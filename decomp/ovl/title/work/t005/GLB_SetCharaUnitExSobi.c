#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct GlbItemRow { u8 data[0x28]; } GlbItemRow;
typedef struct GlbEquipRow { u8 data[0x20]; } GlbEquipRow;
typedef struct GlbItemRowH { u16 data[0x14]; } GlbItemRowH;
typedef struct GlbWeaponRowH { u16 data[0xA]; } GlbWeaponRowH;
#define GLB_FIXED_BASE 0x01FDD000
#define GLB_ITEM_ROW(no) ((GlbItemRow *)GLB_FIXED_BASE + (no))
#define GLB_ITEM_KIND(row) ((row)->data[0x231B])
#define GLB_ITEM_INFONO(row) (*(u16 *)&(row)->data[0x231C])
#define GLB_EQUIP_JOINT(infoNo) (((GlbEquipRow *)GLB_FIXED_BASE)[infoNo].data[0xBFB6])
#define GLB_ITEM_INFONO_OF(no) (((GlbItemRowH *)GLB_FIXED_BASE)[no].data[0x231C / 2])
#define GLB_PARTS_EXSOBI(infoNo) (((GlbWeaponRowH *)GLB_FIXED_BASE)[infoNo].data[0xF6B6 / 2])
/* code */
/* Puts the extra equipment that comes with the unit's body parts (parts 3, 4 and 0) into its sub equipment slots. */
void GLB_SetCharaUnitExSobi(LdmsUnitModel *unit)
{
    s32 i;
    u16 exSobi;

    exSobi = GLB_PARTS_EXSOBI(GLB_ITEM_INFONO_OF(unit->parts[3]));
    if (exSobi != 0xFFFF) {
        if (exSobi == 0x260) {
            for (i = 0; i < 6 && !(unit->sub[i].kind == 0 && unit->sub[i].id < 0x261); i++) {
                if (unit->sub[i].kind == 0xFFFF || (u32)(unit->sub[i].id - 0x261) < 9) {
                    unit->sub[i].kind = 0;
                    unit->sub[i].id = exSobi;
                    break;
                }
            }
        } else {
            for (i = 0; i < 6 && unit->sub[i].kind != 3; i++) {
                if (unit->sub[i].kind == 0xFFFF) {
                    unit->sub[i].kind = 3;
                    unit->sub[i].id = exSobi;
                    break;
                }
            }
        }
    }
    exSobi = GLB_PARTS_EXSOBI(GLB_ITEM_INFONO_OF(unit->parts[4]));
    if (exSobi != 0xFFFF) {
        for (i = 0; i < 6 && unit->sub[i].kind != 4; i++) {
            if (unit->sub[i].kind == 0xFFFF) {
                unit->sub[i].kind = 4;
                unit->sub[i].id = exSobi;
                break;
            }
        }
    }
    exSobi = GLB_PARTS_EXSOBI(GLB_ITEM_INFONO_OF(unit->parts[0]));
    if (exSobi != 0xFFFF) {
        for (i = 0; i < 6; i++) {
            if (unit->sub[i].kind == 0xFFFF) {
                unit->sub[i].kind = 5;
                unit->sub[i].id = exSobi;
                break;
            }
        }
    }
}
