#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_0010FE60(void);
extern void ADXM_ExecMain(void);
extern void func_0010E7B8(s32 port);
extern void SNDDRV_Main(void);
extern void DISC_Main(void);
extern void FSF_Man(void);
extern void func_0010F1F8(void);
extern void SYS_DLLMain(void);
extern void MOVIE_Main(void);
extern s32 B3D_Main(void);
extern s32 B3D_ShowRaster(void);
extern void SYS_EndDLL(void);
extern s32 SNDDRVN_Reset(void);
extern s32 DISC_Reset(void);
extern void SND_Reset(void);
extern void MOVIE_TermSystem(void);
extern void FSF_Exit(void);
extern s32 B3D_TermSystem(void);
extern void func_0010E540(void);
extern u16 sys_pad[2];
extern u8 D_00442CD4;
extern u8 D_00442CD7;
extern u8 D_00442CD8;
extern u8 D_00442CD9;
/* code */
/* Main loop: runs all subsystems each frame and handles the soft-reset pad combo (shut down and reinitialize). */
void func_0010E618(void)
{
    s32 result;
    s32 next;  /* state to switch to */

    for (;;) {
        switch (D_00442CD4) {
        case 0:
            func_0010FE60();
            ADXM_ExecMain();
            func_0010E7B8(0);
            func_0010E7B8(1);
            SNDDRV_Main();
            DISC_Main();
            FSF_Man();
            func_0010F1F8();
            SYS_DLLMain();
            MOVIE_Main();
            B3D_Main();
            B3D_ShowRaster();
            if ((sys_pad[0] & 0x90F) == 0x90F) {
                if (D_00442CD8 == 1 && D_00442CD7 == 0) {
                    D_00442CD7 = 1;
                    D_00442CD4 = 1;
                }
            } else {
                D_00442CD7 = 0;
            }
            break;
        case 1:
            SYS_EndDLL();
            next = 3;
            D_00442CD4 = next;
            break;
        case 3:
            if (SNDDRVN_Reset() == 1) {
                next = 4;
                D_00442CD4 = next;
            }
            break;
        case 4:
            DISC_Main();
            ADXM_ExecMain();
            result = DISC_Reset();
            if (result == 1) {
                SND_Reset();
                MOVIE_TermSystem();
                FSF_Exit();
                B3D_TermSystem();
                func_0010E540();
                D_00442CD8 = 0;
                D_00442CD9 = result;
                D_00442CD4 = 0;
            }
            break;
        }
    }
}
