#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_0059E1CC;
typedef struct EvpfPachiChara { s32 charaNo; s32 model; B3dV3d pos[8]; } EvpfPachiChara;
typedef struct EvpfPachiSlot { s32 handle; s16 state; u16 timer; u16 flags; u16 sleepTime; void *anim; u8 pad10[2]; s16 unk12; u8 pad14[8]; } EvpfPachiSlot;
typedef struct EvpfPachiWork { EvpfPachiChara chara[12]; u8 pad4E0[0x68]; EvpfPachiSlot slot[12]; } EvpfPachiWork;
extern void func_0056CA10(void);
/* code */
/* Detaches the face animation callback from every registered character model. */
void func_0056CA10(void)
{
    EvpfPachiWork *work;
    s32 *head;
    s32 model;
    s32 i;

    work = (EvpfPachiWork *)D_0059E1CC->state;
    for (i = 0; i < 12 && work->chara[i].charaNo >= 0; i++) {
        head = (s32 *)func_0(work->slot[i].handle);
        model = *head;
        func_0(work->slot[i].handle);
        *head = model;
        B3D_GetModel(model)->unk54 = 0;
    }
}
