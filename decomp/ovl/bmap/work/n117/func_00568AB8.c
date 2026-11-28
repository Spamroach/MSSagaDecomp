#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; u8 padE[0x10]; s16 unk1E; s32 unk20; s32 unk24; u8 pad28[0x18]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; u8 pad50[6]; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern void func_0056D5A8(MnmfMapMenuWork *work, s32 arg1);
extern s32 MSF_MsgOn(s32 id, s32 msg);
extern s32 MSList_Open(s32 list, s32 arg1, s32 arg2);
extern s32 PilotList_Open(s32 arg0, s32 arg1);
/* code */
/* Opens the list chosen in the shop menu (MS lists 0-3, pilot list 4), shows its message and switches mode. */
void func_00568AB8(MnmfMapMenuWork *work, s32 list)
{
    s32 msg;
    s32 mode;

    switch (list) {
    case 0:
        msg = 2;
        mode = 3;
        goto open_ms;
    case 1:
        msg = 4;
        mode = 4;
        goto open_ms;
    case 2:
        msg = 6;
        mode = 5;
        goto open_ms;
    case 3:
        msg = 8;
        mode = 6;
    open_ms:
        MSList_Open(list, -1, 3);
        func_0056D5A8(work, 0);
        break;
    case 4:
        PilotList_Open(0, 3);
        msg = 10;
        mode = 7;
        func_0056D5A8(work, 0);
        break;
    }
    work->unkC = list;
    msg += (work->unk42 >> list) & 1;
    MSF_MsgOn(work->unk44, work->unk48 + msg);
    work->mode = mode;
    work->step = 0;
}
