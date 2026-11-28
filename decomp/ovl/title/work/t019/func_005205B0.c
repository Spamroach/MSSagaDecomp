#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_005453E0[16];
typedef struct SlFileHead { u8 unk0; char unk1[0xE]; char unkF[0x12]; u8 unk21; u8 unk22; u8 pad23; u8 unk24; u8 pad25; s16 unk26; u8 unk28; u8 unk29; u8 unk2A; u8 unk2B; u8 unk2C; u8 unk2D; } SlFileHead;
extern SlFileHead D_00545100[];
typedef struct SlMcDate { u8 resv; u8 sec; u8 min; u8 hour; u8 day; u8 month; u16 year; } SlMcDate;
typedef struct SlMcDirEntry { SlMcDate created; SlMcDate modified; u32 size; u16 attr; u16 unk16; u32 unk18; u32 unk1C; char name[0x20]; } SlMcDirEntry;
extern s32 D_0052FEF8;
extern SlMcDirEntry D_00543F80[16];
extern SlMcDirEntry D_00544380[6];
extern u8 D_00544780[0x40];
extern s32 D_005447C0;
extern char D_005458B0[0x40];
extern u8 D_005458F0;
extern void func_00520540(void);
extern void func_00520578(void);
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);
/* code */
/* Save file list state machine: finds the save directories on the memory card, checks the files of each
   one and reads its header. Returns 0 while busy, 1 when done and -1 when there is no card. */
s32 func_005205B0(void)
{
    s32 ret;
    s32 i;
    s32 blocks;
    s32 count;
    s32 slot;
    char *name;

    switch (D_0052FEF8) {
    case 0:
        func_00520540();
        func_00520578();
        D_005458F0 = 0;
        strcpy(D_005458B0, "/BASLUS-21270G*");
        D_0052FEF8 = 1;
        break;
    case 1:
        ret = MC_GetDir(D_005458B0, 0x10, D_00543F80);
        if (ret > 0) {
            D_005458F0 = ret;
            for (i = 0; i < D_005458F0; i++) {
                strcpy(D_005453E0[i].path, "/");
                strcat(D_005453E0[i].path, D_00543F80[i].name);
                D_005453E0[i].year = D_00543F80[i].modified.year;
                D_005453E0[i].month = D_00543F80[i].modified.month;
                D_005453E0[i].day = D_00543F80[i].modified.day;
                D_005453E0[i].hour = D_00543F80[i].modified.hour;
                D_005453E0[i].min = D_00543F80[i].modified.min;
                D_005453E0[i].sec = D_00543F80[i].modified.sec;
                D_005453E0[i].slot = slot; /* not set yet here in the original either; case 2 fills it in */
            }
            D_005447C0 = 0;
            D_0052FEF8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_0052FEF8 = 0;
            return 1;
        } else if (ret == -2 || ret == -1) {
            D_0052FEF8 = 0;
            return -1;
        }
        break;
    case 2:
        strcpy((char *)D_00544780, D_005453E0[D_005447C0].path);
        strcat((char *)D_00544780, "/*");
        slot = (D_00544780[0x10] - '0') * 10 + (D_00544780[0x11] - '0');
        D_0052FEF8 = 3;
        D_005453E0[D_005447C0].slot = slot;
        break;
    case 3:
        ret = MC_GetDir((char *)D_00544780, 6, D_00544380);
        if (ret > 0) {
            blocks = 0;
            for (i = 0; i < ret; i++) {
                blocks += (D_00544380[i].size + 0x3FF) >> 10;
            }
            blocks += (ret - 1) / 2;
            blocks += 2;
            if (blocks != 0x5E) {
                D_00545100[D_005447C0].unk0 = 0xFF;
                D_005447C0++;
                if (D_005447C0 >= D_005458F0) {
                    D_0052FEF8 = 0;
                    return 1;
                }
                D_0052FEF8 = 2;
            } else {
                count = 0;
                for (i = 0; i < ret; i++) {
                    name = D_00544380[i].name;
                    if (strncmp(name, "BASLUS-21270G", 13) == 0 && D_00544380[i].size == 0xF200) {
                        count++;
                    }
                    if (strncmp(name, "icon.sys", 8) == 0 && D_00544380[i].size == 0x3C4) {
                        count++;
                    }
                    if (strncmp(name, "pad.bin", 7) == 0 && D_00544380[i].size == 0x400) {
                        count++;
                    }
                    if (strncmp(name, "user.ico", 8) == 0 && D_00544380[i].size == 0x6A96) {
                        count++;
                    }
                }
                if (count == 4 && ret == 6) {
                    strcpy((char *)D_00544780, D_005453E0[D_005447C0].path);
                    strcat((char *)D_00544780, "/");
                    strcat((char *)D_00544780, "pad.bin");
                    D_0052FEF8 = 4;
                } else {
                    D_00545100[D_005447C0].unk0 = 0xFF;
                    D_005447C0++;
                    if (D_005447C0 >= D_005458F0) {
                        D_0052FEF8 = 0;
                        return 1;
                    }
                    D_0052FEF8 = 2;
                }
            }
        } else if (ret == -4 || ret == -3) {
            D_00545100[D_005447C0].unk0 = 0xFF;
            D_005447C0++;
            if (D_005447C0 >= D_005458F0) {
                D_0052FEF8 = 0;
                return 1;
            }
            D_0052FEF8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_0052FEF8 = 0;
            D_005458F0 = 0;
            return -1;
        }
        break;
    case 4:
        ret = MC_Read((char *)D_00544780, (u8 *)&D_00545100[D_005447C0], sizeof(SlFileHead));
        if (ret == 1) {
            D_005447C0++;
            if (D_005447C0 >= D_005458F0) {
                D_0052FEF8 = 0;
                return 1;
            }
            D_0052FEF8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_00545100[D_005447C0].unk0 = 0xFF;
            D_005447C0++;
            if (D_005447C0 >= D_005458F0) {
                D_0052FEF8 = 0;
                return 1;
            }
            D_0052FEF8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_0052FEF8 = 0;
            D_005458F0 = 0;
            return -1;
        }
        break;
    }
    return 0;
}
