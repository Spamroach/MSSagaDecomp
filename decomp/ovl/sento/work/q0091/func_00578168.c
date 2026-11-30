#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntAllwCtrlWork { u8 state; s8 select; u8 tekiNum; } SntAllwCtrlWork;
extern Task *D_00601704;
extern u16 D_003C98C0;
extern u8 tekiHenkanIdx[];
extern s32 SNTALLW_GetPaddata(void);
extern void SNTALLW_Close(void);
extern void SNTANALYSEW_Close(void);
extern void SNTANALYSEW_Open(u8 id, s32 mode);
extern void func_005784D0(void);
/* code */
/* Controller task of the all-enemy list: list window, then per-enemy analysis pages with fades. */
void func_00578168(Task *task)
{
    SntAllwCtrlWork *work = (SntAllwCtrlWork *)task->state;
    s32 result;

    switch (work->state) {
    case 0:
        INFOW_ChangeMessage(0x25, NULL);
        func_005784D0();
        work->state = 1;
        break;
    case 1:
        result = SNTALLW_GetPaddata();
        if (result == 3) {
            do {
                work->select++;
                work->select = work->select % (work->tekiNum + 1);
                if (work->select == 0) {
                    PS2_SysError2("SNTALLW_OPEN::PAGE NO ERROR");
                }
            } while (NAIBU_DATA->teki[tekiHenkanIdx[work->select - 1] - 6].hp == 0);
            SNTALLW_Close();
            SNDDRV_StartSound(0xFC);
            FADEOUT_Start(6);
            work->state = 3;
        } else if (result == 2) {
            SNTALLW_Close();
            goto end;
        }
        break;
    case 2:
        if (D_003C98C0 & 0x20) {
            SNTANALYSEW_Close();
            SES_SetModelStatusPosition(0xFF);
            SEC_SetCommandCamera();
        end:
            SYS_DelTask(task);
            D_00601704 = NULL;
            SNDDRV_StartSound(0xFE);
        } else if (D_003C98C0 & 0x10) {
            work->select++;
            work->select = work->select % (work->tekiNum + 1);
            if (work->select != 0) {
                while (NAIBU_DATA->teki[tekiHenkanIdx[work->select - 1] - 6].hp == 0) {
                    work->select++;
                    work->select = work->select % (work->tekiNum + 1);
                }
            }
            SNTANALYSEW_Close();
            FADEOUT_Start(6);
            SNDDRV_StartSound(0xFC);
            work->state = 3;
        }
        break;
    case 3:
        if (FADEOUT_IsEnd()) {
            FADE_Reset();
            if (work->select == 0) {
                SES_SetModelStatusPosition(0xFF);
                SEC_SetCommandCamera();
                INFOW_ChangeMessage(0x25, NULL);
                func_005784D0();
            } else {
                SNTANALYSEW_Reset();
                INFOW_ChangeMessage(0x26, NULL);
                SNTANALYSEW_Open(tekiHenkanIdx[work->select - 1], 0);
                SES_SetModelStatusPosition(tekiHenkanIdx[work->select - 1]);
            }
            FADEIN_Start(6);
            work->state = 4;
        }
        break;
    case 4:
        if (FADEIN_IsEnd()) {
            if (work->select == 0) {
                work->state = 1;
            } else {
                work->state = 2;
            }
            FADE_Reset();
        }
        break;
    }
}
