#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesEnshutsuEntry { u8 unk0; u8 unit; u8 target; u8 unk3; u16 kind; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s16 unk10; u8 unk12; u8 pad13; s32 unk14; s16 unk18; u8 charge; u8 pad1B; s32 unk1C; s32 unk20; u32 unk24; } SesEnshutsuEntry;
extern u16 D_005DFD10[];
extern u8 D_005E1C78[];
extern s32 SentoNaibu_KodoKanoChk(u8 id);
extern s32 SEF_FuncRgst(u16 kind, u8 unit, u8 target, u16 arg3, u16 arg4, u16 arg5, s16 arg6);
/* code */
/* Builds the opening-scene play list: an entrance entry for every unit that can act (with its starting
 * status effect), a waiting entry for party members that cannot, and the per-unit "no entrance" flags.
 * The flag value 1 is written as !off (off is a local zero set before the loop): the original computes
 * it from a loop-invariant value, not from a literal. */
void SES_OpeningEnshutsuDataMake(void)
{
    u16 *header;
    SesEnshutsuEntry *entry;
    SesUnitEffect *effect;
    u8 count;
    u8 i;
    u8 off = 0;

    header = D_005DFD10;
    entry = (SesEnshutsuEntry *)D_005DFD28;
    effect = D_005DE7D8;
    count = 0;
    *header++ = 0;
    for (i = 0; i < 11; i++, effect++) {
        if (i < 3) {
            if (SentoNaibu_KodoKanoChk(i) == 0) {
                entry->unit = i;
                entry->target = i;
                entry->kind = 1;
                entry->unk0 = 0;
                entry->unk3 = 0;
                entry->unk6 = 0;
                entry->unk8 = 0;
                entry->unkC = 0;
                entry->unk10 = 0;
                entry->unk12 = 0;
                entry->unk14 = 0;
                entry->unk18 = 0;
                entry->charge = 0;
                entry->unk1C = 0;
                entry->unk20 = 0;
                entry->unk24 = 0;
                if (Naibu_MsJyotaiChk(i, 0) == 1) {
                    effect->effect[0] = SEF_FuncRgst(0x1E, i, i, 0, 0, 0, -1);
                    effect->flags |= 1;
                }
                count++;
                D_005E1C78[i] = 0;
                entry++;
            } else {
                if (GLB_DATA->unkB89[i] != 0xFF) {
                    entry->kind = 0x1B;
                    count++;
                    entry->unit = i;
                    entry->target = i;
                    entry->unk0 = 0;
                    entry->unk3 = 0;
                    entry->unk6 = 0;
                    entry->unk8 = 0;
                    entry->unkC = 0;
                    entry->unk10 = 0;
                    entry->unk12 = 0;
                    entry->unk14 = 0;
                    entry->unk18 = 0;
                    entry->charge = 0;
                    entry->unk1C = 0;
                    entry->unk20 = 0;
                    entry->unk24 = 0;
                    entry++;
                }
                D_005E1C78[i] = !off;
            }
        } else if (i >= 6 && SentoNaibu_KodoKanoChk(i) == 0) {
            entry->unit = i;
            entry->target = i;
            entry->kind = 1;
            entry->unk0 = 0;
            entry->unk3 = 0;
            entry->unk6 = 0;
            entry->unk8 = 0;
            entry->unkC = 0;
            entry->unk10 = 0;
            entry->unk12 = 0;
            entry->unk14 = 0;
            entry->unk18 = 0;
            entry->charge = 0;
            entry->unk1C = 0;
            entry->unk20 = 0;
            entry->unk24 = 0;
            if (Naibu_MsJyotaiChk(i, 0) == 1) {
                effect->effect[0] = SEF_FuncRgst(0x1E, i, i, 0, 0, 0, -1);
                effect->flags |= 1;
            }
            count++;
            D_005E1C78[i] = 0;
            entry++;
        } else {
            D_005E1C78[i] = !off;
        }
    }
    *header++ = count;
    *header = 0xFFFF;
}
