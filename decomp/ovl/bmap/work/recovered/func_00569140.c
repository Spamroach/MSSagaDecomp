#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapPartsShopWork { s16 unk0; s16 state; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 unkC; s16 chara; u8 pad10[6]; u16 itemNo; s16 slot; s16 unk1A; u8 pad1C[4]; s32 result; s32 cursor; s32 cancel; u8 pad2C[0x14]; u16 flags; u16 flags2; s32 msgId; s32 msgBase; u8 pad4C[2]; s16 msFreed; s16 errMsg; u8 pad52[4]; s16 unk56; s16 unk58; } BmapPartsShopWork;
typedef struct TownPartsHenkoParam { u16 msNo; u16 newItemNo; s8 kind; s8 slot; s32 unk8; } TownPartsHenkoParam;
extern void TownNaibu_GetPartsHenkaryo(TownPartsHenkoParam *param, s32 *out);
extern void func_0056DC78(s32 chara, s32 arg1, s32 itemNo, s32 *status);
extern s32 func_0056DEE8(s32 chara, s32 slot, s32 itemNo, u16 *buf);
extern s32 func_0056E1C8(BmapPartsShopWork *work, s32 chara, s32 slot, s32 itemNo, u16 *buf, s32 arg5, s32 arg6, s32 arg7);
extern void func_6AD0B0(s32 val0, s32 val1, s32 val2, s32 val3, s32 val4, s32 val5, s32 val6);
/* code */
/* Shows the status values of the selected unit, or the values it would have with part itemNo in the current slot. */
void func_00569140(BmapPartsShopWork *work, s32 arg1, s32 itemNo)
{
    s32 status[7];
    TownPartsHenkoParam param;
    s32 out[8];
    u16 buf[16];
    s32 chara;
    register s16 msNo;

    func_0056DC78(work->chara, arg1, itemNo, status);
    if (itemNo >= 0 && func_0056DEE8(work->chara, work->slot, itemNo, NULL) == -1) {
        func_0056E1C8(work, work->chara, work->slot, itemNo, buf, 0, 0, 1);
        chara = (u16)work->chara;
        __asm__ ("" : "+r"(chara));
        msNo = ((s16)chara < 0) ? ~chara : chara;

        param.msNo = msNo;
        param.kind = (u32)(chara & 0xFFFF) >> 15;
        param.slot = work->slot;
        param.unk8 = (s32)&buf[1];
        param.newItemNo = itemNo;
        TownNaibu_GetPartsHenkaryo(&param, out);
        status[0] = out[1];
        status[1] = out[3];
        status[2] = out[4];
        status[3] = out[5];
        status[4] = out[6];
        status[5] = out[2];
        status[6] = out[0];
    }
    func_6AD0B0((s16)status[6], (s16)status[0], (s16)status[5], (s16)status[1], (s16)status[3], (s16)status[2], (s16)status[4]);
}
