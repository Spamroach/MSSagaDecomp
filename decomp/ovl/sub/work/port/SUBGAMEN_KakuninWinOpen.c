#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern void func_0068F7B0(void);
typedef struct KakuninWinParam { s32 unk0; s32 choice[3]; u16 *msg16; s32 *msg32; s32 choiceCount; u8 type; } KakuninWinParam;
extern Task *D_006A7EE8;
typedef struct KakuninWinWork { u8 state; u8 type; u8 pad2[2]; s32 msg[9]; s32 unk28; s32 choice[3]; s32 width; s32 choiceCount; s32 result; s32 unk44; } KakuninWinWork;
extern void func_0068F8C8(Task *task);
extern void SUBGAMEN_KakuninWinReset(void);
/* code */
/* Opens the confirmation window: registers its task and copies the message and choices. */
void SUBGAMEN_KakuninWinOpen(KakuninWinParam *param)
{
    s32 widths[4] = { 0, 0, 0x70, 0x70 };
    KakuninWinWork *work;
    s32 i;

    if (D_006A7EE8 != NULL) {
        SUBGAMEN_KakuninWinReset();
    }
    D_006A7EE8 = SYS_RgstTask(func_0068F8C8, 0x48, 0xFA);
    work = (KakuninWinWork *)D_006A7EE8->state;
    work->result = -1;
    work->state = 0;
    work->type = param->type;
    work->unk28 = param->unk0;
    work->choiceCount = param->choiceCount;
    work->width = widths[param->choiceCount];
    if (param->msg16 != NULL) {
        u16 *src = param->msg16;

        for (i = 0; i < 8 && src != NULL && *src != 0xFFFF; i++, src++) {
            work->msg[i] = *src;
        }
        work->msg[i] = 0xFFFF;
    }
    if (param->msg32 != NULL) {
        s32 *src = param->msg32;

        for (i = 0; i < 8 && src != NULL && *src != 0xFFFF; i++, src++) {
            work->msg[i] = *src;
        }
        work->msg[i] = 0xFFFF;
    }
    work->unk44 = 3;
    for (i = 0; i < work->choiceCount; i++) {
        work->choice[i] = param->choice[i];
    }
    func_0068F7B0();
}
