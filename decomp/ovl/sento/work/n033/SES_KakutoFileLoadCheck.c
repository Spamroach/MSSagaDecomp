#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
#define GLB_EQUIP ((GlbRecBFA8 *)0x01FE8FA8)
/* code */
/* Returns 1 if the melee-weapon file of this item has to be loaded (not a built-in melee item, and its equip kind is not 0x1B-0x1E). */
s32 SES_KakutoFileLoadCheck(u16 itemNo)
{
    switch (itemNo) {
    case 0x261 ... 0x26A:
    case 0x2AF ... 0x2B0:
    case 0x2B7 ... 0x2B9:
    case 0x343 ... 0x353:
        return 0;
    }
    return (u32)(GLB_EQUIP[GLB_DATA->unk22FC[itemNo & 0x7FFF].unk20].unkF - 0x1B) >= 4;
}
