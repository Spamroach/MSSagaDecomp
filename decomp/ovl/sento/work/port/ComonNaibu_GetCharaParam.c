#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 ComonNaibu_MakeParam(s16 value, s8 big);
extern s32 func_0051C620(u16 charNo);
extern s32 func_0051C478(u16 charNo);
extern s32 func_0051C2D0(u16 charNo);
extern s32 func_0051C3C8(u16 charNo);
extern s32 func_0051C528(u16 charNo);
/* code */
/* Fills out[0..4] with the five pilot parameters of a character, clamped for display. */
void ComonNaibu_GetCharaParam(u16 charNo, s32 *out)
{
    out[0] = ComonNaibu_MakeParam(func_0051C3C8(charNo), 0);
    out[1] = ComonNaibu_MakeParam(func_0051C478(charNo), 0);
    out[2] = ComonNaibu_MakeParam(func_0051C2D0(charNo), 0);
    out[3] = ComonNaibu_MakeParam(func_0051C620(charNo), 0);
    out[4] = ComonNaibu_MakeParam(func_0051C528(charNo), 0);
}
