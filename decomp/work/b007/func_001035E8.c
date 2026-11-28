#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 func_001025A0(s32 x, s32 y, s32 dir);
extern void func_00102500(s32 x, s32 y, s32 dir, s32 bits);
extern void func_00102488(s32 *x, s32 *y, s32 dir);
extern s32 D_00285870;
extern s8 D_003C9B40[][9];
extern s8 D_003C9B80[][9];
extern s8 D_003C9BC0[][8];
extern s32 D_003C9BF0;
extern s32 D_003C9BF4;
extern s32 D_003C9BF8;
extern s32 D_003C9BFC;
extern s32 D_003C9C00;
extern s32 D_003C9C04;
extern s32 D_003C9C88;
extern s32 D_003C9C8C;
extern s32 D_003C9C90;
extern s32 D_003C9C94;
extern s32 D_003C9C98;
extern s32 D_003C9C9C;
extern s8 D_003C9CA0;
extern s8 D_003C9CA1;
extern s8 D_003C9CA2;
extern s8 D_003C9CA3;
extern s8 D_003C9CA4;
extern f32 D_003C9CA8[][220];
extern s8 D_003CA6F8[];
extern u8 D_00285888;
/* code */
/* Advances both route heads one step, marks newly enclosed grid cells and appends the step to the path buffers. */
s32 func_001035E8(void)
{
    s32 bits;
    s32 bits2;
    s32 row;
    s32 col;
    s32 ret;

    D_003C9BF8 = D_003C9BF0;
    D_003C9BFC = D_003C9BF4;
    D_003C9C00 = D_003C9C04;
    bits = func_001025A0(D_003C9BF0, D_003C9BF4, D_003C9C04) & 0xF0;
    func_00102500(D_003C9BF0, D_003C9BF4, D_003C9C04, bits);
    func_00102488(&D_003C9BF0, &D_003C9BF4, D_003C9C04);
    D_003C9C90 = D_003C9C88;
    D_003C9C94 = D_003C9C8C;
    D_003C9C04 = bits >> 4;
    D_003C9C98 = D_003C9C9C;
    bits2 = func_001025A0(D_003C9C88, D_003C9C8C, D_003C9C9C) & 0xF0;
    func_00102500(D_003C9C88, D_003C9C8C, D_003C9C9C, bits2);
    func_00102488(&D_003C9C88, &D_003C9C8C, D_003C9C9C);
    D_003C9C9C = bits2 >> 4;
    for (row = 0; row <= D_003C9CA1 - 1; row++) {
        for (col = 0; col <= D_003C9CA0 - 1; col++) {
            if (D_003C9BC0[row][col] == 0
                && !(D_003C9B40[row][col] & 0xF)
                && !(D_003C9B40[row + 1][col] & 0xF)
                && !(D_003C9B80[row][col] & 0xF)
                && !(D_003C9B80[row][col + 1] & 0xF)) {
                D_003CA6F8[D_00285888] = row * D_003C9CA0 + col;
                D_003C9BC0[row][col] = 1;
                D_00285888++;
            }
            if (D_003C9BC0[row][col] > 0 && D_003C9BC0[row][col] < 9) {
                D_003C9BC0[row][col]++;
            }
        }
    }
    if (D_00285870 < D_003C9CA4 * 2) {
        D_003C9CA8[0][D_00285870 * 2] = D_003C9BF8 * D_003C9CA2;
        D_003C9CA8[1][D_00285870 * 2] = D_003C9BFC * D_003C9CA3;
        D_003C9CA8[2][D_00285870 * 2] = 65535.0f;
        D_003C9CA8[0][D_00285870 * 2 + 1] = D_003C9BF0 * D_003C9CA2;
        D_003C9CA8[1][D_00285870 * 2 + 1] = D_003C9BF4 * D_003C9CA3;
        D_003C9CA8[2][D_00285870 * 2 + 1] = 65535.0f;
        D_003C9CA8[0][(D_00285870 + 1) * 2] = D_003C9C90 * D_003C9CA2;
        D_003C9CA8[1][(D_00285870 + 1) * 2] = D_003C9C94 * D_003C9CA3;
        D_003C9CA8[2][(D_00285870 + 1) * 2] = 65535.0f;
        D_003C9CA8[0][(D_00285870 + 1) * 2 + 1] = D_003C9C88 * D_003C9CA2;
        D_003C9CA8[1][(D_00285870 + 1) * 2 + 1] = D_003C9C8C * D_003C9CA3;
        D_003C9CA8[2][(D_00285870 + 1) * 2 + 1] = 65535.0f;
        D_00285870 += 2;
        ret = 0;
    } else {
        ret = 1;
    }
    return ret;
}
