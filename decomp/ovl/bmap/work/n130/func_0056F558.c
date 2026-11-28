#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[8]; s16 unk1C; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; u8 pad30[0x10]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; s16 unk50; s16 unk52; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern void func_6A9790(void);
/* code */
/* Map menu mode: sets up the menu message once, then returns to mode 2 (no map) or 3. */
s32 func_0056F558(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case 0:
        func_6A9790();
        work->step++;
    case 1:
        func_6A97A0(-1, NULL);
        work->unk2C = 1;
        if (work->map < 0) {
            work->step = 0;
            work->mode = 2;
        } else {
            work->step = 0;
            work->mode = 3;
        }
        return 0;
    }
    return 1;
}
