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
/* Returns 1 when the item may be added to the inventory (0 for ids 0x261-0x26A and equipment of joint type 5). */
s32 GLB_CheckItemAdd(s32 itemNo)
{
    GlbItemRow *item = GLB_ITEM_ROW(itemNo);

    if (GLB_ITEM_KIND(item) == 1) {
        if ((u32)(itemNo - 0x261) < 10) {
            return 0;
        }
        if (GLB_EQUIP_JOINT(GLB_ITEM_INFONO(item)) == 5) {
            return 0;
        }
    }
    return 1;
}
