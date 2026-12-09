/* Reads one named file out of a .zip (miniz) or .7z (7-Zip's C decoder)
 * archive. Names match on the last path component, ignoring case, so a ROM
 * set packed inside a subfolder is found too. */
#include <stdlib.h>
#include <string.h>

#include <miniz.h>

#include <7z.h>
#include <7zAlloc.h>
#include <7zBuf.h>
#include <7zCrc.h>
#include <7zFile.h>

#include "port.h"

static int same_name(const char* path, const char* name) {
    const char* base = path;
    const char* p;

    for (p = path; *p; p++) {
        if (*p == '/' || *p == '\\') {
            base = p + 1;
        }
    }
    for (; *base && *name; base++, name++) {
        char a = *base, b = *name;
        if (a >= 'A' && a <= 'Z') {
            a += 'a' - 'A';
        }
        if (b >= 'A' && b <= 'Z') {
            b += 'a' - 'A';
        }
        if (a != b) {
            return 0;
        }
    }
    return *base == 0 && *name == 0;
}

static unsigned char* read_zip(const char* archive, const char* name,
                               size_t* size) {
    mz_zip_archive zip;
    unsigned char* out = NULL;
    mz_uint i, count;

    memset(&zip, 0, sizeof(zip));
    if (!mz_zip_reader_init_file(&zip, archive, 0)) {
        return NULL;
    }
    count = mz_zip_reader_get_num_files(&zip);
    for (i = 0; i < count && !out; i++) {
        char path[1024];
        void* data;
        size_t n = 0;

        mz_zip_reader_get_filename(&zip, i, path, sizeof(path));
        if (!same_name(path, name)) {
            continue;
        }
        data = mz_zip_reader_extract_to_heap(&zip, i, &n, 0);
        if (data) {
            out = malloc(n ? n : 1);
            if (out) {
                memcpy(out, data, n);
                *size = n;
            }
            mz_free(data);
        }
    }
    mz_zip_reader_end(&zip);
    return out;
}

#define SZ_INPUT_BUF (1 << 18)

static unsigned char* read_7z(const char* archive, const char* name,
                              size_t* size) {
    static const ISzAlloc alloc = {SzAlloc, SzFree};
    CFileInStream file;
    CLookToRead2 look;
    CSzArEx db;
    unsigned char* out = NULL;
    Byte* block = NULL;
    size_t block_size = 0;
    UInt32 block_index = 0xFFFFFFFF;
    UInt32 i;

    if (InFile_Open(&file.file, archive) != 0) {
        return NULL;
    }
    FileInStream_CreateVTable(&file);
    file.wres = 0;
    LookToRead2_CreateVTable(&look, False);
    look.buf = ISzAlloc_Alloc(&alloc, SZ_INPUT_BUF);
    if (!look.buf) {
        File_Close(&file.file);
        return NULL;
    }
    look.bufSize = SZ_INPUT_BUF;
    look.realStream = &file.vt;
    LookToRead2_INIT(&look)
    CrcGenerateTable();
    SzArEx_Init(&db);
    if (SzArEx_Open(&db, &look.vt, &alloc, &alloc) == SZ_OK) {
        for (i = 0; i < db.NumFiles && !out; i++) {
            UInt16 wide[1024];
            char path[1024];
            size_t len, k, offset = 0, got = 0;

            if (SzArEx_IsDir(&db, i)) {
                continue;
            }
            len = SzArEx_GetFileNameUtf16(&db, i, NULL);
            if (len > 1024) {
                continue;
            }
            SzArEx_GetFileNameUtf16(&db, i, wide);
            for (k = 0; k < len; k++) {
                path[k] = wide[k] < 0x80 ? (char)wide[k] : '?';
            }
            if (!same_name(path, name)) {
                continue;
            }
            if (SzArEx_Extract(&db, &look.vt, i, &block_index, &block,
                               &block_size, &offset, &got, &alloc,
                               &alloc) == SZ_OK) {
                out = malloc(got ? got : 1);
                if (out) {
                    memcpy(out, block + offset, got);
                    *size = got;
                }
            }
        }
    }
    ISzAlloc_Free(&alloc, block);
    SzArEx_Free(&db, &alloc);
    ISzAlloc_Free(&alloc, look.buf);
    File_Close(&file.file);
    return out;
}

static int has_suffix(const char* s, const char* suffix) {
    size_t n = strlen(s), m = strlen(suffix);
    return n >= m && same_name(s + n - m, suffix);
}

int PortArchiveKind(const char* path) {
    return has_suffix(path, ".zip") ? 1 : has_suffix(path, ".7z") ? 2 : 0;
}

unsigned char* PortArchiveRead(const char* archive, const char* name,
                               size_t* size) {
    switch (PortArchiveKind(archive)) {
    case 1:
        return read_zip(archive, name, size);
    case 2:
        return read_7z(archive, name, size);
    }
    return NULL;
}
