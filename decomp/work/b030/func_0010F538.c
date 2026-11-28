#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SysMemBlock { struct SysMemBlock *prev; struct SysMemBlock *next; void *owner; s32 size; } SysMemBlock;
extern SysMemBlock D_00438BE0;
extern SysMemBlock D_00438C00;
/* code */
/* Initializes the task heap: a sentinel block plus one free 0x2000-byte block, linked in a ring. */
void func_0010F538(void)
{
    D_00438C00.prev = &D_00438BE0;
    D_00438C00.size = 0x2000;
    D_00438C00.next = &D_00438BE0;
    D_00438C00.owner = 0;
    D_00438BE0.size = 0x10;
    D_00438BE0.next = &D_00438C00;
    D_00438BE0.prev = &D_00438C00;
    D_00438BE0.owner = (void *)0xFFFFFFFF;
}
