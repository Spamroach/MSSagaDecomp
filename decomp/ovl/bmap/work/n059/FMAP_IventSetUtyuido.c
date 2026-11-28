#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapMapObj { s16 id; u16 flags; f32 pos[3]; f32 rot[3]; u8 pad1C[4]; } FmapMapObj;
typedef struct FmapPlayerWork { u16 unk0; u16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 padC[4]; s16 unk10; u8 pad12[0xE]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
typedef struct FmapSaveWork { u8 pad0[0x2594]; f32 playerPos[3]; f32 playerRot[3]; } FmapSaveWork;
#define FMAP_SAVE_WORK ((FmapSaveWork *)0x01FFD000)
extern FmapPlayerWork FMAP_glb_player;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s16 func_00537E60(void);
/* code */
/* Space-travel event: saves the position/direction of map object 0x12BD as the return point, then starts the warp (player state 5). */
void FMAP_IventSetUtyuido(s16 msNo)
{
    FmapMapData *map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    FmapMapObj *obj;
    s16 i;

    if (msNo != -1 && func_00537E60() != msNo) {
        return;
    }
    switch (FMAP_glb_player.unk4) {
    case 0:
    case 1:
        obj = (FmapMapObj *)(((u32)&map->grid[map->width * map->height] + 3) & 0xFFFFFFFC);
        for (i = 0; i < map->objNum; i++, obj++) {
            if (obj->id != 0x12BD) {
                continue;
            }
            if (!(obj->flags & 1)) {
                /* both branches are the same in the original (the 0x4 test survives as a dead andi) */
                if (obj->flags & 4) {
                    FMAP_SAVE_WORK->playerRot[0] = obj->rot[0];
                    FMAP_SAVE_WORK->playerRot[1] = obj->rot[1];
                    FMAP_SAVE_WORK->playerRot[2] = obj->rot[2];
                } else {
                    FMAP_SAVE_WORK->playerRot[0] = obj->rot[0];
                    FMAP_SAVE_WORK->playerRot[1] = obj->rot[1];
                    FMAP_SAVE_WORK->playerRot[2] = obj->rot[2];
                }
            }
            if (!(obj->flags & 2)) {
                FMAP_SAVE_WORK->playerPos[0] = obj->pos[0];
                FMAP_SAVE_WORK->playerPos[1] = obj->pos[1];
                FMAP_SAVE_WORK->playerPos[2] = obj->pos[2];
            }
            break;
        }
        break;
    }
    FMAP_glb_player.unk2 = 5;
}
