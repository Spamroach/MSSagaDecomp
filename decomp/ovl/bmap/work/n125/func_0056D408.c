#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapPartsShopWork { s16 unk0; s16 state; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 unkC; s16 chara; s16 unk10; u8 pad12[4]; u16 itemNo; s16 slot; s16 unk1A; u8 pad1C[4]; s32 result; s32 cursor; s32 cancel; u8 pad2C[0x14]; u16 flags; u16 flags2; s32 msgId; s32 msgBase; u8 pad4C[2]; s16 msFreed; s16 errMsg; u8 pad52[4]; s16 unk56; s16 unk58; } BmapPartsShopWork;
extern s32 PilotList_GetCharNo(void);
extern s32 MemberList_GetCharaNo(void);
extern s32 MSList_GetMSNo(void);
extern void MSDispWindow_SetUnitNo(s32 unitNo);
/* code */
/* Takes the selected character (pilot or member list) or MS from the active list and shows it in the MS window. */
void func_0056D408(BmapPartsShopWork *work)
{
    if (work->flags & 0x400) {
        work->chara = work->unk10 = PilotList_GetCharNo();
    } else if (work->flags & 0x100) {
        work->chara = work->unk10 = MemberList_GetCharaNo();
    } else {
        work->chara = MSList_GetMSNo();
    }
    MSDispWindow_SetUnitNo(work->chara);
}
