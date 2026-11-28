#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
typedef struct StaffLoadWork { s32 step; s32 readId; s32 fileId; } StaffLoadWork;
extern Task *D_00519D84;
/* code */
/* Loader task of the scrolling pictures: requests the file, waits for the read, then deletes itself. */
void func_00517D00(Task *task)
{
    StaffLoadWork *work = (StaffLoadWork *)task->state;

    switch (work->step) {
    case 0:
        work->readId = _DISC_RegistReadFile(work->fileId, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->step = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            SYS_DelTask(task);
            D_00519D84 = NULL;
        }
        break;
    }
}
