#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefScreenWork { u8 *fade; s32 camera; u8 pad8[4]; s32 priority; u8 wnd[0x2C]; B3dRGBA *colors; u8 pad40[0x3A]; s16 step; s16 id; u8 pad7E[2]; u16 flags; } EsefScreenWork;
extern Task *D_0059ADB8[5];
/* code */
/* Returns the slot of the running screen effect with number id, or NULL when it is not running. */
Task **func_0057FF88(s32 id)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_0059ADB8[i] != NULL && ((EsefScreenWork *)D_0059ADB8[i]->state)->id == id) {
            return &D_0059ADB8[i];
        }
    }
    return NULL;
}
