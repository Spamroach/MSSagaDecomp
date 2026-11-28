#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[6]; s16 unk10; u8 pad12[0xE]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x77]; s32 unk88; u8 pad8C[4]; s32 encList; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapNpcEntry { u16 type; u16 cond; u8 pad4[2]; s16 id; u8 pad8[4]; f32 unkC; u8 pad10[4]; f32 radius; f32 pos[3]; } FmapNpcEntry;
typedef struct FmapNpcBlock { u8 pad0[0x10]; u16 cond[4]; u8 pad18[0x18]; s16 entryNum; u8 pad32[2]; FmapNpcEntry entry[1]; } FmapNpcBlock;
extern f32 D_00587770[4];
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_00534038(s32 handle);
extern void *func_00533FF8(s32 handle);
extern s32 func_00534040(s32 handle);
extern s32 func_00532248(u16 *cond);
extern s32 func_0052A270(s32 data, s32 a1, s16 msNo, s32 a3, s32 a4);
extern s32 FMAP_ChkID(s16 id);
extern s32 FMAP_chkNpcAnimeIsEnd(FmapNpcEntry *npc);
extern void sceVu0RotMatrixY(f32 m0[4][4], f32 m1[4][4], f32 ry);
/* code */
/* Finds the nearest NPC inside the player's 120-degree front cone and in reach, and stores its id as the talk target. */
s32 func_005245C0(void)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    FmapNpcEntry *self;
    f32 left[4];
    f32 right[4];
    f32 rot[4][4];
    f32 nearDist[1];
    s16 nearId[1];
    f32 angle;
    f32 dx;
    f32 dz;
    f32 dy;
    f32 dist;
    f32 sideL;
    f32 sideR;
    f32 reach;
    f32 selfRadius;
    s32 handle;
    s16 count;
    s16 i;
    s16 j;
    s16 k;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_00534038(work->unk68) != 0) {
        return 0;
    }
    if (!(work->unk10 & 0x40)) {
        return 0;
    }

    /* the two edges of the cone, 60 degrees to each side of the facing */
    angle = FMAP_glb_player.rot[1] - 1.0471975511965976 + 1.5707963267948966;
    while (angle < -3.141592653589793) {
        angle = angle + 6.283185307179586;
    }
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixY(rot, rot, angle);
    sceVu0ApplyMatrix(left, rot, D_00587770);
    angle = FMAP_glb_player.rot[1] + 1.0471975511965976 + 1.5707963267948966;
    while (angle > 3.141592653589793) {
        angle = angle - 6.283185307179586;
    }
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixY(rot, rot, angle);
    sceVu0ApplyMatrix(right, rot, D_00587770);

    map = FMAP_maddress(work->unk68);
    self = (FmapNpcEntry *)func_0052A270(map->unk88, -1, FMAP_glb_player.unk10, -1, -1);
    if (self != NULL) {
        switch (self->type) {
        case 0:
        case 1:
        case 2:
            selfRadius = self->unkC;
            break;
        }
    } else {
        selfRadius = 0.0f;
    }

    count = 0;
    for (handle = map->unk88; func_00534038(handle) == 0; handle = func_00534040(handle)) {
        block = (FmapNpcBlock *)func_00533FF8(handle);
        if (func_00532248(block->cond) == 0) {
            continue;
        }
        npc = block->entry;
        for (i = 0; i < block->entryNum; i++) {
            switch (npc->type) {
            case 0:
            case 1:
                if (func_00532248(&npc->cond) == 0) {
                    break;
                }
                if (FMAP_ChkID(npc->id) == 3 && FMAP_chkNpcAnimeIsEnd(npc) == 0) {
                    break;
                }
                if (self != NULL && npc == self) {
                    break;
                }
                dx = npc->pos[0] - FMAP_glb_player.pos[0];
                dz = npc->pos[2] - FMAP_glb_player.pos[2];
                dy = npc->pos[1] - FMAP_glb_player.pos[1];
                sideL = dx * left[0] + dz * left[2];
                sideR = dx * right[0] + dz * right[2];
                if (!(sideL > 0.0f) || !(sideR < 0.0f)) {
                    break;
                }
                if (map->type == 1) {
                    if (dy < -1.5 || dy > 1.5) {
                        break;
                    }
                } else {
                    if (dy < -5.0f || dy > 5.0f) {
                        break;
                    }
                }
                reach = npc->radius + selfRadius;
                dist = dx * dx + dz * dz;
                if (reach * reach < dist) {
                    break;
                }
                for (j = 0; j < count; j++) {
                    if (dist < nearDist[j]) {
                        break;
                    }
                }
                if (j < 1) {
                    /* make room at j (dead with a single slot, kept as the original wrote it) */
                    for (k = 0; k > j; k--) {
                        nearDist[k - 1] = nearDist[k];
                        nearId[k - 1] = nearId[k];
                    }
                    nearDist[j] = dist;
                    nearId[j] = npc->id;
                    if (count < 1) {
                        count++;
                    }
                }
                break;
            case 2:
            case 3:
                break;
            }
            switch (npc->type) {
            case 0:
            case 1:
            case 2:
                npc = (FmapNpcEntry *)((u8 *)npc + 0xAC);
                break;
            case 3:
                npc = (FmapNpcEntry *)((u8 *)npc + 8);
                break;
            }
        }
    }

    if (count > 0) {
        work->unk18 |= 4;
        for (i = 0; i < 1; i++) {
            if (work->unk40[i] == -1) {
                break;
            }
        }
        for (j = 0; j < count && i + j < 1; j++) {
            work->unk40[i + j] = nearId[j];
        }
        return 1;
    }
    return 0;
}
