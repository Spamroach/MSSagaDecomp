#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
typedef struct StaffRollWork { s32 step; s32 unk4; s32 frame; s32 unkC; s32 unk10; s16 fade; s16 unk16; s8 unk18; s8 unk19; } StaffRollWork;
extern s32 func_00517E10(void);
extern void func_00517B58(s32 index, s32 texHandle, s32 primId);
extern void func_00517DA0(s32 index);
/* code */
/* Every 111 frames cross-fades the two picture sprites, then loads the next picture into the hidden one. */
void func_00517960(StaffRollWork *work)
{
    if (work->frame % 111 == 0 && work->unkC < 0x2A) {
        work->unk18 = 1;
    }
    if (work->unk18 == 1 && func_00517E10() == 1) {
        if (work->unk19 == 0) {
            work->fade -= 10;
            if (work->fade <= 0) {
                work->fade = 0;
            }
            B3D_Get2DDrawPrim(0x5E8)->color.a = work->fade;
            work->unk16 += 10;
            if (work->unk16 >= 0xFF) {
                work->unk16 = 0xFF;
            }
            B3D_Get2DDrawPrim(0x5E9)->color.a = work->unk16;
            if (work->fade > 0 || work->unkC >= 0x29) {
                return;
            }
            B3D_DelTexture(0xA8);
            B3D_UnLink2DDrawPrim(0x5E8);
            func_00517B58(work->unkC, 0xA8, 0x5E8);
            work->unkC++;
            func_00517DA0(work->unkC);
            work->unk19 = 1;
        } else {
            work->unk16 -= 10;
            if (work->unk16 <= 0) {
                work->unk16 = 0;
            }
            B3D_Get2DDrawPrim(0x5E9)->color.a = work->unk16;
            work->fade += 10;
            if (work->fade >= 0xFF) {
                work->fade = 0xFF;
            }
            B3D_Get2DDrawPrim(0x5E8)->color.a = work->fade;
            if (work->unk16 > 0 || work->unkC >= 0x29) {
                return;
            }
            B3D_DelTexture(0xA9);
            B3D_UnLink2DDrawPrim(0x5E9);
            func_00517B58(work->unkC, 0xA9, 0x5E9);
            work->unkC++;
            func_00517DA0(work->unkC);
            work->unk19 = 0;
        }
        work->unk18 = 0;
    }
}
