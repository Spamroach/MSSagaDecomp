#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtScene { s32 id; u8 pad4[4]; s16 unk8; s16 objectCount; s16 lightCount; s16 lightFadeCount; s16 unk10; s16 messageCount; u8 pad14[2]; s16 sortCount; s16 soundCount; u16 commandCount; u8 pad1C[4]; s32 cameraOffset; s32 fogOffset; s32 objectOffset; s32 lightOffset; s32 unk30; s32 unk34; s32 unk38; u8 pad3C[4]; s32 sortOffset; s32 unk44; s32 commandOffset; s32 unk4C; } EvtScene;
typedef struct EvtSceneCommand { u16 code; s16 frame; s16 type; s16 unk6; s16 unk8; s16 unkA; } EvtSceneCommand;
typedef struct EvtSceneSortSrc { s16 start; s16 end; s16 id; s16 pad6; } EvtSceneSortSrc;
typedef struct EvtSceneWork { EvtSceneCommand *command; void *unk4; void *unk8; EvtSceneSortSrc *sortSrc; void *unk10; void *unk14; void *unk18; s16 unk1C; s8 unk1E; s8 unk1F; s8 unk20; s8 unk21; s8 unk22; s8 unk23; s8 unk24; s8 unk25; s8 unk26; s8 unk27; } EvtSceneWork;
typedef struct EvtSceneSound { u16 id; s16 frame; u16 flags; } EvtSceneSound;
/* code */
/* At scene end, stops every remaining plain sound command's sound that is still playing. */
void func_0051DD78(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneSound *snd;
    s32 size;

    if (work->unk1F >= scene->soundCount) {
        return;
    }
    do {
        snd = work->unk4;
        size = (snd->flags & 8) ? 6 : 2;
        if (snd->flags == 0 && SNDDRV_GetStat(snd->id) == 2) {
            SNDDRV_StopSound(snd->id);
        }
        work->unk4 = (u8 *)work->unk4 + (size + 6);
        work->unk1F++;
    } while (work->unk1F < scene->soundCount);
}
