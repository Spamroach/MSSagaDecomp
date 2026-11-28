#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoActHit { u8 result; u8 pad1[0xB]; } SentoActHit;
typedef struct SentoActResult { u8 chara[0xD]; u8 kind; u16 waza; u8 pad10[0x59]; SentoActHit hit[11]; u8 padED[0xB5B]; } SentoActResult;
extern SentoActResult actionResult[];
/* code */
/* Returns the player character (0-5) who acted last this turn, or -1 (an action with one player target counts for that target). */
s8 SES_GetLastTurnActionPlayer(void)
{
    SentoActResult *act;
    s32 i;
    s32 n;
    u8 *target;

    act = actionResult;
    for (i = 0; i < 8; i++, act++) {
        if (act->chara[0] == 0xFF) {
            break;
        }
    }
    act--;
    if (act->chara[0] < 3) {
        return act->chara[0];
    }
    for (n = 0; n < 12; n++) {
        target = &act->chara[1];
        if (target[n] == 0xFF) {
            break;
        }
    }
    if (n == 1) {
        if (act->chara[1] < 6) {
            return act->chara[1];
        }
        return -1;
    }
    return -1;
}
