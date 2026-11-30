#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3[5]; s32 unk8; u8 padC; s8 unkD; s8 unkE; u8 padF; s32 count; s32 total; s32 oldTop; s32 top; s32 oldCursor; s32 cursor; u8 pad28[4]; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
extern u16 D_003C98A0;
extern u16 D_003C98C0;
extern s32 D_00601B78[4][131];
/* code */
/* Input of the technique selection list: moves the cursor through the two-column list and scrolls it, takes decide/cancel. */
void func_00580538(SellistWork *work)
{
    s32 entry;

    if (D_003C98A0 & 0x1000) {
        if (work->cursor == 2 || work->cursor == 3) {
            if (work->top == 0) {
                work->cursor -= 2;
            } else {
                work->top -= 2;
            }
        } else if (work->cursor < 2) {
            if (work->top == 0) {
                if (D_003C98C0 & 0x1000) {
                    work->top = (work->total - work->count) * 2;
                    work->cursor = (work->cursor + work->count * 2 - 2) % (work->count * 2);
                }
            } else {
                work->top -= 2;
            }
        } else {
            work->cursor -= 2;
        }
    } else if (D_003C98A0 & 0x4000) {
        if ((work->count - 2) * 2 == work->cursor || (work->count - 2) * 2 + 1 == work->cursor) {
            if ((work->total - work->count) * 2 == work->top) {
                work->cursor += 2;
            } else {
                work->top += 2;
            }
        } else if ((work->count - 1) * 2 == work->cursor || (work->count - 1) * 2 + 1 == work->cursor) {
            if ((work->total - work->count) * 2 == work->top) {
                if (D_003C98C0 & 0x4000) {
                    work->top = 0;
                    work->cursor = work->cursor & 1;
                }
            } else {
                work->top += 2;
            }
        } else {
            work->cursor += 2;
        }
    } else if (D_003C98A0 & 0x8000) {
        if (work->cursor == 0) {
            if (work->top == 0) {
                if (D_003C98C0 & 0x8000) {
                    work->cursor = work->count * 2 - 1;
                    work->top = (work->total - work->count) * 2;
                }
            } else {
                work->cursor = 1;
                work->top -= 2;
            }
        } else if (work->cursor == 2) {
            if (work->top == 0) {
                work->cursor = 1;
            } else {
                work->top -= 2;
                work->cursor = 3;
            }
        } else {
            work->cursor--;
        }
    } else if (D_003C98A0 & 0x2000) {
        if (work->count * 2 - 1 == work->cursor) {
            if ((work->total - work->count) * 2 == work->top) {
                if (D_003C98C0 & 0x2000) {
                    work->top = 0;
                    work->cursor = 0;
                }
            } else {
                work->top += 2;
                work->cursor = work->count * 2 - 2;
            }
        } else if (work->count * 2 - 3 == work->cursor) {
            if ((work->total - work->count) * 2 == work->top) {
                work->cursor = work->count * 2 - 2;
            } else {
                work->top += 2;
                work->cursor = work->count * 2 - 4;
            }
        } else {
            work->cursor++;
        }
    } else if (D_003C98C0 & 0x1) {
        if (work->total >= work->count) {
            if (work->top == 0) {
                work->cursor = 0;
            } else {
                work->top -= work->count * 2;
                if (work->top < 0) {
                    work->top = 0;
                }
            }
        }
    } else if (D_003C98C0 & 0x2) {
        if (work->total >= work->count) {
            if (work->top == (work->total - work->count) * 2) {
                work->cursor = work->count * 2 - 1;
            } else {
                work->top += work->count * 2;
                if (work->top > (work->total - work->count) * 2) {
                    work->top = (work->total - work->count) * 2;
                }
            }
        }
    } else if (D_003C98C0 & 0x20) {
        work->state = work->result = 2;
        SNDDRV_StartSound(0xFE);
    } else if (D_003C98C0 & 0x40) {
        entry = D_00601B78[work->id][work->top + work->cursor];
        if (entry == 1) {
            work->result = entry;
            work->state = 2;
            SNDDRV_StartSound(0xFD);
        } else {
            SNDDRV_StartSound(0xFF);
        }
    }
    if (work->oldCursor != work->cursor || work->oldTop != work->top) {
        SNDDRV_StartSound(0xFC);
    }
    work->oldCursor = work->cursor;
    work->oldTop = work->top;
}
