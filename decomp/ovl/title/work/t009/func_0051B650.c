#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 *func_0051C1F8(void *data, s32 index);
extern char *strcpy(char *dst, const char *src);
extern void GLB_SetCharaUnitStatus(GlbCharaUnit *unit);
/* code */
/* Recalculates the unit status of all 11 character records. */
void func_0051B650(void)
{
    s32 i;

    for (i = 0; i < 11; i++) {
        GLB_SetCharaUnitStatus((GlbCharaUnit *)&GLB_DATA->unk1DA8[i]);
    }
}
