#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapNpc { u16 type; u8 pad2[4]; s16 model; u8 pad8[0x10]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x17]; s8 unk82; u8 pad83[3]; s16 linkNo; f32 target[3]; f32 lookRate; s16 moveMode; u8 pad9A[2]; f32 moveTarget[3]; f32 moveSpeed; } FmapNpc;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_0052A270(s32 data, s32 a1, s16 msNo, s32 a3, s32 a4);
extern f32 D_00587770[4];
extern f32 func_00527DE8(f32 *from, f32 *to);
extern f32 func_00527F10(f32 from, f32 to);
extern void FMAP_setNpcFollowOnNpc(FmapNpc *npc, s16 targetId);
/* code */
/* Turns the NPC towards the NPC targetId; once roughly facing it (within 45 degrees) the NPC starts following it. */
s32 FMAP_setNpcLookAtNpc2(FmapNpc *npc, s16 targetId, f32 rate)
{
    FmapMapData *map;
    FmapNpc *target;
    f32 vec[4];
    f32 angle;

    if (npc == NULL) {
        return 0;
    }
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    if (func_0052A270(map->unk88, -1, -1, targetId, -1) == 0) {
        return 0;
    }
    npc->lookRate = rate;
    npc->linkNo = targetId;
    npc->flags |= 0x802;
    target = (FmapNpc *)func_0052A270(map->unk88, -1, targetId, -1, -1);
    if (target != NULL) {
        vec[0] = target->pos[0] - npc->pos[0];
        vec[1] = 0.0f;
        vec[2] = target->pos[2] - npc->pos[2];
        vec[3] = 1.0f;
        angle = func_00527F10(npc->rot[1], func_00527DE8(D_00587770, vec));
        if (angle > -0.7853981633974483 && angle < 0.7853981633974483) {
            npc->flags &= ~2;
            FMAP_setNpcFollowOnNpc(npc, targetId);
            return 1;
        }
        if (angle > -0.017453292519943295 && angle < 0.017453292519943295) {
            npc->flags &= ~2;
        }
    }
    return 1;
}
