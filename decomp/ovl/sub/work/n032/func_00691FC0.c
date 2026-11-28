#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct MSWinWork { u8 state; s8 fade; u8 pad2[2]; s32 closing; s32 scene; s32 texture; s32 model; s32 chara; u8 pad18[8]; f32 pos[3]; f32 rot[3]; } MSWinWork;
extern Task *D_006C43F0;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
extern void WIN_Draw(WinDrawParam *param);
extern void SUBGAMEN_MSWinReset(void);
extern void func_00691F48(void);
extern s32 func_517DA8(s32 arg0, s16 file, s16 scene);
extern s32 func_517E00(s16 model);
extern s32 func_517F48(s16 model, f32 *pos, f32 *rot);
extern s32 win_texHTop;
extern s16 sys_padR3X[2];
extern u8 D_006A7FA0[];
extern u8 D_006A8000[];
/* code */
/* Mobile suit window task: makes the sub raster, loads the suit model, lets the right stick turn it and draws the frame. */
void func_00691FC0(Task *task)
{
    WinDrawParam param;
    MSWinWork *work;
    s32 alpha;

    work = (MSWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_00691F48();
        work->texture = B3D_MakeSubRaster(0, 0, 0x200, 0x1C0, win_texHTop + 0x52);
        if (work->texture == -1) {
            PS2_SysError2("SUBGAMEN_MSWINMAIN::MAKE SUBRASTER FAILED\n");
        }
        work->state = 1;
        /* fallthrough */
    case 1:
        work->rot[1] = -3.0543263f;
        work->pos[0] = 4.62945f;
        work->pos[1] = -5.37855f;
        work->pos[2] = 28.4568f;
        work->rot[0] = 0.0f;
        work->rot[2] = 0.0f;
        if (work->chara >= 0) {
            work->model = func_517DA8(2, work->chara + 0x401, work->scene);
        } else {
            work->model = func_517DA8(2, -work->chara + 0x419, work->scene);
        }
        func_517F48(work->model, work->pos, work->rot);
        work->state = 2;
        break;
    case 2:
        if (func_517E00(work->model) == 1) {
            work->state = 3;
        }
        break;
    case 3:
        if (sys_padR3X[0] != 0) {
            work->rot[1] += (f32)sys_padR3X[0] * 0.03125f * 3.1415927f / 180.0f;
            if (work->rot[1] < -3.1415927f) {
                work->rot[1] += 6.2831855f;
            }
            if (work->rot[1] > 3.1415927f) {
                work->rot[1] -= 6.2831855f;
            }
        }
        func_517F48(work->model, work->pos, work->rot);
        break;
    case 4:
    case 5:
    case 6:
        break;
    }

    if (work->state == 6) {
        SUBGAMEN_MSWinReset();
        return;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
    } else if (work->fade < 4) {
        work->fade++;
    }
    alpha = work->fade * 0x7F / 4 + 0x80;
    param.unk0 = 0x5A4;
    param.unk4 = 5;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = D_006A7FA0;
    param.unk38 = D_006A8000;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    WIN_Draw(&param);
    B3D_Get2DDrawPrim(0x5A4)->unk48 = 0.0f;
}
