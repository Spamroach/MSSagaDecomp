#include "common.h"
#include "game_decls.h"
/* decls */
extern u8 D_003CAB80;
extern s32 D_003CAB84;
extern u8 gEvtStat;
extern s32 evtWaitFlag;
extern s32 EvtMain(void);
extern s32 func_00106D38(void);
extern s32 func_00106D78(void);
/* code */
/* Runs the event script for one frame; returns 1 when the event has finished. */
s32 EVTHI_EventMain(void)
{
    s32 done;
    s32 result;

    switch (gEvtStat) {
    case 0:
        done = 0;
        for (;;) {
            result = EvtMain();
            if (result == 1) {
                if (D_003CAB80 != 0) {
                    gEvtStat = 4;
                } else if (func_00106D38() == result) {
                    gEvtStat = 2;
                } else {
                    done = 1;
                }
                break;
            }
            if (result == 0) {
                if (D_003CAB80 != 0) {
                    gEvtStat = 3;
                } else if (func_00106D38() == 1) {
                    gEvtStat = 1;
                } else {
                    evtWaitFlag = 0;
                }
                break;
            }
        }
        break;
    case 1:
        if (func_00106D78() == 1) {
            gEvtStat = 0;
            evtWaitFlag = 0;
        }
        done = 0;
        break;
    case 2:
        done = func_00106D78() == 1;
        break;
    case 3:
        if (--D_003CAB84 <= 0) {
            D_003CAB80 = 0;
            evtWaitFlag = 0;
            gEvtStat = 0;
        }
        done = 0;
        break;
    case 4:
        if (--D_003CAB84 <= 0) {
            D_003CAB80 = 0;
            done = 1;
            break;
        }
        done = 0;
        break;
    }
    return done;
}
