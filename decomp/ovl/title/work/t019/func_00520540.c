#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_005453E0[16];
/* code */
/* Marks all 16 save file entries as unused (slot 0xFF). */
void func_00520540(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        D_005453E0[i].slot = 0xFF;
    }
}
