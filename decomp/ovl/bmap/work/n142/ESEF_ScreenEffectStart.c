#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefSprite { u8 pad0[0x2C]; u8 *unk2C; u8 pad30[4]; } EsefSprite;
typedef struct EsefWork { u8 pad0[4]; s32 type; s32 camera; u8 padC[4]; EsefSprite sprite[2]; u8 pad78[4]; s16 id; u8 pad7E[2]; u16 flags; u8 pad82[2]; } EsefWork;
extern Task *D_0059ADB8[5];
extern void func_00580050(Task *task);
/* code */
/* Starts screen effect `id` in a free effect slot unless it is already running. */
s32 ESEF_ScreenEffectStart(s32 id)
{
    Task *task;
    EsefWork *work;
    s32 freeSlot;
    s32 i;

    freeSlot = -1;
    if ((u32)id < 51) {
        for (i = 0; i < 5; i++) {
            if (D_0059ADB8[i] == NULL) {
                freeSlot = i;
            } else if (((EsefWork *)D_0059ADB8[i]->state)->id == id) {
                return 0;
            }
        }
        if (freeSlot >= 0) {
            task = SYS_RgstTask(func_00580050, sizeof(EsefWork), 1);
            memset(task->state, 0, sizeof(EsefWork));
            D_0059ADB8[freeSlot] = task;
            work = (EsefWork *)task->state;
            work->id = id;
            work->type = -1;
            return 1;
        }
    }
    return 0;
}
