#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscSoundSlot { u16 unk0; u16 unk2; s32 unk4; s32 unk8; s32 unkC; } DiscSoundSlot;
typedef struct DiscCrossFadeWork { s32 unk0; s32 unk4; s32 unk8; s32 unkC; } DiscCrossFadeWork;
extern DiscSoundSlot D_003D7958[2];
extern u8 D_003D7978[2][0x301E4];
extern s32 D_00437D44;
extern Task *cross_task;
extern s32 ADXT_Create(s32 maxnch, void *work, s32 worksize);
extern void ADXT_SetNumRetry(s32 num);
extern void ADXT_SetLpFlg(s32 adxt, s32 flag);
extern void func_0010C280(Task *task);
/* code */
/* Registers a looping BGM on a free stream slot and starts the cross-fade task towards it; returns the slot or -1. */
s32 DISC_CrossFadeBGM(u16 soundId)
{
    s32 i;
    DiscCrossFadeWork *work;

    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unk0 == 0xFFFF) {
            D_003D7958[i].unkC = ADXT_Create(2, D_003D7978[i], 0x301E4);
            D_003D7958[i].unk2 = 0;
            D_003D7958[i].unk8 = 0;
            ADXT_SetLpFlg(D_003D7958[i].unkC, 1);
            ADXT_SetNumRetry(-1);
            D_003D7958[i].unk0 = soundId;
            D_003D7958[i].unk4 = 2;
            if (cross_task != NULL) {
                SYS_DelTask(cross_task);
            }
            cross_task = SYS_RgstTask(func_0010C280, 0x10, 0xFF);
            work = (DiscCrossFadeWork *)cross_task->state;
            work->unkC = -500;
            work->unk0 = (i + 1) % 2;
            work->unk8 = D_00437D44;
            work->unk4 = i;
            D_003D7958[i].unk4 = 3;
            return i;
        }
    }
    return -1;
}
