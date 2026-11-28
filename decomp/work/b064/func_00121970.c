#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_001218A0(u32 *dst, u32 reg, unsigned long data);
/* code */
/* Writes a GS register 0x52 (TRXREG) packet entry from the transfer width and height. */
void func_00121970(u32 *dst, u32 width, u32 height)
{
    func_001218A0(dst, 0x52, ((unsigned long)height << 32) | (unsigned long)width);
}
