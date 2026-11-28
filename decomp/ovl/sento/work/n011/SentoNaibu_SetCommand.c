#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoNaibuCmd { u8 kind; u8 pad1; u16 waza; u16 unk4; u8 target[0xC]; } SentoNaibuCmd;
extern s32 SentoNaibu_GetSobiBuki(u8 id, u16 *items, u16 *kinds);
extern s32 SentoNaibu_SelectBukiTaishoChk(u8 id, u8 target, u16 bukiNo);
/* code */
/* Builds a random attack command for a unit: a random equipped weapon aimed at a random enemy it can reach. */
void SentoNaibu_SetCommand(u8 id, SentoNaibuCmd *cmd)
{
    u16 items[8];
    u16 kinds[8];
    u8 targets[16];
    s32 count;
    s32 num;
    s32 i;
    u16 buki;
    u8 target;

    num = 0;
    count = SentoNaibu_GetSobiBuki(id, items, kinds);
    buki = items[((RND_Godo0() >> 8) * count) >> 24];
    for (i = 6; i < 11; i++) {
        if (SentoNaibu_SelectBukiTaishoChk(id, i, buki) == 0) {
            targets[num] = i;
            num++;
        }
    }
    target = targets[((RND_Godo0() >> 8) * num) >> 24];
    cmd->waza = buki;
    cmd->unk4 = 0xFFFF;
    cmd->kind = 1;
    cmd->target[0] = target;
    for (i = 1; i < 12; i++) {
        cmd->target[i] = 0xFF;
    }
}
