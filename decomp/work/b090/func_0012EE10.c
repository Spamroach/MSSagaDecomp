#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SlcSortieRec { u8 pad0[0xA]; s16 msNo; u8 padC[8]; } SlcSortieRec;
typedef struct SlcMsRec { u8 pad0[0x18]; u16 kind; u8 pad1A[0x4A]; } SlcMsRec;
typedef struct SlcGameData {
    u8 pad0[0x12F54];
    u16 sortie[5];
    u8 pad12F5E[0x4A];
    SlcSortieRec unit[1];
    u8 pad12FBC[0x8B4E];
    SlcMsRec ms[16];
} SlcGameData;
#define SLC_GAME_DATA ((SlcGameData *)0x01FDD000)
/* code */
/* Returns 1 if any of the five sortie slots holds a unit whose MS kind belongs to the special camera set. */
s32 func_0012EE10(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (SLC_GAME_DATA->sortie[i] != 0xFFFF) {
            /* MS record lookup written as "shift the whole block by msNo records" (needed to match) */
            switch (((SlcGameData *)((u8 *)SLC_GAME_DATA + SLC_GAME_DATA->unit[SLC_GAME_DATA->sortie[i]].msNo * sizeof(SlcMsRec)))->ms[0].kind) {
            case 0x129: case 0x12A: case 0x12B: case 0x12C: case 0x12D: case 0x12E:
            case 0x13B: case 0x13C: case 0x13D: case 0x13E: case 0x13F: case 0x140: case 0x141: case 0x142:
            case 0x14D: case 0x14E: case 0x14F: case 0x150: case 0x151: case 0x152: case 0x153: case 0x154: case 0x155:
            case 0x158:
            case 0x15B: case 0x15C: case 0x15D: case 0x15E:
                return 1;
            }
        }
    }
    return 0;
}
