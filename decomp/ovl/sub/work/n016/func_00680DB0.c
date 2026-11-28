#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern void SUBGAMEN_SobiSetUpWinSuspendON(void);
extern void SUBGAMEN_MSInfoWinSuspendON(void);
extern void SUBGAMEN_SobiInfoWinSuspendON(void);
extern void SUBGAMEN_TokushuInfoWinSuspendON(void);
extern void SUBGAMEN_SobiSetUpWinSuspendOFF(void);
extern void SUBGAMEN_MSInfoWinSuspendOFF(void);
extern void SUBGAMEN_SobiInfoWinSuspendOFF(void);
extern void SUBGAMEN_TokushuInfoWinSuspendOFF(void);
/* code */
/* Suspends or resumes the four windows of the MS equipment screen (setup, MS info, equipment info, special info). */
void func_00680DB0(s32 suspend)
{
    if (suspend != 0) {
        SUBGAMEN_SobiSetUpWinSuspendON();
        SUBGAMEN_MSInfoWinSuspendON();
        SUBGAMEN_SobiInfoWinSuspendON();
        SUBGAMEN_TokushuInfoWinSuspendON();
    } else {
        SUBGAMEN_SobiSetUpWinSuspendOFF();
        SUBGAMEN_MSInfoWinSuspendOFF();
        SUBGAMEN_SobiInfoWinSuspendOFF();
        SUBGAMEN_TokushuInfoWinSuspendOFF();
    }
}
