#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapPartsShopWork { s16 unk0; s16 state; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 unkC; s16 chara; s16 unk10; u8 pad12[4]; u16 itemNo; s16 slot; s16 unk1A; u8 pad1C[4]; s32 result; s32 cursor; s32 cancel; u8 pad2C[0x14]; u16 flags; u16 flags2; s32 msgId; s32 msgBase; u8 pad4C[2]; s16 msFreed; s16 errMsg; u8 pad52[4]; s16 unk56; s16 unk58; } BmapPartsShopWork;
extern void PilotList_Disp(s32 on);
extern s32 PilotList_Suspend(s32 suspend);
extern s32 PilotList_ButtonMode(s32 mode);
/* code */
void func_0056D508(BmapPartsShopWork *work)
{
    PilotList_Disp(0);
    PilotList_Suspend(0);
    PilotList_ButtonMode(2);
}
