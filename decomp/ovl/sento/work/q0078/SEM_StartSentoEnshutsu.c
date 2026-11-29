#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SemEnshutsuWork { u8 step; u8 kind; u8 playStat; u8 pad3; s32 unk4; } SemEnshutsuWork;
extern Task *D_005ED160;
extern Task *D_005ED164;
extern u8 D_005ED16B;
extern void func_00571940(Task *task);
/* code */
/* Registers the battle cut-in (enshutsu) control task and clears its state. */
void SEM_StartSentoEnshutsu(void)
{
    SemEnshutsuWork *work;

    D_005ED160 = SYS_RgstTask(func_00571940, 8, 1);
    work = (SemEnshutsuWork *)D_005ED160->state;
    work->unk4 = 0;
    work->step = 0;
    work->kind = 0;
    work->playStat = 0;
    D_005ED16B = 0;
    D_005ED164 = NULL;
}
