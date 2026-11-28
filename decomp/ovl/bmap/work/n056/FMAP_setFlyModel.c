#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[4]; s16 unk90; u8 pad92[2]; f32 unk94; u8 pad98[0xA]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapNpc { u16 type; u16 cond[2]; s16 model; u8 pad8[4]; f32 radius; u8 pad10[8]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; s16 animeIdle; s16 anime; s16 animeNext; s16 faceAnime; s16 faceAnimeIdle; s16 faceAnimeCur; s16 faceAnimeHandle; s16 face; s16 faceCur; s16 faceHandle; u8 pad52[2]; s16 animFlags; s16 animCur; s16 animNo; s16 animReq; s16 animNext; u8 pad5E[6]; f32 animTime; f32 animSpeed; f32 animNextTime; f32 animNextSpeed; f32 animBlend; f32 animBlendSpeed; void *animSe; s16 lastModel; s8 unk82; s8 unk83; u8 pad84[2]; s16 linkNo; f32 target[3]; f32 turnSpeed; s16 moveLink; u8 pad9A[2]; f32 movePos[3]; f32 moveSpeed; } FmapNpc;
typedef struct FmapGatePoint { s16 id; s16 gate; f32 pos[3]; f32 rotX; f32 rotY; f32 rotZ; } FmapGatePoint;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_0052A270(s32 handle, s32 flags, s32 msNo, s32 id, s32 objStart);
extern FmapGatePoint *func_0052A3B8(s32 handle, s32 gate, s32 id);
extern s32 FMAP_ChkID(s16 id);
extern s16 func_00537E60(void);
extern s32 FMAP_GetPlayerIriguchiPosition(s16 id, f32 *x, f32 *y, f32 *z);
/* code */
/* Makes NPC `model` (-1 = the player's model) fly to gate point `gate` (or entrance `gate`) at its area's flying speed. */
void FMAP_setFlyModel(s16 model, s16 gate)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapGatePoint *point;
    f32 speed;
    f32 x;
    f32 z;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    if (model == -1) {
        model = func_00537E60();
    }
    npc = (FmapNpc *)func_0052A270(map->unk88, -1, model, -1, -1);
    if (npc == NULL) {
        return;
    }
    point = func_0052A3B8(map->unk88, gate, -1);
    if (point != NULL) {
        npc->movePos[0] = point->pos[0];
        npc->movePos[1] = npc->pos[1];
        npc->movePos[2] = point->pos[2];
    } else if (FMAP_GetPlayerIriguchiPosition(gate, &x, NULL, &z)) {
        npc->movePos[0] = x;
        npc->movePos[1] = npc->pos[1];
        npc->movePos[2] = z;
    }
    switch (FMAP_ChkID(model)) {
    case 0:
        speed = 0.180000007f;
        break;
    case 1:
        speed = 1.48114276f;
        break;
    case 10:
        speed = 2.96228552f;
        break;
    }
    npc->moveLink = -1;
    npc->flags |= 0x820;
    npc->moveSpeed = speed;
    if (npc->pos[0] == npc->movePos[0] && npc->pos[2] == npc->movePos[2]) {
        npc->flags &= ~0x20;
    }
    npc->flags |= 0x300;
}
