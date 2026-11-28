#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgMember { u8 no; u8 id; u16 charNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 charaJyotai; u16 charNo2; u8 padE; u8 hpRate; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1A[2]; u32 msJyotai; u8 pad20[4]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; } BlgMember;
typedef struct BlgWeapon { u16 part; s8 charge; u8 flag; } BlgWeapon;
typedef struct BlgWeaponList { s32 count; BlgWeapon entry[6]; } BlgWeaponList;
typedef union BlgCmd { struct { u16 no; s8 priority; u8 target; u8 effect; u8 pad5; s8 weaponList; s8 weaponIdx; } f; s32 w[2]; } BlgCmd;
typedef struct BlgTechList { s32 count; BlgCmd entry[8]; } BlgTechList;
typedef struct BlgChargeList { s32 count; BlgCmd entry[14]; BlgWeaponList weapons[14]; } BlgChargeList;
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u32 unk24; s16 usableCharge; u8 pad2A[2]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; BlgTechList techs[16]; BlgChargeList charges[11]; s8 bestWeapons; s8 bestTechs; s8 bestCharges; s8 maxCharge2; } BlgEnemy;
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 unk7; } BlgDecision;
typedef struct BlgLogicPtn { s16 logic; s16 unk2; s16 hpRate; s16 percent; } BlgLogicPtn;
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; u8 pad4[0x86]; u8 unk8A; s8 unk8B; s8 unk8C; u8 unk8D; u8 unk8E; u8 unk8F; u8 unk90; u8 unk91; u8 unk92; u8 unk93; u8 unk94; u8 unk95; u8 unk96; u8 unk97; u8 unk98; u8 unk99; u8 unk9A; u8 unk9B; u8 unk9C; u8 unk9D; u8 unk9E; u8 unk9F[3]; u8 padA2[2]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
extern BlgManager *BLGV_man;
extern s32 func_0052D560(u16 wazaNo, s32 slot);
extern s32 func_0052D4D0(BlgEnemy *e, BlgCmd *cmd, BlgDecision *d);
/* code */
/* Picks a charge command from charge list `listNo` (or lists 7-9 when negative), preferring single-target ones, and fills a charge decision with it. */
s32 func_0052A6A0(BlgEnemy *e, BlgDecision *d, s32 listNo)
{
    BlgCmd *cmd;
    s32 last;
    s32 j;
    s32 count;

    if (e->unk24 & 2) {
        return 0;
    }
    last = listNo;
    if (listNo < 0) {
        listNo = 7;
        last = 9;
    }
    for (; listNo <= last; listNo++) {
        count = e->charges[listNo].count;
        cmd = e->charges[listNo].entry;
        for (j = 0; j < count; j++, cmd++) {
            if (cmd->f.target < 2) {
                break;
            }
        }
        if (j == count) {
            cmd = e->charges[listNo].entry;
            for (j = 0; j < count; j++, cmd++) {
                if (cmd->f.target >= 2) {
                    break;
                }
            }
            if (j == count) {
                continue;
            }
        }
        if (BLGV_man->unk8C == 0 && cmd->f.no == 0x1D) {
            continue;
        }
        if (func_0052D560(cmd->f.no, -1) == 0) {
            continue;
        }
        d->kind = 3;
        d->waza = cmd->f.no;
        d->kodo = 2;
        d->unk7 = 6;
        func_0052D4D0(e, cmd, d);
        if (cmd->f.weaponIdx >= 0) {
            d->unk4 = e->charges[listNo].weapons[cmd->f.weaponIdx].entry[0].part;
            d->unk4 |= e->charges[listNo].weapons[cmd->f.weaponIdx].entry[0].flag << 15;
        }
        return 1;
    }
    return 0;
}
