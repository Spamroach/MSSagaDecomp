#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtScene { s32 id; u8 pad4[4]; s16 unk8; s16 objectCount; s16 lightCount; s16 lightFadeCount; s16 unk10; s16 messageCount; u8 pad14[2]; s16 sortCount; s16 soundCount; u16 commandCount; u8 pad1C[4]; s32 cameraOffset; s32 fogOffset; s32 objectOffset; s32 lightOffset; s32 unk30; s32 unk34; s32 unk38; u8 pad3C[4]; s32 sortOffset; s32 unk44; s32 commandOffset; s32 unk4C; } EvtScene;
typedef struct EvtSceneCommand { u16 code; s16 frame; s16 type; s16 unk6; s16 unk8; s16 unkA; } EvtSceneCommand;
typedef struct EvtSceneSortSrc { s16 start; s16 end; s16 id; s16 pad6; } EvtSceneSortSrc;
typedef struct EvtSceneWork { EvtSceneCommand *command; void *unk4; void *unk8; EvtSceneSortSrc *sortSrc; void *unk10; void *unk14; void *unk18; s16 unk1C; s8 unk1E; s8 unk1F; s8 unk20; s8 unk21; s8 unk22; s8 unk23; s8 unk24; s8 unk25; s8 unk26; s8 unk27; } EvtSceneWork;
typedef struct EvtSceneS16Vec { s16 x; s16 y; s16 z; } EvtSceneS16Vec;
typedef struct EvtSceneU8Vec { u8 x; u8 y; u8 z; } EvtSceneU8Vec;
typedef struct EvtSceneLightFade { s16 light; s16 frame; EvtSceneU8Vec from; EvtSceneU8Vec to; s16 duration; } EvtSceneLightFade;
extern s32 D_005A63C0[5];
extern u8 D_005A63D8[];
extern s8 D_005A63E0[5];
extern EvtSceneS16Vec D_005A63E8[5];
extern u16 D_005A6408[5];
extern u16 D_005A6418[5];
extern EvtSceneU8Vec D_005A6428[5];
extern EvtSceneS16Vec D_005A6438[5];
/* code */
/* Starts the light colour fades scheduled for the current frame, each in a free fade slot (colours kept in 1/100 steps). */
void func_0051E288(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneLightFade *fade;
    s32 found;
    s32 i;
    s32 j;
    s32 k;
    s16 *step;
    u8 *target;
    s16 *color;

    if (work->unk23 >= scene->lightFadeCount) {
        return;
    }
    do {
        fade = work->unk14;
        if ((u16)work->unk1C != fade->frame) {
            return;
        }
        found = 0;
        for (i = 0; i < 5; i++) {
            if (D_005A63E0[i] < 0) {
                j = 0;
                while (fade->light != (s8)D_005A63D8[j]) {
                    j++;
                }
                D_005A63E0[i] = D_005A63C0[j];
                k = i * 3;
                step = &((s16 *)D_005A63E8)[k];
                step[0] = (fade->to.x - fade->from.x) * 100 / fade->duration;
                step[1] = (fade->to.y - fade->from.y) * 100 / fade->duration;
                step[2] = (fade->to.z - fade->from.z) * 100 / fade->duration;
                D_005A6408[i] = fade->duration - 1;
                D_005A6418[i] = 1;
                target = &((u8 *)D_005A6428)[k];
                target[0] = fade->to.x;
                target[1] = fade->to.y;
                target[2] = fade->to.z;
                color = &((s16 *)D_005A6438)[k];
                color[0] = fade->from.x * 100;
                color[1] = fade->from.y * 100;
                color[2] = fade->from.z * 100;
                found = 1;
                break;
            }
        }
        if (!found) {
            for (;;) {
            }
        }
        work->unk14 = (EvtSceneLightFade *)work->unk14 + 1;
        work->unk23++;
    } while (work->unk23 < scene->lightFadeCount);
}
