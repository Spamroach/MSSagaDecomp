#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_GetHayasa(u8 id);
/* code */
/* Compares the average speed of the allies with the enemies' and rolls who acts first (0/1 allies, 2 enemies). */
s32 func_0051CC28(void)
{
    s32 i;
    s32 sum;
    s8 mikataNum;
    s8 tekiNum;
    f32 mikataAvg;
    f32 tekiAvg;
    f32 ratio;
    s32 border;
    s32 rnd;

    mikataNum = 0;
    sum = 0;
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            sum += SentoNaibu_GetHayasa(i);
            mikataNum++;
        }
    }
    if (mikataNum == 0) {
        for (;;) {
        }
    }
    mikataAvg = sum / mikataNum;

    sum = 0;
    tekiNum = 0;
    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F54[i] != 0xFFFF) {
            sum += SentoNaibu_GetHayasa(i + 6);
            tekiNum++;
        }
    }
    if (tekiNum == 0) {
        for (;;) {
        }
    }
    tekiAvg = sum / tekiNum;

    if (tekiAvg <= mikataAvg) {
        ratio = mikataAvg / tekiAvg;
        if (ratio > 5.0) {
            ratio = 5.0f;
        }
        border = ratio * 10.0f - 9.0f;
        rnd = ((RND_Godo0() >> 8) * 100) >> 24;
        return border < rnd;
    }
    ratio = tekiAvg / mikataAvg;
    if (ratio > 5.0) {
        ratio = 5.0f;
    }
    border = ratio * 10.0f - 5.0f;
    rnd = ((RND_Godo0() >> 8) * 100) >> 24;
    return (border < rnd) ? 1 : 2;
}
