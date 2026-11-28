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
/* Runs the scene's sound commands due at the current frame: stop, start, set the volume or fade each named sound. */
void func_0051DBC8(EvtScene *scene, EvtSceneWork *work)
{
    s16 fade[3];
    s16 *src;
    EvtSceneSound *snd;
    s32 size;
    s16 vol;

    if (work->unk1F >= scene->soundCount) {
        return;
    }
    do {
        snd = work->unk4;
        if ((u16)work->unk1C != snd->frame) {
            return;
        }
        if (snd->flags & 4) {
            vol = *(s16 *)(snd + 1);
            size = 2;
        } else if (snd->flags & 8) {
            src = (s16 *)(snd + 1);
            fade[0] = src[0];
            fade[1] = src[1];
            fade[2] = src[2];
            size = 6;
        } else {
            size = 2;
        }
        if ((s16)snd->flags == 0) {
            if (SNDDRV_StopSound(snd->id) < 0) {
                for (;;) {
                }
            }
        }
        if (snd->flags & 2) {
            if (SNDDRV_StartSound(snd->id) < 0) {
                for (;;) {
                }
            }
            SNDDRV_SetVolume(snd->id, 0x7F);
        }
        if (snd->flags & 4) {
            SNDDRV_SetVolume(snd->id, vol);
        }
        if (snd->flags & 8) {
            SNDDRV_StreamFade(snd->id, fade[2], fade[0], fade[1], 0);
        }
        work->unk4 = (u8 *)work->unk4 + (size + 6);
        work->unk1F++;
    } while (work->unk1F < scene->soundCount);
}
