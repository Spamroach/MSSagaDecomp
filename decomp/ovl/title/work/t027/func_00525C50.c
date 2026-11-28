#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_005453E0[16];
typedef struct SlSaveHeader { u8 unk0; u8 pad1[0x2B]; s16 unk2C; } SlSaveHeader;
extern SlSaveHeader D_00545100[16];
/* code */
/* Returns the index of the valid save file with the newest time stamp. */
s32 func_00525C50(void)
{
    s32 newest;
    s32 i;

    newest = 0;
    for (i = 1; i < 16; i++) {
        if (D_005453E0[i].slot == 0xFF) {
            continue;
        }
        if (D_00545100[i].unk0 == 0xFF) {
            continue;
        }
        if (D_005453E0[newest].year < D_005453E0[i].year) {
            newest = i;
        } else if (D_005453E0[newest].year == D_005453E0[i].year) {
            if (D_005453E0[newest].month < D_005453E0[i].month) {
                newest = i;
            } else if (D_005453E0[newest].month == D_005453E0[i].month) {
                if (D_005453E0[newest].day < D_005453E0[i].day) {
                    newest = i;
                } else if (D_005453E0[newest].day == D_005453E0[i].day) {
                    if (D_005453E0[newest].hour < D_005453E0[i].hour) {
                        newest = i;
                    } else if (D_005453E0[newest].hour == D_005453E0[i].hour) {
                        if (D_005453E0[newest].min < D_005453E0[i].min) {
                            newest = i;
                        } else if (D_005453E0[newest].min == D_005453E0[i].min) {
                            if (D_005453E0[newest].sec < D_005453E0[i].sec) {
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
