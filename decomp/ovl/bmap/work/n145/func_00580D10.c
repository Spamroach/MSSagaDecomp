#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefScreenWork { u8 *fade; s32 camera; s32 prevCamera; s32 priority; u8 wnd[0x2C]; B3dRGBA *colors; u8 pad40[0x3A]; s16 step; s16 id; u16 timer; u16 flags; } EsefScreenWork;
extern s32 ESEF_ScreenEffectStop(s32 id);
extern u16 *CMMF_GetSwEffectInfo(void);
/* code */
/* Switch screen effects 25, 28 and 29: stops the field sounds, boots the switch effect, then ends one frame later. */
s32 func_00580D10(EsefScreenWork *work)
{
    u16 args[2];
    u16 *info;
    s32 *sound;
    s32 i;

    switch (work->step) {
    case 0:
        if (*(u8 *)0x01FFFD21 == 0) {
            sound = (s32 *)0x01FFF878;
            for (i = 0; i < 2; i++, sound++) {
                if (EvtGetHairetsu(0x66, i) == 0 && *sound >= 0) {
                    SNDDRV_StopSound(*sound);
                }
            }
        }
        SWEF_BlurRemove();
        info = CMMF_GetSwEffectInfo();
        args[0] = info[0];
        args[1] = info[1];
        if (info[0] == 0) {
            if (work->id == 28) {
                args[0] = 1;
            } else if (work->id == 29) {
                args[0] = 2;
            }
        }
        SWEF_SwEffectBoot(args);
        work->timer = 1;
        work->step++;
        break;
    case 1:
        if (--work->timer == 0) {
            ESEF_ScreenEffectStop(work->id);
        }
        break;
    }
    return 1;
}
