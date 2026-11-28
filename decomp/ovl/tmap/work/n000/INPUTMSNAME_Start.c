#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct InputMsNameWork { u8 state; u8 pad1[3]; s32 msNo; char name[0x20]; } InputMsNameWork;
extern Task *D_0064F950;
extern void func_005678E8(Task *task);
/* code */
/* Starts the mobile suit name input task for the given unit. */
void INPUTMSNAME_Start(s32 msNo)
{
    InputMsNameWork *work;

    D_0064F950 = SYS_RgstTask(func_005678E8, 0x28, 0x6E);
    if (D_0064F950 == NULL) {
        PS2_SysError2("INPUTMSNAME_OPEN::RGST TASK FAILED\n");
    }
    work = (InputMsNameWork *)D_0064F950->state;
    work->msNo = msNo;
    work->state = 0;
}
