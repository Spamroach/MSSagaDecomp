#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 *func_0051C1F8(void *data, s32 index);
extern char *strcpy(char *dst, const char *src);
extern void GLB_SetCharaUnitStatus(GlbCharaUnit *unit);
/* code */
/* Unpacks table 5 of the global data file into the weapon records. */
void func_0051AFE0(void *data)
{
    u8 *src;
    s32 i;

    src = func_0051C1F8(data, 5);
    for (i = 0; i < 412; i++) {
        GLB_DATA->unkF6A8[i].unk0 = *src;
        src += 1;
        GLB_DATA->unkF6A8[i].unk1 = *src;
        src += 1;
        GLB_DATA->unkF6A8[i].unk2 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkF6A8[i].unk4 = *src;
        src += 2;
        GLB_DATA->unkF6A8[i].unk6 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkF6A8[i].unk8 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkF6A8[i].unkA = *(u16 *)src;
        src += 2;
        GLB_DATA->unkF6A8[i].unkC = *(u16 *)src;
        src += 2;
        GLB_DATA->unkF6A8[i].unkE = *(u16 *)src;
        src += 2;
        GLB_DATA->unkF6A8[i].unk10 = *(s32 *)src;
        src += 4;
    }
}
