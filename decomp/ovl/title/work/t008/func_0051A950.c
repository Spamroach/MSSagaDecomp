#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 *func_0051C1F8(void *data, s32 index);
extern char *strcpy(char *dst, const char *src);
/* code */
/* Copies section 0 of the global data file (the 11 player MS records) into the game data. */
void func_0051A950(void *data)
{
    u8 *src = func_0051C1F8(data, 0);
    s32 i;
    s32 j;

    for (i = 0; i < 11; i++) {
        strcpy((char *)&GLB_DATA->unk1880[i].unk0, (char *)src);
        src += 0xE;
        GLB_DATA->unk1880[i].unkE = *src;
        src++;
        GLB_DATA->unk1880[i].unkF = *src;
        src++;
        GLB_DATA->unk1880[i].unk10 = *(s32 *)src;
        src += 4;
        GLB_DATA->unk1880[i].unk14[0] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1880[i].unk14[1] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1880[i].unk14[2] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1880[i].unk14[3] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1880[i].unk14[4] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1880[i].unk14[5] = *(u16 *)src;
        src += 2;
        for (j = 0; j < 28; j++) {
            GLB_DATA->unk1880[i].unk20[j] = *(u16 *)src;
            src += 2;
        }
        for (j = 0; j < 14; j++) {
            GLB_DATA->unk1880[i].unk58[j] = *(u16 *)src;
            src += 2;
        }
        GLB_DATA->unk1880[i].unk74 = *src;
        src++;
        GLB_DATA->unk1880[i].unk75 = *src;
        src += 3;
    }
}
