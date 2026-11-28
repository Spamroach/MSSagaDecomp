#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00596C7C;
extern Task *D_00596C74;
extern s32 D_0063EDF4;
/* code */
/* Load task: reads the radar texture file and registers its four images. */
void func_0055AB70(Task *task)
{
    s32 handle;
    u8 *file;
    s32 *ofs;
    s32 i;

    if (*D_00596C74->state == 0) {
        D_0063EDF4 = _DISC_RegistReadFile(0x6497, 4, 0xFFFFFFFF);
        if (D_0063EDF4 >= 0) {
            *D_00596C74->state = 1;
        }
    } else if (DISC_ReadEndChk(D_0063EDF4) != 0) {
        handle = FIFO_GetHandle(DISC_GetFifoId(0x6497));
        file = FIFO_GetAddress(handle);
        ofs = (s32 *)(file + 0xC);
        D_00596C7C = 1;
        for (i = 0; i < 4; i++) {
            B3D_SetImageTexture((s32 *)(file + *ofs), 1, 1, -1, i + 0xB0);
            ofs++;
        }
        FIFO_OpenMemory(handle);
        SYS_DelTask(D_00596C74);
        D_00596C74 = NULL;
    }
}
