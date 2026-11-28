#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Lowers *value by a technique's effect amount: a random roll plus a bonus from the user's intelligence (or spirit). */
void func_00563530(u8 charNo, u16 techNo, s32 *value)
{
    s16 chiryoku;
    s16 seishin;
    GlbRec116D8 *tech;

    tech = &GLB_DATA->unk116D8[techNo];
    chiryoku = Naibu_GetCharChiryoku(charNo);
    /* called through an int-returning prototype, as in the original build */
    seishin = ((s32 (*)(u8))Naibu_GetCharSeishin)(charNo);
    switch (tech->unk21) {
    case 0: {
        u32 roll = ((RND_Godo0() >> 8) * 50 >> 24);
        s32 bonus = chiryoku * 2 + 200;
        *value -= roll + bonus;
        break;
    }
    case 1: {
        u32 roll = ((RND_Godo0() >> 8) * 50 >> 24);
        s32 bonus = chiryoku * 150 / 100 + 200;
        *value -= roll + bonus;
        break;
    }
    case 2: {
        u32 roll = ((RND_Godo0() >> 8) * 30 >> 24);
        s32 bonus = chiryoku + 120;
        *value -= roll + bonus;
        break;
    }
    case 3: {
        u32 roll = ((RND_Godo0() >> 8) * 30 >> 24);
        s32 bonus = chiryoku + 120;
        *value -= roll + bonus;
        break;
    }
    case 4: {
        u32 roll = ((RND_Godo0() >> 8) * 10 >> 24);
        s32 bonus = chiryoku / 4 + 40;
        *value -= roll + bonus;
        break;
    }
    case 5: {
        u32 roll = ((RND_Godo0() >> 8) * 10 >> 24);
        s32 bonus = chiryoku / 4 + 40;
        *value -= roll + bonus;
        break;
    }
    case 6: {
        u32 roll = ((RND_Godo0() >> 8) * 20 >> 24);
        s32 bonus = seishin / 2 + 150;
        *value -= roll + bonus;
        break;
    }
    case 7: {
        u32 roll = ((RND_Godo0() >> 8) * 40 >> 24);
        s32 bonus = seishin / 3 + 100;
        *value -= roll + bonus;
        break;
    }
    case 8: {
        u32 roll = ((RND_Godo0() >> 8) * 20 >> 24);
        s32 bonus = seishin / 5 + 60;
        *value -= roll + bonus;
        break;
    }
    case 9: {
        u32 roll = ((RND_Godo0() >> 8) * 20 >> 24);
        s32 bonus = seishin / 6 + 40;
        *value -= roll + bonus;
        break;
    }
    case 17: {
        u32 roll = ((RND_Godo0() >> 8) * 10 >> 24);
        s32 bonus = chiryoku / 4 + 30;
        *value -= roll + bonus;
        break;
    }
    case 18: {
        u32 roll = ((RND_Godo0() >> 8) * 20 >> 24);
        s32 bonus = chiryoku / 3 + 70;
        *value -= roll + bonus;
        break;
    }
    case 19: {
        u32 roll = ((RND_Godo0() >> 8) * 30 >> 24);
        s32 bonus = chiryoku / 2 + 120;
        *value -= roll + bonus;
        break;
    }
    case 20: {
        u32 roll = ((RND_Godo0() >> 8) * 10 >> 24);
        s32 bonus = chiryoku / 6 + 20;
        *value -= roll + bonus;
        break;
    }
    case 21: {
        u32 roll = ((RND_Godo0() >> 8) * 20 >> 24);
        s32 bonus = chiryoku / 5 + 40;
        *value -= roll + bonus;
        break;
    }
    case 22: {
        u32 roll = ((RND_Godo0() >> 8) * 30 >> 24);
        s32 bonus = chiryoku / 5 + 60;
        *value -= roll + bonus;
        break;
    }
    }
}
