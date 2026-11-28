#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006A6610;
typedef struct SbmMapItem { u16 unk0; u16 unk2; u16 unk4; u8 unk6; u8 unk7; u16 unk8; s16 unkA; } SbmMapItem;
extern SbmMapItem SBMV_mapitem;
extern void func_0067F010(Task *task);
/* code */
/* Starts the sub-screen (camp menu) main task unless it is already running, and clears the map-item request. */
void SBMF_SubMainBoot(void)
{
    Task *task;

    if (D_006A6610 == NULL) {
        task = SYS_RgstTask(func_0067F010, 0x5C, 0x64);
        memset(task->state, 0, 0x5C);
        D_006A6610 = task;
        SBMV_mapitem.unk0 = 0;
        SBMV_mapitem.unk7 = 0;
    }
}
