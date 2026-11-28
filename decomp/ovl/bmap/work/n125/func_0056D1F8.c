#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[8]; s16 unk1C; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; s16 unk50; u8 pad52[2]; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern s32 func_0();
extern u16 D_003C98C0;
extern u16 D_003C98A0;
/* code */
/* Polls an (unresolved) list: when it is done stores the result; in menu 1 / mode 9 also reacts to pad buttons. */
s32 func_0056D1F8(MnmfMapMenuWork *work)
{
    s32 stat;
    s32 button;
    s32 pad;
    s32 held;

    stat = func_0();
    if ((u32)(stat - 2) >= 2) {
        if (work->menu == 1 && work->mode == 9) {
            pad = D_003C98C0;
            if (pad & 0x10) {
                work->unk20 = 3;
            } else {
                held = pad | D_003C98A0;
                if (held & 0x5003) {
                    if (held & 0x1001) {
                        work->unk20 = 0x3EA;
                    } else {
                        work->unk20 = 0x3EB;
                    }
                } else {
                    return 0;
                }
            }
            func_0(0);
            return 1;
        }
        return 0;
    }
    if (stat == 2 || (button = func_0()) == 1) {
        work->unk20 = 1;
        work->unk24 = func_0();
    } else if (button == 0) {
        work->unk20 = 2;
    } else {
        work->unk20 = -1;
    }
    return 1;
}
