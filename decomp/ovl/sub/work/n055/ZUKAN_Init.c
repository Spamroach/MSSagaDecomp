#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C6C30;
extern Task *D_006C6C34;
extern s32 D_006C6C78;
extern s32 D_006C6C7C;
extern s32 D_006C6C80;
extern s32 D_006C6D98;
extern s32 D_006C6D9C;
/* code */
/* Clears the enemy encyclopedia's state: tasks, selected enemy and main state. */
void ZUKAN_Init(void)
{
    D_006C6C30 = NULL;
    D_006C6C34 = NULL;
    D_006C6D98 = 0;
    D_006C6D9C = 0;
    D_006C6C78 = 0;
    D_006C6C7C = 0;
    D_006C6C80 = 0;
}
