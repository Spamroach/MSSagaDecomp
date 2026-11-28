#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecRgstCamera { s32 dataNo; s16 cameraNo; s8 kind; s8 unk7; s8 loaded; s8 unk9; u8 padA[2]; } SecRgstCamera;
extern SecRgstCamera D_005ED040[20];
typedef struct SecCameraInfo { s16 dataNo; u8 pad2[0x2A]; } SecCameraInfo;
extern SecCameraInfo D_0059EAB8[];
typedef struct SecUnitCamera { u16 cameraNo; u16 cameraNoEx; u8 pad4[4]; } SecUnitCamera;
extern SecUnitCamera D_005A2870[];
extern s8 D_005A2950[];
extern s8 func_00570998(s8 kind);
extern s16 func_00570A70(u16 kind, u16 atk, s16 unit);
extern s32 func_00570F58(s8 side, s8 sel);
/* code */
/* Picks the battle camera for an action of the given kind and registers it in a free camera slot. */
void SEC_RgstCameraData(u16 kind, u16 atk, u16 def, s16 unit, s8 mode)
{
    s32 idx;
    s32 rnd;
    s16 cam;
    s32 atkType;
    s32 defType;
    s8 unitCam;

    idx = func_00570998(-1);
    D_005ED040[idx].unk7 = -1;
    D_005ED040[idx].kind = kind;
    D_005ED040[idx].loaded = 0;
    D_005ED040[idx].unk9 = 0;
    switch (kind) {
    case 21:
        mode = 1;
    case 0:
        if (func_00570F58(1, atk) == 1 || func_00570F58(1, def) == 1) {
            rnd = RND_Godo0() >> 30;
            cam = func_00570A70(kind, atk, unit);
            if (cam == -1) {
                if (atk < 6) {
                    D_005ED040[idx].cameraNo = rnd + 0x51;
                } else {
                    D_005ED040[idx].cameraNo = rnd + 0x6F;
                }
            } else {
                D_005ED040[idx].cameraNo = cam;
            }
        } else {
            if (mode == 1 || mode == 3) {
                rnd = 10;
            } else {
                rnd = 0;
                if (mode == 2) {
                    rnd = ((RND_Godo0() >> 8) * 10) >> 24;
                }
            }
            if (rnd < 7) {
                D_005ED040[idx].dataNo = -1;
                D_005ED040[idx].cameraNo = -1;
                break;
            }
            rnd = RND_Godo0() >> 30;
            if (atk < 6) {
                D_005ED040[idx].cameraNo = rnd + 0x51;
                D_005ED040[idx].dataNo = D_0059EAB8[rnd + 0x51].dataNo;
                break;
            }
            cam = func_00570A70(kind, atk, unit);
            if (cam == -1) {
                D_005ED040[idx].cameraNo = rnd + 0x6F;
            } else {
                D_005ED040[idx].cameraNo = cam;
            }
        }
        D_005ED040[idx].dataNo = D_0059EAB8[D_005ED040[idx].cameraNo].dataNo;
        break;
    case 22:
        mode = 1;
    case 1:
        if (func_00570F58(1, atk) == 1 || func_00570F58(1, def) == 1) {
            rnd = RND_Godo0() >> 31;
            switch (atk) {
            case 0: atkType = 2; break;
            case 1: atkType = 0; break;
            case 2: atkType = 1; break;
            case 6: atkType = 9; break;
            case 7: atkType = 7; break;
            case 8: atkType = 6; break;
            case 9: atkType = 8; break;
            case 10: atkType = 10; break;
            }
            switch (def) {
            case 0: defType = 2; break;
            case 1: defType = 0; break;
            case 2: defType = 1; break;
            case 6: defType = 9; break;
            case 7: defType = 7; break;
            case 8: defType = 6; break;
            case 9: defType = 8; break;
            case 10: defType = 10; break;
            }
            switch (atkType) {
            case 0:
                D_005ED040[idx].cameraNo = defType + 0xF + rnd * 5;
                break;
            case 1:
                D_005ED040[idx].cameraNo = defType + 0x19 + rnd * 5;
                break;
            case 2:
                D_005ED040[idx].cameraNo = defType + 0x23 + rnd * 5;
                break;
            case 6:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = defType + 0x33 + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 7:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = defType + 0x39 + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 8:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = defType + 0x3F + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 9:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = defType + 0x45 + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 10:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = defType + 0x4B + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            }
        } else {
            if (mode == 1 || mode == 3) {
                rnd = 10;
            } else {
                rnd = 0;
                if (mode == 2) {
                    rnd = ((RND_Godo0() >> 8) * 10) >> 24;
                }
            }
            if (rnd < 7) {
                D_005ED040[idx].dataNo = -1;
                D_005ED040[idx].cameraNo = -1;
                break;
            }
            rnd = RND_Godo0() >> 31;
            switch (atk) {
            case 0: atkType = 2; break;
            case 1: atkType = 0; break;
            case 2: atkType = 1; break;
            case 6: atkType = 9; break;
            case 7: atkType = 7; break;
            case 8: atkType = 6; break;
            case 9: atkType = 8; break;
            case 10: atkType = 10; break;
            }
            switch (def) {
            case 0: defType = 2; break;
            case 1: defType = 0; break;
            case 2: defType = 1; break;
            case 6: defType = 9; break;
            case 7: defType = 7; break;
            case 8: defType = 6; break;
            case 9: defType = 8; break;
            case 10: defType = 10; break;
            }
            switch (atkType) {
            case 0:
                D_005ED040[idx].cameraNo = defType + 0xF + rnd * 5;
                break;
            case 1:
                D_005ED040[idx].cameraNo = defType + 0x19 + rnd * 5;
                break;
            case 2:
                D_005ED040[idx].cameraNo = defType + 0x23 + rnd * 5;
                break;
            case 6:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = defType + 0x33 + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 7:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = defType + 0x39 + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 8:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = defType + 0x3F + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 9:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = defType + 0x45 + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 10:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = defType + 0x4B + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            }
        }
        D_005ED040[idx].dataNo = D_0059EAB8[D_005ED040[idx].cameraNo].dataNo;
        break;
    case 13:
        if (atk < 6) {
            unitCam = D_005A2950[unit];
            if (unitCam == -1) {
                D_005ED040[idx].cameraNo = unitCam;
                D_005ED040[idx].dataNo = unitCam;
            } else {
                D_005ED040[idx].cameraNo = D_005A2870[unitCam].cameraNo;
                D_005ED040[idx].dataNo = D_0059EAB8[(s16)D_005A2870[unitCam].cameraNo].dataNo;
            }
        } else {
            cam = func_00570A70(kind, atk, unit);
            if (cam != -1) {
                D_005ED040[idx].cameraNo = cam;
                D_005ED040[idx].dataNo = D_0059EAB8[cam].dataNo;
            } else {
                unitCam = D_005A2950[unit];
                if (unitCam == -1) {
                    D_005ED040[idx].cameraNo = cam;
                    D_005ED040[idx].dataNo = cam;
                } else {
                    D_005ED040[idx].cameraNo = D_005A2870[unitCam].cameraNoEx;
                    D_005ED040[idx].dataNo = D_0059EAB8[(s16)D_005A2870[unitCam].cameraNoEx].dataNo;
                }
            }
        }
        break;
    case 36:
        rnd = RND_Godo0() >> 31;
        if (atk < 6) {
            rnd = rnd * 5 + 0x15;
        } else {
            rnd = rnd * 3 + 0x33;
        }
        D_005ED040[idx].cameraNo = rnd;
        D_005ED040[idx].dataNo = D_0059EAB8[rnd].dataNo;
        break;
    case 11:
        if (def >= 6) {
            cam = func_00570A70(kind, atk, unit);
            if (cam != -1) {
                D_005ED040[idx].cameraNo = cam;
                D_005ED040[idx].dataNo = D_0059EAB8[cam].dataNo;
                break;
            }
        }
        D_005ED040[idx].dataNo = 0x35E;
        D_005ED040[idx].cameraNo = 0x97;
        break;
    default:
        D_005ED040[idx].unk9 = -1;
        D_005ED040[idx].cameraNo = -1;
        D_005ED040[idx].dataNo = -1;
        D_005ED040[idx].kind = -1;
        D_005ED040[idx].unk7 = -1;
        D_005ED040[idx].loaded = -1;
        break;
    }
}
