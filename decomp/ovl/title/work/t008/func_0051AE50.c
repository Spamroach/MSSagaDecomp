#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 *func_0051C1F8(void *data, s32 index);
/* code */
/* Copies section 3 of the global data file (131 six-byte records) into the game data. */
void func_0051AE50(void *data)
{
    u8 *src = func_0051C1F8(data, 3);
    s32 i;

    for (i = 0; i < 131; i++) {
        GLB_DATA->unkBC94[i].unk0 = *src;
        src++;
        GLB_DATA->unkBC94[i].unk1 = *src;
        src++;
        GLB_DATA->unkBC94[i].unk2 = *src;
        src++;
        GLB_DATA->unkBC94[i].unk3[0] = *src;
        src++;
        GLB_DATA->unkBC94[i].unk3[1] = *src;
        src++;
        GLB_DATA->unkBC94[i].unk5 = *src;
        src++;
    }
}
