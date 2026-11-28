#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern s8 D_0054392C;
extern void func_0051A950(void *data);
extern void func_0051AAD8(void *data);
extern void func_0051ADA8(void *data);
extern void func_0051AE50(void *data);
extern void func_0051AED0(void *data);
extern void func_0051AFE0(void *data);
extern void func_0051B090(void *data);
extern void func_0051B120(void *data);
extern void func_0051B1B8(void *data);
extern void func_0051B228(void *data);
extern void func_0051B3B8(void *data);
extern void func_0051B9D0(void);
extern void func_0051BD78(void);
extern void func_0051B650(void);
extern void func_0051A898(void *data);
extern void func_0051A928(void *data);
extern void func_0051BDC8(void);
extern void func_0051C1D8(void);
/* code */
/* Task: reads the global data file (file 14), unpacks all its sections into the game data and sets up a new game. */
void func_0051A718(Task *task)
{
    u8 *state = task->state;
    s32 handle;
    void *data;
    s32 ret;

    switch (state[0]) {
    case 0:
        D_0054392C = _DISC_RegistReadFile(0xE, 4, 0xFFFFFFFF);
        if (D_0054392C != -1) {
            state[0] = 1;
        }
        break;
    case 1:
        ret = DISC_ReadEndChk(D_0054392C);
        if (ret == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(0xE));
            FIFO_LockMemory(handle);
            data = FIFO_GetAddress(handle);
            func_0051A950(data);
            func_0051AAD8(data);
            func_0051ADA8(data);
            func_0051AE50(data);
            func_0051AED0(data);
            func_0051AFE0(data);
            func_0051B090(data);
            func_0051B120(data);
            func_0051B1B8(data);
            func_0051B228(data);
            func_0051B3B8(data);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            func_0051B9D0();
            func_0051BD78();
            func_0051B650();
            func_0051A898(data);
            func_0051A928(data);
            func_0051BDC8();
            func_0051C1D8();
            state[1] = ret;
            state[0] = 2;
        }
        break;
    case 2:
        break;
    }
}
