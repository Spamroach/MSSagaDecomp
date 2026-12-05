#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Copies the geometry of the part model just loaded for slot `part` (model 0xD) into the build model, then frees model 0xD. */
void func_00572248(MakeMsWork *work, u8 part)
{
    u16 partId;
    u16 type;
    u16 bodyId;
    u8 i;

    partId = work->unk8[1][part];
    switch (part) {
    case 0:
        for (i = 0; i < 9; i++) {
            if (D_00599FA8[partId][i] == 1) {
                B3D_AddGeometry(3, D_00599F80[i], 0xD, D_00599F80[i]);
            }
        }
        if (work->unk7 == 0 && D_00599FA8[partId][2] == 1) {
            B3D_ModelSetNodeDisp(3, 4, 1);
        }
        break;
    case 1:
        for (i = 0; i < 8; i++) {
            if (D_0059A108[partId - 0x27][i] == 1) {
                B3D_AddGeometry(3, D_00599F90[i], 0xD, D_00599F90[i]);
            }
        }
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            if (D_0059A398[partId - 0x7F][i] == 1) {
                B3D_AddGeometry(3, D_00599FA0[i], 0xD, D_00599FA0[i]);
            }
        }
        break;
    case 3:
        for (i = 0; i < 5; i++) {
            if (D_0059A2A0[partId - 0x4E][i] == 1) {
                B3D_AddGeometry(3, D_00599F98[i], 0xD, D_00599F98[i]);
            }
        }
        break;
    case 4:
        if (D_0059A270[partId - 0xDD] == 1) {
            B3D_AddGeometry(3, 0x14, 0xD, 0x14);
        }
        break;
    case 5:
        if (D_0059A240[partId - 0xAE] == 1) {
            B3D_AddGeometry(3, 0x13, 0xD, 0x13);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        partId = 0xFFFF;
        if (work->unitNo & 0x8000) {
            type = 0xFFFF;
        } else {
            type = MS_WORK->unk1DC8[work->unitNo].parts[part - 6].type;
            partId = MS_WORK->unk1DC8[work->unitNo].parts[part - 6].part - 0x19C;
        }
        switch (type) {
        case 0:
        case 1:
        case 5:
            break;
        case 4:
            if (partId >= 0x17) {
                partId += 0x1A1;
            }
        case 2:
        case 3:
            B3D_AddGeometry(3, D_0059A940[partId], 0xD, D_0059A940[partId]);
            break;
        }
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        if (work->unitNo & 0x8000) {
            u32 stockNo = work->unitNo;
            stockNo &= 0x7FFF;
            partId = MS_WORK->unkBF8[stockNo].unkC[part - 12] - 0x15F;
            bodyId = MS_WORK->unkBF8[stockNo].unk0;
        } else {
            partId = MS_WORK->unk1DC8[work->unitNo].unk3E[part - 12] - 0x15F;
            bodyId = MS_WORK->unk1DC8[work->unitNo].unk32;
        }
        B3D_AddGeometry(3, D_0059AB10[partId], 0xD, D_0059AB10[partId]);
        partId += 0x15F;
        if (partId >= 0x16B && partId < 0x174) {
            if (work->unk8[0][0] == bodyId && D_00599FA8[bodyId][2] == 1) {
                B3D_ModelSetNodeDisp(3, 4, 1);
            }
            work->unk7 = 0;
            if (partId == 0x16E) {
                B3D_AddGeometry(3, 0x28, 0xD, 0x28);
                B3D_AddGeometry(3, 0x29, 0xD, 0x29);
                B3D_AddGeometry(3, 0x2A, 0xD, 0x2A);
                B3D_AddGeometry(3, 0x2B, 0xD, 0x2B);
            }
        }
        break;
    }
    B3D_DelModel(0xD);
}
