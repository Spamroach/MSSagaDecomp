#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysDllBlock { struct SysDllBlock *prev; struct SysDllBlock *next; s32 used; s32 size; } SysDllBlock;
extern SysDllBlock D_003CAB68;
/* code */
/* Sets up the DLL heap: one free block covering the whole buffer, linked to the list head. */
void func_00106788(SysDllBlock *buf, s32 size)
{
    buf->size = size;
    buf->used = 0;
    buf->next = &D_003CAB68;
    buf->prev = &D_003CAB68;
    D_003CAB68.used = 1;
    D_003CAB68.next = buf;
    D_003CAB68.prev = buf;
    D_003CAB68.size = 16;
}
