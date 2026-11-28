#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvmfItemBoxInfo { s16 id; u8 pad2[0xA]; } EvmfItemBoxInfo;
extern s32 CMMF_DoEvent_CheckItemBox(s16 id);
/* code */
/* Returns 1 if the item box with this id is still closed (its flag in event array 0x60-0x62 is clear). */
s32 func_00553F78(s16 id)
{
    EvmfItemBoxInfo *box;
    s32 flag;
    s32 bit;
    s32 block;

    box = (EvmfItemBoxInfo *)CMMF_DoEvent_CheckItemBox(id);
    if (box == NULL) {
        return 1;
    }
    flag = box->id - 2000;
    block = flag / 256;
    bit = flag % 256;
    if (block == 0) {
        block = 0x60;
    } else if (block == 1) {
        block = 0x61;
    } else {
        block = 0x62;
    }
    return EvtGetHairetsu(block, bit) == 0;
}
