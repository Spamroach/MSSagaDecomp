#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapListNode { s32 unk0; s32 prev; s32 next; } FmapListNode;
extern void *func_00533FF8(s32 handle);
/* code */
/* Unlinks element `handle` from the doubly linked list `*list`. */
void func_005340C8(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_00533FF8(handle);
    if (node->prev != 0) {
        ((FmapListNode *)func_00533FF8(node->prev))->next = node->next;
    } else {
        *list = node->next;
    }
    if (node->next != 0) {
        ((FmapListNode *)func_00533FF8(node->next))->prev = node->prev;
    }
}
