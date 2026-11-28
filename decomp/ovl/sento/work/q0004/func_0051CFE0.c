#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Picks up to three drops of the defeated enemies (listed in defeated) by their drop rates; unused slots get 0xFFFF. */
void func_0051CFE0(s16 *defeated, u16 *drops)
{
    s32 dropNo[4];
    s32 rate[4];
    s32 i;
    s32 j;
    s32 num;
    s32 count; /* enemies looked at, then drops chosen */
    s32 id;    /* last enemy id seen, then the drop being sorted */
    s32 flag;
    s32 value;
    s32 kind;
    s32 lo;
    s32 hi;

    count = 0;
    num = 0;
    id = -1;
    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F60[i].unk0 != 0xFFFF && id != GLB_DATA->unk12F60[i].unk0) {
            flag = 0;
            id = GLB_DATA->unk12F60[i].unk0;
            for (j = 0; j < 5; j++) {
                if (defeated[j] == id) {
                    flag = 1;
                    break;
                }
            }
            if (flag == 1) {
                value = GLB_DATA->unk12FB0[id].unkA;
                if ((u32)(value - 1) < 200) {
                    dropNo[num] = GLB_DATA->unk12FB0[id].unk6;
                    rate[num] = value;
                    num++;
                    if (num >= 4) {
                        break;
                    }
                }
                value = GLB_DATA->unk12FB0[id].unkB;
                if ((u32)(value - 1) < 200) {
                    dropNo[num] = GLB_DATA->unk12FB0[id].unk8;
                    rate[num] = value;
                    num++;
                    if (num >= 4) {
                        break;
                    }
                }
                count++;
                if (count >= 2) {
                    break;
                }
            }
        }
    }

    /* insertion sort, highest rate first */
    for (j = 1; j < num; j++) {
        value = rate[j];
        id = dropNo[j];
        for (i = j - 1; i >= 0 && rate[i] < value; i--) {
            rate[i + 1] = rate[i];
            dropNo[i + 1] = dropNo[i];
        }
        rate[i + 1] = value;
        dropNo[i + 1] = id;
    }

    count = 0;
    for (j = 0; j < num; j++) {
        if (rate[j] == 200) {
            drops[count++] = dropNo[j];
        } else if ((u32)(rate[j] - 1) < 199) {
            if (rate[j] < 101) {
                kind = ((RND_Godo0() >> 8) * 3) >> 24;
                flag = RND_Godo0() >> 31;
                if (kind == 0) {
                    if (flag == 1) {
                        kind = 1;
                    }
                } else {
                    s32 tails = flag ^ 1;

                    if (kind == 1) {
                        if (!tails) {
                            kind = 2;
                        }
                    } else if (kind == 2) {
                        if (!tails) {
                            kind = 0;
                        }
                    } else {
                        for (;;) {
                        }
                    }
                }
            } else {
                flag = RND_Godo0() >> 31;
                kind = flag * 2;
            }
            if (kind == 0) {
                hi = 200;
                lo = 200 - rate[j];
            } else if (kind == 1) {
                lo = 101 - rate[j] / 2;
                if (!(rate[j] & 1)) { /* kind doubles as the round-up bit here */
                    kind = 0;
                }
                hi = rate[j] / 2 + 100 + kind;
            } else if (kind == 2) {
                hi = rate[j];
                lo = 0;
            }
            value = ((RND_Godo0() >> 8) * 200) >> 24;
            if (value >= lo && value <= hi) {
                drops[count++] = dropNo[j];
            }
        }
        if (count >= 3) {
            break;
        }
    }
    for (; count < 3; count++) {
        drops[count] = 0xFFFF;
    }
}
