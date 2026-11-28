#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 *func_0051C1F8(void *data, s32 index);
extern char *strcpy(char *dst, const char *src);
extern void GLB_SetCharaUnitStatus(GlbCharaUnit *unit);
/* code */
/* Unpacks table 9 of the global data file (270 named records of 0x70 bytes). */
void func_0051B228(void *data)
{
    u8 *src;
    s32 i;
    s32 j;

    src = func_0051C1F8(data, 9);
    for (i = 0; i < 270; i++) {
        strcpy((char *)&GLB_DATA->unk144C8[i].unk0, (char *)src);
        src += 0xE;
        GLB_DATA->unk144C8[i].unkE = *src;
        src += 2;
        GLB_DATA->unk144C8[i].unk10[0] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk144C8[i].unk10[1] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk144C8[i].unk10[2] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk144C8[i].unk10[3] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk144C8[i].unk10[4] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk144C8[i].unk10[5] = *(u16 *)src;
        src += 2;
        for (j = 0; j < 28; j++) {
            GLB_DATA->unk144C8[i].unk1C[j] = *(u16 *)src;
            src += 2;
        }
        for (j = 0; j < 14; j++) {
            GLB_DATA->unk144C8[i].unk54[j] = *(u16 *)src;
            src += 2;
        }
    }
}
