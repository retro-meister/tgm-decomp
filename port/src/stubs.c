/* Placeholders for everything the port does not implement yet. Each one
 * reports its first call so a run shows what the game actually reaches. */
#include <stdio.h>

#define STUB(name)                                                             \
    long name() {                                                              \
        static int seen;                                                       \
        if (!seen) {                                                           \
            seen = 1;                                                          \
            fprintf(stderr, "[stub] %s\n", #name);                             \
        }                                                                      \
        return 0;                                                              \
    }

/* PSY-Q functions missing from PsyZ */
STUB(ChangeTh)
STUB(CloseTh)
STUB(GsInit3D)
STUB(GsSetRefViewLUnit)
STUB(KanjiFntClose)
STUB(KanjiFntFlush)
STUB(KanjiFntOpen)
STUB(KanjiFntPrint)
STUB(MulRotMatrix0)
STUB(OpenTh)
STUB(ScaleMatrixL)

/* ZN board library */
STUB(ZnBiosB60)
STUB(ZnBusRegGet)
STUB(ZnBusRegSet)
STUB(ZnCoinOutClear)
STUB(ZnCoinOutClear2)
STUB(ZnCoinOutSet)
STUB(ZnCoinOutSet2)
STUB(ZnEepromRead)
STUB(ZnEepromWrite)
STUB(ZnPadRead)
STUB(ZnSystemRead)

/* Hand-written assembly and unidentified SDK functions */
STUB(func_8005018C)
STUB(func_80050BD0)
STUB(func_80051578)
STUB(func_80051620)
STUB(func_80051738)
STUB(func_80051854)
STUB(func_8005186C)
STUB(func_80051890)
STUB(func_80051ABC)
STUB(func_800558DC)
STUB(func_8005E92C)
STUB(func_8005EBEC)

/* Sound bank (VAB header and body) that the arcade build links into MAIN.BIN. */
unsigned char D_8007A820[4];
unsigned char D_8007B844[4];

/* Defined in rom_writer.c, which the port leaves out. */
void *D_801711D4;

void PortBreak(int code) {
    fprintf(stderr, "[break] %d\n", code);
}
