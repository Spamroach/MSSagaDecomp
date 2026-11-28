#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern void *func_005232E0(void *data, u8 index);
/* code */
/* Returns the address of entry index of a packed file: the offset table starts at +0xC, offsets are rounded down to 4. */
void *func_005232E0(void *data, u8 index)
{
    return (u8 *)data + ((u32 *)data)[index + 3] / 4 * 4;
}
