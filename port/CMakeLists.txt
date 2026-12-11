cmake_minimum_required(VERSION 3.21..3.31)

project(tgmj C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(psyz/psyz psyz)

# Archive readers for the user's ROM set: miniz for .zip, 7-Zip's C decoder
# for .7z. See THIRD_PARTY.md.
set(MZ ${CMAKE_CURRENT_SOURCE_DIR}/miniz)
add_library(miniz STATIC
    ${MZ}/miniz.c ${MZ}/miniz_tdef.c ${MZ}/miniz_tinfl.c ${MZ}/miniz_zip.c)
target_include_directories(miniz PUBLIC ${MZ})
target_compile_options(miniz PRIVATE -w)

set(SZ ${CMAKE_CURRENT_SOURCE_DIR}/lzma)
add_library(sevenzip_dec STATIC
    ${SZ}/7zAlloc.c ${SZ}/7zArcIn.c ${SZ}/7zBuf.c ${SZ}/7zCrc.c
    ${SZ}/7zCrcOpt.c ${SZ}/7zDec.c ${SZ}/7zFile.c ${SZ}/7zStream.c
    ${SZ}/Bcj2.c ${SZ}/Bra.c ${SZ}/Bra86.c ${SZ}/BraIA64.c ${SZ}/CpuArch.c
    ${SZ}/Delta.c ${SZ}/Lzma2Dec.c ${SZ}/LzmaDec.c ${SZ}/Ppmd7.c
    ${SZ}/Ppmd7Dec.c)
target_compile_definitions(sevenzip_dec PRIVATE Z7_PPMD_SUPPORT Z7_EXTRACT_ONLY)
target_include_directories(sevenzip_dec PUBLIC ${SZ})
target_compile_options(sevenzip_dec PRIVATE -w)

# The game source is shared with the matching build. Files that only exist
# for the arcade board's development hardware are left out.
file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/../src/*.c)
list(FILTER GAME_SOURCES EXCLUDE REGEX "/test/(flash_rom|rom_writer|cd)\\.c$")

# Japanese text is UTF-8 inside SJIS(...); tools/sjis.py turns those files into
# copies with the Shift-JIS bytes, which are compiled instead.
find_package(Python3 REQUIRED COMPONENTS Interpreter)
get_filename_component(REPO_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/.. ABSOLUTE)
foreach(source IN LISTS GAME_SOURCES)
    file(STRINGS ${source} uses_sjis REGEX "SJIS\\(" LIMIT_COUNT 1)
    if(NOT uses_sjis)
        continue()
    endif()
    file(RELATIVE_PATH relative ${REPO_ROOT} ${source})
    set(staged ${CMAKE_CURRENT_BINARY_DIR}/sjis/${relative})
    add_custom_command(OUTPUT ${staged}
        COMMAND Python3::Interpreter ${REPO_ROOT}/tools/sjis.py ${relative} ${staged}
        WORKING_DIRECTORY ${REPO_ROOT}
        DEPENDS ${source} ${REPO_ROOT}/tools/sjis.py
        VERBATIM)
    get_filename_component(source_dir ${source} DIRECTORY)
    set_source_files_properties(${staged} PROPERTIES INCLUDE_DIRECTORIES ${source_dir})
    list(REMOVE_ITEM GAME_SOURCES ${source})
    list(APPEND GAME_SOURCES ${staged})
endforeach()

file(GLOB PORT_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.c)

add_executable(tgmj ${GAME_SOURCES} ${PORT_SOURCES} src/coro_switch.S)
target_include_directories(tgmj PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include
    ${CMAKE_CURRENT_SOURCE_DIR}/chips)

# The game keeps its own main(); the port starts first and then calls it.
set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/../src/main.c
    PROPERTIES COMPILE_DEFINITIONS main=game_main)

# Put all game .data/.bss into dedicated contiguous sections for save states
# without modifying any shared decomp source under src/.
set_source_files_properties(${GAME_SOURCES}
    PROPERTIES COMPILE_OPTIONS
    "-include;${CMAKE_CURRENT_SOURCE_DIR}/src/game_sections.h")
add_subdirectory(ui)
target_link_libraries(tgmj PRIVATE controls miniz sevenzip_dec)
if(WIN32)
    target_link_libraries(tgmj PRIVATE ws2_32)
endif()

if(MSVC)
    message(FATAL_ERROR "Build with clang-cl or MinGW; the game source uses GNU C.")
endif()
if(NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR "Build with clang (-DCMAKE_C_COMPILER=clang): save states need its section pragmas.")
endif()
target_compile_options(tgmj PRIVATE
    -fno-strict-aliasing -fwrapv -fsigned-char -fno-common -fgnu89-inline
    -Wno-everything
    -ferror-limit=0
    -Werror=implicit-function-declaration)

# Pointer-size problems (a pointer kept in a 32-bit field or parameter) are the
# work list for making the game 64-bit clean. Turn this on to see them.
option(TGM_POINTER_ERRORS "Fail the build on pointer-size conversions" ON)
if(TGM_POINTER_ERRORS)
    target_compile_options(tgmj PRIVATE
        -Werror=int-conversion
        -Werror=pointer-to-int-cast
        -Werror=int-to-pointer-cast)
endif()
