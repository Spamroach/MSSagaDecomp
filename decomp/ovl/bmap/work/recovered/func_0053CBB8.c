#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapListNode { s32 unk0; s32 prev; s32 next; } FmapListNode;
extern void *func_0053CB50(s32 handle);
/* code */
void func_0053CBB8(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_0053CB50(handle);
    if (*list != 0) {
        ((FmapListNode *)func_0053CB50(*list))->prev = handle;
    }
    node->prev = 0;
    node->next = *list;
    *list = handle;
}
