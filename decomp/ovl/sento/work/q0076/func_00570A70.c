#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecOpeningCamera { union { s32 no[18]; struct { s32 cameraNo; s32 nextCamera; s32 unk8; }; }; } SecOpeningCamera;
extern SecOpeningCamera D_005A29C0[];
extern s32 func_00570DA0(u16 msNo);
extern s16 func_00570E80(u16 msNo, s16 weaponNo);
/* code */
/* Returns the camera number of one kind from the opening-camera table of an enemy slot's mobile suit (-1 when there is none). */
s32 func_00570A70(u16 kind, u16 slot, s16 partNo)
{
    s32 index;
    s32 i;
    s8 pos;
    u16 kindNo;
    u16 msNo;

    if ((u16)(slot - 6) >= 5) {
        return -1;
    }
    if (GLB_DATA->unk12F60[slot - 6].unk0 == 0xFFFF) {
        return -1;
    }
    msNo = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2;
    kindNo = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk4;
    switch (kind) {
    case 0:
    case 21:
        index = func_00570DA0(msNo);
        if (index != -1) {
            pos = func_00570E80(msNo, partNo);
            return (s16)D_005A29C0[index].no[pos + 3];
        }
        break;
    case 1:
    case 22:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].no[8];
        }
        break;
    case 13:
        index = func_00570DA0(msNo);
        if (index != -1) {
            pos = 0;
            for (i = 0; i < 14; i++) {
                if (GLB_DATA->unk144C8[kindNo].unk54[i] == 0xFFFF) {
                    continue;
                }
                if (GLB_DATA->unk144C8[kindNo].unk54[i] == partNo) {
                    break;
                }
                pos++;
            }
            if (i < 14) {
                return (s16)D_005A29C0[index].no[pos + 9];
            }
        }
        break;
    case 11:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].no[14];
        }
        break;
    case 15:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].no[15];
        }
        break;
    case 17:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].nextCamera;
        }
        break;
    case 18:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].unk8;
        }
        break;
    case 19:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].no[16];
        }
        break;
    case 20:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].no[0];
        }
        break;
    case 14:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].no[17];
        }
        break;
    }
    return -1;
}
