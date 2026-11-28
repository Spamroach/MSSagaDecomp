#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns whether weapon item itemNo can be used for an attack (non-weapon items always can). */
s32 KogekiKanoBukiChk(u16 itemNo)
{
    if (itemNo - 0x19C < 0x22U) {
        return GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20].unk4 != 0;
    }
    return 1;
}
