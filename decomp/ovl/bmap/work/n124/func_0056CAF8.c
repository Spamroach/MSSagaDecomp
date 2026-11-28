#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapPartsShopWork { s16 unk0; s16 state; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 unkC; s16 chara; u8 pad10[6]; u16 itemNo; s16 slot; s16 unk1A; u8 pad1C[4]; s32 result; s32 cursor; s32 cancel; u8 pad2C[0x14]; u16 flags; u16 flags2; s32 msgId; s32 msgBase; u8 pad4C[2]; s16 msFreed; s16 errMsg; u8 pad52[4]; s16 unk56; s16 unk58; } BmapPartsShopWork;
extern s32 Kakunin2_GetStat(void);
extern s32 Kakunin2_GetPressButton(void);
extern s32 Kakunin2_GetCursorPos(void);
/* code */
/* Parts shop: waits for the yes/no confirmation; result 1 = yes, 2 = no or cancelled; returns 1 once decided. */
s32 func_0056CAF8(BmapPartsShopWork *work)
{
    s32 stat;
    s32 button;

    stat = Kakunin2_GetStat();
    if (stat != 2) {
        return 0;
    }
    button = Kakunin2_GetPressButton();
    if (button == 1) {
        if (Kakunin2_GetCursorPos() == 0) {
            work->result = button;
        } else {
            work->result = stat;
        }
    } else {
        work->result = stat;
    }
    return 1;
}
