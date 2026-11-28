#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_00129070(void);
/* code */
/* Copies size bytes from src to dst through scratchpad RAM, 16KB at a time, using the toSPR/fromSPR DMA channels. */
void func_00129098(s32 dst, s32 src, s32 size)
{
    u32 qwc;

    qwc = (u32)size >> 4;
    while (qwc > 0x400) {
        *(volatile u32 *)0x1000E020 = 0xFFFFFC00;
        *(volatile u32 *)0x1000E010 = 0x200;
        qwc -= 0x400;
        *(volatile s32 *)0x1000D410 = src;
        src += 0x4000;
        *(volatile u32 *)0x1000D420 = 0x400;
        *(volatile u32 *)0x1000D480 = 0x70000000;
        *(volatile u32 *)0x1000E020 |= 0x200;
        *(volatile u32 *)0x1000D400 = 0x101;
        func_00129070();
        *(volatile u32 *)0x1000E020 = 0xFFFFFC00;
        *(volatile u32 *)0x1000E010 = 0x100;
        *(volatile s32 *)0x1000D010 = dst;
        *(volatile u32 *)0x1000D020 = 0x400;
        *(volatile u32 *)0x1000D080 = 0x70000000;
        dst += 0x4000;
        *(volatile u32 *)0x1000E020 |= 0x100;
        *(volatile u32 *)0x1000D000 = 0x100;
        func_00129070();
    }
    *(volatile u32 *)0x1000E020 = 0xFFFFFC00;
    *(volatile u32 *)0x1000E010 = 0x200;
    *(volatile s32 *)0x1000D410 = src;
    *(volatile u32 *)0x1000D420 = qwc;
    *(volatile u32 *)0x1000D480 = 0x70000000;
    *(volatile u32 *)0x1000E020 |= 0x200;
    *(volatile u32 *)0x1000D400 = 0x101;
    func_00129070();
    *(volatile u32 *)0x1000E020 = 0xFFFFFC00;
    *(volatile u32 *)0x1000E010 = 0x100;
    *(volatile s32 *)0x1000D010 = dst;
    *(volatile u32 *)0x1000D020 = qwc;
    *(volatile u32 *)0x1000D080 = 0x70000000;
    *(volatile u32 *)0x1000E020 |= 0x100;
    *(volatile u32 *)0x1000D000 = 0x100;
    func_00129070();
}
