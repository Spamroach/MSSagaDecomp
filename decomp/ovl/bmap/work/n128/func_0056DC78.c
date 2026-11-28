#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct TownKaizoParam { s16 msNo; s8 stock; s8 kind; } TownKaizoParam;
extern void TownNaibu_GetMsKaizoParam(TownKaizoParam *param, s32 *out);
extern u8 func_0056D8B0(s32 unitNo, s32 slot);
extern void func_69EFB0(s32 no, s32 arg1, s32 *status, s32 stock);
/* code */
/* Fills a unit's (no >= 0) or stocked MS's (~no) status values; with preview < 0 also the values one upgrade of `kind` (0 HP, 1 attack, 2 mobility) would give. */
void func_0056DC78(s32 no, s32 kind, s32 preview, s32 *status)
{
    TownKaizoParam param;
    s32 result[4];
    s32 msNo;
    s32 stock;

    msNo = no;
    if (msNo < 0) {
        msNo = -msNo - 1;
    }
    stock = (u32)no >> 31;
    func_69EFB0(msNo, 0, status, stock);
    if (preview < 0 && kind >= 0 && func_0056D8B0(no, kind) + 1 < 9) {
        param.stock = stock;
        param.msNo = msNo;
        if (kind != 1) {
            param.kind = kind;
        } else {
            param.kind = 3;
        }
        TownNaibu_GetMsKaizoParam(&param, result);
        if (kind == 0) {
            status[0] = result[0];
        } else if (kind == 1) {
            status[1] = result[0];
            status[2] = result[1];
        } else if (kind == 2) {
            status[4] = result[0];
        }
    }
}
