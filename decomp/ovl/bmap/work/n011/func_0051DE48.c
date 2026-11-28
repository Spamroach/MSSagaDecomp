#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtScene { s32 id; u8 pad4[4]; s16 unk8; s16 objectCount; s16 lightCount; s16 lightFadeCount; s16 unk10; s16 messageCount; u8 pad14[2]; s16 sortCount; s16 soundCount; u16 commandCount; u8 pad1C[4]; s32 cameraOffset; s32 fogOffset; s32 objectOffset; s32 lightOffset; s32 unk30; s32 unk34; s32 unk38; u8 pad3C[4]; s32 sortOffset; s32 unk44; s32 commandOffset; s32 unk4C; } EvtScene;
typedef struct EvtSceneCommand { u16 code; s16 frame; s16 type; s16 unk6; s16 unk8; s16 unkA; } EvtSceneCommand;
typedef struct EvtSceneSortSrc { s16 start; s16 end; s16 id; s16 pad6; } EvtSceneSortSrc;
typedef struct EvtSceneWork { EvtSceneCommand *command; void *unk4; void *unk8; EvtSceneSortSrc *sortSrc; void *unk10; void *unk14; void *unk18; s16 unk1C; s8 unk1E; s8 unk1F; s8 unk20; s8 unk21; s8 unk22; s8 unk23; s8 unk24; s8 unk25; s8 unk26; s8 unk27; } EvtSceneWork;
typedef struct EvtSceneMessage { s16 msg; s16 start; s16 end; s16 handle; } EvtSceneMessage;
extern void EVMF_SetCharMsg(s32 chara, s16 msg, s32 arg2, s32 arg3);
extern void EVMF_DelMsg(s16 handle);
/* code */
/* Shows the scene message that starts at the current frame and removes the ones that end at it. */
void func_0051DE48(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneMessage *msg;
    s32 shown;

    shown = 0;
    while (work->unk20 < scene->messageCount) {
        msg = work->unk8;
        if ((u16)work->unk1C == msg->start && !shown) {
            EVMF_SetCharMsg(-1, msg->msg, 0, 0);
            shown = 1;
            continue;
        }
        if ((u16)work->unk1C != msg->end) {
            break;
        }
        EVMF_DelMsg(msg->handle);
        work->unk8 = (EvtSceneMessage *)work->unk8 + 1;
        work->unk20++;
    }
}
