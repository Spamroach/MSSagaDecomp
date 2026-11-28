#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_005491C8(void);
typedef struct SlMcDate { u8 resv; u8 sec; u8 min; u8 hour; u8 day; u8 month; u16 year; } SlMcDate;
typedef struct SlMcDirEntry { SlMcDate created; SlMcDate modified; u32 size; u16 attr; u16 unk16; u32 unk18; u32 unk1C; char name[0x20]; } SlMcDirEntry;
extern SlMcDirEntry D_00631300[16];
extern SlMcDirEntry D_00631700[6];
typedef struct SlFileHead { u8 unk0; char unk1[0xE]; char unkF[0x12]; u8 unk21; u8 unk22; u8 unk23; u8 unk24; u8 pad25; s16 unk26; u8 unk28; u8 unk29; u8 unk2A; u8 unk2B; u8 unk2C; u8 unk2D; } SlFileHead;
extern void func_00549190(void);
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_00632760[16];
extern char D_00632C30[0x40];
extern u8 D_00631B00[0x40];
extern u8 D_00632C70;
extern char *strcpy(char *dst, const char *src);
extern s32 D_005937F8;
extern s32 D_00631B40;
extern char *strcat(char *dst, const char *src);
extern SlFileHead D_00632480[];
/* code */
/* Save file list state machine: finds the save directories on the memory card, checks the files of each
   one and reads its header. Returns 0 while busy, 1 when done and -1 when there is no card. */
s32 func_00549200(void)
{
    s32 ret;
    s32 i;
    s32 blocks;
    s32 count;
    s32 slot;
    char *name;

    switch (D_005937F8) {
    case 0:
        func_00549190();
        func_005491C8();
        D_00632C70 = 0;
        strcpy(D_00632C30, "/BASLUS-21270G*");
        D_005937F8 = 1;
        break;
    case 1:
        ret = MC_GetDir(D_00632C30, 0x10, D_00631300);
        if (ret > 0) {
            D_00632C70 = ret;
            for (i = 0; i < D_00632C70; i++) {
                strcpy(D_00632760[i].path, "/");
                strcat(D_00632760[i].path, D_00631300[i].name);
                D_00632760[i].year = D_00631300[i].modified.year;
                D_00632760[i].month = D_00631300[i].modified.month;
                D_00632760[i].day = D_00631300[i].modified.day;
                D_00632760[i].hour = D_00631300[i].modified.hour;
                D_00632760[i].min = D_00631300[i].modified.min;
                D_00632760[i].sec = D_00631300[i].modified.sec;
                D_00632760[i].slot = slot; /* not set yet here in the original either; case 2 fills it in */
            }
            D_00631B40 = 0;
            D_005937F8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_005937F8 = 0;
            return 1;
        } else if (ret == -2 || ret == -1) {
            D_005937F8 = 0;
            return -1;
        }
        break;
    case 2:
        strcpy((char *)D_00631B00, D_00632760[D_00631B40].path);
        strcat((char *)D_00631B00, "/*");
        slot = (D_00631B00[0x10] - '0') * 10 + (D_00631B00[0x11] - '0');
        D_005937F8 = 3;
        D_00632760[D_00631B40].slot = slot;
        break;
    case 3:
        ret = MC_GetDir((char *)D_00631B00, 6, D_00631700);
        if (ret > 0) {
            blocks = 0;
            for (i = 0; i < ret; i++) {
                blocks += (D_00631700[i].size + 0x3FF) >> 10;
            }
            blocks += (ret - 1) / 2;
            blocks += 2;
            if (blocks != 0x5E) {
                D_00632480[D_00631B40].unk0 = 0xFF;
                D_00631B40++;
                if (D_00631B40 >= D_00632C70) {
                    D_005937F8 = 0;
                    return 1;
                }
                D_005937F8 = 2;
            } else {
                count = 0;
                for (i = 0; i < ret; i++) {
                    name = D_00631700[i].name;
                    if (strncmp(name, "BASLUS-21270G", 13) == 0 && D_00631700[i].size == 0xF200) {
                        count++;
                    }
                    if (strncmp(name, "icon.sys", 8) == 0 && D_00631700[i].size == 0x3C4) {
                        count++;
                    }
                    if (strncmp(name, "pad.bin", 7) == 0 && D_00631700[i].size == 0x400) {
                        count++;
                    }
                    if (strncmp(name, "user.ico", 8) == 0 && D_00631700[i].size == 0x6A96) {
                        count++;
                    }
                }
                if (count == 4 && ret == 6) {
                    strcpy((char *)D_00631B00, D_00632760[D_00631B40].path);
                    strcat((char *)D_00631B00, "/");
                    strcat((char *)D_00631B00, "pad.bin");
                    D_005937F8 = 4;
                } else {
                    D_00632480[D_00631B40].unk0 = 0xFF;
                    D_00631B40++;
                    if (D_00631B40 >= D_00632C70) {
                        D_005937F8 = 0;
                        return 1;
                    }
                    D_005937F8 = 2;
                }
            }
        } else if (ret == -4 || ret == -3) {
            D_00632480[D_00631B40].unk0 = 0xFF;
            D_00631B40++;
            if (D_00631B40 >= D_00632C70) {
                D_005937F8 = 0;
                return 1;
            }
            D_005937F8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_005937F8 = 0;
            D_00632C70 = 0;
            return -1;
        }
        break;
    case 4:
        ret = MC_Read((char *)D_00631B00, (u8 *)&D_00632480[D_00631B40], sizeof(SlFileHead));
        if (ret == 1) {
            D_00631B40++;
            if (D_00631B40 >= D_00632C70) {
                D_005937F8 = 0;
                return 1;
            }
            D_005937F8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_00632480[D_00631B40].unk0 = 0xFF;
            D_00631B40++;
            if (D_00631B40 >= D_00632C70) {
                D_005937F8 = 0;
                return 1;
            }
            D_005937F8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_005937F8 = 0;
            D_00632C70 = 0;
            return -1;
        }
        break;
    }
    return 0;
}
