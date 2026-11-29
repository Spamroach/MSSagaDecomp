#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SemEnshutsuWork { u8 step; u8 kind; u8 playStat; u8 pad3; s32 unk4; } SemEnshutsuWork;
typedef struct SefEndWork { u8 step; u8 done; s8 unit; u8 kekka; } SefEndWork;
extern Task *D_005ED160;
extern void SEC_LoadSentoEndCamera(u8 kind);
/* code */
/* Battle end task: picks the unit to show, loads and plays the end camera for the battle result. */
void func_00571F68(Task *task)
{
    SefEndWork *work = (SefEndWork *)task->state;
    SemEnshutsuWork *enshutsu;
    s32 kekka;
    s32 err;
    s32 i;

    switch (work->step) {
    case 0:
        work->unit = SES_GetLastTurnActionPlayer();
        if (work->unit == -1) {
            for (i = 0; i < 3; i++) {
                if ((s16)GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk4 > 0) {
                    work->unit = i;
                    break;
                }
            }
        }
        SEC_ClearRgstCamera();
        work->kekka = Sento_GetSentoKekka();
        kekka = work->kekka;
        switch (kekka) {
        case 1:
            SES_WinningEnshutsuDataMake();
            SEC_LoadSentoEndCamera(8);
            work->step = kekka;
            break;
        case 2:
            SEC_LoadSentoEndCamera(9);
            work->step = kekka;
            break;
        case 3:
            SEC_LoadSentoEndCamera(10);
            work->step = kekka;
            work->unit = 13;
            break;
        default:
            PS2_SysError3("SENTO KEKKA FUKA ATAI\n", err, 0, 0, 0);
            break;
        }
        break;
    case 1:
        if (SEC_LoadIsEndCameraData() == 1) {
            SES_PlayStart();
            SEC_SetSentoEndCamera(8, work->unit);
            work->step = 4;
        }
        break;
    case 2:
        if (SEC_LoadIsEndCameraData() == 1) {
            if (work->unit == -1) {
                if (GLB_DATA->unkB89[1] != 0xFF) {
                    work->unit = 1;
                } else {
                    work->unit = 0;
                }
            }
            SEC_SetSentoEndCamera(9, work->unit);
            SES_SetModelStatusPosition(0xFF);
            work->step = 4;
        }
        break;
    case 3:
        if (SEC_LoadIsEndCameraData() == 1) {
            SEC_SetSentoEndCamera(10, work->unit);
            work->step = 4;
        }
        break;
    case 4:
        enshutsu = (SemEnshutsuWork *)D_005ED160->state;
        if (enshutsu->playStat == 5) {
            enshutsu->playStat = 6;
            work->done = 1;
            work->step = 5;
        }
        break;
    }
}
