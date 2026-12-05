/* NONMATCHING (51 instructions differ, all in the case-1 cursor-offset block plus one register in case -1).
 * The original keeps t (= 0) in a register that cse never learns is 0: both moveX arms end up as literal
 * 'dx = 0' moves (branch kept), while dy's neg and the scale's int->float convert still read t. In this
 * build cse1 sees t = 0 in the dx arms and makes them copies of t (cse prefers a reg over const 0), and
 * the dy test gets the 'dy = 0' arm hoisted into the bltz delay slot instead of a bgez + 'b' layout.
 * Findings from ~200 scripted variants (work/b007/scratch/gen*.py):
 *  - dx arms become literal 0 only when the zero comes from memory at cse1 time (an address-taken local,
 *    e.g. '*&u = 0'); but then the same t in dy/float is folded by gcse cprop + cse2.
 *  - t survives in dy/float (negu/mtc1 of a reg) when t's set is not visible to cse (set in both moveX
 *    arms, or a value only combine proves 0 such as '(u16)x >> 16'), but then the dx branch is merged.
 *  - Setting t between the dx and dy code lets cse follow into the dy arm and fold -t.
 *  - Types of t/dx/dy do not matter except s16 dy (one fewer diff). The original's 't3 = 0' and the
 *    'a1 = index' copy sit before the moveX branch, which hints at sched1 interblock motion from a later
 *    block, i.e. t may be set after the dx code in the source with something cse cannot see.
 * Case -1 computes index*3 from $s0 (entry index*2) where the original uses $s5 (its copy).
 * Later finding (pass dumps, -da): with t = 0 on the cse path, cse1 turns a literal 'dx = 0' arm into
 * 'dx = t', gcse cprop turns it back into 'dx = 0', and cse2 turns it into 'dx = t' again. So in the
 * original the set of t was not on the cse2 path of the dx arms and of the 'dy = 0' arm, although it ends
 * up in the first block of case 1. A copy of index (a1) sits there too and is only shifted later.
 * The struct declarations now come from include/game_decls.h. */
#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Per-frame update of one player's cursor sprite and its trail lines (state in work->unk6C[index]). */
void func_00103B30(GridPuzzleWork *work, s32 index)
{
    B3d2DDrawPrim *prim;
    B3d2DLinePrim *line;
    s16 state;
    s32 t;
    s32 dx;
    s16 dy;
    s32 count;
    s32 i;
    s32 j;
    s32 a;
    s32 base;

    state = work->unk6C[index];
    prim = B3D_Get2DDrawPrim(index + 0x6C1);
    switch (state) {
    case 0:
        func_00103DE8(work, index);
        state = 1;
        /* fallthrough */
    case 1:
        prim->unk8 &= ~1;
        t = 0;
        dx = 0;
        if (work->moveX[index] < 0) { dx = -t; } else if (work->moveX[index] > 0) { dx = t; }
        if (work->moveY[index] < 0) { dy = 0; } else if (work->moveY[index] > 0) { dy = -t; } else { dy = 0; }
        prim->x = (f32)(work->posX[index] + dx * 6);
        prim->unk38 = 1.0f - (f32)t * 0.2f;
        prim->y = (f32)(work->posY[index] + dy * 6);
        count = work->step - 1;
        base = index * 3 + 0x6C3;
        for (i = 0; i < 3; i++) {
            line = (B3d2DLinePrim *)B3D_Get2DDrawPrim(base + i);
            if (count < 0) {
                line->unk8 &= ~1;
            } else {
                line->unk8 |= 1;
                line->x[1] = D_003C9CA8[0][count * 4 + index * 2];
                line->y[1] = D_003C9CA8[1][count * 4 + index * 2];
                line->x[0] = D_003C9CA8[0][count * 4 + index * 2 + 1];
                line->y[0] = D_003C9CA8[1][count * 4 + index * 2 + 1];
                count--;
            }
        }
        break;
    case -1:
        prim->unk8 &= ~1;
        base = index * 3 + 0x6C3;
        for (i = 0; i < 3; i++) {
            line = (B3d2DLinePrim *)B3D_Get2DDrawPrim(base + i);
            for (j = 0; j < 2; j++) {
                a = line->color[j].a - 0x20;
                if (a < 0) {
                    a = 0;
                }
                line->color[j].a = a;
            }
        }
        break;
    }
    work->unk6C[index] = state;
}
