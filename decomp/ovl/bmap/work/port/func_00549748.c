#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct SlFileHead { u8 unk0; char unk1[0xE]; char unkF[0x12]; u8 unk21; u8 unk22; u8 unk23; u8 unk24; u8 pad25; s16 unk26; u8 unk28; u8 unk29; u8 unk2A; u8 unk2B; u8 unk2C; u8 unk2D; } SlFileHead;
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_00632760[16];
extern SlFileHead D_00632480[];
/* code */
/* Sorts the save file entries and their headers by save slot number; unused slots become empty. */
void func_00549748(void)
{
    SlSaveFileEntry entries[16];
    SlFileHead headers[16];
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        entries[i].slot = 0xFF;
        headers[i].unk0 = 0xFE;
    }
    /* i is the save slot here, j the directory index */
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            if (D_00632760[j].slot == i) {
                entries[i] = D_00632760[j];
                headers[i] = D_00632480[j];
            }
        }
    }
    for (i = 0; i < 16; i++) {
        D_00632760[i] = entries[i];
        D_00632480[i] = headers[i];
    }
}
