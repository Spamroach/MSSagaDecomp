#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapPartsShopWork { s16 unk0; s16 state; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 unkC; s16 chara; u8 pad10[6]; u16 itemNo; s16 slot; s16 unk1A; u8 pad1C[4]; s32 result; s32 cursor; s32 cancel; u8 pad2C[0x14]; u16 flags; u16 flags2; s32 msgId; s32 msgBase; u8 pad4C[2]; s16 msFreed; s16 errMsg; u8 pad52[4]; s16 unk56; s16 unk58; } BmapPartsShopWork;
typedef struct KakuninWinInfo { s32 result; s32 type; } KakuninWinInfo;
extern void TMENU_StatusWinGetInfo(KakuninWinInfo *info);
extern void TMENU_StatusWinChangeChara(s32 chara);
extern void func_0056D408(BmapPartsShopWork *work);
extern void func_00569140(BmapPartsShopWork *work, s32 arg1, s32 itemNo);
/* code */
/* Status window step: shows the help message of the selected entry; L1/R1 (5/6) switch to the previous/next character. */
void func_0056CE88(BmapPartsShopWork *work)
{
    TMENU_StatusWinGetInfo((KakuninWinInfo *)&work->result);
    func_6A9B10(work->cursor + 8, NULL);
    if (sys_padTrig[0] & 0xC) {
        if (sys_padTrig[0] & 4) {
            work->result = 5;
        } else {
            work->result = 6;
        }
        func_0056D408(work);
        TMENU_StatusWinChangeChara(work->chara);
        func_00569140(work, -1, -1);
    }
}
