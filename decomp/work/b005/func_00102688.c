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
extern s8 D_003C9B40[][9];
extern s8 D_003C9B80[][9];
extern s8 D_003C9CA0;
extern s8 D_003C9CA1;
extern s8 D_003C9CA2;
extern s8 D_003C9CA3;
extern s8 D_003C9CA4;
extern s32 D_003C9BF0;
extern s32 D_003C9BF4;
extern s32 D_003C9BF8;
extern s32 D_003C9BFC;
extern s32 D_003C9C00;
extern s32 D_003C9C04;
extern MazePreset D_00285858[];
#define RND_GODO0_NEXT() (((u32 (*)(void))RND_Godo0)())
extern s32 func_001022D0(s32 x, s32 y);
extern void func_001023C8(s32 x, s32 y, s32 dir, s32 flags);
extern void func_00102488(s32 *x, s32 *y, s32 dir);
extern void func_00102500(s32 x, s32 y, s32 dir, s32 value);
extern s32 func_001025A0(s32 x, s32 y, s32 dir);
/* code */
/* Sets up the maze grid: copies a preset layout or carves a random maze by random walk with dead-end restarts. */
void func_00102688(MazeSetupInfo *info)
{
    s32 x;
    s32 y;
    s32 dir;
    s32 wall;   /* wall byte, then open-side count, then the second passage side */
    s32 walls;  /* preset index, then closed-side count, then the first passage side */
    s32 firstDir;
    s32 tmp;

    D_003C9CA0 = info->width;
    D_003C9CA1 = info->height;
    D_003C9CA2 = (D_003C9CA0 + 0x1FF) / D_003C9CA0;
    D_003C9CA3 = (D_003C9CA1 + 0x1BF) / D_003C9CA1;
    D_003C9CA4 = D_003C9CA0 * D_003C9CA1;

    if (info->preset != 0) {
        walls = info->preset - 1;
        *(MazeWallGrid *)D_003C9B40 = *D_00285858[walls].horiz;
        *(MazeWallGrid *)D_003C9B80 = *D_00285858[walls].vert;
        return;
    }

    for (y = 0; y <= D_003C9CA1; y++) {
        for (x = 0; x <= D_003C9CA0; x++) {
            D_003C9B40[y][x] = -1;
            D_003C9B80[y][x] = -1;
        }
    }
    for (x = 1; x <= D_003C9CA0 - 1; x += 2) {
        D_003C9B40[0][x] = 0;
        if (D_003C9CA1 & 1) {
            D_003C9B40[D_003C9CA1][x] = 0;
        } else {
            D_003C9B40[D_003C9CA1][x - 1] = 0;
        }
    }
    for (y = 0; y <= D_003C9CA1 - 1; y++) {
        if (y & 1) {
            D_003C9B80[y][0] = 0;
        } else {
            D_003C9B80[y][D_003C9CA0] = 0;
        }
    }

    D_003C9BF0 = 0;
    D_003C9BF4 = 0;
    D_003C9BF8 = -1;
    D_003C9BFC = -1;
    firstDir = -1;
    for (;;) {
        if (func_001022D0(D_003C9BF0, D_003C9BF4)) do {
            do {
                dir = (RND_GODO0_NEXT() >> 30) + 1;
                wall = func_001025A0(D_003C9BF0, D_003C9BF4, dir);
            } while (wall != -1);
            func_00102500(D_003C9BF0, D_003C9BF4, dir, dir);
            D_003C9C04 = dir;
            if (D_003C9BF8 != wall) {
                func_001023C8(D_003C9BF8, D_003C9BFC, D_003C9C00, dir << 4);
            } else if (firstDir == -1) {
                firstDir = dir;
            }
            D_003C9BF8 = D_003C9BF0;
            D_003C9BFC = D_003C9BF4;
            D_003C9C00 = D_003C9C04;
            func_00102488(&D_003C9BF0, &D_003C9BF4, dir);
        } while (func_001022D0(D_003C9BF0, D_003C9BF4));
        func_001023C8(D_003C9BF8, D_003C9BFC, D_003C9C00, firstDir << 4);

        for (y = 1; y <= D_003C9CA1 - 1; y++) {
            for (x = 1; x <= D_003C9CA0 - 1; x++) {
                wall = 0;
                walls = 0;
                for (dir = 1; dir < 5; dir++) {
                    if (func_001025A0(x, y, dir) == -1) {
                        wall++;
                    }
                    if (func_001025A0(x, y, dir) > 0) {
                        walls++;
                    }
                }
                if (walls == 2 && wall == walls) {
                    break;
                }
            }
            if (x <= D_003C9CA0 - 1) {
                break;
            }
        }
        if (y > D_003C9CA1 - 1) {
            break;
        }

        if (func_001025A0(x, y, 1) > 0) {
            walls = 1;
            if (func_001025A0(x, y, 2) > 0) {
                wall = 2;
            } else if (func_001025A0(x, y, 3) > 0) {
                wall = 3;
            } else {
                wall = 4;
            }
        } else if (func_001025A0(x, y, 2) > 0) {
            wall = 4;
            walls = 2;
            if (func_001025A0(x, y, 3) > 0) {
                wall = 3;
            }
        } else {
            walls = 3;
            wall = 4;
        }
        if ((func_001025A0(x, y, walls) & 0xF) != (walls + 1) % 4 + 1) {
            tmp = walls;
            walls = wall;
            wall = tmp;
        }
        firstDir = wall;
        func_00102500(x, y, walls, func_001025A0(x, y, walls) & 0xF);
        D_003C9BF8 = D_003C9BF0 = x;
        D_003C9BFC = D_003C9BF4 = y;
        D_003C9C04 = D_003C9C00 = (walls + 1) % 4 + 1;
        func_00102488(&D_003C9BF8, &D_003C9BFC, walls);
    }
}
