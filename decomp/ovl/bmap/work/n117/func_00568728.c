#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; u8 padE[0x10]; s16 unk1E; s32 unk20; s32 unk24; u8 pad28[0x18]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; u8 pad50[6]; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern s16 D_00599030[];
extern void func_6AB2A0(void);
extern void func_6ACFD0(void);
extern void func_6AE7F8(void);
extern void func_6BDB30(void);
extern void func_6BE000(void);
extern void TMENU_StatusWinInit(void);
extern void func_6A9790(void);
/* code */
/* Map menu mode 0: sets up the menu windows once, then switches to the mode of the requested menu. */
s32 func_00568728(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case 0:
        func_6AB2A0();
        func_6ACFD0();
        func_6AE7F8();
        func_6BDB30();
        func_6BE000();
        TMENU_StatusWinInit();
        func_6A9790();
        work->step++;
    case 1:
        if (D_00599030[work->menu] != 0x11) {
            func_6A97A0(-1, NULL);
        }
        work->unk44 = 1;
        work->unk1E = 8;
        work->unkA = 0;
        work->mode = D_00599030[work->menu];
        work->step = 0;
        return 0;
    }
    return 1;
}
