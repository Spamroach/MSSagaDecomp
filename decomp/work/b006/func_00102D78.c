#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct MazeSetupInfo {
    s8 width;
    s8 height;
    s8 preset;
} MazeSetupInfo;
typedef struct MazeWallGrid {
    s8 cells[7][9];
} MazeWallGrid;
typedef struct MazePreset {
    MazeWallGrid *horiz;
    MazeWallGrid *vert;
    s32 unk8;
} MazePreset;
#define RND_GODO0_NEXT() (((u32 (*)(void))RND_Godo0)())
extern s32 func_001025A0(s32 x, s32 y, s32 dir);
extern void func_00102500(s32 x, s32 y, s32 dir, s32 bits);
extern void func_00102488(s32 *x, s32 *y, s32 dir);
extern MazePreset D_00285858[];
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
extern s8 D_003C9C08[][9];
extern s8 D_003C9C48[][9];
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
/* code */
/* Clears the maze marks, places the start (preset or random edge cell) and walks the route ahead, then sets the screen points. */
void func_00102D78(MazeSetupInfo *info)
{
    s32 col;        /* column index, then the start direction */
    s32 row;        /* row index, then the start cell bits */
    s32 startBits;
    s32 stepBits;
    s32 step;
    s32 endBits;
    s8 *points;

    for (row = 0; row <= D_003C9CA1 - 1; row++) {
        for (col = 0; col <= D_003C9CA0 - 1; col++) {
            D_003C9BC0[row][col] = 0;
        }
    }

    if (info->preset != 0) {
        points = (s8 *)D_00285858[info->preset - 1].unk8;
        D_003C9BF0 = points[0];
        D_003C9BF4 = points[1];
        D_003C9C00 = points[2];
        D_003C9C04 = points[3];
        D_003C9BF8 = D_003C9BF0;
        D_003C9BFC = D_003C9BF4;
        startBits = func_001025A0(D_003C9BF0, D_003C9BF4, D_003C9C04) & 0xF0;
        func_00102500(D_003C9BF0, D_003C9BF4, D_003C9C04, startBits);
        func_00102488(&D_003C9BF0, &D_003C9BF4, D_003C9C04);
        D_003C9C04 = startBits >> 4;
        D_003C9C88 = points[4];
        D_003C9C8C = points[5];
        D_003C9C98 = points[6];
        D_003C9C9C = points[7];
        D_003C9C90 = D_003C9C88;
        D_003C9C94 = D_003C9C8C;
        endBits = func_001025A0(D_003C9C88, D_003C9C8C, D_003C9C9C) & 0xF0;
        func_00102500(D_003C9C88, D_003C9C8C, D_003C9C9C, endBits);
        func_00102488(&D_003C9C88, &D_003C9C8C, D_003C9C9C);
        D_003C9C9C = endBits >> 4;
    } else {
        if ((s32)RND_GODO0_NEXT() < 0) {
            D_003C9BF0 = (RND_GODO0_NEXT() >> 16) * (D_003C9CA0 + 1) >> 16;
            D_003C9BF4 = (RND_GODO0_NEXT() >> 31) * D_003C9CA1;
        } else {
            D_003C9BF0 = (RND_GODO0_NEXT() >> 31) * D_003C9CA0;
            D_003C9BF4 = ((RND_GODO0_NEXT() >> 16) * (D_003C9CA1 - 1) >> 16) + 1;
        }
        if ((D_003C9CA1 & 1) && D_003C9BF0 == D_003C9CA0 && (D_003C9BF4 == 0 || D_003C9BF4 == D_003C9CA1)) {
            D_003C9BF0 = (RND_GODO0_NEXT() >> 16) * D_003C9CA0 >> 16;
        } else if (!(D_003C9CA1 & 1) && D_003C9BF0 == 0 && D_003C9BF4 == D_003C9CA1) {
            D_003C9BF0 = ((RND_GODO0_NEXT() >> 16) * D_003C9CA0 >> 16) + 1;
        } else if (!(D_003C9CA1 & 1) && D_003C9BF0 == D_003C9CA0 && D_003C9BF4 == 0) {
            D_003C9BF0 = (RND_GODO0_NEXT() >> 16) * D_003C9CA0 >> 16;
        }
        D_003C9BF8 = D_003C9BF0;
        D_003C9BFC = D_003C9BF4;
        do {
            col = (RND_GODO0_NEXT() >> 30) + 1;
            row = func_001025A0(D_003C9BF0, D_003C9BF4, col);
        } while ((row & 0xF) != col);
        func_00102500(D_003C9BF0, D_003C9BF4, col, row & 0xF0);
        func_00102488(&D_003C9BF0, &D_003C9BF4, col);
        D_003C9C00 = col;
        row = (row & 0xF0) >> 4;
        D_003C9C04 = row;
        D_003C9C88 = D_003C9BF0;
        D_003C9C8C = D_003C9BF4;
        *(MazeWallGrid *)D_003C9C08 = *(MazeWallGrid *)D_003C9B40;
        D_003C9C9C = row;
        *(MazeWallGrid *)D_003C9C48 = *(MazeWallGrid *)D_003C9B80;
        for (step = 0; step < D_003C9CA4; step++) {
            D_003C9C90 = D_003C9C88;
            D_003C9C94 = D_003C9C8C;
            D_003C9C98 = D_003C9C9C;
            stepBits = func_001025A0(D_003C9C88, D_003C9C8C, D_003C9C9C) & 0xF0;
            func_00102500(D_003C9C88, D_003C9C8C, D_003C9C9C, stepBits);
            func_00102488(&D_003C9C88, &D_003C9C8C, D_003C9C9C);
            D_003C9C9C = stepBits >> 4;
        }
        *(MazeWallGrid *)D_003C9B40 = *(MazeWallGrid *)D_003C9C08;
        *(MazeWallGrid *)D_003C9B80 = *(MazeWallGrid *)D_003C9C48;
    }

    D_003C9CA8[0][0] = D_003C9BF8 * D_003C9CA2;
    D_003C9CA8[1][0] = D_003C9BFC * D_003C9CA3;
    D_003C9CA8[0][1] = D_003C9BF0 * D_003C9CA2;
    D_003C9CA8[1][1] = D_003C9BF4 * D_003C9CA3;
    D_003C9CA8[0][2] = D_003C9C90 * D_003C9CA2;
    D_003C9CA8[1][2] = D_003C9C94 * D_003C9CA3;
    D_003C9CA8[0][3] = D_003C9C88 * D_003C9CA2;
    D_003C9CA8[1][3] = D_003C9C8C * D_003C9CA3;
    D_003C9CA8[2][0] = 65535.0f;
    D_003C9CA8[2][1] = 65535.0f;
    D_003C9CA8[2][2] = 65535.0f;
    D_003C9CA8[2][3] = 65535.0f;
    D_00285870 = 2;
}
