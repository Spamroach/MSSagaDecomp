#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
/* code */
/* Returns the address of entry "index" of a packed file (offset table at +0xC, low 2 bits masked). */
u8 *func_0052CC48(u8 *pack, u8 index)
{
    return pack + (*(u32 *)(index * 4 + pack + 0xC) >> 2) * 4;
}
