#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefSprite { u8 pad0[0x2C]; u8 *unk2C; u8 pad30[4]; } EsefSprite;
typedef struct EsefWork { u8 pad0[4]; s32 type; s32 camera; u8 padC[4]; EsefSprite sprite[2]; u8 pad78[4]; s16 id; u8 pad7E[2]; u16 flags; u8 pad82[2]; } EsefWork;
extern Task *D_0059ADB8[5];
extern Task **func_0057FF88(s32 id);
extern void func_0057F530(EsefWork *work);
extern s32 SWEF_BlurStop(u32 type);
extern s32 MSF_Remove2D(void *obj, s32 mode);
extern void EVMF_SetCamera(s32 camera);
/* code */
/* Stops screen effect `id` (or every running one except effect 27 when id is -1) and frees its slot. */
s32 ESEF_ScreenEffectStop(s32 id)
{
    Task **slot;
    EsefWork *work;
    s32 i;
    s32 j;

    if (id == -1) {
        for (i = 0; i < 5; i++) {
            if (D_0059ADB8[i] != NULL) {
                work = (EsefWork *)D_0059ADB8[i]->state;
                if (work->id != 27) {
                    if (work->id >= 21 && work->id <= 23) {
                        SWEF_BlurStop(1);
                    }
                    for (j = 0; j < 2; j++) {
                        MSF_Remove2D(&work->sprite[j], 1);
                    }
                    func_0057F530(work);
                    SYS_DelTask(D_0059ADB8[i]);
                    D_0059ADB8[i] = NULL;
                }
            }
        }
        return 1;
    }
    slot = func_0057FF88(id);
    if (slot == NULL) {
        return 0;
    }
    work = (EsefWork *)(*slot)->state;
    if (work->id == 27) {
        EVMF_SetCamera(work->camera);
    }
    if (work->id >= 21 && work->id <= 23) {
        SWEF_BlurStop(2);
    }
    for (j = 0; j < 2; j++) {
        MSF_Remove2D(&work->sprite[j], 1);
    }
    func_0057F530(work);
    SYS_DelTask(*slot);
    *slot = NULL;
    return 1;
}
