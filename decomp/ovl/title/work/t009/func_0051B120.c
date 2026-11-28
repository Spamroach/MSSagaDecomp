#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 *func_0051C1F8(void *data, s32 index);
extern char *strcpy(char *dst, const char *src);
extern void GLB_SetCharaUnitStatus(GlbCharaUnit *unit);
/* code */
/* Copies table 7 of the global data file (111 records of 0x23 bytes). */
void func_0051B120(void *data)
{
    GlbRec12024 *src;
    s32 i;

    src = (GlbRec12024 *)func_0051C1F8(data, 7);
    for (i = 0; i < 111; i++) {
        GLB_DATA->unk12024[i] = *src++;
    }
}
