#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct ColorListSave { u8 pad0[0x2D10]; s16 cursor; s16 top; } ColorListSave;
#define COLOR_LIST_SAVE ((ColorListSave *)0x01FFD000)
extern Task *D_00591B10;
extern Task *D_00591B14;
extern s32 D_00591B18;
extern s32 D_00591B1C;
extern s32 D_0064FAD0;
extern s32 D_0064FAD8;
extern s32 D_0064FADC;
/* code */
/* Closes the colour list: remembers the cursor, deletes the task, closes the window and unlinks the colour chips. */
s32 ColorList_Close(void)
{
    s32 i;

    if (D_00591B18 != 0) {
        COLOR_LIST_SAVE->cursor = D_0064FAD0;
        COLOR_LIST_SAVE->top = D_0064FAD8;
        SYS_DelTask(D_00591B10);
        D_00591B14->state[0] = 1;
        D_00591B18 = 0;
        D_00591B10 = NULL;
        D_00591B14 = NULL;
        for (i = 0; i < D_0064FADC; i++) {
            B3D_UnLink2DDrawPrim(D_00591B1C + i);
        }
        return 1;
    }
    return 0;
}
