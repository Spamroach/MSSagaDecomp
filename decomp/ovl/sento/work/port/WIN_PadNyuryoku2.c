#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
/* code */
/* Pad input of a two-column scrolling menu: moves the cursor/scroll position (d-pad, page keys), plays the move sound and returns the pressed button code (-1 = none). */
s32 WIN_PadNyuryoku2(WinPadWork *pad)
{
    s32 ret;
    s32 maxScroll;
    s32 lastPage;

    ret = -1;
    if (sys_padRepeat[0] & 0x1000) {
        if (pad->cursor == 2 || pad->cursor == 3) {
            if (pad->unk6 == 0) {
                pad->cursor -= 2;
            } else {
                pad->unk6 -= 2;
            }
        } else if (pad->cursor < 2) {
            if (pad->unk6 == 0) {
                if (sys_padTrig[0] & 0x1000) {
                    pad->unk6 = (pad->unk2 - pad->unk0) * 2;
                    if (pad->unk6 < 0) {
                        pad->unk6 = 0;
                    }
                    pad->cursor = (pad->cursor + pad->unk0 * 2 - 2) % (pad->unk0 * 2);
                }
            } else {
                pad->unk6 -= 2;
            }
        } else {
            pad->cursor -= 2;
        }
    } else if (sys_padRepeat[0] & 0x4000) {
        if ((pad->unk0 - 2) * 2 == pad->cursor || (pad->unk0 - 2) * 2 + 1 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll * 2 == pad->unk6) {
                pad->cursor += 2;
            } else {
                pad->unk6 += 2;
            }
        } else if ((pad->unk0 - 1) * 2 == pad->cursor || (pad->unk0 - 1) * 2 + 1 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll * 2 == pad->unk6) {
                if (sys_padTrig[0] & 0x4000) {
                    pad->unk6 = 0;
                    pad->cursor &= 1;
                }
            } else {
                pad->unk6 += 2;
            }
        } else {
            pad->cursor += 2;
        }
    } else if (sys_padRepeat[0] & 0x8000) {
        if (pad->cursor == 0) {
            if (pad->unk6 == 0) {
                if (sys_padTrig[0] & 0x8000) {
                    pad->unk6 = (pad->unk2 - pad->unk0) * 2;
                    if (pad->unk6 < 0) {
                        pad->unk6 = 0;
                    }
                    pad->cursor = pad->unk0 * 2 - 1;
                }
            } else {
                pad->cursor = 1;
                pad->unk6 -= 2;
            }
        } else if (pad->cursor == 2) {
            if (pad->unk6 != 0) {
                pad->unk6 -= 2;
                pad->cursor++;
            } else {
                pad->cursor--;
            }
        } else {
            pad->cursor--;
        }
    } else if (sys_padRepeat[0] & 0x2000) {
        if (pad->unk0 * 2 - 1 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll * 2 == pad->unk6) {
                if (sys_padTrig[0] & 0x2000) {
                    pad->unk6 = 0;
                    pad->cursor = 0;
                }
            } else {
                pad->unk6 += 2;
                pad->cursor--;
            }
        } else if (pad->unk0 * 2 - 3 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll * 2 != pad->unk6) {
                pad->unk6 += 2;
                pad->cursor--;
            } else {
                pad->cursor++;
            }
        } else {
            pad->cursor++;
        }
    } else if (sys_padTrig[0] & 1) {
        if (pad->unk2 >= pad->unk0) {
            if (pad->unk6 == 0) {
                pad->cursor = 0;
            } else {
                pad->unk6 -= pad->unk0 * 2;
                if (pad->unk6 < 0) {
                    pad->unk6 = 0;
                }
            }
        }
    } else if (sys_padTrig[0] & 2) {
        if (pad->unk2 >= pad->unk0) {
            lastPage = (pad->unk2 - pad->unk0) * 2;
            if (pad->unk6 == lastPage) {
                pad->cursor = pad->unk0 * 2 - 1;
            } else {
                pad->unk6 += pad->unk0 * 2;
                if (pad->unk6 > lastPage) {
                    pad->unk6 = lastPage;
                }
            }
        }
    } else if (sys_padTrig[0] & 0x20) {
        ret = 2;
    } else if (sys_padTrig[0] & 0x40) {
        ret = 1;
    } else if (sys_padTrig[0] & 0x10) {
        ret = 3;
    } else if (sys_padTrig[0] & 8) {
        ret = 6;
    } else if (sys_padTrig[0] & 4) {
        ret = 5;
    } else if (sys_padTrig[0] & 2) {
        ret = 8;
    } else if (sys_padTrig[0] & 1) {
        ret = 7;
    }
    if (pad->unk8 != pad->cursor || pad->unk4 != pad->unk6) {
        SNDDRV_StartSound(0xFC);
    }
    pad->unk8 = pad->cursor;
    pad->unk4 = pad->unk6;
    return ret;
}
