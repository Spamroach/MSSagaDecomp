#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtScene { s32 id; u8 pad4[4]; s16 unk8; s16 objectCount; s16 lightCount; s16 lightFadeCount; s16 unk10; s16 messageCount; u8 pad14[2]; s16 sortCount; s16 soundCount; u16 commandCount; u8 pad1C[4]; s32 cameraOffset; s32 fogOffset; s32 objectOffset; s32 lightOffset; s32 unk30; s32 unk34; s32 unk38; u8 pad3C[4]; s32 sortOffset; s32 unk44; s32 commandOffset; s32 unk4C; } EvtScene;
typedef struct EvtSceneCommand { u16 code; s16 frame; s16 type; s16 unk6; s16 unk8; s16 unkA; } EvtSceneCommand;
typedef struct EvtSceneSortSrc { s16 start; s16 end; s16 id; s16 pad6; } EvtSceneSortSrc;
typedef struct EvtSceneWork { EvtSceneCommand *command; void *unk4; void *unk8; EvtSceneSortSrc *sortSrc; void *unk10; void *unk14; void *unk18; s16 unk1C; s8 unk1E; s8 unk1F; s8 unk20; s8 unk21; s8 unk22; s8 unk23; s8 unk24; s8 unk25; s8 unk26; s8 unk27; } EvtSceneWork;
typedef struct EvtSceneSortEntry { s32 frame; s32 id; } EvtSceneSortEntry;
extern s32 ESEF_ScreenEffectStart(s32 id);
extern s32 ESEF_ScreenEffectStop(s32 id);
extern EvtSceneSortEntry D_005A6A20[];
extern u8 D_005A6B60;
/* code */
/* Starts or stops the screen effects scheduled for the current frame; a started fade effect (11..19) is stored in *fade. */
void func_0051DEF8(EvtScene *scene, EvtSceneWork *work, s32 *fade)
{
    s32 id;

    while (work->unk21 < D_005A6B60) {
        if ((u16)work->unk1C != D_005A6A20[work->unk21].frame) {
            return;
        }
        id = D_005A6A20[work->unk21].id;
        if (id >= 100) {
            ESEF_ScreenEffectStop(id - 101);
        } else {
            id--;
            ESEF_ScreenEffectStart(id);
            if ((u32)(id - 11) < 9) {
                *fade = id;
            }
        }
        work->unk21++;
    }
}
