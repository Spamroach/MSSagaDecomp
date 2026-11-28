#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
s32 func_0056B4E8(MnmfMapMenuWork *work)
{
    s32 stat;

    switch (work->step) {
    case 0:
        if (func_0056CAF8((BmapPartsShopWork *)work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                if (!(work->unk40 & 0x10)) {
                    work->unk56 = 2;
                    work->unk58 = 0x102;
                }
                SWEF_FadeOut(0x1C, 1, 0);
                if (CMMV_hbgm_plane >= 0) {
                    SNDDRV_StopSound(CMMV_hbgm_plane);
                }
                work->step = 1;
            } else if (work->unk20 == 2) {
                work->step = 0;
                work->mode = 11;
                return 0;
            }
        }
        break;
    case 1:
        if (SWEF_FadeSync() == 0) {
            SNDDRV_StartSound(0x45);
            work->unk42 |= 2;
            func_0056F368(work->unk8);
            work->unk54 = 60;
            work->step = 2;
        }
        break;
    case 2:
        if (SNDDRV_GetStat(0x45) == 4) {
            if (EvtGetHensu(0x12) != -1) {
                work->unk40 |= 0x80;
                func_0056D838(work);
                MSF_MsgOff(work->unk44);
                work->step = 0;
                work->mode = 1;
                return 0;
            }
            if (CMMV_hbgm_plane >= 0) {
                SNDDRV_StartSound(CMMV_hbgm_plane);
            }
            SWEF_FadeIn(0xFF, 1, 0);
            func_0056D7C8(work, 1);
            ESEF_LFilterSetDispChunk(0);
            FMAP_TaskDispOff();
            SL_StartSaveKakunin();
            SL_SaveKakuninPadOn();
            work->step = 3;
        }
        break;
    case 3:
        stat = SL_GetSaveKakuninStat();
        if (stat != 0) {
            if (stat == 1) {
                work->unk40 |= 0x40;
            }
            SL_EndSaveKakunin();
            SWEF_FadeOut(0xFF, 1, 0);
            work->step = 4;
        }
        break;
    case 4:
        if (SWEF_FadeSync() == 0) {
            if (!(work->unk40 & 0x40)) {
                work->unk40 |= 8;
                FMAP_TaskDispOn();
                ESEF_LFilterSetDispChunk(1);
                SWEF_FadeIn(0x30, 1, 0);
                work->step = 5;
            } else {
                work->step = 0;
                work->mode = 14;
            }
        }
        break;
    case 5:
        if (SWEF_FadeSync() == 0) {
            work->step = 0;
            work->mode = 11;
        }
        break;
    }
    return 1;
}
