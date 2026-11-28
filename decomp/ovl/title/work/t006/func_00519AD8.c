#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern Task *D_00543920;
/* code */
/* Unlinks the five 2D draw prims of the info window frame. */
void func_00519AD8(void)
{
    s32 id;

    for (id = 0x262; id < 0x267; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}
