#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 CE_CmpData(s32 *def, u8 *data, u8 *bits);
extern s32 BIT_ADDSUM(u16 *src, u8 *work, u8 *dst, s32 size, u16 key);
extern s32 D_005939A8[];
/* code */
/* Builds the save file image: compresses the global data, then scrambles it with a key made from the clock; returns the image. */
u8 *func_0057F720(void)
{
    sceCdCLOCK clock;
    s32 handle;
    u8 *packed;
    u8 *image;
    u8 *work;

    handle = FIFO_GetMemory(0xD836, 0xF066);
    FIFO_LockMemory(handle);
    packed = FIFO_GetAddress(handle);
    memset(packed, 0, 0xF066);
    CE_CmpData(D_005939A8, (u8 *)0x01FDD000, packed);
    image = FIFO_GetAddress(FIFO_GetHandle(0xD837));
    handle = FIFO_GetMemory(0xD838, 0xF200);
    FIFO_LockMemory(handle);
    work = FIFO_GetAddress(handle);
    sceCdReadClock(&clock);
    BIT_ADDSUM((u16 *)packed, work, image, 0xF066,
               clock.second + (clock.year + (clock.month + (clock.day + (clock.hour + (clock.minute + clock.second * 60) * 24) * 30) * 12) * 100));
    FIFO_UnLockMemory(FIFO_GetHandle(0xD836));
    FIFO_UnLockMemory(FIFO_GetHandle(0xD838));
    return image;
}
