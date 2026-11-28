#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapPartsShopWork { s16 unk0; s16 state; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 unkC; s16 chara; u8 pad10[6]; u16 itemNo; s16 slot; s16 unk1A; u8 pad1C[4]; s32 result; s32 cursor; s32 cancel; u8 pad2C[0x14]; u16 flags; u16 flags2; s32 msgId; s32 msgBase; u8 pad4C[2]; s16 msFreed; s16 errMsg; u8 pad52[4]; s16 unk56; s16 unk58; } BmapPartsShopWork;
extern void func_6AE930(s32 *result);
extern void func_6AEB68(void);
/* code */
/* Parts list step: triangle (3), L1/R1 (5/6, then calls func_6AEB68) or the list's own result. */
void func_0056CFD0(BmapPartsShopWork *work)
{
    u16 trig;

    trig = sys_padTrig[0];
    if (trig & 0x10) {
        work->result = 3;
    } else if (trig & 0xC) {
        if (trig & 4) {
            work->result = 5;
        } else {
            work->result = 6;
        }
        func_6AEB68();
    } else {
        func_6AE930(&work->result);
    }
}
