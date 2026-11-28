#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct ColorWindowWork { s8 col[11]; u8 unkB; u8 unkC; u8 unkD; u8 padE[2]; s32 no; } ColorWindowWork;
typedef struct ColorWinMsRec { u16 parts[6]; u16 weapons[4]; u8 partCol[6]; u8 weaponCol[2]; u8 pad1C[0x2C]; } ColorWinMsRec;
typedef struct ColorWinSubPart { u16 kind; u16 id; } ColorWinSubPart;
typedef struct ColorWinUnitRec { u16 unk0; ColorWinSubPart sub[6]; u8 pad1A[0x18]; u16 parts[6]; u16 weapons[4]; u8 partCol[6]; u8 weaponCol[2]; u8 subCol[3]; u8 pad51[0x2B]; } ColorWinUnitRec;
typedef struct ColorWinGlbData { u8 pad0[0xBF8]; ColorWinMsRec ms[45]; u8 pad18A0[0x528]; ColorWinUnitRec unit[11]; LdmsItemInfo item[1001]; u8 padBF84[0x24]; LdmsRemEquipInfo equip[440]; LdmsWeaponInfo weapon[1]; } ColorWinGlbData;
#define COLORWIN_GLB ((ColorWinGlbData *)0x01FDD000)
static inline ColorWinGlbData *ColorWin_GetGlbData(void) { return COLORWIN_GLB; }
#define CW_REC(no, type, field) (((ColorWinGlbData *)((u8 *)ColorWin_GetGlbData() + (no) * sizeof(type)))->field[0])
#define CW_UNIT(no) CW_REC(no, ColorWinUnitRec, unit)
#define CW_MS(no) CW_REC(no, ColorWinMsRec, ms)
#define CW_ITEM(no) CW_REC(no, LdmsItemInfo, item)
#define CW_EQUIP(no) CW_REC(no, LdmsRemEquipInfo, equip)
#define CW_WEAPON(no) CW_REC(no, LdmsWeaponInfo, weapon)
extern Task *D_00591BC0;
/* code */
/* Reloads the colour slots of unit no (or of MS ~no when no is negative) into the colour window; -1 marks a slot with no part. */
s32 ColorWindow_Refresh(s32 no)
{
    ColorWindowWork *work;
    s32 isMs;
    s32 i;
    u16 infoNo;
    u8 type;
    u16 mainWeapon;
    u16 subWeapon;
    u16 sub2;
    u16 sub3;
    u16 sub4;

    work = (ColorWindowWork *)D_00591BC0->state;
    work->no = no;
    isMs = 0;
    if (no < 0) {
        isMs = 1;
        no = ~no;
    }
    if (!isMs) {
        if (CW_UNIT(no).parts[0] != 0xFFFF) {
            work->col[0] = CW_UNIT(no).partCol[0];
        } else {
            work->col[0] = -1;
        }
        if (CW_UNIT(no).parts[1] != 0xFFFF) {
            work->col[1] = CW_UNIT(no).partCol[1];
        } else {
            work->col[1] = -1;
        }
        if (CW_UNIT(no).parts[2] != 0xFFFF) {
            work->col[2] = CW_UNIT(no).partCol[2];
        } else {
            work->col[2] = -1;
        }
        if (CW_UNIT(no).parts[3] != 0xFFFF) {
            work->col[3] = CW_UNIT(no).partCol[3];
        } else {
            work->col[3] = -1;
        }
        if (CW_UNIT(no).parts[4] != 0xFFFF) {
            work->col[4] = CW_UNIT(no).partCol[4];
        } else {
            work->col[4] = -1;
        }
        if (CW_UNIT(no).parts[5] != 0xFFFF) {
            work->col[5] = CW_UNIT(no).partCol[5];
        } else {
            work->col[5] = -1;
        }
        sub2 = 0xFFFF;
        sub3 = 0xFFFF;
        sub4 = 0xFFFF;
        subWeapon = 0xFFFF;
        mainWeapon = 0xFFFF;
        for (i = 0; i < 4; i++) {
            if (COLORWIN_GLB->unit[no].weapons[i] != 0xFFFF) {
                infoNo = CW_ITEM(COLORWIN_GLB->unit[no].weapons[i]).infoNo;
                type = CW_WEAPON(infoNo).type;
                if (type == 7 || type == 9 || type == 11 || type == 12) {
                    mainWeapon = COLORWIN_GLB->unit[no].weapons[i];
                }
                type = CW_WEAPON(infoNo).type;
                if (type == 8 || type == 10) {
                    subWeapon = COLORWIN_GLB->unit[no].weapons[i];   /* the unit table, also for an MS (as in the original) */
                }
            }
        }
        if (mainWeapon != 0xFFFF) {
            work->col[6] = CW_UNIT(no).weaponCol[0];
        } else {
            work->col[6] = -1;
        }
        if (subWeapon != 0xFFFF) {
            work->col[7] = CW_UNIT(no).weaponCol[1];
        } else {
            work->col[7] = -1;
        }
        for (i = 0; i < 6; i++) {
            if (CW_UNIT(no).sub[i].kind != 0xFFFF) {
                if (CW_EQUIP(CW_ITEM(CW_UNIT(no).sub[i].id).infoNo).jointType != 5) {
                    switch (CW_UNIT(no).sub[i].kind) {
                    case 2:
                        sub2 = CW_UNIT(no).sub[i].id;
                        break;
                    case 3:
                        sub3 = CW_UNIT(no).sub[i].id;
                        break;
                    case 4:
                        sub4 = CW_UNIT(no).sub[i].id;
                        break;
                    }
                }
            }
        }
        if (sub2 != 0xFFFF) {
            work->col[8] = CW_UNIT(no).subCol[0];
        } else {
            work->col[8] = -1;
        }
        if (sub3 != 0xFFFF) {
            work->col[9] = CW_UNIT(no).subCol[1];
        } else {
            work->col[9] = -1;
        }
        if (sub4 != 0xFFFF) {
            work->col[10] = CW_UNIT(no).subCol[2];
        } else {
            work->col[10] = -1;
        }
    } else {
        if (CW_MS(no).parts[0] != 0xFFFF) {
            work->col[0] = CW_MS(no).partCol[0];
        } else {
            work->col[0] = -1;
        }
        if (CW_MS(no).parts[1] != 0xFFFF) {
            work->col[1] = CW_MS(no).partCol[1];
        } else {
            work->col[1] = -1;
        }
        if (CW_MS(no).parts[2] != 0xFFFF) {
            work->col[2] = CW_MS(no).partCol[2];
        } else {
            work->col[2] = -1;
        }
        if (CW_MS(no).parts[3] != 0xFFFF) {
            work->col[3] = CW_MS(no).partCol[3];
        } else {
            work->col[3] = -1;
        }
        if (CW_MS(no).parts[4] != 0xFFFF) {
            work->col[4] = CW_MS(no).partCol[4];
        } else {
            work->col[4] = -1;
        }
        if (CW_MS(no).parts[5] != 0xFFFF) {
            work->col[5] = CW_MS(no).partCol[5];
        } else {
            work->col[5] = -1;
        }
        subWeapon = 0xFFFF;
        mainWeapon = 0xFFFF;
        for (i = 0; i < 4; i++) {
            if (COLORWIN_GLB->ms[no].weapons[i] != 0xFFFF) {
                infoNo = CW_ITEM(COLORWIN_GLB->ms[no].weapons[i]).infoNo;
                type = CW_WEAPON(infoNo).type;
                if (type == 7 || type == 9 || type == 11 || type == 12) {
                    mainWeapon = COLORWIN_GLB->ms[no].weapons[i];
                }
                type = CW_WEAPON(infoNo).type;
                if (type == 8 || type == 10) {
                    subWeapon = COLORWIN_GLB->unit[no].weapons[i];   /* the unit table, also for an MS (as in the original) */
                }
            }
        }
        if (mainWeapon != 0xFFFF) {
            work->col[6] = CW_MS(no).weaponCol[0];
        } else {
            work->col[6] = -1;
        }
        if (subWeapon != 0xFFFF) {
            work->col[7] = CW_MS(no).weaponCol[1];
        } else {
            work->col[7] = -1;
        }
        work->col[10] = work->col[9] = work->col[8] = -1;
    }
    work->unkD = 1;
    work->unkB = 0;
    return 1;
}
