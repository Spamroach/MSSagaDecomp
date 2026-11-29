#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns the position of a weapon among the weapons of a mobile suit that have their own camera (-1 with an error when it is not equipped). */
s16 func_00570E80(u16 msNo, s16 weaponNo)
{
    s32 count;
    s32 i;
    u16 partNo;

    count = 0;
    for (i = 0; i < 6; i++) {
        partNo = GLB_DATA->unk1BAE8[msNo].unk22[i].part;
        if (partNo == weaponNo) {
            return count;
        }
        switch (GLB_DATA->unk1BAE8[msNo].unk22[i].type) {
        case 1:
        case 5:
            count++;
            break;
        default:
            if ((u8)(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[partNo].unk20].unkF - 0x1F) < 4) {
                count++;
            }
            break;
        }
    }
    PS2_SysError2("ENEMY UNIT NOT SOBI = %d\n", weaponNo);
    return -1;
}
