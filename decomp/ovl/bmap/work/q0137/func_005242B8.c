#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMapEvent { s16 id; u16 flags; u16 fileNo; u16 unk6; f32 pos[3]; f32 rot[3]; u8 pad20[4]; } FmapMapEvent;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_00534038(s32 mapNo);
extern FmapPlayerWork FMAP_glb_player;
typedef struct FmapChengInfo { s16 unk0; s16 unk2; s16 unk4; u8 pad6[2]; f32 pos[3]; f32 rot[3]; s16 unk20; s16 unk22; u8 pad24[0xC]; } FmapChengInfo;
extern const s16 FMAP_glb_map2fileId[];
/* code */
/* Fills a map change record from the current map's event entry with the given id; returns 1 if found. */
s32 func_005242B8(s16 id, FmapChengInfo *info)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapMapEvent *event;
    s32 i;
    s32 file;

    info->unk4 = info->unk2 = -1;
    if (id < 0) {
        return 0;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_00534038(work->unk68) != 0) {
        return 0;
    }
    map = FMAP_maddress(work->unk68);
    /* the event table follows the grid and the object table, each 4-aligned */
    event = (FmapMapEvent *)((((((u32)&map->grid[map->width * map->height] + 3) & 0xFFFFFFFC)
                               + map->objNum * 0x20 + 3) & 0xFFFFFFFC));
    for (i = 0; i < map->eventNum; i++) {
        if (event[i].id != id) {
            continue;
        }
        for (file = 0; file < 0x311; file++) {
            if (FMAP_glb_map2fileId[file] == event[i].fileNo + 0x43CB) {
                info->unk2 = file;
                break;
            }
        }
        info->unk20 = id;
        info->unk4 = event[i].unk6;
        if (event[i].flags & 1) {
            info->rot[0] = FMAP_glb_player.rot[0];
            info->rot[1] = FMAP_glb_player.rot[1];
            info->rot[2] = FMAP_glb_player.rot[2];
        } else if (event[i].flags & 4) { /* same as the default (kept: it shapes the code) */
            info->rot[0] = event[i].rot[0];
            info->rot[1] = event[i].rot[1];
            info->rot[2] = event[i].rot[2];
        } else {
            info->rot[0] = event[i].rot[0];
            info->rot[1] = event[i].rot[1];
            info->rot[2] = event[i].rot[2];
        }
        if (event[i].flags & 2) {
            info->pos[0] = FMAP_glb_player.pos[0];
            info->pos[1] = FMAP_glb_player.pos[1];
            info->pos[2] = FMAP_glb_player.pos[2];
        } else {
            info->pos[0] = event[i].pos[0];
            info->pos[1] = event[i].pos[1];
            info->pos[2] = event[i].pos[2];
        }
        if (info->unk2 < 2) {
            info->unk0 = 0;
        } else if (info->unk2 < 0xEB) {
            info->unk0 = 1;
        } else {
            info->unk0 = 2;
        }
        info->unk20 = id;
        info->unk22 = FMAP_glb_player.unk4;
        return 1;
    }
    return 0;
}
