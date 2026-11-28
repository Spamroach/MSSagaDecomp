#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 D_004EFB24;
extern s32 D_004EFB30;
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
/* Picks the opening camera (file id and camera index) from the MS kinds of the five sortie slots. */
void func_0012EC30(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (SLC_GAME_DATA->sortie[i] != 0xFFFF) {
            /* MS record lookup written as "shift the whole block by msNo records" (needed to match) */
            switch (((SlcGameData *)((u8 *)SLC_GAME_DATA + SLC_GAME_DATA->unit[SLC_GAME_DATA->sortie[i]].msNo * sizeof(SlcMsRec)))->ms[0].kind) {
            case 0x12C: case 0x12D: case 0x12E:
                D_004EFB24 = 0x36B;
                D_004EFB30 = 10;
                break;
            case 0x14E: case 0x14F:
                D_004EFB24 = 0x383;
                D_004EFB30 = 11;
                break;
            case 0x14D:
                D_004EFB24 = 0x38A;
                D_004EFB30 = 12;
                break;
            case 0x158:
                D_004EFB24 = 0x398;
                D_004EFB30 = 14;
                break;
            case 0x15B: case 0x15C:
                D_004EFB24 = 0x38F;
                D_004EFB30 = 13;
                break;
            case 0x150: case 0x151:
                D_004EFB24 = 0x39E;
                D_004EFB30 = 15;
                break;
            case 0x154: case 0x155:
                D_004EFB24 = 0x3A6;
                D_004EFB30 = 16;
                break;
            case 0x152: case 0x153:
                D_004EFB24 = 0x3AE;
                D_004EFB30 = 17;
                break;
            case 0x15D:
                D_004EFB24 = 0x3B6;
                D_004EFB30 = 18;
                break;
            case 0x15E:
                D_004EFB24 = 0x3CA;
                D_004EFB30 = 19;
                break;
            case 0x13B: case 0x13C:
                D_004EFB24 = 0x374;
                D_004EFB30 = 20;
                break;
            case 0x141: case 0x142:
                D_004EFB24 = 0x3C1;
                D_004EFB30 = 21;
                break;
            case 0x13F: case 0x140:
                D_004EFB24 = 0x3C1;
                D_004EFB30 = 22;
                break;
            case 0x159: case 0x15A:
                D_004EFB24 = 0x398;
                D_004EFB30 = 23;
                break;
            case 0x13D: case 0x13E:
                D_004EFB24 = 0x362;
                D_004EFB30 = 24;
                break;
            case 0x129: case 0x12A: case 0x12B:
                D_004EFB24 = 0x37C;
                D_004EFB30 = 25;
                break;
            }
        }
    }
}
