#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapListNode { s32 unk0; s32 prev; s32 next; } FmapListNode;
extern void *func_00533FF8(s32 handle);
/* code */
/* Returns the handle of the next element after `handle`. */
s32 func_00534040(s32 handle)
{
    return ((FmapListNode *)func_00533FF8(handle))->next;
}
