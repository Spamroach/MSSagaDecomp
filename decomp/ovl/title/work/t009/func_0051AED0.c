#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 *func_0051C1F8(void *data, s32 index);
extern char *strcpy(char *dst, const char *src);
extern void GLB_SetCharaUnitStatus(GlbCharaUnit *unit);
/* code */
/* Unpacks table 4 of the global data file into the equipment records. */
void func_0051AED0(void *data)
{
    u8 *src;
    s32 i;

    src = func_0051C1F8(data, 4);
    for (i = 0; i < 440; i++) {
        GLB_DATA->unkBFA8[i].unk0 = *src;
        src += 2;
        GLB_DATA->unkBFA8[i].unk2 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkBFA8[i].unk4 = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk5 = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk6 = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk7 = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk8 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkBFA8[i].unkA = *(u16 *)src;
        src += 2;
        GLB_DATA->unkBFA8[i].unkC = *(u16 *)src;
        src += 2;
        GLB_DATA->unkBFA8[i].unkE = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unkF = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk10 = *(s32 *)src;
        src += 4;
        GLB_DATA->unkBFA8[i].unk14 = *src;
        src += 2;
        GLB_DATA->unkBFA8[i].unk16 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkBFA8[i].unk18 = *(u16 *)src;
        src += 2;
        GLB_DATA->unkBFA8[i].unk1A = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk1B = *src;
        src += 1;
        GLB_DATA->unkBFA8[i].unk1C = *src;
        src += 4;
    }
}
