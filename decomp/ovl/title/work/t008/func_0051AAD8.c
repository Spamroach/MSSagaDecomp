#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 *func_0051C1F8(void *data, s32 index);
extern char *strcpy(char *dst, const char *src);
/* code */
/* Copies section 1 of the global data file (the 11 player character records) into the game data. */
void func_0051AAD8(void *data)
{
    u8 *src = func_0051C1F8(data, 1);
    s32 i;
    s32 j;

    for (i = 0; i < 11; i++) {
        strcpy((char *)&GLB_DATA->unk1DA8[i].unk0, (char *)src);
        src += 0x12;
        for (j = 0; j < 3; j++) {
            (&GLB_DATA->unk1DA8[i].unk12)[j] = *src;
            src++;
        }
        GLB_DATA->unk1DA8[i].unk15 = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk16[0] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk16[1] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk16[2] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk16[3] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk16[4] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk20 = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk21 = *src;
        src++;
        for (j = 0; j < 6; j++) {
            GLB_DATA->unk1DA8[i].unk22[j].type = *(u16 *)src;
            src += 2;
            GLB_DATA->unk1DA8[i].unk22[j].part = *(u16 *)src;
            src += 2;
        }
        for (j = 0; j < 6; j++) {
            GLB_DATA->unk1DA8[i].unk3A[j].type = *(u16 *)src;
            src += 2;
            GLB_DATA->unk1DA8[i].unk3A[j].part = *(u16 *)src;
            src += 2;
        }
        GLB_DATA->unk1DA8[i].unk52[0] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk52[1] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk52[2] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk52[3] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk52[4] = *(u16 *)src;
        src += 2;
        GLB_DATA->unk1DA8[i].unk52[5] = *(u16 *)src;
        src += 2;
        for (j = 0; j < 4; j++) {
            GLB_DATA->unk1DA8[i].unk52[j + 6] = *(u16 *)src;
            src += 2;
        }
        GLB_DATA->unk1DA8[i].unk66[0] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[1] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[2] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[3] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[4] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[5] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[6] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[7] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[8] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[9] = *src;
        src++;
        GLB_DATA->unk1DA8[i].unk66[10] = *src;
        src += 4;
        GLB_DATA->unk1DA8[i].unk74 = *(s32 *)src;
        src += 4;
        GLB_DATA->unk1DA8[i].unk78 = *(s32 *)src;
        src += 4;
    }
}
