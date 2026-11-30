#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 tekiHenkanIdx[];
/* code */
/* Builds the table of enemy unit ids (6..10) whose enemy slot is in use, in slot order. */
void MakeTekiHenkanIdxTbl(void)
{
    s32 n;
    s32 i;

    n = 0;
    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F60[i].unk0 != 0xFFFF) {
            tekiHenkanIdx[n++] = i + 6;
        }
    }
}
