#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapListNode { s32 unk0; s32 prev; s32 next; } FmapListNode;
extern void *func_0053CB50(s32 handle);
/* code */
s32 func_0053CB98(s32 handle)
{
    return ((FmapListNode *)func_0053CB50(handle))->next;
}
