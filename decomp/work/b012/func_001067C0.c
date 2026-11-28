#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysDllBlock { struct SysDllBlock *prev; struct SysDllBlock *next; s32 used; s32 size; } SysDllBlock;
extern SysDllBlock D_003CAB68;
/* code */
/* Allocates size bytes (rounded to 128, plus a 128-byte header) from the DLL heap, first fit; NULL if full. */
void *func_001067C0(s32 size)
{
    SysDllBlock *block;
    SysDllBlock *rest;
    s32 need;

    size = (size + 0x7F) & ~0x7F;
    need = size + 0x80;
    for (block = D_003CAB68.next; block != &D_003CAB68; block = block->next) {
        if (block->used == 0 && block->size >= need) {
            if (block->size - need >= 0x80) {
                rest = (SysDllBlock *)((u8 *)block + need);
                rest->used = 0;
                rest->size = block->size - need;
                block->size = need;
                block->used = 1;
                block->next->prev = rest;
                rest->next = block->next;
                rest->prev = block;
                block->next = rest;
            } else {
                block->used = 1;
            }
            return (u8 *)block + 0x80;
        }
    }
    return NULL;
}
