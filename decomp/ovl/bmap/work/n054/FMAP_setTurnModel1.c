#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapNpc { u16 type; u8 pad2[4]; s16 model; u8 pad8[0x10]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x17]; s8 unk82; u8 pad83[3]; s16 linkNo; f32 target[3]; f32 lookRate; s16 moveMode; u8 pad9A[2]; f32 moveTarget[3]; f32 moveSpeed; } FmapNpc;
typedef struct FmapGatePoint { s16 id; s16 gate; f32 pos[3]; f32 rotX; f32 rotY; f32 rotZ; } FmapGatePoint;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_0052A270(s32 data, s32 a1, s16 msNo, s32 a3, s32 a4);
extern FmapGatePoint *func_0052A3B8(s32 handle, s32 gate, s32 id);
extern s32 FMAP_setNpcLookAtPos(FmapNpc *npc, f32 x, f32 y, f32 z, f32 rate);
/* code */
/* Turns NPC `id` towards NPC `target` (or gate point `target` when there is no such NPC) at turn rate `rate`. */
void FMAP_setTurnModel1(s16 id, s16 target, f32 rate)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapNpc *other;
    FmapGatePoint *point;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_0052A270(map->unk88, -1, id, -1, -1);
    if (npc != NULL) {
        other = (FmapNpc *)func_0052A270(map->unk88, -1, target, -1, -1);
        if (other != NULL) {
            FMAP_setNpcLookAtPos(npc, other->pos[0], other->pos[1], other->pos[2], rate);
            npc->flags |= 0xA00;
        } else {
            point = func_0052A3B8(map->unk88, target, -1);
            if (point != NULL) {
                FMAP_setNpcLookAtPos(npc, point->pos[0], point->pos[1], point->pos[2], rate);
                npc->flags |= 0xA00;
            }
        }
    }
}
