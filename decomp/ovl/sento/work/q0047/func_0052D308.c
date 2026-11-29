#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 unk7; } BlgDecision;
extern BlgManager *BLGV_man;
extern u16 D_0058FD60[12][6];
extern s32 BLGF_QueryHistoryCharge(BlgEnemy *e, s32 partNo, s32 mode);
extern void BLGF_LogicOrgBoneChargeWeapon(BlgEnemy *e, BlgDecision *d);
extern s32 func_0052D4D0(BlgEnemy *e, BlgCmd *cmd, BlgDecision *d);
extern s32 func_0052D560(s32 wazaNo, s32 slot);
/* code */
/* Revise logic: picks the first charge of revise set `kind` that the enemy has in its charge lists 8-10 and that
 * may be used this turn, and turns the decision into that charge (returns 1), else returns 0. */
s32 func_0052D308(BlgEnemy *e, s32 kind, BlgDecision *d)
{
    BlgCmd *cmd;
    s32 i;
    s32 listNo;
    s32 j;
    s32 count;
    u16 waza;

    if (kind >= 0) {
        for (i = 0; i < 5; i++) {
            waza = D_0058FD60[kind][i + 1];
            if (waza == 0xFFFF) {
                break;
            }
            for (listNo = 8; listNo < 11; listNo++) {
                count = e->charges[listNo].count;
                cmd = e->charges[listNo].entry;
                for (j = 0; j < count; j++, cmd++) {
                    if (waza != cmd->f.no) {
                        continue;
                    }
                    if (func_0052D4D0(e, cmd, d) != 1 || func_0052D560(waza, d->waza) != 1) {
                        return 0;
                    }
                    BLGF_QueryHistoryCharge(e, d->waza, -1);
                    d->kind = 3;
                    d->waza = cmd->f.no;
                    d->kodo = 2;
                    d->unk7 = 7;
                    if (cmd->f.weaponIdx >= 0) {
                        d->unk4 = e->charges[listNo].weapons[cmd->f.weaponIdx].entry[0].part;
                        d->unk4 |= e->charges[listNo].weapons[cmd->f.weaponIdx].entry[0].flag << 15;
                    }
                    BLGF_LogicOrgBoneChargeWeapon(e, d);
                    return 1;
                }
            }
        }
    }
    return 0;
}
