#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapNpc { u16 type; u8 pad2[4]; s16 model; u8 pad8[0x10]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x17]; s8 unk82; u8 pad83[3]; s16 linkNo; f32 target[3]; f32 lookRate; s16 moveMode; u8 pad9A[2]; f32 moveTarget[3]; f32 moveSpeed; } FmapNpc;
typedef struct FmapModelObj { u8 pad0[0x10]; u16 cond[7]; s16 type; s16 id; s16 handle; s16 kage; s16 node; f32 yOfs; u8 pad2C[4]; f32 pos[3]; f32 rot[4]; s32 animWork; s16 anime; u8 pad52[2]; s16 animeNext; u8 pad56[6]; f32 animeTime; u8 pad60[4]; f32 animeEnd; u8 pad68[4]; f32 animeDiv; f32 animeLen; u8 pad74[0xC]; s32 visible; } FmapModelObj;
typedef struct FmapGatePoint { s16 id; s16 gate; f32 pos[3]; f32 rotX; f32 rotY; f32 rotZ; } FmapGatePoint;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_0052A270(s32 data, s32 a1, s16 msNo, s32 a3, s32 a4);
extern FmapGatePoint *func_0052A3B8(s32 handle, s32 gate, s32 id);
extern u8 *FMAP_MdlSerch(s32 list, s32 no, s32 id, s32 kind);
extern void func_0052CAC8(FmapModelObj *obj, u8 noAnim);
/* code */
/* Moves NPC/model `id` of the current field map onto the position and rotation of gate point `gate`. */
void FMAP_setLocateModel(s16 id, s16 gate)
{
    FmapMapData *map;
    FmapGatePoint *point;
    FmapNpc *npc;
    FmapModelObj *mdl;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    point = func_0052A3B8(map->unk88, gate, -1);
    if (point == NULL) {
        return;
    }
    npc = (FmapNpc *)func_0052A270(map->unk88, -1, id, -1, -1);
    if (npc != NULL) {
        npc->pos[0] = point->pos[0];
        npc->pos[1] = point->pos[1];
        npc->pos[2] = point->pos[2];
        npc->rot[0] = point->rotX;
        npc->rot[1] = point->rotY;
        npc->rot[2] = point->rotZ;
        npc->flags |= 0x200;
    }
    mdl = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, id, -1);
    if (mdl != NULL) {
        mdl->pos[0] = point->pos[0];
        mdl->pos[1] = point->pos[1];
        mdl->pos[2] = point->pos[2];
        mdl->rot[0] = point->rotX;
        mdl->rot[1] = point->rotY;
        mdl->rot[2] = point->rotZ;
        func_0052CAC8(mdl, 1);
    }
}
