#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_001218A0(u32 *dst, u32 reg, unsigned long data);
/* code */
/* Writes a GS register 0x51 (TRXPOS) packet entry from its five fields. */
void func_00121928(u32 *dst, u32 ssax, u32 ssay, u32 dsax, u32 dsay, u32 dir)
{
    func_001218A0(dst, 0x51, (unsigned long)ssax | ((unsigned long)ssay << 16) | ((unsigned long)dsax << 32) |
                                 ((unsigned long)dsay << 48) | ((unsigned long)dir << 59));
}
