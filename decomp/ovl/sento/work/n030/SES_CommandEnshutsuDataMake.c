#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesEnshutsuEntry { u8 unk0; u8 unit; u8 target; u8 unk3; u16 kind; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s16 unk10; u8 unk12; u8 pad13; s32 unk14; s16 unk18; u8 charge; u8 pad1B; s32 unk1C; s32 unk20; u32 unk24; } SesEnshutsuEntry;
typedef struct SesUnitEffect { u8 pad0[3]; u8 effect[3]; u8 flags; u8 pad7[0x5D]; } SesUnitEffect;
typedef struct SesFlags { u8 unk0; u8 unk1; } SesFlags;
extern u16 D_005DFD10[];
extern SesEnshutsuEntry D_005DFD28[];
extern SesUnitEffect D_005DE7D8[];
extern u8 D_005E1C84;
extern u8 D_005E0CD0[];
extern u8 D_005E0CE0[];
extern SesFlags D_005E0CF0;
extern s32 D_005E0CF8[11];
extern s32 SentoNaibu_KodoKanoChk(u8 id);
extern s32 SentoNaibu_GetNowCharge(u8 id);
extern s32 Naibu_CharJyotaiChk(u8 no, s8 jyotai);
extern s32 SEF_FuncRgst(u16 kind, u8 unit, u8 target, u16 arg3, u16 arg4, u16 arg5, s16 arg6);
extern void SEF_FuncDelete(u8 no);
/* code */
/* Builds the command-phase play list: an entry per unit able to act, and drops status effects that have worn off. */
void SES_CommandEnshutsuDataMake(void)
{
    u16 *header;
    SesEnshutsuEntry *entry;
    SesUnitEffect *effect;
    u8 count;
    u8 i;

    header = D_005DFD10;
    *header++ = 0;
    D_005E1C84 = 1;
    entry = D_005DFD28;
    effect = D_005DE7D8;
    count = 0;
    for (i = 0; i < 11; i++, effect++) {
        if (SentoNaibu_KodoKanoChk(i) == 0) {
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
            if (D_005E0CF8[i] > 0) {
                entry->unkC = (s16)D_005E0CF8[i];
                entry->charge = SentoNaibu_GetNowCharge(i);
                entry->unk24 = 0xFFFFFFFF;
                if (D_005E0CE0[i] == 1) {
                    entry->kind = 0x7D;
                } else if (D_005E0CE0[i] == 2) {
                    entry->kind = 0x7E;
                } else {
                    entry->kind = 0x7C;
                }
            } else {
                if (D_005E0CE0[i] == 1) {
                    entry->kind = 0x49;
                } else if (D_005E0CE0[i] == 2) {
                    entry->kind = 0x5C;
                } else {
                    entry->kind = 1;
                }
            }
            if ((effect->flags & 1) && Naibu_MsJyotaiChk(i, 0) == 0) {
                effect->flags &= ~1;
                if (effect->effect[0] != 0xFF) {
                    SEF_FuncDelete(effect->effect[0]);
                    effect->effect[0] = 0xFF;
                }
            }
            if ((effect->flags & 2) && Naibu_MsJyotaiChk(i, 4) == 0) {
                effect->flags &= ~2;
                if (effect->effect[1] != 0xFF) {
                    SEF_FuncDelete(effect->effect[1]);
                    effect->effect[1] = 0xFF;
                }
                if (effect->flags & 4) {
                    effect->effect[2] = SEF_FuncRgst(0x20, i, i, 0, 0, 0, -1);
                }
            }
            if ((effect->flags & 4) && Naibu_MsJyotaiChk(i, 2) == 0) {
                effect->flags &= ~4;
                if (effect->effect[2] != 0xFF) {
                    SEF_FuncDelete(effect->effect[2]);
                    effect->effect[2] = 0xFF;
                }
            }
            if ((effect->flags & 8) && Naibu_CharJyotaiChk(i, 2) == 0) {
                effect->flags &= ~8;
            }
            count++;
            entry++;
        }
        D_005E0CE0[i] = 0;
        D_005E0CD0[i] = 0;
        D_005E0CF8[i] = 0;
    }
    D_005E0CF0.unk1 = 0;
    D_005E0CF0.unk0 = 0;
    *header++ = count;
    *header = 0xFFFF;
}
