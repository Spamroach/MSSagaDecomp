#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MakeMsWork { u16 stat; u16 unitNo; u8 readId; s8 cloned; u8 unk6; u8 unk7; u16 unk8[3][16]; u8 unk68[16]; s8 unk78[16]; u16 unk88[3][16]; u8 unkE8[16]; s16 unkF8[16]; s8 unk118[16]; } MakeMsWork;
extern Task *D_0059AB9C;
extern void func_00572748(MakeMsWork *work, u8 slot);
extern LdmsPartFile D_00599050[];
extern LdmsPartFile D_00599750[];
/* code */
/* Sets the MS model request from stock unit stockNo of the save data: body frame, parts and weapons. */
s32 MakeMS_SetStockUnitNo(s32 stockNo)
{
    MakeMsWork *work;
    GlbRecBD8 *stock;
    s32 i;
    u8 color;
    u8 kind;

    if (stockNo >= 45) {
        PS2_SysError3("MKMS: MSNO ERROR", stockNo, 0, 0, 0);
    }
    work = (MakeMsWork *)D_0059AB9C->state;
    stock = &GLB_DATA->unkBD8[stockNo];
    for (i = 0; i < 16; i++) {
        work->unk8[2][i] = 0xFFFF;
        work->unk88[2][i] = 0xFFFF;
        if (work->unk8[0][i] != 0xFFFF) {
            func_00572748(work, i);
            work->unk8[0][i] = 0xFFFF;
            work->unk88[0][i] = 0xFFFF;
        }
    }
    if (work->cloned == 0) {
        B3D_CloneModel(boneModelHandle, 3);
        work->cloned = 1;
    }
    work->unk8[2][0] = stock->unk20[0];
    work->unk88[2][0] = D_00599050[stock->unk20[0]].txdFileId + stock->unk34[0];
    if (stock->unk20[5] != 0xFFFF) {
        work->unk8[2][1] = stock->unk20[5];
        work->unk88[2][1] = D_00599050[stock->unk20[5]].txdFileId + stock->unk34[5];
    } else if (work->unk8[0][1] != 0xFFFF || work->unk8[1][1] != 0xFFFF) {
        work->unk88[2][1] = work->unk8[2][1] = 0xFFFE;
    }
    if (stock->unk20[4] != 0xFFFF) {
        work->unk8[2][2] = stock->unk20[4];
        work->unk88[2][2] = D_00599050[stock->unk20[4]].txdFileId + stock->unk34[4];
    } else if (work->unk8[0][2] != 0xFFFF || work->unk8[1][2] != 0xFFFF) {
        work->unk88[2][2] = work->unk8[2][2] = 0xFFFE;
    }
    if (stock->unk20[3] != 0xFFFF) {
        work->unk8[2][3] = stock->unk20[3];
        work->unk88[2][3] = D_00599050[stock->unk20[3]].txdFileId + stock->unk34[3];
    } else if (work->unk8[0][3] != 0xFFFF || work->unk8[1][3] != 0xFFFF) {
        work->unk88[2][3] = work->unk8[2][3] = 0xFFFE;
    }
    if (stock->unk20[2] != 0xFFFF) {
        work->unk8[2][4] = stock->unk20[2];
        work->unk88[2][4] = D_00599050[stock->unk20[2]].txdFileId + stock->unk34[2];
    } else if (work->unk8[0][4] != 0xFFFF || work->unk8[1][4] != 0xFFFF) {
        work->unk88[2][4] = work->unk8[2][4] = 0xFFFE;
    }
    if (stock->unk20[1] != 0xFFFF) {
        work->unk8[2][5] = stock->unk20[1];
        work->unk88[2][5] = D_00599050[stock->unk20[1]].txdFileId + stock->unk34[1];
    } else if (work->unk8[0][5] != 0xFFFF || work->unk8[1][5] != 0xFFFF) {
        work->unk88[2][5] = work->unk8[2][5] = 0xFFFE;
    }

    for (i = 0; i < 4; i++) {
        if (stock->unk20[6 + i] != 0xFFFF && D_00599750[stock->unk20[6 + i] - 0x15F].fileId != -1) {
            kind = ((GlbRecF6A8 *)0x01FEC6A8)[GLB_DATA->unk22FC[stock->unk20[6 + i]].unk20].unk0;
            if (kind != 8 && kind != 10) {
                color = stock->unk34[6];
            } else {
                color = stock->unk34[7];
            }
            work->unk8[2][12 + i] = stock->unk20[6 + i];
            work->unk88[2][12 + i] = D_00599750[stock->unk20[6 + i] - 0x15F].txdFileId + color;
        } else if (work->unk8[0][12 + i] != 0xFFFF || work->unk8[1][12 + i] != 0xFFFF) {
            work->unk8[2][12 + i] = 0xFFFE;
            work->unk88[2][12 + i] = 0xFFFE;
        }
    }
    for (i = 0; i < 6; i++) {
        if (work->unk8[0][6 + i] != 0xFFFF || work->unk8[1][6 + i] != 0xFFFF) {
            work->unk8[2][6 + i] = 0xFFFE;
            work->unk88[2][6 + i] = 0xFFFE;
        }
    }
    work->unitNo = stockNo | 0x8000;
    work->stat = 1;
    if (work->unk8[0][0] == work->unk8[2][0]) {
        work->unk6 = 1;
    } else {
        work->unk6 = 0;
    }
    return 1;
}
