#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapListNode { s32 unk0; s32 prev; s32 next; } FmapListNode;
extern void *func_00533FF8(s32 handle);
/* code */
/* Inserts element `handle` at the head of the doubly linked list `*list`. */
void func_00534060(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_00533FF8(handle);
    if (*list != 0) {
        ((FmapListNode *)func_00533FF8(*list))->prev = handle;
    }
    node->prev = 0;
    node->next = *list;
    *list = handle;
}
