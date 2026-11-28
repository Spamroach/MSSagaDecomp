#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern s32 D_005846B8;
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_006205E0[16];
extern char D_00620AB0[0x40];
typedef struct SlMcDate { u8 resv; u8 sec; u8 min; u8 hour; u8 day; u8 month; u16 year; } SlMcDate;
typedef struct SlMcDirEntry { SlMcDate created; SlMcDate modified; u32 size; u16 attr; u16 unk16; u32 unk18; u32 unk1C; char name[0x20]; } SlMcDirEntry;
extern SlMcDirEntry D_0061F180[16];
extern SlMcDirEntry D_0061F580[6];
extern s32 D_0061F9C0;
extern char *strcpy(char *dst, const char *src);
extern void func_00543D88(void);
typedef struct SlFileHead { u8 unk0; char unk1[0xE]; char unkF[0x12]; u8 unk21; u8 unk22; u8 unk23; u8 unk24; u8 pad25; s16 unk26; u8 unk28; u8 unk29; u8 unk2A; u8 unk2B; u8 unk2C; u8 unk2D; } SlFileHead;
extern u8 D_0061F980[0x40];
extern SlFileHead D_00620300[];
extern char *strcat(char *dst, const char *src);
extern void func_00543D50(void);
extern u8 D_00620AF0;
/* code */
/* Save file list state machine: finds the save directories on the memory card, checks the files of each
   one and reads its header. Returns 0 while busy, 1 when done and -1 when there is no card. */
s32 func_00543DC0(void)
{
    s32 ret;
    s32 i;
    s32 blocks;
    s32 count;
    s32 slot;
    char *name;

    switch (D_005846B8) {
    case 0:
        func_00543D50();
        func_00543D88();
        D_00620AF0 = 0;
        strcpy(D_00620AB0, "/BASLUS-21270G*");
        D_005846B8 = 1;
        break;
    case 1:
        ret = MC_GetDir(D_00620AB0, 0x10, D_0061F180);
        if (ret > 0) {
            D_00620AF0 = ret;
            for (i = 0; i < D_00620AF0; i++) {
                strcpy(D_006205E0[i].path, "/");
                strcat(D_006205E0[i].path, D_0061F180[i].name);
                D_006205E0[i].year = D_0061F180[i].modified.year;
                D_006205E0[i].month = D_0061F180[i].modified.month;
                D_006205E0[i].day = D_0061F180[i].modified.day;
                D_006205E0[i].hour = D_0061F180[i].modified.hour;
                D_006205E0[i].min = D_0061F180[i].modified.min;
                D_006205E0[i].sec = D_0061F180[i].modified.sec;
                D_006205E0[i].slot = slot; /* not set yet here in the original either; case 2 fills it in */
            }
            D_0061F9C0 = 0;
            D_005846B8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_005846B8 = 0;
            return 1;
        } else if (ret == -2 || ret == -1) {
            D_005846B8 = 0;
            return -1;
        }
        break;
    case 2:
        strcpy((char *)D_0061F980, D_006205E0[D_0061F9C0].path);
        strcat((char *)D_0061F980, "/*");
        slot = (D_0061F980[0x10] - '0') * 10 + (D_0061F980[0x11] - '0');
        D_005846B8 = 3;
        D_006205E0[D_0061F9C0].slot = slot;
        break;
    case 3:
        ret = MC_GetDir((char *)D_0061F980, 6, D_0061F580);
        if (ret > 0) {
            blocks = 0;
            for (i = 0; i < ret; i++) {
                blocks += (D_0061F580[i].size + 0x3FF) >> 10;
            }
            blocks += (ret - 1) / 2;
            blocks += 2;
            if (blocks != 0x5E) {
                D_00620300[D_0061F9C0].unk0 = 0xFF;
                D_0061F9C0++;
                if (D_0061F9C0 >= D_00620AF0) {
                    D_005846B8 = 0;
                    return 1;
                }
                D_005846B8 = 2;
            } else {
                count = 0;
                for (i = 0; i < ret; i++) {
                    name = D_0061F580[i].name;
                    if (strncmp(name, "BASLUS-21270G", 13) == 0 && D_0061F580[i].size == 0xF200) {
                        count++;
                    }
                    if (strncmp(name, "icon.sys", 8) == 0 && D_0061F580[i].size == 0x3C4) {
                        count++;
                    }
                    if (strncmp(name, "pad.bin", 7) == 0 && D_0061F580[i].size == 0x400) {
                        count++;
                    }
                    if (strncmp(name, "user.ico", 8) == 0 && D_0061F580[i].size == 0x6A96) {
                        count++;
                    }
                }
                if (count == 4 && ret == 6) {
                    strcpy((char *)D_0061F980, D_006205E0[D_0061F9C0].path);
                    strcat((char *)D_0061F980, "/");
                    strcat((char *)D_0061F980, "pad.bin");
                    D_005846B8 = 4;
                } else {
                    D_00620300[D_0061F9C0].unk0 = 0xFF;
                    D_0061F9C0++;
                    if (D_0061F9C0 >= D_00620AF0) {
                        D_005846B8 = 0;
                        return 1;
                    }
                    D_005846B8 = 2;
                }
            }
        } else if (ret == -4 || ret == -3) {
            D_00620300[D_0061F9C0].unk0 = 0xFF;
            D_0061F9C0++;
            if (D_0061F9C0 >= D_00620AF0) {
                D_005846B8 = 0;
                return 1;
            }
            D_005846B8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_005846B8 = 0;
            D_00620AF0 = 0;
            return -1;
        }
        break;
    case 4:
        ret = MC_Read((char *)D_0061F980, (u8 *)&D_00620300[D_0061F9C0], sizeof(SlFileHead));
        if (ret == 1) {
            D_0061F9C0++;
            if (D_0061F9C0 >= D_00620AF0) {
                D_005846B8 = 0;
                return 1;
            }
            D_005846B8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_00620300[D_0061F9C0].unk0 = 0xFF;
            D_0061F9C0++;
            if (D_0061F9C0 >= D_00620AF0) {
                D_005846B8 = 0;
                return 1;
            }
            D_005846B8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_005846B8 = 0;
            D_00620AF0 = 0;
            return -1;
        }
        break;
    }
    return 0;
}
