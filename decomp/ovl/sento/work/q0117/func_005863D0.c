#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SnttgtselWork {
    u8 unk0;
    s8 cursor;
    u8 side;
    u8 pad3;
    s32 invalid[2][5];
    s32 koeiInvalid[3];
    u8 fixedTarget;
    u8 scope;
    u8 pad3A[6];
    s32 result;
} SnttgtselWork;
extern Task *D_0060286C;
extern u8 tekiHenkanIdx[];
extern void SNTZENEIW_SetSelectMark(s8 *list);
/* code */
/* Target selection task: moves the cursor or picks the whole side by scope, handles accept/cancel and shows the marks and cursors. */
void func_005863D0(void)
{
    u8 cursor[16];
    s8 mark[2][16];
    SnttgtselWork *work = (SnttgtselWork *)D_0060286C->state;
    s32 old;
    s32 n;
    s32 partyCount;
    s32 i;

    mark[0][0] = -1;
    mark[1][0] = -1;
    cursor[0] = 0xFF;
    if (work->unk0 == 0) {
        if (work->scope == 3 || work->scope == 0 || work->scope == 2) {
            work->unk0 = 1;
        } else if (work->scope == 4 || work->scope == 1) {
            work->unk0 = 2;
        } else {
            work->unk0 = 3;
        }
    }
    switch (work->unk0) {
    case 1:
        if (work->result == -1) {
            if (sys_padRepeat[0] & 0x9000) {
                old = work->cursor;
                for (i = 0; i < 5; i++) {
                    work->cursor = (work->cursor + 4) % 5;
                    if (work->invalid[work->side][work->cursor] == 0) {
                        break;
                    }
                }
                if (!(sys_padTrig[0] & 0x9000) && old < work->cursor) {
                    work->cursor = old;
                }
                if (work->cursor != old) {
                    SNDDRV_StartSound(0xFC);
                }
            } else if (sys_padRepeat[0] & 0x6000) {
                old = work->cursor;
                for (i = 0; i < 5; i++) {
                    work->cursor = (work->cursor + 1) % 5;
                    if (work->invalid[work->side][work->cursor] == 0) {
                        break;
                    }
                }
                if (!(sys_padTrig[0] & 0x6000) && work->cursor < old) {
                    work->cursor = old;
                }
                if (work->cursor != old) {
                    SNDDRV_StartSound(0xFC);
                }
            } else if (sys_padTrig[0] & 0x20) {
                work->result = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                work->result = 1;
                SNDDRV_StartSound(0xFD);
            }
        }
        if (work->side == 0) {
            mark[0][0] = work->cursor;
            mark[0][1] = -1;
            cursor[0] = work->cursor;
            cursor[1] = 0xFF;
        } else {
            mark[1][0] = work->cursor + 6;
            mark[1][1] = -1;
            cursor[0] = tekiHenkanIdx[work->cursor];
            cursor[1] = 0xFF;
        }
        break;
    case 2:
        if (work->result == -1 && !(sys_padRepeat[0] & 0x5000)) {
            if (sys_padTrig[0] & 0x20) {
                work->result = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                work->result = 1;
                SNDDRV_StartSound(0xFD);
            }
        }
        if (work->side == 0) {
            n = 0;
            for (i = 0; i < 5; i++) {
                if (work->invalid[0][i] == 0) {
                    mark[0][n] = i;
                    cursor[n] = i;
                    n++;
                }
            }
            mark[0][n] = -1;
            cursor[n] = -1;
        } else {
            n = 0;
            for (i = 0; i < 5; i++) {
                if (work->invalid[1][i] == 0) {
                    mark[1][n] = i + 6;
                    cursor[n] = tekiHenkanIdx[i];
                    n++;
                }
            }
            mark[1][n] = -1;
            cursor[n] = -1;
        }
        break;
    case 3:
        if (work->result == -1) {
            if (sys_padTrig[0] & 0x40) {
                work->result = 1;
                SNDDRV_StartSound(0xFD);
            } else if (sys_padTrig[0] & 0x20) {
                work->result = 2;
                SNDDRV_StartSound(0xFE);
            }
        }
        n = 0;
        for (i = 0; i < 5; i++) {
            if (work->invalid[0][i] == 0) {
                mark[0][n] = i;
                cursor[n] = i;
                n++;
            }
        }
        mark[0][n] = -1;
        partyCount = n;
        n = 0;
        for (i = 0; i < 5; i++) {
            if (work->invalid[1][i] == 0) {
                mark[1][n] = i + 6;
                cursor[partyCount + n] = tekiHenkanIdx[i];
                n++;
            } else if (sys_padTrig[0] & 0x20) {
                work->result = 2;
            }
        }
        mark[1][n] = -1;
        cursor[partyCount + n] = 0xFF;
        break;
    }
    SNTZENEIW_SetSelectMark(mark[0]);
    SES_CursorDisp(cursor);
}
