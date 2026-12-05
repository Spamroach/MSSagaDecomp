#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; union { s16 unk40[4]; struct { s16 pad40[2]; s16 unk44[2]; }; }; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; union { s32 unk7C; f32 moveDistance; }; s32 unk80; s32 unk84; f32 unk88; s16 unk8C; s16 unk8E; s16 unk90; u8 pad92[2]; f32 unk94; s16 unk98; s16 unk9A[4]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; s16 unkF2; u8 padF4; u8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; s16 unk106; u8 pad108[4]; s16 unk10C[6]; } FmapTaskWork;
/* code */
/* Collects the NPC the player is touching (nearest first) into the touch list, drops the ids that were
 * already touched last time and keeps the touched-last-time list in step; returns 1 (and sets flag 8)
 * when a new NPC is touched. */
s32 func_00524C68(void)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    FmapNpcEntry *self;
    f32 nearDist[8];
    s16 nearId[8];
    f32 dx;
    f32 dz;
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
    for (i = 0; i < 2; i++) {
        work->unk44[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        nearId[i] = -1;
    }

    map = FMAP_maddress(work->unk68);
    handle = map->unk88;
    self = (FmapNpcEntry *)func_0052A270(handle, -1, FMAP_glb_player.unk10, -1, -1);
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
            case 1:
            case 2:
                if (func_00532248(&npc->cond) == 0) {
                    break;
                }
                if (self != NULL && npc == self) {
                    break;
                }
                if (!(npc->radius > 0.0)) {
                    break;
                }
                /* the NPC must be level with the player: 1 unit on type-1 maps, 5 elsewhere */
                if (map->type == 1) {
                    if (FMAP_glb_player.pos[1] - 1.0f > npc->pos[1] + npc->ofs[1] || FMAP_glb_player.pos[1] + 1.0f < npc->pos[1] + npc->ofs[1]) {
                        break;
                    }
                } else {
                    if (FMAP_glb_player.pos[1] - 5.0f > npc->pos[1] + npc->ofs[1] || FMAP_glb_player.pos[1] + 5.0f < npc->pos[1] + npc->ofs[1]) {
                        break;
                    }
                }
                dx = npc->pos[0] + npc->ofs[0] - FMAP_glb_player.pos[0];
                dz = npc->pos[2] + npc->ofs[2] - FMAP_glb_player.pos[2];
                reach = npc->radius + selfRadius;
                reach = reach * reach;
                if (!(dx * dx + dz * dz <= reach)) {
                    break;
                }
                for (j = 0; j < count; j++) {
                    if (reach < nearDist[j]) {
                        break;
                    }
                }
                for (k = 7; k > j; k--) {
                    nearDist[k] = nearDist[k - 1];
                    nearId[k] = nearId[k - 1];
                }
                nearDist[j] = reach;
                nearId[j] = npc->id;
                if (count < 1) {
                    count++;
                }
                break;
            case 0:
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
        /* append the touched ids to the touch list */
        for (i = 0; i < 1 && work->unk44[i] != -1; i++) {
        }
        for (j = 0; j < count && i + j < 1; j++) {
            work->unk44[i + j] = nearId[j];
        }
        /* mark the ones that were already touched last time */
        for (i = 0; i < 1 && work->unk44[i] != -1; i++) {
            for (j = 0; j < 1 && work->unk9A[j] != -1; j++) {
                if (work->unk44[i] == work->unk9A[j]) {
                    work->unk44[i] = -2;
                    break;
                }
            }
        }
        for (i = 0; i < 1 && work->unk44[i] != -1; i++) {
            while (work->unk44[i] == -2) {
                for (j = i; j < 1; j++) {
                    work->unk44[j] = work->unk44[j + 1];
                }
                work->unk44[j] = -1;
            }
        }
        /* forget the previously touched ids that are no longer touched */
        for (i = 0; i < 1 && work->unk9A[i] != -1; i++) {
            for (j = 0; j < 8; j++) {
                if (nearId[j] == -1) {
                    j = 8;
                    break;
                }
                if (work->unk9A[i] == nearId[j]) {
                    break;
                }
            }
            if (j >= 8) {
                work->unk9A[i] = -2;
            }
        }
        for (i = 0; i < 1 && work->unk9A[i] != -1; i++) {
            while (work->unk9A[i] == -2) {
                for (j = i; j < 1; j++) {
                    work->unk9A[j] = work->unk9A[j + 1];
                }
                work->unk9A[j] = -1;
            }
        }
        if (work->unk44[0] != -1) {
            work->unk18 |= 8;
            return 1;
        }
    } else {
        for (i = 0; i < 1; i++) {
            work->unk9A[i] = -1;
        }
    }
    return 0;
}
