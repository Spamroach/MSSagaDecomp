#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 win_texHTop;
/* code */
void func_0054F6E0(Task *task)
{
    MenuTextureLoad *load = (MenuTextureLoad *)task->state;
    s32 fifo;
    switch (load->state) {
    case 0:
        load->readId = _DISC_RegistReadFile(0x1C2, 4, 0xFFFFFFFF);
        if (load->readId != -1) load->state = 1;
        break;
    case 1:
        if (DISC_ReadEndChk(load->readId) != 1) break;
        fifo = FIFO_GetHandle(DISC_GetFifoId(0x1C2));
        FIFO_LockMemory(fifo);
        win_texHList[70] = B3D_SetImageTexture(FIFO_GetAddress(fifo), 1, 0, -1, win_texHTop + 70);
        FIFO_UnLockMemory(fifo);
        FIFO_OpenMemory(fifo);
        SYS_DelTask(task);
        D_00594CFC = NULL;
        break;
    }
}
