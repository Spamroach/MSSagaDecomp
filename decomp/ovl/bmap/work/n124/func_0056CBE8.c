#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapPartsShopWork { s16 unk0; s16 state; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 unkC; s16 chara; u8 pad10[6]; u16 itemNo; s16 slot; s16 unk1A; u8 pad1C[4]; s32 result; s32 cursor; s32 cancel; u8 pad2C[0x14]; u16 flags; u16 flags2; s32 msgId; s32 msgBase; u8 pad4C[2]; s16 msFreed; s16 errMsg; u8 pad52[4]; s16 unk56; s16 unk58; } BmapPartsShopWork;
typedef struct BmapShopMsgTbl { s16 *msg; s32 unk4; } BmapShopMsgTbl;
extern BmapShopMsgTbl D_00598FA8[];
extern s32 MSList_GetMSNo(void);
extern s32 MSList_Suspend(s32 suspend);
extern s32 MSList_IsSelect(void);
/* code */
/* Parts shop MS list step: help message; triangle (3) or ok (1, with MS number and whether it can be chosen) or cancel; returns 1 once decided. */
s32 func_0056CBE8(BmapPartsShopWork *work)
{
    s32 stat;
    s32 button;

    func_6A9B10(D_00598FA8[work->unk6].msg[work->unkC], NULL);
    if (sys_padTrig[0] & 0x10) {
        work->result = 3;
        work->cursor = MSList_GetMSNo();
        MSList_Suspend(1);
        SNDDRV_StartSound(0xFD);
        return 1;
    }
    stat = MSList_GetSata();
    if (stat != 2) {
        return 0;
    }
    button = MSList_GetPressButton();
    if (button == 1) {
        work->result = button;
        work->cursor = MSList_GetMSNo();
        if (MSList_IsSelect()) {
            work->cancel = 0;
        } else {
            work->cancel = -1;
        }
    } else if (button == 0) {
        work->result = stat;
    } else {
        work->result = -1;
    }
    return 1;
}
