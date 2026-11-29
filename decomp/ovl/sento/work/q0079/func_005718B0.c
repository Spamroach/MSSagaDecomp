#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005ED158;
extern Task *D_005ED15C;
/* code */
/* Task: loads the battle start data, then sets the "load finished" flag and removes itself. */
void func_005718B0(Task *task)
{
    u8 *state = task->state;
    s32 result;

    switch (state[0]) {
    case 0:
        SES_BattleStartDataLoadTaskStart(0);
        state[0] = 1;
    case 1:
        result = SES_BattleStartDataLoadEndCheck();
        if (result == 1) {
            SES_BattleStartDataLoadTaskEnd();
            SYS_DelTask(task);
            D_005ED15C = NULL;
            D_005ED158 = result;
        }
        break;
    }
}
