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
/* Builds a DMA chain that uploads an image to GS memory in 16-pixel-wide column strips. */
void func_001219C8(s32 dbp, u32 packet, s32 src, s32 stride, s32 dsax, s32 dsay, s32 width, s32 height,
                   s32 srcY, s32 srcX, s32 gap, s32 bpp)
{
    s32 psmTable[9] = { -1, 20, 19, -1, 2, -1, 1, -1, 0 };
    s32 columns;
    s32 rows;
    s32 psm;
    s32 i;
    s32 bw;
    s32 last;
    s32 trxHeight;
    u128 *pkt;

    columns = width >> 4;
    rows = height >> 4;
    trxHeight = rows << 4;
    bw = (width + 63) / 64;
    pkt = (u128 *)((packet & 0x0FFFFFFF) | 0x20000000);
    psm = psmTable[bpp / 4];
    func_00121800((unsigned long *)pkt, 0, 0, 0, 1, 0, 3);
    pkt++;
    func_00121850((u32 *)pkt, 0xE, 1, 0, 0, 0, 0, 2);
    pkt++;
    func_001218D0((u32 *)pkt, 0, 0, 0, dbp, bw, psm);
    pkt++;
    func_00121970((u32 *)pkt, 16, trxHeight);
    pkt++;
    src += stride * (rows + (gap >> 4)) * (srcY >> 4);
    src += stride * (srcX >> 4);
    for (i = 0; i < columns; i++) {
        last = (i == columns - 1);
        func_00121800((unsigned long *)pkt, 0, 0, 0, 1, 0, 4);
        pkt++;
        func_00121850((u32 *)pkt, 0xE, 1, 0, 0, 0, 0, 2);
        pkt++;
        func_00121928((u32 *)pkt, 0, 0, dsax + i * 16, dsay, 0);
        pkt++;
        func_001219A0((u32 *)pkt, 0);
        pkt++;
        func_00121850((u32 *)pkt, 0, 0, 2, 0, 0, last, rows << 6);
        pkt++;
        func_00121800((unsigned long *)pkt, 0, src & 0x0FFFFFFF, 0, 3, 0, rows << 6);
        pkt++;
        src += stride * rows;
        src += stride * (gap >> 4);
    }
    func_00121800((unsigned long *)pkt, 0, 0, 1, 7, 0, 0);
}
