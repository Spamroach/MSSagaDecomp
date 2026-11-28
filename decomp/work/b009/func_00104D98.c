#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefFadeWork { s16 speed; u16 count; u16 flags; s16 delay; } SwefFadeWork;
extern s32 D_002858A0;
extern void func_00104B90(void);
extern void func_00104EB0(Task *task);
extern s32 SWEF_SetupColWnd(s32 id, s32 unkC, u16 width, u16 height, B3dRGBA color, s16 x, s16 y, u8 unkE);
/* code */
/* Starts a fade task (speed < 0: fade in) and sets up its full-screen black or white window. */
void func_00104D98(s16 speed, u16 frames, s32 color)
{
    Task *task;
    SwefFadeWork *work;
    s32 alpha;
    B3dRGBA rgba;

    D_002858A0 = 0x17;
    func_00104B90();
    task = SYS_RgstTask(func_00104EB0, sizeof(SwefFadeWork), 0x63);
    memset(task->state, 0, sizeof(SwefFadeWork));
    work = (SwefFadeWork *)task->state;
    work->speed = speed;
    work->count = 0;
    work->flags = 0;
    alpha = speed < 0 ? 0xFF : 0;
    if (color == 0) {
        *(u32 *)&rgba = alpha << 24;
    } else {
        *(u32 *)&rgba = (alpha << 24) | 0xFFFFFF;
    }
    SWEF_SetupColWnd(speed < 0 ? 0x6B4 : 0x6B5, D_002858A0, 0x200, 0x1C0, rgba, 0, 0, 1);
    if (speed < 0) {
        D_00285894 = task;
    } else {
        D_00285898 = task;
    }
}
