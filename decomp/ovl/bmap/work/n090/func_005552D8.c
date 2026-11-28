#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapChengInfo { s16 unk0; s16 unk2; s16 unk4; u8 pad6[2]; f32 pos[3]; f32 rot[3]; u8 pad20[0x10]; } FmapChengInfo;
typedef struct CmmvReturnSave { u8 pad0[0x257A]; s16 mapNo; f32 pos[3]; f32 rot[3]; u8 pad2594[0x2DC]; s16 unk2870; u8 pad2872[2]; s16 unk2874; } CmmvReturnSave;
#define CMMV_RETURN_SAVE ((CmmvReturnSave *)0x01FFD000)
extern void FMAP_ChengGet(FmapChengInfo *info);
extern s32 D_00594DBC;
/* code */
/* Saves the player's current field map and position as the map to return to (previous map kept in D_00594DBC). */
void func_005552D8(void)
{
    FmapChengInfo info;

    FMAP_ChengGet(&info);
    D_00594DBC = (u16)CMMV_RETURN_SAVE->mapNo;
    CMMV_RETURN_SAVE->mapNo = info.unk2;
    CMMV_RETURN_SAVE->unk2870 = -1;
    CMMV_RETURN_SAVE->pos[0] = info.pos[0];
    CMMV_RETURN_SAVE->pos[1] = info.pos[1];
    CMMV_RETURN_SAVE->pos[2] = info.pos[2];
    CMMV_RETURN_SAVE->rot[0] = info.rot[0];
    CMMV_RETURN_SAVE->rot[1] = info.rot[1];
    CMMV_RETURN_SAVE->rot[2] = info.rot[2];
}
