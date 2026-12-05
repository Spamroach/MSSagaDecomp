#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3; s32 unk4; s32 unk8; s8 unkC; s8 unkD; s8 unkE; u8 padF; s32 count; s32 total; s32 oldTop; s32 top; s32 oldCursor; s32 cursor; s16 unk28; s16 unk2A; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
typedef struct SellistLayout { s16 x; s16 y; u16 w; u16 h; u8 pad8[4]; u8 unkC; u8 prio; } SellistLayout;
extern SellistLayout D_005C76D8[];
extern WincmnLinkF4 D_005C7710[4][8];
/* code */
/* Sets up selection list `id` of unit `unit`: restores the saved cursor, places the window and scroll bar. */
void func_00580BC0(SellistWork *work, u8 id, u8 unit)
{
    s32 rows[4] = { 7, 8, 8, 9 };
    s32 top;
    s32 cursor;
    SellistLayout *layout;

    work->state = 0;
    layout = &D_005C76D8[id];
    if (GLB_DATA->unk22577 == 0) {
        work->oldTop = work->top = 0;
        work->oldCursor = work->cursor = 0;
    } else {
        switch (id) {
        case 0:
            top = (s16)GLB_DATA->unk22C8C[GLB_DATA->unkB89[unit]][0];
            cursor = (s16)GLB_DATA->unk22C8C[GLB_DATA->unkB89[unit]][1];
            WINCMN_CursorPosShusei1(&top, &cursor, work->count, work->total);
            GLB_DATA->unk22C8C[GLB_DATA->unkB89[unit]][0] = top;
            GLB_DATA->unk22C8C[GLB_DATA->unkB89[unit]][1] = cursor;
            work->oldTop = work->top = (s16)GLB_DATA->unk22C8C[GLB_DATA->unkB89[unit]][0];
            work->oldCursor = work->cursor = (s16)GLB_DATA->unk22C8C[GLB_DATA->unkB89[unit]][1];
            break;
        case 1:
            top = (s16)GLB_DATA->unk22CD4[GLB_DATA->unkB89[unit]][0];
            cursor = (s16)GLB_DATA->unk22CD4[GLB_DATA->unkB89[unit]][1];
            WINCMN_CursorPosShusei2(&top, &cursor, work->count, work->total);
            GLB_DATA->unk22CD4[GLB_DATA->unkB89[unit]][0] = top;
            GLB_DATA->unk22CD4[GLB_DATA->unkB89[unit]][1] = cursor;
            work->oldTop = work->top = (s16)GLB_DATA->unk22CD4[GLB_DATA->unkB89[unit]][0];
            work->oldCursor = work->cursor = (s16)GLB_DATA->unk22CD4[GLB_DATA->unkB89[unit]][1];
            break;
        case 2:
            top = (s16)GLB_DATA->unk22CA4[GLB_DATA->unkB89[unit]][0];
            cursor = (s16)GLB_DATA->unk22CA4[GLB_DATA->unkB89[unit]][1];
            WINCMN_CursorPosShusei2(&top, &cursor, work->count, work->total);
            GLB_DATA->unk22CA4[GLB_DATA->unkB89[unit]][0] = top;
            GLB_DATA->unk22CA4[GLB_DATA->unkB89[unit]][1] = cursor;
            work->oldTop = work->top = (s16)GLB_DATA->unk22CA4[GLB_DATA->unkB89[unit]][0];
            work->oldCursor = work->cursor = (s16)GLB_DATA->unk22CA4[GLB_DATA->unkB89[unit]][1];
            break;
        case 3:
            top = (s16)GLB_DATA->unk22CBC[GLB_DATA->unkB89[unit]][0];
            cursor = (s16)GLB_DATA->unk22CBC[GLB_DATA->unkB89[unit]][1];
            WINCMN_CursorPosShusei1(&top, &cursor, work->count, work->total);
            GLB_DATA->unk22CBC[GLB_DATA->unkB89[unit]][0] = top;
            GLB_DATA->unk22CBC[GLB_DATA->unkB89[unit]][1] = cursor;
            work->oldTop = work->top = (s16)GLB_DATA->unk22CBC[GLB_DATA->unkB89[unit]][0];
            work->oldCursor = work->cursor = (s16)GLB_DATA->unk22CBC[GLB_DATA->unkB89[unit]][1];
            break;
        }
    }
    work->id = id;
    work->unkC = 0;
    work->x = layout->x;
    work->y = layout->y;
    work->w = layout->w;
    work->h = layout->h - (rows[id] - work->count) * 0x18;
    work->unkE = 4;
    work->result = -1;
    work->unk8 = 1;
    work->unk4 = 0;
    work->unkD = 0;
    work->unk28 = D_005C7710[id][5].h - 2;
    D_005C7710[id][7].h = work->unk2A = work->unk28 * work->count / work->total;
    work->unit = unit;
    work->camera = 3;
}
