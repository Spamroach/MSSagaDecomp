#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 *func_0051C1F8(void *data, s32 index);
extern char *strcpy(char *dst, const char *src);
extern void GLB_SetCharaUnitStatus(GlbCharaUnit *unit);
/* code */
/* Adds count to the stock of an item, registering it in the first free slot of the item list when it is new. */
void func_0051B6A0(u16 item, s16 count)
{
    s32 i;
    u16 slot;

    for (i = 0; i < 983; i++) {
        if (GLB_DATA->unk4[i] == item) {
            slot = GLB_DATA->unk4[i];
            break;
        }
        if (GLB_DATA->unk4[i] == 0xFFFF) {
            GLB_DATA->unk4[i] = item;
            slot = GLB_DATA->unk4[i];
            break;
        }
    }
    GLB_DATA->unk7B2[slot] += count;
}
