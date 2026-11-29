#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecOpeningCamera { s32 cameraNo; s32 nextCamera; s32 unk8; u8 padC[0x3C]; } SecOpeningCamera;
/* code */
/* Looks up the opening camera of the first enemy on the field by its body part and returns that camera's third value (-1 when none has one). */
s16 func_005711F0(void)
{
    s32 i;
    s32 opCamera;

    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F60[i].unk0 != 0xFFFF) {
            switch (GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk2].unk3A[0]) {
            case 0x12C:
            case 0x12D:
            case 0x12E:
                opCamera = 0;
                break;
            case 0x14E:
            case 0x14F:
                opCamera = 1;
                break;
            case 0x14D:
                opCamera = 2;
                break;
            case 0x158:
                opCamera = 4;
                break;
            case 0x15B:
            case 0x15C:
                opCamera = 3;
                break;
            case 0x150:
            case 0x151:
                opCamera = 5;
                break;
            case 0x154:
            case 0x155:
                opCamera = 6;
                break;
            case 0x152:
            case 0x153:
                opCamera = 7;
                break;
            case 0x15D:
                opCamera = 8;
                break;
            case 0x15E:
                opCamera = 9;
                break;
            case 0x13B:
            case 0x13C:
                opCamera = 10;
                break;
            case 0x13F:
            case 0x140:
                opCamera = 12;
                break;
            case 0x141:
            case 0x142:
                opCamera = 11;
                break;
            case 0x159:
            case 0x15A:
                opCamera = 13;
                break;
            case 0x13D:
            case 0x13E:
                opCamera = 14;
                break;
            case 0x129:
            case 0x12A:
            case 0x12B:
                opCamera = 15;
                break;
            case 0x125:
            case 0x127:
                opCamera = 16;
                break;
            default:
                opCamera = -1;
                break;
            }
            if (opCamera != -1) {
                return D_005A29C0[opCamera].unk8;
            }
        }
    }
    return -1;
}
