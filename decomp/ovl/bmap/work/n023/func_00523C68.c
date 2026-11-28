#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; s16 unk8C; s16 unk8E; s16 unk90; u8 pad92[2]; f32 unk94; s16 unk98; s16 unk9A[4]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapMapEvent { s16 id; u16 flags; u16 fileNo; u16 unk6; f32 pos[3]; f32 rot[3]; u8 pad20[4]; } FmapMapEvent;
typedef struct FmapMapSound { s16 id; u16 soundNo; } FmapMapSound;
typedef struct FmapHitFace { u8 type; u8 kind; u16 zokusei; s16 xMin; s16 zMin; s16 xMax; s16 zMax; f32 vtx[7]; f32 plane[4]; } FmapHitFace;
typedef struct FmapHitBlock { u8 pad0[8]; s32 next; u8 pad0C[4]; u16 cond[4]; f32 yMax; f32 yMin; f32 x; f32 z; f32 w; f32 d; u8 pad30[0xC]; u16 faceNum; u8 pad3E[2]; FmapHitFace face[1]; } FmapHitBlock;
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
typedef struct FmapChengInfo { s16 unk0; s16 unk2; s16 unk4; u8 pad6[2]; f32 pos[3]; f32 rot[3]; s16 unk20; s16 unk22; } FmapChengInfo;
typedef struct FmapGatePoint { u8 pad0[0x14]; f32 rotY; } FmapGatePoint;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_00534038(s32 mapNo);
extern FmapHitBlock *func_00533FF8(s32 handle);
extern s32 func_00534040(s32 handle);
extern s32 func_00532248(u16 *cond);
extern f32 func_00521B50(f32 *pos, FmapHitFace *face);
extern s32 func_00521B88(f32 *pos, FmapHitFace *face);
extern s32 func_005245C0(void);
extern s32 func_00524C68(void);
extern s32 FMAP_ChkID(s16 id);
extern s32 func_005242B8(s16 id, FmapChengInfo *info);
extern void func_005244B8(s16 id);
extern void *FMAP_getNpcData(s32 a0, s32 a1, s32 a2);
extern void FMAP_setNpcMoveAUTO(void *npc);
extern s32 func_0052AE28(s16 id, s16 msNo);
extern FmapGatePoint *func_0052A3B8(s32 list, s32 id, s32 arg2);
extern f32 func_00527F10(f32 from, f32 to);
extern void func_00534920(s16 id, s16 mode);
extern u16 D_003C98C0;
/* code */
/* Per-frame check of the hit faces under the player: map changes, gates, warps and area sounds. */
void func_00523C68(s16 mode)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapHitBlock *block;
    FmapHitFace *face;
    FmapMapSound *sound;
    FmapGatePoint *point;
    s32 handle;
    s32 busy;
    s32 talk;
    s32 i;
    s16 px;
    s16 pz;
    s16 event;
    s16 gate;
    s16 warp;
    s16 snd;
    f32 height;
    f32 best;
    f32 diff;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_00534038(work->unk68) != 0) {
        return;
    }
    if (work->flags & 0x10) {
        return;
    }
    if (work->unk18 != 0) {
        return;
    }
    if (work->unk104 >= 0 && mode != 1) {
        if (work->unk104 <= 0) {
            work->unk18 |= 2;
            work->unk48[0] = 0x128D;
            return;
        }
        work->unk104--;
    }
    busy = func_005245C0();
    talk = func_00524C68();
    if (busy != 0) {
        return;
    }
    if (talk != 0) {
        return;
    }
    snd = -1;
    warp = -1;
    gate = -1;
    map = FMAP_maddress(work->unk68);
    best = -9999999.0f;
    /* the sound table follows the grid, the object table and the event table, each 4-aligned */
    sound = (FmapMapSound *)((((((((u32)&map->grid[map->width * map->height] + 3) & 0xFFFFFFFC)
                                 + map->objNum * 0x20 + 3) & 0xFFFFFFFC)
                               + map->eventNum * sizeof(FmapMapEvent) + 3) & 0xFFFFFFFC));
    event = -1;
    handle = map->hitList;
    px = FMAP_glb_player.pos[0];
    pz = FMAP_glb_player.pos[2];
    for (; func_00534038(handle) == 0; handle = func_00534040(handle)) {
        block = func_00533FF8(handle);
        if (func_00532248(block->cond) == 0) {
            continue;
        }
        if (block->x > FMAP_glb_player.pos[0] || block->x + block->w < FMAP_glb_player.pos[0]) {
            continue;
        }
        if (block->z > FMAP_glb_player.pos[2] || block->z + block->d < FMAP_glb_player.pos[2]) {
            continue;
        }
        if (block->yMax < FMAP_glb_player.pos[1] || FMAP_glb_player.pos[1] < block->yMin) {
            continue;
        }
        for (i = 0; i < block->faceNum; i++) {
            face = &block->face[i];
            if (px < face->xMin || face->xMax < px || pz < face->zMin || face->zMax < pz) {
                continue;
            }
            if (func_00521B88(FMAP_glb_player.pos, face) == 0) {
                continue;
            }
            height = func_00521B50(FMAP_glb_player.pos, face);
            if (height - FMAP_glb_player.pos[1] > 2.0 || height - FMAP_glb_player.pos[1] < -2.0) {
                continue;
            }
            switch (face->type) {
            case 4:
                if (best < height) {
                    best = height;
                    event = face->zokusei;
                }
                break;
            case 8:
                warp = face->zokusei;
                break;
            case 0x10:
                snd = face->zokusei;
                break;
            case 0x20:
                gate = face->zokusei;
                break;
            }
        }
    }

    if (event != -1) {
        if (work->unk98 != event) {
            work->unk98 = event;
            if (FMAP_ChkID(event) == 0xD) {
                work->unk18 = 8;
                work->unk40[2] = event;
            } else {
                work->unk18 = 2;
                work->unk48[0] = event;
            }
            return;
        }
    } else {
        work->unk98 = event;
    }

    if (gate != -1) {
        if (gate < 0xD7C) {
            if (gate >= 0xD7A) {
                /* elevator gate: start it once */
                if (work->unk90 != gate) {
                    FMAP_setNpcMoveAUTO(FMAP_getNpcData(-1, -1, 1));
                    work->unk90 = gate;
                    work->unk94 = -4.0f;
                    func_005244B8(gate);
                    func_0052AE28(gate, 1);
                    work->flags |= 0x10;
                }
                goto check_warp;
            }
        }
        if (func_005242B8(gate, (FmapChengInfo *)&work->unk1C) != 0) {
            point = func_0052A3B8(map->unk88, gate, -1);
            if (point != NULL) {
                diff = func_00527F10(FMAP_glb_player.rot[1], point->rotY);
                if (diff >= -3.141592653589793 && diff <= 3.141592653589793) {
                    goto check_warp;
                }
            }
            if (D_003C98C0 & 0x40) {
                return;
            }
            if (work->unk90 == gate) {
                return;
            }
            work->unk48[0] = gate;
            work->unk18 |= 2;
            return;
        }
    } else if (work->unk94 == -4.0f) {
        work->unk90 = gate;
    }

check_warp:
    if (warp != -1) {
        if (work->unk8C != warp && func_005242B8(warp, (FmapChengInfo *)&work->unk1C) != 0) {
            work->unk48[0] = warp;
            work->unk18 |= 1;
            return;
        }
    } else {
        work->unk8C = warp;
    }

    if (work->unk8E != snd) {
        for (i = 0; i < map->soundNum; i++) {
            if (sound[i].id == snd) {
                func_00534920(sound[i].soundNo + 0x43CB, 2);
            }
        }
        work->unk8E = snd;
    }
}
