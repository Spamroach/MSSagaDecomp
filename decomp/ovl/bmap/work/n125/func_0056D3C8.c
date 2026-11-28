#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapPartsShopWork { s16 unk0; s16 state; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 unkC; s16 chara; s16 unk10; u8 pad12[4]; u16 itemNo; s16 slot; s16 unk1A; u8 pad1C[4]; s32 result; s32 cursor; s32 cancel; u8 pad2C[0x14]; u16 flags; u16 flags2; s32 msgId; s32 msgBase; u8 pad4C[2]; s16 msFreed; s16 errMsg; u8 pad52[4]; s16 unk56; s16 unk58; } BmapPartsShopWork;
extern void MSDispWindow_Close(void);
extern void SosaGuide_Close(void);
/* code */
/* Closes the MS display window and, if it was opened with it, the button guide. */
void func_0056D3C8(BmapPartsShopWork *work)
{
    MSDispWindow_Close();
    if (work->flags & 0x2000) {
        work->flags &= ~0x2000;
        SosaGuide_Close();
    }
}
