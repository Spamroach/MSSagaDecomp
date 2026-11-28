#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 *func_0051C1F8(void *data, s32 index);
extern char *strcpy(char *dst, const char *src);
extern void GLB_SetCharaUnitStatus(GlbCharaUnit *unit);
/* code */
/* Copies table 8 of the global data file (270 records of 0x14 bytes). */
void func_0051B1B8(void *data)
{
    GlbRec12FB0 *src;
    s32 i;

    src = (GlbRec12FB0 *)func_0051C1F8(data, 8);
    for (i = 0; i < 270; i++) {
        GLB_DATA->unk12FB0[i] = *src++;
    }
}
