#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24[6]; } FmapIventInfo;
typedef struct CmmvReturnSave { u8 pad0[0x257A]; s16 mapNo; f32 pos[3]; f32 rot[3]; u8 pad2594[0x2DC]; s16 unk2870; u8 pad2872[2]; s16 unk2874; } CmmvReturnSave;
#define CMMV_RETURN_SAVE ((CmmvReturnSave *)0x01FFD000)
extern s32 D_00594DBC;
/* code */
/* Sets the map to return to (map number, entry point and position) from a map event (previous map kept in D_00594DBC). */
void func_00555348(FmapIventInfo *info)
{
    D_00594DBC = (u16)CMMV_RETURN_SAVE->mapNo;
    CMMV_RETURN_SAVE->mapNo = info->mapNo;
    CMMV_RETURN_SAVE->unk2874 = CMMV_RETURN_SAVE->unk2870 = info->unk8;
    CMMV_RETURN_SAVE->pos[0] = info->pos[0];
    CMMV_RETURN_SAVE->pos[1] = info->pos[1];
    CMMV_RETURN_SAVE->pos[2] = info->pos[2];
    CMMV_RETURN_SAVE->rot[0] = info->rot[0];
    CMMV_RETURN_SAVE->rot[1] = info->rot[1];
    CMMV_RETURN_SAVE->rot[2] = info->rot[2];
}
