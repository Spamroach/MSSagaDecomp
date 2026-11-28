#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysDllBlock { struct SysDllBlock *prev; struct SysDllBlock *next; s32 used; s32 size; } SysDllBlock;
/* code */
/* Frees a DLL heap allocation, merging the block with free neighbours. */
void func_00106860(void *buf)
{
    SysDllBlock *block = (SysDllBlock *)((u8 *)buf - 0x80);

    if (block->prev->used == 0) {
        block->prev->next = block->next;
        block->next->prev = block->prev;
        block->prev->size += block->size;
        block = block->prev;
    }
    if (block->next->used == 0) {
        block->size += block->next->size;
        block->next->next->prev = block;
        block->next = block->next->next;
    }
    block->used = 0;
}
