#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; s16 unk8C; s16 unk8E; s16 unk90; u8 pad92[2]; f32 unk94; s16 unk98; s16 unk9A[4]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapEvent { s16 id; u16 flags; u16 fileNo; u16 unk6; f32 pos[3]; f32 rot[3]; u8 pad20[4]; } FmapMapEvent;
typedef struct FmapMapSound { s16 id; u16 soundNo; } FmapMapSound;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_00534038(s32 mapNo);
extern void func_00534920(s16 id, s16 mode);
/* code */
/* Starts every sound entry of the current map whose id equals the given one. */
void func_005244B8(s16 id)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapMapSound *sound;
    s32 i;

    if (id < 0) {
        return;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_00534038(work->unk68) != 0) {
        return;
    }
    map = FMAP_maddress(work->unk68);
    /* the sound table follows the grid, the object table and the event table, each 4-aligned */
    sound = (FmapMapSound *)((((((((u32)&map->grid[map->width * map->height] + 3) & 0xFFFFFFFC)
                                 + map->objNum * 0x20 + 3) & 0xFFFFFFFC)
                               + map->eventNum * sizeof(FmapMapEvent) + 3) & 0xFFFFFFFC));
    for (i = 0; i < map->soundNum; i++) {
        if (sound[i].id == id) {
            func_00534920(sound[i].soundNo + 0x43CB, 2);
        }
    }
}
