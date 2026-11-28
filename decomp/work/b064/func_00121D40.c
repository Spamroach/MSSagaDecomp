#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_00121800(unsigned long *dst, unsigned long irq, u32 addr, u32 id, u32 pce, u32 mode, u32 qwc);
extern void func_00121850(u32 *dst, unsigned long data, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern void func_001218D0(u32 *dst, u32 sbp, u32 sbw, u32 spsm, u32 dbp, unsigned long dbw, unsigned long dpsm);
extern void func_00121928(u32 *dst, u32 ssax, u32 ssay, u32 dsax, u32 dsay, u32 dir);
extern void func_00121970(u32 *dst, u32 width, u32 height);
extern void func_001219A0(u32 *dst, u32 dir);
/* code */
/* Builds a DMA chain that copies a rectangle between two GS memory buffers (local-to-local transfer). */
void func_00121D40(u32 packet, s32 dbp, s32 sbp, s32 bpp, s32 x, s32 y, s32 width, s32 height)
{
    s32 psmTable[9] = { -1, 20, 19, -1, 2, -1, 1, -1, 0 };
    s32 psm;
    u128 *pkt;

    pkt = (u128 *)((packet & 0x0FFFFFFF) | 0x20000000);
    psm = psmTable[bpp / 4];
    func_00121800((unsigned long *)pkt, 0, 0, 0, 1, 0, 5);
    pkt++;
    func_00121850((u32 *)pkt, 0xE, 1, 0, 0, 0, 1, 4);
    pkt++;
    func_001218D0((u32 *)pkt, sbp, width >> 6, psm, dbp, width >> 6, psm);
    pkt++;
    func_00121970((u32 *)pkt, width, height);
    pkt++;
    func_00121928((u32 *)pkt, x, y, x, y, 0);
    pkt++;
    func_001219A0((u32 *)pkt, 2);
    pkt++;
    func_00121800((unsigned long *)pkt, 0, 0, 0, 7, 0, 0);
}
