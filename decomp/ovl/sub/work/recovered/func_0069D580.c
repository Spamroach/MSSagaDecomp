#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C53E8;
extern void SUBGAMEN_StatusWinReset(void);
extern void func_0069D778(u8 member);
extern void func_0069D990(u8 oldPage, u8 newPage);
extern u8 func_0069DCB0(s32 member);
extern u8 func_0069DD28(u8 member);
extern void SUBGAMEN_PartsInfoWinParamDispON_OFF(u8 on);
/* code */
/* Status window task: cancel, page change (pad left/right and one button), member change and the parameter display toggle of the MS page. */
void func_0069D580(Task *task)
{
    StatusWinWork *work;
    u8 next;

    work = (StatusWinWork *)task->state;
    switch (work->state) {
    case 0:
        work->state = 1;
        break;
    case 1:
        if (sys_padTrig[0] & 0x20) {
            work->state = work->unk4 = 2;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            next = (work->unk2 + 1) % 4;
            func_0069D990(work->unk2, next);
            SNDDRV_StartSound(0xFD);
            work->unk2 = next;
        } else if (sys_padTrig2[0] & 0x8000) {
            next = (work->unk2 + 3) % 4;
            func_0069D990(work->unk2, next);
            work->unk2 = next;
            SNDDRV_StartSound(0xFD);
        } else if (sys_padTrig2[0] & 0x2000) {
            next = (work->unk2 + 1) % 4;
            func_0069D990(work->unk2, next);
            work->unk2 = next;
            SNDDRV_StartSound(0xFD);
        } else if (sys_padTrig[0] & 4) {
            next = func_0069DD28(work->memberNo);
            if (next != work->memberNo) {
                func_0069D778(next);
                work->memberNo = next;
                SNDDRV_StartSound(0xFC);
            }
            work->unk4 = 5;
        } else if (sys_padTrig[0] & 8) {
            next = func_0069DCB0(work->memberNo);
            if (next != work->memberNo) {
                func_0069D778(next);
                work->memberNo = next;
                SNDDRV_StartSound(0xFC);
            }
            work->unk4 = 6;
        } else if (sys_padTrig[0] & 0x10) {
            if (work->unk2 == 1) {
                SNDDRV_StartSound(0xFD);
                work->unk3 = 1 - work->unk3;
                SUBGAMEN_PartsInfoWinParamDispON_OFF(work->unk3);
            }
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_StatusWinReset();
    }
}
