#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns the special-ability flags of the part an ally's MS has equipped at slot no (0 if the slot is empty). */
s32 Sento_GetTokushu(u8 id, s8 no)
{
    GlbRec1DA8 *ms;
    u16 partsNo;

    if (TekiMikataHantei(id) == 1) {
        ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0];
        switch (no) {
        case 0:
            partsNo = ms->unk52[6];
            break;
        case 1:
            partsNo = ms->unk52[7];
            break;
        case 2:
            partsNo = ms->unk52[8];
            break;
        case 3:
            partsNo = ms->unk52[9];
            break;
        case 4:
            partsNo = ms->unk52[1];
            break;
        case 5:
            partsNo = ms->unk52[2];
            break;
        case 6:
            partsNo = ms->unk52[3];
            break;
        case 7:
            partsNo = ms->unk52[4];
            break;
        case 8:
            partsNo = ms->unk52[5];
            break;
        case 9:
            partsNo = ms->unk52[0];
            break;
        default:
            PS2_SysError2("S-Main : partsPos Error [%d] (GetTokushu)\n", no);
            break;
        }
    } else {
        PS2_SysError2("S-Main : charNo Error [%d] (GetTokushu)\n", id);
    }
    if (partsNo != 0xFFFF) {
        return GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partsNo].unk20].unk10;
    }
    return 0;
}
