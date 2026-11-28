#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefSwEffectWork { u8 pad0[0x36]; u16 type; s32 *typeEntry; u8 pad3C[4]; s16 state; u8 pad42[6]; u16 unk48; u8 pad4A[0x1A8]; s16 trigger; u8 pad1F4[4]; } SwefSwEffectWork;
extern Task *D_0028588C;
extern void func_00101860(Task *task);
extern s32 D_00285B68[];
extern s32 func_0();
/* code */
/* Starts the switch-effect task (args[0] = effect type, args[1] = parameter) unless one is already running. */
void SWEF_SwEffectBoot(u16 *args)
{
    Task *task;
    SwefSwEffectWork *work;

    if (D_0028588C == NULL) {
        task = SYS_RgstTask(func_00101860, 0x1F8, 0x63);
        memset(task->state, 0, 0x1F8);
        D_0028588C = task;
        work = (SwefSwEffectWork *)task->state;
        work->type = args[0];
        work->typeEntry = &D_00285B68[work->type];
        work->unk48 = args[1];
        work->state = 0;
        if (D_003CA910.unk10 == 0) {
            func_0(*(u8 *)0x01FEFF52);
        }
    }
}
