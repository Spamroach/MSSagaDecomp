#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 *func_0051C1F8(void *data, s32 index);
extern char *strcpy(char *dst, const char *src);
/* code */
/* Copies section 2 of the global data file (the item table) into the game data. */
void func_0051ADA8(void *data)
{
    u8 *src = func_0051C1F8(data, 2);
    s32 i;

    for (i = 0; i < 983; i++) {
        strcpy((char *)&GLB_DATA->unk22FC[i].unk0, (char *)src);
        src += 0x1E;
        GLB_DATA->unk22FC[i].unk1E = *src;
        src++;
        GLB_DATA->unk22FC[i].unk1F = *src;
        src++;
        GLB_DATA->unk22FC[i].unk20 = *(u16 *)src;
        src += 4;
        GLB_DATA->unk22FC[i].unk24 = *(s32 *)src;
        src += 4;
    }
}
