#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern void func_0057A288(void);
typedef struct SlFileHead { u8 unk0; char unk1[0xE]; char unkF[0x12]; u8 unk21; u8 unk22; u8 unk23; u8 unk24; u8 pad25; s16 unk26; u8 unk28; u8 unk29; u8 unk2A; u8 unk2B; u8 unk2C; u8 unk2D; } SlFileHead;
extern char *strcat(char *dst, const char *src);
extern u8 D_006541F0;
typedef struct SlMcDate { u8 resv; u8 sec; u8 min; u8 hour; u8 day; u8 month; u16 year; } SlMcDate;
typedef struct SlMcDirEntry { SlMcDate created; SlMcDate modified; u32 size; u16 attr; u16 unk16; u32 unk18; u32 unk1C; char name[0x20]; } SlMcDirEntry;
extern SlMcDirEntry D_00652C80[6];
extern s32 D_006530C0;
extern u8 D_00653080[0x40];
extern SlFileHead D_00653A00[];
extern void func_0057A250(void);
extern s32 D_00593E28;
extern SlMcDirEntry D_00652880[16];
extern char *strcpy(char *dst, const char *src);
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_00653CE0[16];
extern char D_006541B0[0x40];
/* code */
/* Save file list state machine: finds the save directories on the memory card, checks the files of each
   one and reads its header. Returns 0 while busy, 1 when done and -1 when there is no card. */
s32 func_0057A2C0(void)
{
    s32 ret;
    s32 i;
    s32 blocks;
    s32 count;
    s32 slot;
    char *name;

    switch (D_00593E28) {
    case 0:
        func_0057A250();
        func_0057A288();
        D_006541F0 = 0;
        strcpy(D_006541B0, "/BASLUS-21270G*");
        D_00593E28 = 1;
        break;
    case 1:
        ret = MC_GetDir(D_006541B0, 0x10, D_00652880);
        if (ret > 0) {
            D_006541F0 = ret;
            for (i = 0; i < D_006541F0; i++) {
                strcpy(D_00653CE0[i].path, "/");
                strcat(D_00653CE0[i].path, D_00652880[i].name);
                D_00653CE0[i].year = D_00652880[i].modified.year;
                D_00653CE0[i].month = D_00652880[i].modified.month;
                D_00653CE0[i].day = D_00652880[i].modified.day;
                D_00653CE0[i].hour = D_00652880[i].modified.hour;
                D_00653CE0[i].min = D_00652880[i].modified.min;
                D_00653CE0[i].sec = D_00652880[i].modified.sec;
                D_00653CE0[i].slot = slot; /* not set yet here in the original either; case 2 fills it in */
            }
            D_006530C0 = 0;
            D_00593E28 = 2;
        } else if (ret == -4 || ret == -3) {
            D_00593E28 = 0;
            return 1;
        } else if (ret == -2 || ret == -1) {
            D_00593E28 = 0;
            return -1;
        }
        break;
    case 2:
        strcpy((char *)D_00653080, D_00653CE0[D_006530C0].path);
        strcat((char *)D_00653080, "/*");
        slot = (D_00653080[0x10] - '0') * 10 + (D_00653080[0x11] - '0');
        D_00593E28 = 3;
        D_00653CE0[D_006530C0].slot = slot;
        break;
    case 3:
        ret = MC_GetDir((char *)D_00653080, 6, D_00652C80);
        if (ret > 0) {
            blocks = 0;
            for (i = 0; i < ret; i++) {
                blocks += (D_00652C80[i].size + 0x3FF) >> 10;
            }
            blocks += (ret - 1) / 2;
            blocks += 2;
            if (blocks != 0x5E) {
                D_00653A00[D_006530C0].unk0 = 0xFF;
                D_006530C0++;
                if (D_006530C0 >= D_006541F0) {
                    D_00593E28 = 0;
                    return 1;
                }
                D_00593E28 = 2;
            } else {
                count = 0;
                for (i = 0; i < ret; i++) {
                    name = D_00652C80[i].name;
                    if (strncmp(name, "BASLUS-21270G", 13) == 0 && D_00652C80[i].size == 0xF200) {
                        count++;
                    }
                    if (strncmp(name, "icon.sys", 8) == 0 && D_00652C80[i].size == 0x3C4) {
                        count++;
                    }
                    if (strncmp(name, "pad.bin", 7) == 0 && D_00652C80[i].size == 0x400) {
                        count++;
                    }
                    if (strncmp(name, "user.ico", 8) == 0 && D_00652C80[i].size == 0x6A96) {
                        count++;
                    }
                }
                if (count == 4 && ret == 6) {
                    strcpy((char *)D_00653080, D_00653CE0[D_006530C0].path);
                    strcat((char *)D_00653080, "/");
                    strcat((char *)D_00653080, "pad.bin");
                    D_00593E28 = 4;
                } else {
                    D_00653A00[D_006530C0].unk0 = 0xFF;
                    D_006530C0++;
                    if (D_006530C0 >= D_006541F0) {
                        D_00593E28 = 0;
                        return 1;
                    }
                    D_00593E28 = 2;
                }
            }
        } else if (ret == -4 || ret == -3) {
            D_00653A00[D_006530C0].unk0 = 0xFF;
            D_006530C0++;
            if (D_006530C0 >= D_006541F0) {
                D_00593E28 = 0;
                return 1;
            }
            D_00593E28 = 2;
        } else if (ret == -2 || ret == -1) {
            D_00593E28 = 0;
            D_006541F0 = 0;
            return -1;
        }
        break;
    case 4:
        ret = MC_Read((char *)D_00653080, (u8 *)&D_00653A00[D_006530C0], sizeof(SlFileHead));
        if (ret == 1) {
            D_006530C0++;
            if (D_006530C0 >= D_006541F0) {
                D_00593E28 = 0;
                return 1;
            }
            D_00593E28 = 2;
        } else if (ret == -4 || ret == -3) {
            D_00653A00[D_006530C0].unk0 = 0xFF;
            D_006530C0++;
            if (D_006530C0 >= D_006541F0) {
                D_00593E28 = 0;
                return 1;
            }
            D_00593E28 = 2;
        } else if (ret == -2 || ret == -1) {
            D_00593E28 = 0;
            D_006541F0 = 0;
            return -1;
        }
        break;
    }
    return 0;
}
