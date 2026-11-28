#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_006205E0[16];
typedef struct SlFileHead { u8 unk0; char unk1[0xE]; char unkF[0x12]; u8 unk21; u8 unk22; u8 unk23; u8 unk24; u8 pad25; s16 unk26; u8 unk28; u8 unk29; u8 unk2A; u8 unk2B; u8 unk2C; u8 unk2D; } SlFileHead;
extern SlFileHead D_00620300[];
/* code */
/* Returns the index of the valid save file with the newest time stamp. */
s32 func_00549460(void)
{
    s32 newest;
    s32 i;

    newest = 0;
    for (i = 1; i < 16; i++) {
        if (D_006205E0[i].slot == 0xFF) {
            continue;
        }
        if (D_00620300[i].unk0 == 0xFF) {
            continue;
        }
        if (D_006205E0[newest].year < D_006205E0[i].year) {
            newest = i;
        } else if (D_006205E0[newest].year == D_006205E0[i].year) {
            if (D_006205E0[newest].month < D_006205E0[i].month) {
                newest = i;
            } else if (D_006205E0[newest].month == D_006205E0[i].month) {
                if (D_006205E0[newest].day < D_006205E0[i].day) {
                    newest = i;
                } else if (D_006205E0[newest].day == D_006205E0[i].day) {
                    if (D_006205E0[newest].hour < D_006205E0[i].hour) {
                        newest = i;
                    } else if (D_006205E0[newest].hour == D_006205E0[i].hour) {
                        if (D_006205E0[newest].min < D_006205E0[i].min) {
                            newest = i;
                        } else if (D_006205E0[newest].min == D_006205E0[i].min) {
                            if (D_006205E0[newest].sec < D_006205E0[i].sec) {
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
