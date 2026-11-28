#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpc { u16 type; u8 pad2[0x16]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x19]; s16 linkNo; f32 target[3]; } FmapNpc;
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern f32 D_00587770[4];
extern f32 func_00527DE8(f32 *from, f32 *to);
extern s32 func_0052A270(s32 data, s32 a1, s16 msNo, s32 a3, s32 a4);
/* code */
/* Reads the NPC's rotation; when it is set to face a target (flag 2), the y angle is the one towards it. */
s32 FMAP_getNpcRoteto2(FmapNpc *npc, f32 *rx, f32 *ry, f32 *rz)
{
    s32 type;
    f32 dir[4];
    f32 angle;
    FmapTaskWork *work;
    FmapNpc *other;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            if (rx != NULL) {
                *rx = npc->rot[0];
            }
            if (rz != NULL) {
                *rz = npc->rot[2];
            }
            if (!(npc->flags & 2)) {
                if (ry != NULL) {
                    *ry = npc->rot[1];
                }
                return 1;
            }
            switch (npc->linkNo) {
            case -1:
                dir[0] = npc->target[0] - npc->pos[0];
                dir[1] = 0.0f;
                dir[2] = npc->target[2] - npc->pos[2];
                dir[3] = 1.0f;
                angle = func_00527DE8(D_00587770, dir);
                break;
            case -2:
                angle = npc->target[1];
                break;
            default:
                work = (FmapTaskWork *)FMAP_glb_task_info->state;
                other = (FmapNpc *)func_0052A270(FMAP_maddress(work->unk68)->unk88, -1, npc->linkNo, -1, -1);
                if (other != NULL) {
                    dir[0] = other->pos[0] - npc->pos[0];
                    dir[1] = 0.0f;
                    dir[2] = other->pos[2] - npc->pos[2];
                    dir[3] = 1.0f;
                    angle = func_00527DE8(D_00587770, dir);
                } else {
                    angle = npc->rot[1];
                }
                break;
            }
            if (ry != NULL) {
                *ry = angle;
            }
        }
    }
    return 1;
}
