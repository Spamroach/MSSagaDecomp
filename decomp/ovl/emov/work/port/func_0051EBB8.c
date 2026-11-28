#include "common.h"
#include "game_decls.h"
#include "emov_decls.h"
/* decls */
extern s32 D_00524348[];
extern s32 BIT_CHKSUM(u8 *src, u8 *work, u16 *dst, s32 size);
extern void CE_ExtData(s32 *def, u8 *bits, u8 *data);
typedef struct SlLastSaveInfo { u8 pad0[0x25AD]; u8 unk25AD; u8 unk25AE; u8 pad25AF[0x2C1]; s16 unk2870; u8 pad2872[0x4B0]; u8 unk2D22; u8 pad2D23[9]; u8 slot; u8 unk2D2D; u8 unk2D2E; u8 unk2D2F; u8 unk2D30; u8 unk2D31; u8 unk2D32; } SlLastSaveInfo;
#define SL_LAST_SAVE ((SlLastSaveInfo *)0x01FFD000)
/* code */
/* Unpacks the loaded save file image: unscrambles it, expands it into the global data and fixes up a few fields. */
void func_0051EBB8(void)
{
    s32 handle;
    u8 *image;
    u8 *packed;

    image = FIFO_GetAddress(FIFO_GetHandle(0xD837));
    handle = FIFO_GetMemory(0xD836, 0xF066);
    FIFO_LockMemory(handle);
    packed = FIFO_GetAddress(handle);
    handle = FIFO_GetMemory(0xD838, 0xF200);
    FIFO_LockMemory(handle);
    BIT_CHKSUM(image, FIFO_GetAddress(handle), (u16 *)packed, 0xF066);
    CE_ExtData(D_00524348, packed, (u8 *)0x01FDD000);
    SL_LAST_SAVE->unk25AE = SL_LAST_SAVE->unk25AD;
    SL_LAST_SAVE->unk2870 = -1;
    SL_LAST_SAVE->unk2D22 = 1;
    FIFO_UnLockMemory(FIFO_GetHandle(0xD836));
    FIFO_UnLockMemory(FIFO_GetHandle(0xD838));
}
