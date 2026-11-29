#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecRgstCamera { s32 dataNo; s16 cameraNo; s8 kind; s8 unk7; s8 loaded; s8 unk9; u8 padA[2]; } SecRgstCamera;
extern SecRgstCamera D_005ED040[20];
typedef struct SecCameraData { s16 dataNo; s8 kind; u8 pad3; B3dV3d pos; f32 quatX; f32 quatY; f32 quatZ; f32 quatW; f32 fov; s16 nearClip; s16 farClip; s16 frames; u8 pad2A[2]; } SecCameraData;
extern SecCameraData D_0059EAB8[];
typedef struct SecUnitCamera { u16 cameraNo; u16 cameraNoEx; u8 pad4[4]; } SecUnitCamera;
extern SecUnitCamera D_005A2870[];
extern s8 D_005A2950[];
extern s8 func_00570998(s8 kind);
extern s32 func_00570A70(u16 kind, u16 slot, s16 arg2);
extern s32 func_00570F58(s8 side, s8 sel);
/* code */
/* Picks the battle camera for an action of the given kind and registers it in a free camera slot. */
void SEC_RgstCameraData(u16 kind, u16 atk, u16 def, s16 unit, s8 mode)
{
    s32 idx;
    s32 rnd;
    s32 cam;
    s32 atkType;
    s32 defType;
    s8 unitCam;
    s8 unitCamEx;

    idx = func_00570998(-1);
    D_005ED040[idx].kind = kind;
    D_005ED040[idx].loaded = 0;
    D_005ED040[idx].unk9 = 0;
    D_005ED040[idx].unk7 = -1;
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
            D_005ED040[idx].dataNo = D_0059EAB8[D_005ED040[idx].cameraNo].dataNo;
        } else {
            if (mode == 1 || mode == 3) {
                rnd = 10;
            } else if (mode == 2) {
                rnd = ((RND_Godo0() >> 8) * 10) >> 24;
            } else {
                rnd = 0;
            }
            if (rnd < 7) {
                D_005ED040[idx].cameraNo = -1;
                D_005ED040[idx].dataNo = -1;
            } else {
                rnd = RND_Godo0() >> 30;
                if (atk < 6) {
                    D_005ED040[idx].cameraNo = rnd + 0x51;
                    D_005ED040[idx].dataNo = D_0059EAB8[rnd + 0x51].dataNo;
                } else {
                    cam = func_00570A70(kind, atk, unit);
                    if (cam == -1) {
                        D_005ED040[idx].cameraNo = rnd + 0x6F;
                    } else {
                        D_005ED040[idx].cameraNo = cam;
                    }
                    D_005ED040[idx].dataNo = D_0059EAB8[D_005ED040[idx].cameraNo].dataNo;
                }
            }
        }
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
                D_005ED040[idx].cameraNo = (s16)(defType + 0xF) + rnd * 5;
                break;
            case 1:
                D_005ED040[idx].cameraNo = (s16)(defType + 0x19) + rnd * 5;
                break;
            case 2:
                D_005ED040[idx].cameraNo = (s16)(defType + 0x23) + rnd * 5;
                break;
            case 6:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x33) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 7:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x39) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 8:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x3F) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 9:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x45) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 10:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x4B) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            }
            D_005ED040[idx].dataNo = D_0059EAB8[D_005ED040[idx].cameraNo].dataNo;
        } else {
            if (mode == 1 || mode == 3) {
                rnd = 10;
            } else if (mode == 2) {
                rnd = ((RND_Godo0() >> 8) * 10) >> 24;
            } else {
                rnd = 0;
            }
            if (rnd < 7) {
                D_005ED040[idx].cameraNo = -1;
                D_005ED040[idx].dataNo = -1;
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
                D_005ED040[idx].cameraNo = (s16)(defType + 0xF) + rnd * 5;
                break;
            case 1:
                D_005ED040[idx].cameraNo = (s16)(defType + 0x19) + rnd * 5;
                break;
            case 2:
                D_005ED040[idx].cameraNo = (s16)(defType + 0x23) + rnd * 5;
                break;
            case 6:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x33) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 7:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x39) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 8:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x3F) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 9:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x45) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 10:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x4B) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            }
            D_005ED040[idx].dataNo = D_0059EAB8[D_005ED040[idx].cameraNo].dataNo;
        }
        break;
    case 13:
        if (atk >= 6 && (cam = func_00570A70(kind, atk, unit)) != -1) {
            D_005ED040[idx].cameraNo = cam;
            D_005ED040[idx].dataNo = D_0059EAB8[(s16)cam].dataNo;
        } else if (atk < 6) {
            unitCam = D_005A2950[unit];
            if (unitCam != -1) {
                D_005ED040[idx].cameraNo = D_005A2870[unitCam].cameraNo;
                D_005ED040[idx].dataNo = D_0059EAB8[(s16)D_005A2870[unitCam].cameraNo].dataNo;
            } else {
                D_005ED040[idx].dataNo = unitCam;
                D_005ED040[idx].cameraNo = unitCam;
            }
        } else {
            unitCamEx = D_005A2950[unit];
            if (unitCamEx != -1) {
                D_005ED040[idx].cameraNo = D_005A2870[unitCamEx].cameraNoEx;
                D_005ED040[idx].dataNo = D_0059EAB8[(s16)D_005A2870[unitCamEx].cameraNoEx].dataNo;
            } else {
                D_005ED040[idx].dataNo = unitCamEx;
                D_005ED040[idx].cameraNo = unitCamEx;
            }
        }
        break;
    case 36:
        rnd = RND_Godo0() >> 31;
        if (atk < 6) {
            D_005ED040[idx].cameraNo = rnd * 5 + 0x15;
            D_005ED040[idx].dataNo = D_0059EAB8[rnd * 5 + 0x15].dataNo;
        } else {
            D_005ED040[idx].cameraNo = rnd * 3 + 0x33;
            D_005ED040[idx].dataNo = D_0059EAB8[rnd * 3 + 0x33].dataNo;
        }
        break;
    case 11:
        if (def >= 6) {
            cam = func_00570A70(kind, atk, unit);
            if (cam != -1) {
                D_005ED040[idx].cameraNo = cam;
                D_005ED040[idx].dataNo = D_0059EAB8[(s16)cam].dataNo;
                break;
            }
        }
        D_005ED040[idx].cameraNo = 0x97;
        D_005ED040[idx].dataNo = 0x35E;
        break;
    default:
        D_005ED040[idx].dataNo = -1;
        D_005ED040[idx].cameraNo = -1;
        D_005ED040[idx].kind = -1;
        D_005ED040[idx].unk7 = -1;
        D_005ED040[idx].loaded = -1;
        D_005ED040[idx].unk9 = -1;
        break;
    }
}
