#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; u8 padE[2]; s16 unk10; u8 pad12[0xC]; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; u8 pad50[4]; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern s32 func_0056D898(void);
/* code */
/* Turns the shop's status display on or off (flag 0x4000) and updates the imported info window. */
void func_0056D5A8(MnmfMapMenuWork *work, s32 on)
{
    if (on == 1) {
        work->unk40 |= 0x4000;
        if (work->map == 1 && !(work->unk40 & 0x10)) {
            func_0(0, 3);
            func_0(0, func_0056D898());
        }
    } else {
        work->unk40 &= ~0x4000;
        if (work->map == 1 && !(work->unk40 & 0x10)) {
            func_0(0);
        }
    }
}
