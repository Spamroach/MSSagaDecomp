#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtScene { s32 id; u8 pad4[4]; s16 unk8; s16 objectCount; s16 lightCount; u8 padE[2]; s16 unk10; s16 messageCount; u8 pad14[2]; s16 sortCount; s16 soundCount; u16 commandCount; u8 pad1C[4]; s32 cameraOffset; s32 fogOffset; s32 objectOffset; s32 lightOffset; s32 unk30; s32 unk34; s32 unk38; u8 pad3C[4]; s32 sortOffset; s32 unk44; s32 commandOffset; s32 unk4C; } EvtScene;
typedef struct EvtSceneCommand { u16 code; s16 frame; s16 type; s16 unk6; s16 unk8; s16 unkA; } EvtSceneCommand;
typedef struct EvtSceneSortSrc { s16 start; s16 end; s16 id; s16 pad6; } EvtSceneSortSrc;
typedef struct EvtSceneWork { EvtSceneCommand *command; void *unk4; void *unk8; EvtSceneSortSrc *sortSrc; void *unk10; void *unk14; void *unk18; s16 unk1C; s8 unk1E; s8 unk1F; s8 unk20; s8 unk21; s8 unk22; s8 unk23; s8 unk24; s8 unk25; s8 unk26; s8 unk27; } EvtSceneWork;
extern s32 func_0051EA38(s16 type);
extern s32 D_005A6BA4;
extern s32 D_005A6BA8;
/* code */
/* Runs the scene's sound commands due on the current frame: stops, starts, pauses or fades the sounds they name. */
void func_0051D740(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneCommand *cmd;
    s32 mode;
    s8 stop;

    for (; work->unk1E < (s16)scene->commandCount; work->command++, work->unk1E++) {
        cmd = work->command;
        if ((u16)work->unk1C != cmd->frame) {
            return;
        }
        mode = func_0051EA38(cmd->type);
        if (mode == 0) {
            if (cmd->code == D_005A6BA8) {
                D_005A6BA8 = -1;
            } else if (cmd->code == *(s32 *)0x01FFF878 || cmd->code == *(s32 *)0x01FFF87C) {
            } else if (cmd->code == D_005A6BA4) {
                D_005A6BA4 = -1;
            } else {
                for (;;) {
                }
            }
            if (SNDDRV_StopSound(cmd->code) < 0) {
                for (;;) {
                }
            }
        } else if (mode == 1) {
            if (cmd->code == D_005A6BA8) {
                if (SNDDRVN_StreamPause(D_005A6BA8, 0) < 0) {
                    for (;;) {
                    }
                }
            } else {
                if (SNDDRV_StartSound(cmd->code) < 0) {
                    for (;;) {
                    }
                }
                if (cmd->type == 1) {
                    D_005A6BA4 = cmd->code;
                } else {
                    *(s32 *)0x01FFF878 = cmd->code;
                }
            }
        } else if (mode == 2) {
            SNDDRV_StreamFade(cmd->code, cmd->unkA, cmd->unk6, cmd->unk8, 0);
            if (cmd->type == 2) {
                D_005A6BA4 = cmd->code;
            } else {
                *(s32 *)0x01FFF878 = cmd->code;
            }
        } else if (mode == 3) {
            stop = 0;
            if (cmd->type == 4) {
                stop = 1;
            }
            SNDDRV_StreamFade(cmd->code, cmd->unkA, cmd->unk6, cmd->unk8, stop);
            if (cmd->type == 3 && cmd->code != *(s32 *)0x01FFF878 && cmd->code != *(s32 *)0x01FFF87C) {
                for (;;) {
                }
            }
        } else {
            for (;;) {
            }
        }
    }
}
