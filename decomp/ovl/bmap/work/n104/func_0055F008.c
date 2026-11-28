#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
extern s32 FMAP_IventOpenBox(s16 id, s16 *state);
extern void func_694CE0(s32 itemNo, s32 num);
extern s32 func_694E28(s32 stockNo, s32 slot, s32 itemNo);
extern s32 EVMF_SetMsg(s32 msg);
/* code */
/* Event task: opens a treasure box and gives its content (item, unit with its parts, or money), then shows the message. */
void func_0055F008(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;
    s16 boxState[2];
    s32 stock;
    s32 i;

    switch (work->unk18) {
    case 0:
        if (work->unk8 != -1) {
            FMAP_IventOpenBox(work->unk8, boxState);
        }
        if (work->unkC == 0) {
            if (work->unk1C != -1) {
                ((void (*)(s32, s32))EVMF_SetInsVal)(work->unk14, 1);
            }
            func_694CE0((u16)work->unk10, work->unk14);
        } else if (work->unkC == 1) {
            func_694CE0((u16)work->unk10, work->unk14);
        } else if (work->unkC == 2) {
            func_694CE0((u16)work->unk10, work->unk14);
        } else if (work->unkC == 3) {
            func_694CE0((u16)work->unk10, work->unk14);
        } else if (work->unkC == 4) {
            func_694CE0(GLB_DATA->unk1BAE8[work->unk10].unk3A[0], 1);
            stock = func_694E28(-1, 9, GLB_DATA->unk1BAE8[work->unk10].unk3A[0]);
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[1] != 0xFFFF) {
                func_694CE0(GLB_DATA->unk1BAE8[work->unk10].unk3A[1], 1);
                func_694E28(stock, 4, GLB_DATA->unk1BAE8[work->unk10].unk3A[1]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[2] != 0xFFFF) {
                func_694CE0(GLB_DATA->unk1BAE8[work->unk10].unk3A[2], 1);
                func_694E28(stock, 5, GLB_DATA->unk1BAE8[work->unk10].unk3A[2]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[3] != 0xFFFF) {
                func_694CE0(GLB_DATA->unk1BAE8[work->unk10].unk3A[3], 1);
                func_694E28(stock, 6, GLB_DATA->unk1BAE8[work->unk10].unk3A[3]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[4] != 0xFFFF) {
                func_694CE0(GLB_DATA->unk1BAE8[work->unk10].unk3A[4], 1);
                func_694E28(stock, 7, GLB_DATA->unk1BAE8[work->unk10].unk3A[4]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[5] != 0xFFFF) {
                func_694CE0(GLB_DATA->unk1BAE8[work->unk10].unk3A[5], 1);
                func_694E28(stock, 8, GLB_DATA->unk1BAE8[work->unk10].unk3A[5]);
            }
            /* weapons of the unit (unk3A[6..9]) go to slots 0-3 */
            for (i = 0; i < 4; i++) {
                if (*(u16 *)((u8 *)&GLB_DATA->unk1BAE8[0].unk3A[6] + i * 2 + work->unk10 * 100) != 0xFFFF) {
                    func_694CE0(*(u16 *)((u8 *)&GLB_DATA->unk1BAE8[0].unk3A[6] + i * 2 + work->unk10 * 100), 1);
                    func_694E28(stock, i, *(u16 *)((u8 *)&GLB_DATA->unk1BAE8[0].unk3A[6] + i * 2 + work->unk10 * 100));
                }
            }
        } else if (work->unkC == 5) {
            GLB_DATA->unk0 += work->unk10;
            if (GLB_DATA->unk0 > 999999) {
                GLB_DATA->unk0 = 999999;
            }
        }
        if (work->unk1C != -1) {
            ((void (*)(s32, s32))EVMF_SetInsVal)(work->unk10, 0);
            SNDDRV_StartSound(0x10B);
            work->unk18 = 1;
        } else {
            gEvtFuncInfo[work->slot].unk0 = 0;
            gEvtFuncInfo[work->slot].state = 2;
            SYS_DelTask(task);
        }
        break;
    case 1:
        if (EVMF_SetMsg(work->unk1C) == 0) {
            gEvtFuncInfo[work->slot].unk0 = 0;
            gEvtFuncInfo[work->slot].state = 2;
            SYS_DelTask(task);
        }
        break;
    }
}
