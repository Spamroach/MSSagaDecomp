#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 unk7; } BlgDecision;
extern void func_0052C268(BlgDecision *d, s32 flags);
/* code */
/* Picks the first affordable charge attack of charge list `list` (non-self ones first, enemies tried in sort order) and fills a charge decision with it. */
BlgCmd *func_0052BD48(BlgEnemy *e, s32 list, BlgDecision *d)
{
    BlgManager *man = BLGV_man;
    BlgEnemy *ene = man->unk158;
    s32 keys[5];
    s32 ids[5];
    s32 count = e->charges[list].count;
    BlgCmd *cmd;
    s32 *id;
    s32 target;
    s32 hit;
    s32 i;
    s32 j;

    if (count != 0) {
        for (i = 0; i < man->unk3; i++, ene++) {
            keys[i] = ene->unk45;
            ids[i] = ene->no;
        }
        BLGF_InsSortS32(keys, ids, man->unk3, 1);

        cmd = e->charges[list].entry;
        for (i = 0; i < count; i++, cmd++) {
            if (e->usableCharge < cmd->f.priority) {
                continue;
            }
            if (cmd->f.target == 1) {
                continue;
            }
            id = ids;
            for (j = 0; j < man->unk3; id++, j++) {
                target = *id + 6;
                hit = func_0052CCF8(e, cmd->f.no, target, NULL);
                if (hit != 0) {
                    break;
                }
            }
            if (j != man->unk3) {
                break;
            }
        }
        if (i == count) {
            cmd = e->charges[list].entry;
            for (i = 0; i < count; i++, cmd++) {
                if (e->usableCharge < cmd->f.priority) {
                    continue;
                }
                if (cmd->f.target != 1) {
                    continue;
                }
                id = ids;
                for (j = 0; j < man->unk3; id++, j++) {
                    target = *id + 6;
                    hit = func_0052CCF8(e, cmd->f.no, target, NULL);
                    if (hit != 0) {
                        break;
                    }
                }
                if (j != man->unk3) {
                    break;
                }
            }
        }
        if (i != count) {
            d->target = target;
            d->kind = 3;
            d->waza = cmd->f.no;
            d->kodo = 2;
            d->unk7 = 4;
            if (cmd->f.weaponIdx >= 0) {
                d->unk4 = e->charges[list].weapons[cmd->f.weaponIdx].entry[0].part;
                d->unk4 |= e->charges[list].weapons[cmd->f.weaponIdx].entry[0].flag << 15;
            }
            func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk12024[d->waza].unk1B), d);
            func_0052C268(d, hit);
            return cmd;
        }
    }
    d->kind = 0;
    return NULL;
}
