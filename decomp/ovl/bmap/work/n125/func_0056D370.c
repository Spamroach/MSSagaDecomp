#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapPartsShopWork { s16 unk0; s16 state; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 unkC; s16 chara; s16 unk10; u8 pad12[4]; u16 itemNo; s16 slot; s16 unk1A; u8 pad1C[4]; s32 result; s32 cursor; s32 cancel; u8 pad2C[0x14]; u16 flags; u16 flags2; s32 msgId; s32 msgBase; u8 pad4C[2]; s16 msFreed; s16 errMsg; u8 pad52[4]; s16 unk56; s16 unk58; } BmapPartsShopWork;
extern void MSDispWindow_Open(s32 mode);
extern void MSDispWindow_SetUnitNo(s32 unitNo);
extern s32 MSDispWindow_Rotation(s32 on);
extern void SosaGuide_Open(s32 mode);
/* code */
/* Opens the MS display window for the current unit and the button guide. */
void func_0056D370(BmapPartsShopWork *work, s32 on)
{
    MSDispWindow_Open(3);
    MSDispWindow_SetUnitNo(work->chara);
    MSDispWindow_Rotation(on);
    work->flags |= 0x2000;
    SosaGuide_Open(3);
}
