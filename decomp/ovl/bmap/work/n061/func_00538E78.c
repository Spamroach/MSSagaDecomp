#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpcFollow { s16 npcId; s16 targetId; s32 model; s8 state; u8 pad9[3]; f32 angle; s16 neckAnim; u8 pad12[2]; } FmapNpcFollow;
extern FmapNpcFollow D_00630C98[8];
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; s32 unk8C; s32 encList; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapNpcEntry { u16 type; u16 cond; u16 flags; s16 id; s16 msNo; u8 padA[2]; f32 unkC; u8 pad10[4]; f32 radius; f32 pos[3]; u8 pad24[0xC]; f32 ofs[3]; u16 flags2; u8 pad3E[0xC]; s16 face0; u8 pad4C[4]; s16 face1; u8 pad52[0xC]; s16 obj0; s16 obj1; u8 pad62[0x20]; s8 objStart; s8 objNum; u8 pad84[0x28]; } FmapNpcEntry;
typedef struct FmapModelObj { u8 pad0[0x10]; u16 cond[3]; s16 animNo; s16 animHandle; s16 texNo; s16 texHandle; s16 type; s16 id; s16 handle; s16 kage; s16 node; f32 yOfs; u8 pad2C[4]; f32 pos[3]; f32 rot[4]; s32 animWork; s16 anime; u8 pad52[2]; s16 animeNext; u8 pad56[6]; f32 animeTime; u8 pad60[4]; f32 animeEnd; u8 pad68[4]; f32 animeDiv; f32 animeLen; u8 pad74[0xC]; s32 visible; } FmapModelObj;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern u8 *FMAP_MdlSerch(s32 list, s32 no, s32 id, s32 kind);
extern s32 func_0052A270(s32 handle, s32 flags, s32 msNo, s32 id, s32 objStart);
extern f32 func_00527DE8(B3dV3d *a, B3dV3d *b);
extern f32 func_00527F10(f32 from, f32 to);
extern f32 func_00528010(f32 cur, f32 target, f32 step);
extern s32 FMAP_statNeckModel(s16 model);
extern void FMAP_playNeckModel(s16 model, s16 motion);
extern f32 D_00587770[4];
extern void func_00539250(s32 handle);
/* code */
/* Per-frame update of the NPC follow slots: turns each NPC's head toward its target (bone tilt or neck motion).
   0.17453279f / 0.69813114f are 10 and 40 degrees computed with pi = 3.14159. */
void func_00538E78(void)
{
    FmapMapData *map;
    FmapNpcFollow *slot;
    FmapModelObj *self;
    FmapModelObj *target;
    FmapNpcEntry *npc;
    B3dModel *model;
    f32 vec[3];
    f32 angle;
    f32 diff;
    s16 motion;
    s16 i;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    for (i = 0; (u16)i < 8; i++) {
        slot = &D_00630C98[i];
        if (slot->npcId == -1) {
            continue;
        }
        self = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, slot->npcId, -1);
        if (self == NULL) {
            slot->npcId = -1;
            continue;
        }
        if (self->handle == -1) {
            continue;
        }
        switch (slot->state) {
        case 1:
            slot->angle = 0.0f;
            slot->state = 2;
            /* fallthrough */
        case 2:
        case 3:
            npc = (FmapNpcEntry *)func_0052A270(map->unk88, -1, slot->npcId, -1, -1);
            target = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, slot->targetId, -1);
            if (npc == NULL || target == NULL) {
                break;
            }
            vec[0] = target->pos[0] - self->pos[0];
            vec[1] = 0.0f;
            vec[2] = target->pos[2] - self->pos[2];
            angle = func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec);
            if (npc->face0 == -1) {
                diff = func_00527F10(0.0f, angle - self->rot[1]);
                if (diff > -0.17453279f && diff < 0.17453279f) {
                    angle = func_00528010(slot->angle, 0.0f, 0.1f);
                } else {
                    angle = func_00528010(slot->angle, angle - self->rot[1], 0.1f);
                    if (angle < -0.69813114f) {
                        angle = -0.69813114f;
                    }
                    if (angle > 0.69813114f) {
                        angle = 0.69813114f;
                    }
                }
                if (slot->angle == angle) {
                    slot->state = 3;
                }
                slot->angle = angle;
                slot->model = self->handle;
                model = B3D_GetModel(self->handle);
                if (model->unk54 == 0) {
                    model->unk54 = (s32)func_00539250;
                }
            } else {
                angle = func_00527F10(0.0f, angle - self->rot[1]);
                motion = 0x12C0;
                if (angle > 0.17453279f) {
                    motion = 0x12C1;
                }
                if (angle < -0.17453279f) {
                    motion = 0x12C2;
                }
                if (motion != slot->neckAnim && FMAP_statNeckModel(slot->npcId) == 0) {
                    FMAP_playNeckModel(npc->id, motion);
                    slot->neckAnim = motion;
                }
                if (FMAP_statNeckModel(slot->npcId) == 0) {
                    slot->state = 3;
                }
            }
            break;
        case 4:
            npc = (FmapNpcEntry *)func_0052A270(map->unk88, -1, slot->npcId, -1, -1);
            if (npc->face0 == -1) {
                slot->angle = func_00528010(slot->angle, 0.0f, 0.1f);
                if (slot->angle == 0.0f) {
                    slot->npcId = -1;
                    slot->state = 5;
                    break;
                }
                slot->model = self->handle;
                model = B3D_GetModel(self->handle);
                if (model->unk54 == 0) {
                    model->unk54 = (s32)func_00539250;
                }
            } else {
                if (slot->neckAnim != -1) {
                    FMAP_playNeckModel(npc->id, 0x12C0);
                    slot->neckAnim = -1;
                }
                if (FMAP_statNeckModel(slot->npcId) == 0) {
                    slot->npcId = -1;
                    slot->state = 5;
                }
            }
            break;
        }
    }
}
