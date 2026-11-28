#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtScene { s32 id; u8 pad4[4]; s16 unk8; s16 objectCount; s16 lightCount; s16 lightFadeCount; s16 unk10; s16 messageCount; u8 pad14[2]; s16 sortCount; s16 soundCount; u16 commandCount; s16 fovKeyCount; u8 pad1E[2]; s32 cameraOffset; s32 fogOffset; s32 objectOffset; s32 lightOffset; s32 unk30; s32 unk34; s32 unk38; u8 pad3C[4]; s32 sortOffset; s32 unk44; s32 commandOffset; s32 unk4C; } EvtScene;
typedef struct EvtSceneCommand { u16 code; s16 frame; s16 type; s16 unk6; s16 unk8; s16 unkA; } EvtSceneCommand;
typedef struct EvtSceneSortSrc { s16 start; s16 end; s16 id; s16 pad6; } EvtSceneSortSrc;
typedef struct EvtSceneWork { EvtSceneCommand *command; void *unk4; void *unk8; EvtSceneSortSrc *sortSrc; void *unk10; void *unk14; void *unk18; s16 unk1C; s8 unk1E; s8 unk1F; s8 unk20; s8 unk21; s8 unk22; s8 unk23; s8 unk24; s8 unk25; s8 unk26; s8 unk27; } EvtSceneWork;
typedef struct EvtSceneFovKey { u16 frame; u16 length; f32 start; f32 end; } EvtSceneFovKey;
extern f32 D_005A6B64;
extern f32 D_005A6B68;
extern f32 D_005A6B6C;
extern u16 D_005A6B70;
extern u8 D_005A6B72;
/* code */
/* Starts the next camera field-of-view interpolation key of the event scene when its frame is reached. */
void func_0051E500(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneFovKey *key;
    f32 start;
    f32 end;
    u16 length;

    if (work->unk24 < scene->fovKeyCount) {
        key = (EvtSceneFovKey *)work->unk18;
        if ((u16)work->unk1C == key->frame) {
            if (D_005A6B72 != 0) {
                for (;;) {
                }
            }
            start = key->start;
            end = key->end;
            length = key->length;
            D_005A6B70 = length;
            D_005A6B68 = start;
            D_005A6B6C = end;
            D_005A6B72 = 1;
            D_005A6B64 = (end - start) * 100.0f / (f32)D_005A6B70;
            work->unk18 = (EvtSceneFovKey *)work->unk18 + 1;
            work->unk24++;
        }
    }
}
