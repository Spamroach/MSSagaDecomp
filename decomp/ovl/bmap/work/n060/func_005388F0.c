#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 CharaHaichiCheck(s32 chara, s32 arg1);
/* code */
/* Placement check for a character: only some characters go through CharaHaichiCheck, others are always placed. */
s32 func_005388F0(s32 chara, s32 arg1)
{
    switch (chara) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 19:
    case 24:
    case 25:
    case 26:
    case 49:
    case 50:
        return CharaHaichiCheck(chara, arg1);
    }
    return 1;
}
