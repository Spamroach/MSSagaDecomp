#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern Task *D_00543514;
extern void func_00518B58(Task *task);
/* code */
/* Starts the character name input task for the given character. */
void INPUTCHARANAME_Start(s32 charaNo)
{
    u8 *work;

    D_00543514 = SYS_RgstTask(func_00518B58, 0x12, 0xA);
    if (D_00543514 == NULL) {
        PS2_SysError2("INPUTCHARNAME_OPEN::RGST TASK FAILED\n");
    }
    work = D_00543514->state;
    work[1] = charaNo;
    work[0] = 0;
}
