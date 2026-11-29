#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_005718B0(Task *task);
extern u8 D_005ED158;
extern Task *D_005ED15C;
/* code */
/* Starts the task that loads the battle data and clears the "load finished" flag. */
void SEM_LoadSentoData(void)
{
    D_005ED15C = SYS_RgstTask(func_005718B0, 8, 1);
    D_005ED15C->state[0] = 0;
    D_005ED158 = 0;
}
