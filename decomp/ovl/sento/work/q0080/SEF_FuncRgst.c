#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefWork { u8 pad0[4]; s32 unk4; u16 type; u16 kind; u16 unkC; u8 padE[2]; s32 unk10; u16 arg3; u16 arg4; u16 delay; s16 arg6; f32 scale[3]; u8 color[4]; s16 model[30]; u8 unit; u8 target; u8 pad6A[10]; } SefWork;
typedef struct SefFuncDef { u8 type; u8 pad1; u16 unk2; } SefFuncDef;
extern SefFuncDef D_005C6420[];
extern u16 D_005ED178[100];
extern u8 D_005ED240;
extern SefWork D_005ED4A0[100];
/* code */
/* Registers a battle effect of the given kind in a free slot (default scale and colour); returns the slot or 0xFF. */
s32 SEF_FuncRgst(u16 kind, u8 unit, u8 target, u16 arg3, u16 arg4, u16 delay, s16 arg6)
{
    u8 i = 0;
    s32 j;
    SefWork *work;
    s32 freeHandle = 0xFFFF;

    for (; i < 100; i++) {
        if (D_005ED178[i] == freeHandle) {
            D_005ED240++;
            work = &D_005ED4A0[i];
            D_005ED178[i] = kind;
            work->kind = kind;
            work->unit = unit;
            work->target = target;
            work->unkC = D_005C6420[kind].unk2;
            work->type = D_005C6420[kind].type;
            work->arg3 = arg3;
            work->arg4 = arg4;
            work->delay = delay;
            work->arg6 = arg6;
            work->unk4 = 0;
            work->unk10 = 0;
            for (j = 0; j < 30; j++) {
                work->model[j] = -1;
            }
            work->scale[0] = 1.0f;
            work->scale[1] = 1.0f;
            work->scale[2] = 1.0f;
            work->color[0] = 0;
            work->color[1] = 0;
            work->color[2] = 0;
            work->color[3] = 0;
            return i;
        }
    }
    return 0xFF;
}
