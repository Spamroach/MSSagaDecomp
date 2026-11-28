#include "common.h"
#include "game_decls.h"
#include "emov_decls.h"
/* decls */
typedef struct EndMovieWork { u8 step; u8 pad1[3]; s32 movieNo; } EndMovieWork;
typedef struct EndMovieParam { f32 x; f32 y; f32 z; u16 width; u16 height; s32 format; s32 bitrate; u8 blend; s32 unk1C; s32 unk20; u8 unk24; } EndMovieParam;
typedef struct EndMovieUnitRec { u8 pad0[0x56]; u16 flags; u8 pad58[0x20]; } EndMovieUnitRec;
typedef struct EndMovieFixedData { u8 pad0[0x18A0]; EndMovieUnitRec unit[11]; } EndMovieFixedData;
#define ENDMOVIE_FIXED ((EndMovieFixedData *)0x01FDD000)
typedef struct EndMovieSysWork { u8 pad0[0x257A]; s16 mapNo; f32 posX; f32 posY; f32 posZ; s32 unk2588; s32 unk258C; s32 unk2590; u8 pad2594[0x19]; u8 unk25AD; u8 unk25AE; } EndMovieSysWork;
#define ENDMOVIE_SYS ((EndMovieSysWork *)0x01FFD000)
extern Task *D_00536510;
extern void SL_EndGameDataSave(void);
extern void SL_GameDataSavePadOn(void);
extern s32 SL_GetGameDataSaveStat(void);
extern void SL_SlotSosaDispOn(void);
extern void SL_StartGameDataSave(s16 arg0, s16 arg1);
/* code */
/* Ending-movie task: plays the ending movie, then sets up the clear-game state and runs the save screen. */
void func_005179C0(Task *task)
{
    EndMovieWork *work = (EndMovieWork *)task->state;
    EndMovieParam param;

    switch (work->step) {
    case 0:
        B3D_CreateCamera(3);
        ((B3dCameraParam *)B3D_GetCamera(3))->flags |= 7;
        work->step = 1;
        break;
    case 1:
        FIFO_Reset();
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
        work->movieNo = MOVIE_PlayStart(0x649A, 0, 0, (MovieParam *)&param);
        work->step = 2;
        break;
    case 2:
        if (MOVIE_GetStat(work->movieNo) == 3 || MOVIE_GetStat(work->movieNo) == 4 || MOVIE_GetStat(work->movieNo) == 0) {
            work->step = 3;
        }
        break;
    case 3:
        ENDMOVIE_SYS->mapNo = 0x1E7;
        ENDMOVIE_SYS->unk25AD = 4;
        ENDMOVIE_FIXED->unit[1].flags |= 1;
        ENDMOVIE_FIXED->unit[2].flags |= 1;
        ENDMOVIE_FIXED->unit[3].flags |= 1;
        ENDMOVIE_FIXED->unit[8].flags |= 1;
        ENDMOVIE_SYS->posX = -1390.0f;
        ENDMOVIE_SYS->posY = -101.39f;
        ENDMOVIE_SYS->posZ = 334.0f;
        ENDMOVIE_SYS->unk2588 = 0;
        ENDMOVIE_SYS->unk258C = 0;
        ENDMOVIE_SYS->unk2590 = 0;
        EvtSetHensu(0x5A, 1);
        EvtSetHensu(6, 0x14D);
        SL_StartGameDataSave(2, 0x13);
        SL_SlotSosaDispOn();
        SL_GameDataSavePadOn();
        work->step = 4;
        break;
    case 4:
        if (SL_GetGameDataSaveStat() != 0) {
            SL_EndGameDataSave();
            ENDMOVIE_SYS->unk25AD = 6;
            work->step = 5;
        }
        break;
    case 5:
        B3D_DelCamera(3);
        SYS_DelTask(task);
        ENDMOVIE_SYS->unk25AE = 0;
        D_00536510 = 0;
        break;
    }
}
