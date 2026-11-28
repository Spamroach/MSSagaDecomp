#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct KyokaUnitRec { u8 msNo; u8 pad1[0xB]; } KyokaUnitRec;
typedef struct KyokaMsPart { u16 type; u16 item; } KyokaMsPart;
typedef struct KyokaMsRec { u8 pad0[0x22]; KyokaMsPart parts[6]; u8 pad3A[0x42]; } KyokaMsRec;
typedef struct KyokaStockItem { u8 unk0; u8 pad1[0x1E]; u8 kind; u16 no; u8 pad22[6]; } KyokaStockItem;
typedef struct KyokaEquipInfo { u8 pad0[2]; u16 unk2; u8 pad4[6]; s16 unkA; u8 padC[2]; u8 unkE; u8 padF[0x11]; } KyokaEquipInfo;
typedef struct KyokaGlbData { u8 pad0[0xB89]; u8 unitIndex[6]; u8 padB8F; KyokaUnitRec unit[6]; u8 padBD8[0x11D0]; KyokaMsRec ms[11]; KyokaStockItem item[983]; u8 padBC94[0x314]; KyokaEquipInfo equip[440]; } KyokaGlbData;
#define KYOKA_GLB ((KyokaGlbData *)0x01FDD000)
static inline KyokaGlbData *Kyoka_GetGlb(void) { return KYOKA_GLB; }
#define KYOKA_ITEM(i) (((KyokaGlbData *)((u8 *)Kyoka_GetGlb() + (i) * sizeof(KyokaStockItem)))->item[0])
#define KYOKA_UNIT(i) (((KyokaGlbData *)((u8 *)Kyoka_GetGlb() + (i) * sizeof(KyokaUnitRec)))->unit[0])
extern s32 func_0056F3A0(s32 msNo, s32 itemIdx);
extern s32 D_00651B68[6];
extern s16 D_00651B80[6];
extern u16 D_00651B8C;
extern s8 D_00651B8E;
/* code */
/* Prepares the equip comparison for a stock item: per party unit its MS and the best value it has equipped of that kind. */
s32 func_0056F188(s32 itemIdx)
{
    KyokaEquipInfo *equip;
    KyokaEquipInfo *other;
    s32 *msNo;
    KyokaMsRec *ms;
    u32 i;
    u32 j;
    s16 best;

    if (KYOKA_ITEM(itemIdx).kind != 1) {
        D_00651B8E = -1;
        return -1;
    }
    equip = &KYOKA_GLB->equip[KYOKA_ITEM(itemIdx).no];
    for (i = 0; i < 6; i++) {
        if (KYOKA_GLB->unitIndex[i] != 0xFF) {
            msNo = &D_00651B68[i];
            *msNo = KYOKA_UNIT(KYOKA_GLB->unitIndex[i]).msNo;
            if (func_0056F3A0(*msNo, itemIdx) != 0) {
                j = 0;
                best = 0;
                ms = &KYOKA_GLB->ms[*msNo];
                for (; j < 6; j++) {
                    if (ms->parts[j].type != 0xFFFF) {
                        other = &KYOKA_GLB->equip[KYOKA_ITEM(ms->parts[j].item).no];
                        if (equip->unkE == other->unkE) {
                            if (equip->unk2 == 0) {
                                if (other->unkA >= best) {
                                    best = other->unkA;
                                }
                            } else {
                                if ((s16)other->unk2 >= best) {
                                    best = other->unk2;
                                }
                            }
                        }
                    }
                }
                D_00651B80[i] = best;
            } else {
                D_00651B80[i] = -1;
            }
        } else {
            D_00651B68[i] = -1;
        }
    }
    D_00651B8E = equip->unkE;
    if (equip->unk2 != 0) {
        D_00651B8C = equip->unk2;
    } else {
        D_00651B8C = equip->unkA;
    }
    return 0;
}
