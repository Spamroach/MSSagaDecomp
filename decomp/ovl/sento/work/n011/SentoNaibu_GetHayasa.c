#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 Naibu_GetMsSpeed(u8 id);
/* code */
/* Returns the speed of a unit (MS speed plus pilot reaction), adjusted by the first speed up/down status found; hangs if the reaction is 0. */
s32 SentoNaibu_GetHayasa(u8 id)
{
    s8 list[16];
    s32 hayasa;
    s32 count;
    s32 change;
    s32 work; /* the pilot's reaction, then the negative-speed flag */
    s32 i;

    hayasa = Naibu_GetMsSpeed(id);
    if (hayasa < 0) {
        hayasa = 0;
    }
    work = Naibu_GetCharHanno(id);
    if (work == 0) {
        while (1) {
        }
    }
    hayasa += work;
    count = Naibu_GetMsJyotaiIjyo(id, list);
    work = 1;
    if (hayasa >= 0) {
        work = 0;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == 15) {
            change = hayasa * 40 / 100;
            if (work) {
                hayasa -= change;
            } else {
                hayasa += change;
            }
            break;
        }
        if (list[i] == 16) {
            change = hayasa * 40 / 100;
            if (work) {
                hayasa += change;
            } else {
                hayasa -= change;
            }
            break;
        }
        if (list[i] == 17) {
            change = hayasa / 5;
            if (work) {
                hayasa -= change;
            } else {
                hayasa += change;
            }
            break;
        }
        if (list[i] == 18) {
            change = hayasa / 5;
            if (work) {
                hayasa += change;
            } else {
                hayasa -= change;
            }
            break;
        }
    }
    return hayasa;
}
