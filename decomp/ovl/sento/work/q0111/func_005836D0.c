#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Looks up the screen placement (x, y, priority, scale, alpha) of a battle command menu wheel slot. */
void func_005836D0(s32 side, s32 page, s16 *x, s16 *y, s16 *pri, f32 *scale, s32 *alpha)
{
    f32 posTbl[14] = {
        -0.35370716f, 0.087155744f, 0.5107573f, 0.8331972f, 0.99061203f, 0.95182395f, 0.7245154f,
        0.35370764f, -0.087156266f, -0.5107578f, -0.8331975f, -0.9906121f, -0.9518238f, -0.724515f,
    };
    u8 slotTbl[2][14] = {
        { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 },
        { 7, 8, 9, 10, 11, 12, 13, 0, 1, 2, 3, 4, 5, 6 },
    };
    u8 alphaTbl[14] = { 255, 227, 200, 173, 145, 118, 91, 64, 91, 118, 145, 173, 200, 227 };
    u8 priTbl[14] = { 10, 10, 10, 10, 0, 0, 0, 0, 0, 0, 0, 10, 10, 10 };
    u8 yTbl[14] = { 0, 1, 3, 5, 7, 8, 10, 12, 10, 8, 7, 5, 3, 1 };

    *x = (posTbl[slotTbl[side][page]] - posTbl[0]) * 30.0f;
    *y = yTbl[slotTbl[side][page]];
    *pri = priTbl[slotTbl[side][page]] + 0x80;
    *scale = 1.0f;
    *alpha = alphaTbl[slotTbl[side][page]];
}
