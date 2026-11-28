#include "common.h"
#include "game_decls.h"
/* decls */
extern void (*D_004F1074)(s32 mode, void *data);
/* code */
/* DMA callback of the blur effect: passes the blur task's data at offset 0x14 to the hook in D_004F1074. */
void func_001055F8(void)
{
    D_004F1074(2, D_0028589C->state + 0x14);
}
