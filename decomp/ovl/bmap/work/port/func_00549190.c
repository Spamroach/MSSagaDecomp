#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_00632760[16];
/* code */
/* Marks all 16 save file entries as unused (slot 0xFF). */
void func_00549190(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        D_00632760[i].slot = 0xFF;
    }
}
