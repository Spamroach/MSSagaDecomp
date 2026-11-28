#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 *func_0051C1F8(void *data, s32 index);
extern char *strcpy(char *dst, const char *src);
extern void GLB_SetCharaUnitStatus(GlbCharaUnit *unit);
/* code */
/* Copies table 6 of the global data file (70 records of 0x22 bytes). */
void func_0051B090(void *data)
{
    GlbRec116D8 *src;
    s32 i;

    src = (GlbRec116D8 *)func_0051C1F8(data, 6);
    for (i = 0; i < 70; i++) {
        GLB_DATA->unk116D8[i] = *src++;
    }
}
