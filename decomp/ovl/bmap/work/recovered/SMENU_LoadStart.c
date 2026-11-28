#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MenuTextureLoad { u8 state; u8 mode; s16 index; s32 fileId; s32 readId; } MenuTextureLoad;
extern s32 D_00594C18[57];
extern void func_0054F890(Task *task);
/* code */
void SMENU_LoadStart(s32 mode)
{
    Task *task;
    MenuTextureLoad *load;
    s32 texture = win_texHList[D_00594C18[0]];
    if (texture != -1) return;
    if (D_00594CFC != NULL) {
        load = (MenuTextureLoad *)D_00594CFC->state;
        load->mode = mode;
    } else {
        task = SYS_RgstTask(func_0054F890, 12, 255);
        load = (MenuTextureLoad *)task->state;
        D_00594CFC = task;
        load->readId = texture;
        load->mode = mode;
        load->state = 0;
    }
}
