#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct EvtSceneEffect { u8 unk0; u8 unk1; s16 unk2; s16 unk4; s16 unk6; f32 quat[4]; B3dV3d pos; } EvtSceneEffect;
extern EvtSceneEffect *MEFFECT_EffectGetWork(s32 handle);
extern void MEFFECT_EffectDel(s32 handle);
extern s32 MEFFECT_SozaiGetStat(s32 sozai);
extern void MEFFECT_SozaiRegistCancel(s32 sozai);
extern void MEFFECT_SozaiDel(s32 sozai);
/* code */
/* Releases the map's finished effects and their unused sozai; returns whether any effect slot was in use. */
s32 func_0052DDE0(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    register s16 unused;
    register s32 material;
    s8 used = 0;
    s8 i;

    for (i = 0; i < 10; i++) {
        if (work->unkCA[i] == -2) {
            continue;
        }
        used++;
        if (work->unkCA[i] != -1) {
            if (MEFFECT_EffectGetWork(work->unkCA[i])->unk0 == 0xFF) {
                work->unkA2[work->unkDE[i]]--;
                MEFFECT_EffectDel(work->unkCA[i]);
                work->unkCA[i] = -1;
            }
            if (work->unkCA[i] != -1) {
                continue;
            }
        }
        if (work->unkA2[work->unkDE[i]] <= 0) {
            switch (work->unkB6[work->unkDE[i]]) {
            case 1:
                if (MEFFECT_SozaiGetStat(work->unkDE[i]) == 0) {
                    MEFFECT_SozaiRegistCancel(work->unkDE[i]);
                    break;
                }
                /* fall through */
            case 2:
                MEFFECT_SozaiDel(work->unkDE[i]);
                break;
            case 0:
                break;
            }
            unused = -2;
            __asm__ ("" : "+r"(unused));
            material = work->unkDE[i];
            work->unkB6[material] = 0;
            work->unkCA[i] = unused;
        }
    }
    return used != 0;
}
