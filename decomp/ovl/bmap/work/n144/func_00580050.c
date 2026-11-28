#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefScreenWork { u8 *fade; s32 camera; u8 pad8[4]; s32 priority; u8 wnd[0x2C]; B3dRGBA *colors; u8 pad40[0x3A]; s16 step; s16 id; u8 pad7E[2]; u16 flags; } EsefScreenWork;
extern void (*D_0059B4C0[])(Task *task);
/* code */
/* Screen-effect task: runs the handler of the effect number stored in its work. */
void func_00580050(Task *task)
{
    D_0059B4C0[((EsefScreenWork *)task->state)->id](task);
}
