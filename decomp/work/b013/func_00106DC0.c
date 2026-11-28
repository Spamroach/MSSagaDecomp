#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Returns the address of event number idx inside an event file (offset table at +0xC, word aligned). */
u8 *func_00106DC0(u8 *file, u8 idx)
{
    return file + (((u32 *)(file + 0xC))[idx] >> 2 << 2);
}
