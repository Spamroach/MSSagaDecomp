#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MakeMsWork { u16 stat; u16 unitNo; u8 readId; s8 cloned; u8 unk6; u8 unk7; u16 unk8[3][16]; u8 unk68[16]; s8 unk78[16]; u16 unk88[3][16]; u8 unkE8[16]; s16 unkF8[16]; s8 unk118[16]; } MakeMsWork;
extern u8 D_005995D8[][3];
extern s8 D_00599F80[9];
extern s8 D_00599F90[8];
extern s8 D_00599F98[5];
extern s8 D_00599FA0[5];
extern u8 D_00599FA8[][9];
extern u8 D_0059A108[][8];
extern u8 D_0059A240[];
extern u8 D_0059A270[];
extern u8 D_0059A2A0[][5];
extern u8 D_0059A398[][5];
extern u8 D_0059A940[];
extern s16 D_0059AB10[];
/* code */
/* Removes the geometry, sub models and texture dictionary that MS part slot `part` added to the build model. */
void func_00572748(MakeMsWork *work, u8 part)
{
    u16 partId;
    u16 bodyId;
    u8 i;
    s32 j;
    s32 modelNo;
    s32 txdNo;

    partId = work->unk8[0][part];
    bodyId = work->unk8[0][0];
    if (partId == 0xFFFF) {
        return;
    }
    switch (part) {
    case 0:
        for (i = 0; i < 9; i++) {
            if (D_00599FA8[partId][i] == 1) {
                B3D_RemoveGeometry(3, D_00599F80[i]);
            }
        }
        txdNo = 0x36;
        modelNo = 10;
        for (j = 0; j < 3; j++) {
            if (D_005995D8[partId][j] != 0) {
                B3D_RemoveChildModel(modelNo);
                B3D_DelModel(modelNo);
                modelNo++;
                B3D_DelTextureDictionary(txdNo);
                txdNo++;
            }
        }
        work->unk6 = 0;
        break;
    case 1:
        for (i = 0; i < 8; i++) {
            if (D_0059A108[partId - 0x27][i] == 1) {
                B3D_RemoveGeometry(3, D_00599F90[i]);
            }
        }
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            if (D_0059A398[partId - 0x7F][i] == 1) {
                B3D_RemoveGeometry(3, D_00599FA0[i]);
            }
        }
        break;
    case 3:
        for (i = 0; i < 5; i++) {
            if (D_0059A2A0[partId - 0x4E][i] == 1) {
                B3D_RemoveGeometry(3, D_00599F98[i]);
            }
        }
        break;
    case 4:
        if (D_0059A270[partId - 0xDD] == 1) {
            B3D_RemoveGeometry(3, 0x14);
        }
        break;
    case 5:
        if (D_0059A240[partId - 0xAE] == 1) {
            B3D_RemoveGeometry(3, 0x13);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        if (partId != 0xFFFF) {
            if (work->unitNo & 0x8000) {
                partId = partId - 0x19C;
            } else {
                partId = partId - 0x19C;
            }
            B3D_RemoveGeometry(3, D_0059A940[partId]);
        }
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        B3D_RemoveGeometry(3, D_0059AB10[partId - 0x15F]);
        if (partId >= 0x16B && partId < 0x174) {
            if (bodyId != 0xFFFF && D_00599FA8[bodyId][2] == 1) {
                B3D_ModelSetNodeDisp(3, 4, 0);
            }
            work->unk7 = 1;
            if (partId == 0x16E) {
                B3D_RemoveGeometry(3, 0x28);
                B3D_RemoveGeometry(3, 0x29);
                B3D_RemoveGeometry(3, 0x2A);
                B3D_RemoveGeometry(3, 0x2B);
            }
        }
        break;
    }
    B3D_DelTextureDictionary(part + 0x26);
}
