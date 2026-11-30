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
/* code */
/* Returns the selection result and the list of selected targets (terminated by 0xFF). */
void SNTTGTSEL_GetData(s32 *result, u8 *target)
{
    SnttgtselWork *work = (SnttgtselWork *)D_0060286C->state;
    s32 n;
    s32 i;
    u8 fixed;

    *result = work->result;
    fixed = work->fixedTarget;
    if (fixed != 0xFF) {
        target[0] = fixed;
        target[1] = 0xFF;
        return;
    }
    switch (work->scope) {
    case 0:
    case 2:
    case 3:
        if (work->side == 0) {
            target[0] = work->cursor;
        } else {
            target[0] = tekiHenkanIdx[work->cursor];
        }
        target[1] = 0xFF;
        return;
    case 1:
    case 4:
        n = 0;
        for (i = 0; i < 5; i++) {
            if (work->invalid[work->side][i] == 0) {
                if (work->side == 0) {
                    target[n++] = i;
                } else {
                    target[n++] = tekiHenkanIdx[i];
                }
            }
        }
        if (work->side == 0) {
            for (i = 0; i < 3; i++) {
            }
        }
        target[n] = 0xFF;
        break;
    case 5:
        n = 0;
        for (i = 0; i < 5; i++) {
            if (work->invalid[0][i] == 0) {
                target[n++] = i;
            }
        }
        for (i = 0; i < 3; i++) {
        }
        for (i = 0; i < 5; i++) {
            if (work->invalid[1][i] == 0) {
                target[n++] = tekiHenkanIdx[i];
            }
        }
        target[n] = 0xFF;
        break;
    }
}
