#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct Kakunin2Work { Task *win; s32 type; s32 cursor; s32 stat; s32 button; s32 unk14; } Kakunin2Work;
extern Task *D_005984B0;
/* code */
/* Returns the button that closed the confirmation window (-1 when it is not open). */
s32 Kakunin2_GetPressButton(void)
{
    if (D_005984B0 != NULL) {
        return ((Kakunin2Work *)D_005984B0->state)->button;
    }
    return -1;
}
