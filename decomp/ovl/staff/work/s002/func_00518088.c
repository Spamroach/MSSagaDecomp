#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
typedef struct StaffFadeWork { s32 mode; s32 alpha; s32 done; } StaffFadeWork;
extern Task *D_00519D8C;
/* code */
/* Removes the fade cover primitive and deletes the fade task. */
void func_00518088(void)
{
    B3D_UnLink2DDrawPrim(0x5EA);
    SYS_DelTask(D_00519D8C);
    D_00519D8C = NULL;
}
