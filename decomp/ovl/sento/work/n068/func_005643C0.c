#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_SentoTokushuChk(u8 id, s8 kind);
extern s16 Sento_GetSentoTurn(void);
/* code */
/* Returns 1 if unit `id` can use item `itemNo` (special states 0x18/0x23, or 0x1C on turn 0) and the item is of kind 0-4. */
s32 func_005643C0(u8 id, u16 itemNo)
{
    GlbRecBFA8 *rec;

    if (itemNo == 0xFFFF || itemNo == 0x7FFF) {
        return 0;
    }
    rec = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo & 0x7FFF].unk20];
    if (SentoNaibu_SentoTokushuChk(id, 0x18) > 0 || Naibu_GetMsTokushu(id, 0x23) > 0 ||
        (Sento_GetSentoTurn() == 0 && Naibu_GetMsTokushu(id, 0x1C) > 0)) {
        if ((rec->unk14 & 0x1F) < 5) {
            return 1;
        }
    }
    return 0;
}
