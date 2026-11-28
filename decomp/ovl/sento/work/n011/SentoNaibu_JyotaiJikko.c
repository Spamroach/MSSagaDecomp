#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005DD808[11][2];
extern u8 D_005DD820[11][4];
extern u8 D_005DD880[11][10];
extern s32 SentoNaibu_SentoTokushuKaijyo(u8 id, s8 kind);
/* code */
/* Turn end: counts down the timed status effects of every unit and clears those that run out. */
void SentoNaibu_JyotaiJikko(void)
{
    s32 i;
    s32 j;
    s32 side;
    s32 slot;
    s32 *flags;
    u16 *status;

    for (i = 0; i < 11; i++) {
        side = TekiMikataHantei(i);
        if (side == 1) {
            slot = GLB_DATA->unkB89[i];
            flags = &GLB_DATA->unkB90[slot].unk8;
            status = &GLB_DATA->unkB90[slot].unk6;
        } else if (side == 2) {
            flags = &GLB_DATA->unk12F60[i - 6].unkC;
            status = &GLB_DATA->unk12F60[i - 6].unkA;
            slot = i;
        } else {
            continue;
        }
        if (*flags & 4) {
            if (--D_005DD808[slot][0] == 0) {
                *flags &= 0xFFFFFFFB;
                D_005DD808[slot][0] = 0xFF;
            }
        }
        if (*flags & 0x10) {
            if (--D_005DD808[slot][1] == 0) {
                *flags &= 0xFFFFFFEF;
                D_005DD808[slot][1] = 0xFF;
            }
        }
        if (*status & 1) {
            if (--D_005DD820[slot][0] == 0) {
                *status &= ~1;
                D_005DD820[slot][0] = 0xFF;
            }
        }
        if (*status & 2) {
            if (--D_005DD820[slot][1] == 0) {
                *status &= ~2;
                D_005DD820[slot][1] = 0xFF;
            }
        }
        if (*status & 4) {
            if (--D_005DD820[slot][2] == 0) {
                *status &= ~4;
                D_005DD820[slot][2] = 0xFF;
            }
        }
        for (j = 0; j < 10; j++) {
            if (D_005DD880[slot][j] != 0) {
                if (--D_005DD880[slot][j] == 0) {
                    SentoNaibu_SentoTokushuKaijyo(i, j + 0x13);
                }
            }
        }
    }
}
