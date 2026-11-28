#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; u8 padE[2]; s16 unk10; u8 pad12[0xC]; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; u8 pad50[4]; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern void func_6B9230(u16 itemNo, s32 x, s32 y, s32 z);
extern void func_6B9568(void);
/* code */
/* Opens or closes the item preview (flag 0x1000) and dims or restores the menus. */
void func_0056D6A8(MnmfMapMenuWork *work, s32 on, s32 itemNo)
{
    if (on == 1) {
        if (!(work->unk40 & 0x1000)) {
            func_6B9230(itemNo, 0x100, 0xE0, 0xFA);
        }
        func_0(0x32);
        func_0(0, 0x32);
        work->unk40 |= 0x1000;
    } else {
        if (work->unk40 & 0x1000) {
            func_6B9568();
        }
        func_0(0, 100);
        func_0(100);
        work->unk40 &= ~0x1000;
    }
}
