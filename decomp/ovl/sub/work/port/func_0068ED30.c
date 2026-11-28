#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct GlbItemBox { s32 unk0; u16 id[983]; s8 count[983]; } GlbItemBox;
#define GLB_ITEM_BOX ((GlbItemBox *)0x01FDD000)
/* code */
/* Copies count ids into the item box id list starting at index. */
void func_0068ED30(u16 *src, s32 index, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++) {
        GLB_ITEM_BOX->id[index + i] = src[i];
    }
}
