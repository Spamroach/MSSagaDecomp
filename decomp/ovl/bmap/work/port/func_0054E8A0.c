#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_00632760[16];
typedef struct SlFileHead { u8 unk0; char unk1[0xE]; char unkF[0x12]; u8 unk21; u8 unk22; u8 unk23; u8 unk24; u8 pad25; s16 unk26; u8 unk28; u8 unk29; u8 unk2A; u8 unk2B; u8 unk2C; u8 unk2D; } SlFileHead;
extern SlFileHead D_00632480[];
/* code */
/* Returns the index of the valid save file with the newest time stamp. */
s32 func_0054E8A0(void)
{
    s32 newest;
    s32 i;

    newest = 0;
    for (i = 1; i < 16; i++) {
        if (D_00632760[i].slot == 0xFF) {
            continue;
        }
        if (D_00632480[i].unk0 == 0xFF) {
            continue;
        }
        if (D_00632760[newest].year < D_00632760[i].year) {
            newest = i;
        } else if (D_00632760[newest].year == D_00632760[i].year) {
            if (D_00632760[newest].month < D_00632760[i].month) {
                newest = i;
            } else if (D_00632760[newest].month == D_00632760[i].month) {
                if (D_00632760[newest].day < D_00632760[i].day) {
                    newest = i;
                } else if (D_00632760[newest].day == D_00632760[i].day) {
                    if (D_00632760[newest].hour < D_00632760[i].hour) {
                        newest = i;
                    } else if (D_00632760[newest].hour == D_00632760[i].hour) {
                        if (D_00632760[newest].min < D_00632760[i].min) {
                            newest = i;
                        } else if (D_00632760[newest].min == D_00632760[i].min) {
                            if (D_00632760[newest].sec < D_00632760[i].sec) {
                                newest = i;
                            }
                        }
                    }
                }
            }
        }
    }
    return newest;
}
