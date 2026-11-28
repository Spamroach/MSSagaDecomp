#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005950B4;
typedef struct SesMainWork { u8 unk0; u8 unk1; u8 step; u8 unk3; u8 unk4; u8 unk5; u8 unk6; u8 pad7[3]; u8 unkA; } SesMainWork;
typedef struct SesAnimSlot { u8 unk0; u8 pad1; u16 fileNo; } SesAnimSlot;
extern SesAnimSlot D_005E0F64[];
extern SesAnimSlot D_005E1084[];
/* code */
/* Starts the battle scene playback: takes over the requested animation files (slots 0x24..0x48) and binds them. */
void SES_PlayStart(void)
{
    SesMainWork *work = (SesMainWork *)D_005950B4->state;
    SesAnimSlot *slot;
    SesAnimSlot *req;
    s32 i;

    work->step = 1;
    work->unk5 = 0;
    work->unk3 = 0;
    work->unk6 = 0;
    slot = D_005E0F64;
    req = D_005E1084;
    for (i = 0x24; i < 0x49; i++, slot++, req++) {
        slot->unk0 = req->unk0;
        slot->fileNo = req->fileNo;
        if (slot->fileNo != 0xFFFF) {
            B3D_SetAnimation(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo))), i);
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
        }
    }
}
