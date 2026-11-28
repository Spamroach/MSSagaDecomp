#include "common.h"
#include "game_decls.h"
#include "emov_decls.h"
/* decls */
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_00537DE0[16];
typedef struct SlFileHead { u8 unk0; char unk1[0xE]; char unkF[0x12]; u8 unk21; u8 unk22; u8 unk23; u8 unk24; u8 pad25; s16 unk26; u8 unk28; u8 unk29; u8 unk2A; u8 unk2B; u8 unk2C; u8 unk2D; } SlFileHead;
typedef struct SlMcDate { u8 resv; u8 sec; u8 min; u8 hour; u8 day; u8 month; u16 year; } SlMcDate;
typedef struct SlMcDirEntry { SlMcDate created; SlMcDate modified; u32 size; u16 attr; u16 unk16; u32 unk18; u32 unk1C; char name[0x20]; } SlMcDirEntry;
typedef struct sceMcIconSys { char Head[4]; u16 Reserv1; u16 OffsLF; u32 Reserv2; u32 TransRate; s32 BgColor[4][4] __attribute__((aligned(16))); f32 LightDir[3][4] __attribute__((aligned(16))); f32 LightColor[3][4] __attribute__((aligned(16))); f32 Ambient[4] __attribute__((aligned(16))); char TitleName[68]; char FnameView[64]; char FnameCopy[64]; char FnameDel[64]; u8 Reserve3[512]; } sceMcIconSys;
extern s32 D_005247CC;
extern SlMcDirEntry D_00537240[1];
extern SlMcDirEntry D_00537280[6];
extern char D_00537680[0x40];
extern u8 D_005376C0;
extern sceMcIconSys D_00537700;
extern SlFileHead D_00538280;
extern char D_005382B0[0x40];
extern u8 D_00538786;
extern s32 func_0051A728(void);
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);
/* code */
/* Game-data save state machine: builds the save directory name, removes an old save, makes the directory and
   writes icon.sys, user.ico, the game data and the file header. Returns 0 while busy, 1 when done, -1 on an
   error and -2 when there is no card. */
s32 func_0051DE40(s32 overwrite, s16 arg1, s16 arg2)
{
    s32 bgColor[4][4] = {
        { 0x80, 0, 0, 0 },
        { 0, 0x80, 0, 0 },
        { 0, 0, 0x80, 0 },
        { 0x80, 0x80, 0x80, 0 },
    };
    f32 lightDir[3][4] = {
        { 0.5f, 0.5f, 0.5f, 0.0f },
        { 0.0f, -0.4f, -0.1f, 0.0f },
        { -0.5f, -0.5f, 0.5f, 0.0f },
    };
    f32 lightColor[3][4] = {
        { 0.48f, 0.48f, 0.03f, 0.0f },
        { 0.5f, 0.33f, 0.2f, 0.0f },
        { 0.14f, 0.14f, 0.38f, 0.0f },
    };
    f32 ambient[4] = { 0.5f, 0.5f, 0.5f, 0.0f };
    char *digits[10] = {
        "\x82\x4F", "\x82\x50", "\x82\x51", "\x82\x52", "\x82\x53",
        "\x82\x54", "\x82\x55", "\x82\x56", "\x82\x57", "\x82\x58",
    };
    sceCdCLOCK clock;
    char number[16];
    s32 ret;
    s32 handle;
    s32 file;
    u8 *data;

    switch (D_005247CC) {
    case 0:
        if (overwrite == 0) {
            D_00538786 = D_005376C0 = func_0051A728();
            sprintf(number, "%04d", D_005376C0);
            strcpy(D_005382B0, "/");
            strcat(D_005382B0, "BASLUS-21270G");
            strcat(D_005382B0, number);
            D_005247CC = 7;
        } else {
            file = func_0051A728();
            D_005376C0 = D_00537DE0[(u8)file].slot;
            sprintf(number, "%04d", D_005376C0);
            strcpy(D_005382B0, "/");
            strcat(D_005382B0, "BASLUS-21270G");
            strcat(D_005382B0, number);
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, "/*");
            D_005247CC = 1;
        }
        break;
    case 1:
        ret = MC_GetDir(D_00537680, 6, D_00537280);
        if (ret > 0) {
            D_005247CC = 8;
        } else if (ret == -3) {
            D_005247CC = 7;
        } else if (ret == -4) {
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, "/");
            strcat(D_00537680, "icon.sys");
            D_005247CC = 2;
        } else if (ret == -1) {
            D_005247CC = 0;
            return -1;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        break;
    case 2:
        ret = MC_Delete(D_00537680);
        if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        if (ret != 0) {
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, "/");
            strcat(D_00537680, "user.ico");
            D_005247CC = 3;
        }
        break;
    case 3:
        ret = MC_Delete(D_00537680);
        if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        if (ret != 0) {
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, D_005382B0);
            D_005247CC = 4;
        }
        break;
    case 4:
        ret = MC_Delete(D_00537680);
        if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        if (ret != 0) {
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, "/");
            strcat(D_00537680, "pad.bin");
            D_005247CC = 5;
        }
        break;
    case 5:
        ret = MC_Delete(D_00537680);
        if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        if (ret != 0) {
            D_005247CC = 6;
        }
        break;
    case 6:
        ret = MC_Delete(D_005382B0);
        if (ret == 1) {
            D_005247CC = 7;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 7:
        ret = MC_MkDir(D_005382B0);
        if (ret == 1) {
            D_005247CC = 8;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 8:
        memset(&D_00537700, 0, 0x3C4);
        strcpy(D_00537700.Head, "PS2D");
        strcpy(D_00537700.TitleName, "\x82\x6C\x82\x72\x81\x40\x82\x72\x82\x60\x82\x66\x82\x60");
        strcat(D_00537700.TitleName, "\x82\x65\x82\x68\x82\x6B\x82\x64\x81\x40\x81\x6D");
        strcat(D_00537700.TitleName, digits[(D_005376C0 + 1) / 10]);
        strcat(D_00537700.TitleName, digits[(D_005376C0 + 1) % 10]);
        strcat(D_00537700.TitleName, "\x81\x6E\x81\x40");
        if ((u8)(GAME_SYS_WORK->playHour / 10) != 0) {
            strcat(D_00537700.TitleName, digits[GAME_SYS_WORK->playHour / 10]);
        }
        strcat(D_00537700.TitleName, digits[GAME_SYS_WORK->playHour % 10]);
        strcat(D_00537700.TitleName, "\x81\x46");
        strcat(D_00537700.TitleName, digits[GAME_SYS_WORK->playMinute / 10]);
        strcat(D_00537700.TitleName, digits[GAME_SYS_WORK->playMinute % 10]);
        D_00537700.OffsLF = 0xE;
        D_00537700.TransRate = 0x60;
        memcpy(D_00537700.BgColor, bgColor, sizeof(bgColor));
        memcpy(D_00537700.LightDir, lightDir, sizeof(lightDir));
        memcpy(D_00537700.LightColor, lightColor, sizeof(lightColor));
        memcpy(D_00537700.Ambient, ambient, sizeof(ambient));
        strcpy(D_00537700.FnameView, "user.ico");
        strcpy(D_00537700.FnameCopy, "user.ico");
        strcpy(D_00537700.FnameDel, "user.ico");
        strcpy(D_00537680, D_005382B0);
        strcat(D_00537680, "/");
        strcat(D_00537680, "icon.sys");
        D_005247CC = 9;
        break;
    case 9:
        ret = MC_GetDir(D_00537680, 1, D_00537240);
        if (ret == 1) {
            D_005247CC = 0xA;
        } else if (ret == -4 || ret == -3) {
            D_005247CC = 0xB;
        } else if (ret == -1) {
            D_005247CC = 0;
            return -1;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        break;
    case 10:
        ret = MC_Delete(D_00537680);
        if (ret == 1) {
            D_005247CC = 0xB;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 11:
        ret = MC_Write(D_00537680, (u8 *)&D_00537700, 0x3C4);
        if (ret == 1) {
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, "/");
            strcat(D_00537680, "user.ico");
            D_005247CC = 0xC;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 12:
        ret = MC_GetDir(D_00537680, 1, D_00537240);
        if (ret == 1) {
            D_005247CC = 0xD;
        } else if (ret == -4 || ret == -3) {
            D_005247CC = 0xE;
        } else if (ret == -1) {
            D_005247CC = 0;
            return -1;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        break;
    case 13:
        ret = MC_Delete(D_00537680);
        if (ret == 1) {
            D_005247CC = 0xE;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 14:
        handle = FIFO_GetHandle(DISC_GetFifoId(0x648A));
        ret = MC_Write(D_00537680, data = FIFO_GetAddress(handle), 0x6A96);
        if (ret == 1) {
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, D_005382B0);
            D_005247CC = 0xF;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 15:
        ret = MC_GetDir(D_00537680, 1, D_00537240);
        if (ret == 1) {
            D_005247CC = 0x10;
        } else if (ret == -4 || ret == -3) {
            D_005247CC = 0x11;
        } else if (ret == -1) {
            D_005247CC = 0;
            return -1;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        break;
    case 16:
        ret = MC_Delete(D_00537680);
        if (ret == 1) {
            D_005247CC = 0x11;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 17:
        handle = FIFO_GetHandle(0xD837);
        ret = MC_Write(D_00537680, data = FIFO_GetAddress(handle), 0xF200);
        if (ret == 1) {
            D_00538280.unk0 = *(u8 *)0x01FDE88E;
            strcpy(D_00538280.unk1, (char *)0x01FDE880);
            strcpy(D_00538280.unkF, (char *)0x01FDEDA8);
            D_00538280.unk21 = GAME_SYS_WORK->playHour;
            D_00538280.unk22 = GAME_SYS_WORK->playMinute;
            D_00538280.unk23 = GAME_SYS_WORK->playSecond;
            D_00538280.unk26 = arg2;
            D_00538280.unk24 = arg1;
            sceCdReadClock(&clock);
            D_00538280.unk28 = clock.year;
            D_00538280.unk29 = clock.month;
            D_00538280.unk2A = clock.day;
            D_00538280.unk2B = clock.hour;
            D_00538280.unk2C = clock.minute;
            D_00538280.unk2D = clock.second;
            strcpy(D_00537680, D_005382B0);
            strcat(D_00537680, "/");
            strcat(D_00537680, "pad.bin");
            D_005247CC = 0x12;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 18:
        ret = MC_GetDir(D_00537680, 1, D_00537240);
        if (ret == 1) {
            D_005247CC = 0x13;
        } else if (ret == -4 || ret == -3) {
            D_005247CC = 0x14;
        } else if (ret == -1) {
            D_005247CC = 0;
            return -1;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        }
        break;
    case 19:
        ret = MC_Delete(D_00537680);
        if (ret == 1) {
            D_005247CC = 0x14;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    case 20:
        ret = MC_Write(D_00537680, (u8 *)&D_00538280, 0x400);
        if (ret == 1) {
            D_005247CC = 0;
            return 1;
        } else if (ret == -2) {
            D_005247CC = 0;
            return -2;
        } else if (ret != 0) {
            D_005247CC = 0;
            return -1;
        }
        break;
    }
    return 0;
}
