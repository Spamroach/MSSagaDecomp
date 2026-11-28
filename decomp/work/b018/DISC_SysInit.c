#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscDvdFsParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; } DiscDvdFsParam;
typedef struct DiscFcacheParam { char *name; s32 unk4; void *buf; s32 bufSize; } DiscFcacheParam;
typedef struct DiscPtInfo { s32 unk0; s32 unk4; s32 numFiles; u8 padC[0xCC30]; } DiscPtInfo; /* ADXF partition work area */
typedef struct DiscPtTable { u16 count; u8 id; u8 pad3; DiscPtInfo work; } DiscPtTable;
extern DiscFcacheParam D_003D7948;
extern DiscSemaParam D_003D7920;
extern char D_003B3878[];
extern char *afsname[];
extern volatile s32 D_00437D60;
extern s32 D_003D7938;
extern void *malloc(u32 size);
extern s32 DISC_VsyncCbFunc(s32 cause);
extern void ADXPS2_SetupDvdFs(DiscDvdFsParam *param);
/* declared with a result: the scheduler orders the code before this call as the original only then */
extern s32 ADXPS2_LoadFcacheDvd(DiscFcacheParam *param);
extern void ADXPS2_SetOutputDebugLevel(s32 level);
extern void ADXM_SetupThrd(void *param);
extern void ADXPS2_SetupVoice(s32 voice, s32 arg1);
extern void ADXT_Init(void);
extern s32 ADXF_LoadPartitionNw(s32 ptid, char *name, void *dir, void *work);
extern s32 ADXF_GetPtStat(s32 ptid);
/* code */
/* Initializes the disc system: ADX file system and partition, the read file tables and the disc semaphore. */
void DISC_SysInit(void)
{
    DiscDvdFsParam fsParam;
    s8 loaded[1];
    s32 i;
    s32 fileBase;

    memset(&fsParam, 0, sizeof(fsParam));
    fsParam.unk8 = 0xFF;
    fsParam.unkC = 1;
    fsParam.unk0 = 0;
    fsParam.unk4 = 0;
    fsParam.unk10 = 0;
    ADXPS2_SetupDvdFs(&fsParam);
    memset(&D_003D7948, 0, sizeof(D_003D7948));
    D_003D7948.name = D_003B3878;
    D_003D7948.unk4 = 0x20;
    D_003D7948.bufSize = 0x668;
    D_003D7948.buf = malloc(0x668);
    ADXPS2_LoadFcacheDvd(&D_003D7948);
    ADXPS2_SetOutputDebugLevel(2);
    D_00437D60 = 0;
    ADXM_SetupThrd(NULL);
    AddIntcHandler(2, DISC_VsyncCbFunc, 0);
    EnableIntc(2);
    ADXPS2_SetupVoice(2, 0);
    ADXT_Init();
    for (i = 0; i < 1; i++) {
        ADXF_LoadPartitionNw(i, afsname[i], NULL, &D_003CAC78[i].work);
        D_003CAC78[i].id = i;
        loaded[i] = 0;
    }
    do {
        ADXM_ExecMain();
        for (i = 0; i < 1; i++) {
            if (ADXF_GetPtStat(i) == 3) {
                loaded[i] = 1;
            }
        }
        for (i = 0; i < 1; i++) {
            if (!loaded[i]) {
                break;
            }
        }
    } while (i != 1);
    fileBase = 0;
    for (i = 0; i < 1; i++) {
        DiscPtInfo *info = &D_003CAC78[i].work;
        fileBase += info->numFiles;
        D_003CAC78[i].count = fileBase;
    }
    for (i = 9; i >= 0; i--) {
        D_003CABB0[i].fileId = 0xFFFF;
        D_003CABB0[i].handle = -1;
        D_003CABB0[i].refCount = 0;
        D_003CABB0[i].unk8 = 0;
        D_003CABB0[i].flags = 0;
        D_003CABB0[i].unk5 = 0;
        D_003CABB0[i].unk6 = 0;
        D_003CABB0[i].unk7 = 0;
        D_003CABB0[i].unkC = 0;
        D_003CABB0[i].adxf = 0;
    }
    for (i = 9; i >= 0; i--) {
        D_003D78C0[i] = 0;
    }
    for (i = 19; i >= 0; i--) {
        D_003D78D0[i].fileNo = 0xFFFF;
        D_003D78D0[i].refCount = 0;
    }
    for (i = 0; i >= 0; i--) {
        D_003D78B8[i].adr = 0;
        D_003D78B8[i].flag = 0;
    }
    D_003D793C = 0;
    D_003D7940 = 10;
    D_003D7941 = 0;
    D_003D7942 = 0;
    D_00437D64 = 0;
    D_003D7920.maxCount = 1;
    D_003D7920.initCount = 1;
    D_003D7938 = CreateSema(&D_003D7920);
}
