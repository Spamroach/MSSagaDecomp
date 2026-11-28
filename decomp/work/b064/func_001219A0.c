#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_001218A0(u32 *dst, u32 reg, unsigned long data);
/* code */
/* Writes a GS register 0x53 (TRXDIR) packet entry with the transfer direction. */
void func_001219A0(u32 *dst, u32 dir)
{
    func_001218A0(dst, 0x53, (unsigned long)dir);
}
