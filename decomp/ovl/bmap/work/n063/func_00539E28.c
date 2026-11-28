#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapPlayerWork { u8 pad0[2]; u16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 padC[4]; s16 unk10; u8 pad12[0xE]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
typedef struct FmapModelObj { u8 pad0[0x10]; u16 cond[3]; s16 animNo; s16 animHandle; s16 texNo; s16 texHandle; s16 type; s16 id; s16 handle; s16 kage; s16 node; f32 yOfs; s16 animeInit; s16 mdlTexNo; f32 pos[3]; f32 rot[4]; s32 animWork; s16 anime; u8 pad52[2]; s16 animeNext; u8 pad56[6]; f32 animeTime; u8 pad60[4]; f32 animeEnd; u8 pad68[4]; f32 animeDiv; f32 animeLen; u8 pad74[4]; s32 animSize; s32 texSize; s32 visible; } FmapModelObj;
extern FmapPlayerWork FMAP_glb_player;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern u8 *FMAP_MdlSerch(s32 list, s32 no, s32 id, s32 kind);
extern u16 FMAP_GetTikeiZokusei(f32 *pos);
extern s32 func_0053CB90(FmapModelObj *obj);
extern s16 D_0058ECE6;
extern f32 D_0058ECE8;
/* code */
/* Fades the town-effect model 0x3017 in on certain terrain and keeps it spinning above the player. */
void func_00539E28(void)
{
    FmapTaskWork *work;
    FmapModelObj *obj;
    s32 zokusei;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    obj = (FmapModelObj *)FMAP_MdlSerch(FMAP_maddress(work->unk68)->mdlList, -1, 0x3017, -1);
    if (func_0053CB90(obj) != 0) {
        return;
    }
    if (FMAP_glb_player.unk10 == 0x44C) {
        zokusei = FMAP_GetTikeiZokusei(FMAP_glb_player.pos);
        switch (zokusei) {
        case -1:
        case 0xFFFF:
            break;
        case 5:
        case 6:
        case 7:
        case 10:
        case 11:
            D_0058ECE8 = 25.0f;
            break;
        default:
            D_0058ECE8 = 0.0f;
            break;
        }
        if (D_0058ECE8 >= 25.0) {
            D_0058ECE6 += 16;
            if (D_0058ECE6 > 128) {
                D_0058ECE6 = 128;
            }
        } else {
            D_0058ECE6 -= 32;
            if (D_0058ECE6 < 0) {
                D_0058ECE6 = 0;
            }
        }
        if (D_0058ECE6 > 0) {
            obj->cond[0] = 0;
            obj->cond[1] = 0;
            obj->pos[0] = FMAP_glb_player.pos[0];
            obj->pos[1] = FMAP_glb_player.pos[1] + 12.5;
            obj->pos[2] = FMAP_glb_player.pos[2];
            obj->rot[1] -= 0.10471975511965977;
            while (obj->rot[1] < -3.141592653589793) {
                obj->rot[1] += 6.283185307179586;
            }
            B3D_ModelSetMaterialAlpha(D_0058ECE6, obj->handle, 1);
            return;
        }
    }
    obj->cond[0] = 0;
    obj->cond[1] = 0x8000;
}
