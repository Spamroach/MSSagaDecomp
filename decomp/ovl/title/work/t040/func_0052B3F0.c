#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct TitleMainWork { s32 step; s32 nextStep; s32 readId; s32 unkC; s32 unk10; s32 movieNo; u8 pad18[0xC]; u8 mode; u8 unk25; u8 pad26[2]; } TitleMainWork;
typedef struct TitleMovieParam { f32 x; f32 y; f32 z; u16 width; u16 height; s32 format; s32 bitrate; u8 blend; s32 unk1C; s32 unk20; u8 unk24; } TitleMovieParam;
/* The title module calls EvtSetHensu as a function returning int (no prototype in scope in the original). */
#define TITLE_EVT_SET_HENSU(id, value) ((s32 (*)(s32, s32))EvtSetHensu)(id, value)
extern Task *D_00545EB0;
extern void func_0052BF20(void);
extern void func_0052C860(void);
extern void func_0052C950(s32 primId, s32 show);
extern void func_0052CA50(s32 fadeIn);
extern s32 func_0052CBF8(void);
extern void MCK_StartMcCheck(void);
extern s32 MCK_McCheckIsEnd(void);
extern void SL_StartGameDataLoad(void);
extern void SL_GameDataLoadPadOn(void);
extern s32 SL_GetGameDataLoadStat(void);
extern void SL_EndGameDataLoad(void);
extern void INPUTCHARANAME_Start(s32 charaNo);
extern s32 INPUTCHARANAME_IsEnd(void);
/* code */
/* Title screen main task: logos, title menu (load game / new game), attract movie, name entry and opening movie. */
void func_0052B3F0(Task *task)
{
    TitleMainWork *work = (TitleMainWork *)task->state;
    B3dV3d sup;
    B3dV3d inf;
    TitleMovieParam param;
    B3dCamera *camera;
    B3dV3d *pos;
    s32 result;
    u16 repeat;

    switch (work->step) {
    case 0:
        sup.x = sup.y = sup.z = 500.0f;
        inf.x = inf.y = inf.z = -500.0f;
        B3D_MakeSceneSpace(&sup, &inf, 0);
        B3D_CreateCamera(3);
        camera = B3D_GetCamera(3);
        camera->unk11 = 0;
        camera->unk12 = -1;
        camera->unk4C = 0;
        camera->unk4D = 0;
        camera->unk4E = 0;
        camera->unk4F = 0;
        camera->unk18 = 0;
        camera->unk1C = 0;
        camera->unk34 = 1.0f;
        camera->unk38 = 1000.0f;
        camera->unk20 |= 7;
        camera->unk3C = tan(20.0f * 3.1415927f / 180.0f * 0.5f);
        camera->unk40 = camera->unk3C / 1.3333334f;
        camera->unk22 = -1;
        B3D_QuatConvertToMatrix(camera->matrix, 0.0f, -1.0f, 0.0f, 0.0f);
        pos = &camera->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 12.0f;
        work->step = 1;
    case 1:
        work->readId = _DISC_RegistReadFile(0x6498, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->step = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk((s8)work->readId) == 1) {
            func_0052BF20();
            if ((s8)work->mode != 0) {
                SND_SetEffect(8);
                SNDDRV_StartSound(0x29);
                func_0052C950(0x5E8, 1);
                func_0052C950(0x5E9, 1);
                func_0052C950(0x5EA, 1);
                work->unkC = 0;
                func_0052CA50(1);
                work->step = 10;
            } else {
                MCK_StartMcCheck();
                work->step = 3;
            }
        }
        break;
    case 3:
        if (MCK_McCheckIsEnd() == 1) {
            func_0052CA50(1);
            func_0052C950(0x5E5, 1);
            work->nextStep = 4;
            work->unkC = 0;
            work->step = 0x17;
        }
        break;
    case 4:
        work->unkC++;
        if (work->unkC >= 60 || (sys_padTrig[0] & 0x800)) {
            func_0052CA50(0);
            work->step = 5;
        }
        break;
    case 5:
        if (func_0052CBF8() == 1) {
            func_0052C950(0x5E5, 0);
            func_0052C950(0x5E6, 1);
            func_0052CA50(1);
            work->nextStep = 6;
            work->unkC = 0;
            work->step = 0x17;
        }
        break;
    case 6:
        work->unkC++;
        if (work->unkC >= 30 || (sys_padTrig[0] & 0x800)) {
            func_0052CA50(0);
            work->step = 7;
        }
        break;
    case 7:
        if (func_0052CBF8() == 1) {
            func_0052C950(0x5E6, 0);
            func_0052C950(0x5E7, 1);
            func_0052CA50(1);
            work->nextStep = 8;
            work->unkC = 0;
            work->step = 0x17;
        }
        break;
    case 8:
        work->unkC++;
        if (work->unkC >= 30 || (sys_padTrig[0] & 0x800)) {
            func_0052CA50(0);
            work->step = 9;
        }
        break;
    case 9:
        if (func_0052CBF8() == 1) {
            func_0052C950(0x5E7, 0);
            SND_SetEffect(8);
            SNDDRV_StartSound(0x29);
            func_0052C950(0x5E8, 1);
            func_0052C950(0x5E9, 1);
            func_0052C950(0x5EA, 1);
            work->unkC = 0;
            func_0052CA50(1);
            work->step = 10;
        }
        break;
    case 10:
        if (func_0052CBF8() != 1) {
            break;
        }
        work->step = 11;
    case 11:
        if (sys_padTrig[0] & 0x9FF) {
            SNDDRV_StartSound(0xFD);
            func_0052C950(0x5E9, 0);
            func_0052C950(0x5EA, 0);
            func_0052C950(0x5EB, 1);
            func_0052C950(0x5EC, 1);
            func_0052C950(0x5ED, 1);
            func_0052C950(0x5F2, 1);
            work->step = 0x10;
        } else {
            work->unkC++;
            if (work->unkC >= 530) {
                func_0052CA50(0);
                work->step = 12;
            }
        }
        break;
    case 12:
        result = func_0052CBF8();
        if (result == 1) {
            FIFO_Reset();
            SNDDRV_StopSound(0x29);
            func_0052C950(0x5E8, 0);
            func_0052C950(0x5E9, 0);
            func_0052C950(0x5EA, 0);
            param.x = 0.0f;
            param.y = 0.0f;
            param.z = 0.0f;
            param.width = 0x200;
            param.height = 0x1C0;
            param.format = 0;
            param.bitrate = result;
            param.blend = 0;
            param.unk1C = 0;
            param.unk20 = 0;
            param.unk24 = 0;
            work->movieNo = MOVIE_PlayStart(0x6499, 0, 0, (MovieParam *)&param);
            work->step = 13;
        }
        break;
    case 13:
        if (MOVIE_GetStat(work->movieNo) == 3 || MOVIE_GetStat(work->movieNo) == 4) {
            work->unkC = 0;
            work->step = 15;
        }
        if (sys_padTrig[0] & 0x800) {
            MOVIE_Stop(work->movieNo);
            work->step = 14;
        }
        break;
    case 14:
        if (MOVIE_GetStat(work->movieNo) == 3 || MOVIE_GetStat(work->movieNo) == 4 || MOVIE_GetStat(work->movieNo) == 0) {
            work->unkC = 0;
            work->step = 15;
        }
        break;
    case 15:
        work->unkC++;
        if (work->unkC >= 30) {
            SND_SetEffect(8);
            SNDDRV_StartSound(0x29);
            func_0052C950(0x5E8, 1);
            func_0052C950(0x5E9, 1);
            func_0052C950(0x5EA, 1);
            work->unkC = 0;
            func_0052CA50(1);
            work->step = 10;
        }
        break;
    case 16:
        repeat = sys_padRepeat[0];
        if (repeat & 0x1000) {
            if (work->unk10 == 0) {
                if (sys_padTrig[0] & 0x1000) {
                    work->unk10 = 1;
                    SNDDRV_StartSound(0xFC);
                }
            } else {
                work->unk10--;
                SNDDRV_StartSound(0xFC);
            }
        } else if (repeat & 0x4000) {
            if (work->unk10 == 1) {
                if (sys_padTrig[0] & 0x4000) {
                    work->unk10 = 0;
                    SNDDRV_StartSound(0xFC);
                }
            } else {
                work->unk10++;
                SNDDRV_StartSound(0xFC);
            }
        }
        if (work->unk10 == 0) {
            func_0052C950(0x5EE, 0);
            func_0052C950(0x5EF, 0);
            func_0052C950(0x5F0, 0);
            func_0052C950(0x5F1, 0);
            func_0052C950(0x5EB, 1);
            func_0052C950(0x5EC, 1);
            func_0052C950(0x5ED, 1);
            func_0052C950(0x5F2, 1);
        } else {
            func_0052C950(0x5EB, 0);
            func_0052C950(0x5EC, 0);
            func_0052C950(0x5ED, 0);
            func_0052C950(0x5F2, 0);
            func_0052C950(0x5EE, 1);
            func_0052C950(0x5EF, 1);
            func_0052C950(0x5F0, 1);
            func_0052C950(0x5F1, 1);
        }
        if (sys_padTrig[0] & 0x40) {
            SNDDRV_StartSound(0xFD);
            func_0052CA50(0);
            work->step = 17;
        }
        break;
    case 17:
        if (func_0052CBF8() == 1) {
            func_0052C950(0x5E8, 0);
            func_0052C950(0x5E9, 0);
            func_0052C950(0x5EA, 0);
            func_0052C950(0x5EB, 0);
            func_0052C950(0x5EC, 0);
            func_0052C950(0x5ED, 0);
            func_0052C950(0x5EE, 0);
            func_0052C950(0x5EF, 0);
            func_0052C950(0x5F0, 0);
            func_0052C950(0x5F1, 0);
            func_0052C950(0x5F2, 0);
            if (work->unk10 == 0) {
                SL_StartGameDataLoad();
                SL_GameDataLoadPadOn();
                work->step = 18;
            } else {
                INPUTCHARANAME_Start(0);
                work->step = 19;
            }
        }
        break;
    case 18:
        result = SL_GetGameDataLoadStat();
        if (result == 1) {
            SNDDRV_StopSound(0x29);
            SL_EndGameDataLoad();
            DISC_SetChannel(*((u8 *)GAME_SYS_WORK + 0x2578));
            work->step = 24;
        } else if (result == 2) {
            SL_EndGameDataLoad();
            SYS_SetValResetKyokaFlag(0);
            func_0052C950(0x5E8, 1);
            func_0052C950(0x5EB, 1);
            func_0052C950(0x5EC, 1);
            func_0052C950(0x5ED, 1);
            func_0052C950(0x5F2, 1);
            func_0052CA50(1);
            work->nextStep = 16;
            work->step = 0x17;
        }
        break;
    case 19:
        result = INPUTCHARANAME_IsEnd();
        if (result == 1) {
            SNDDRV_StopSound(0x29);
            work->unk25 = result;
            work->step = 20;
        } else if (result == 2) {
            func_0052C950(0x5E8, 1);
            func_0052C950(0x5EE, 1);
            func_0052C950(0x5EF, 1);
            func_0052C950(0x5F0, 1);
            func_0052C950(0x5F1, 1);
            func_0052CA50(1);
            work->nextStep = 16;
            work->step = 0x17;
        }
        break;
    case 20:
        param.x = 0.0f;
        param.y = 0.0f;
        param.z = 0.0f;
        param.width = 0x200;
        param.height = 0x1C0;
        param.format = 0;
        param.bitrate = 1;
        param.blend = 0;
        param.unk1C = 0;
        param.unk20 = 0;
        param.unk24 = 0;
        work->movieNo = MOVIE_PlayStart(0x6499, 0, 0, (MovieParam *)&param);
        work->step = 21;
        break;
    case 21:
        if (MOVIE_GetStat(work->movieNo) == 3 || MOVIE_GetStat(work->movieNo) == 4) {
            if ((s8)work->unk25 == 1) {
                GameSysWork *sys;

                TITLE_EVT_SET_HENSU(6, 0);
                TITLE_EVT_SET_HENSU(0x16, 0);
                sys = GAME_SYS_WORK;
                sys->unk25AE = 4;
                *(s16 *)((u8 *)sys + 0x257A) = 0x2D2;
                *(s16 *)((u8 *)sys + 0x2870) = -2;
            }
            work->step = 24;
        }
        if (sys_padTrig[0] & 0x800) {
            MOVIE_Stop(work->movieNo);
            work->step = 22;
        }
        break;
    case 22:
        if (MOVIE_GetStat(work->movieNo) == 3 || MOVIE_GetStat(work->movieNo) == 4 || MOVIE_GetStat(work->movieNo) == 0) {
            if ((s8)work->unk25 == 1) {
                GameSysWork *sys;

                TITLE_EVT_SET_HENSU(6, 0);
                TITLE_EVT_SET_HENSU(0x16, 0);
                sys = GAME_SYS_WORK;
                sys->unk25AE = 4;
                *(s16 *)((u8 *)sys + 0x257A) = 0x2D2;
                *(s16 *)((u8 *)sys + 0x2870) = -2;
            }
            work->step = 24;
        }
        break;
    case 23:
        if (func_0052CBF8() == 1) {
            work->step = work->nextStep;
        }
        break;
    case 24:
        B3D_DelScene(0);
        B3D_DelCamera(3);
        func_0052C860();
        SYS_DelTask(task);
        D_00545EB0 = NULL;
        break;
    case 25:
    case 26:
        break;
    }
}
