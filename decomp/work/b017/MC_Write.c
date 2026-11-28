#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 sceMcSync(s32 mode, s32 *cmd, s32 *result);
extern s32 sceMcOpen(s32 port, s32 slot, const char *name, s32 mode);
extern s32 sceMcWrite(s32 fd, const void *buf, s32 size);
extern s32 sceMcClose(s32 fd);
extern void FlushCache(s32 mode);
extern s32 D_00285C04;
extern s32 D_003CAB9C;
extern s32 D_003CABA0;
extern s32 D_003CAB94;
extern s32 D_003CABA4;
extern s32 D_003CABA8;
extern s32 D_003CABAC;
/* code */
/* Polled memory card file write (open, write in 1KB chunks, close): 1 when done, negative on error, 0 while busy. */
s32 MC_Write(const char *name, u8 *buf, u32 size)
{
    s32 cmd;
    s32 result;
    s32 sync;

    sync = sceMcSync(1, &cmd, &result);
    switch (D_00285C04) {
    case 0:
        if (sync == -1) {
            FlushCache(0);
            if (sceMcOpen(D_003CAB9C, D_003CABA0, name, 0x203) == 0) {
                D_00285C04 = 1;
            }
        }
        return 0;
    case 1:
        if (cmd == 2) {
            if (sync == 1) {
                if (result >= 0) {
                    D_003CABA4 = result;
                    D_00285C04 = cmd;
                    D_003CABA8 = 0;
                } else if (result == -2) {
                    D_00285C04 = 0;
                    return -1;
                } else if (result == -3 || result == -4 || result == -5 || result == -7) {
                    D_00285C04 = 0;
                    return -3;
                } else {
                    D_00285C04 = 0;
                    return -2;
                }
            }
        } else {
            D_00285C04 = 0;
        }
        break;
    case 2:
        if (sync == -1) {
            if (size - D_003CABA8 < 0x400) {
                D_003CAB94 = size & 0x3FF;
            } else {
                D_003CAB94 = 0x400;
            }
            FlushCache(0);
            if (sceMcWrite(D_003CABA4, buf + D_003CABA8, D_003CAB94) == 0) {
                D_00285C04 = 3;
            }
        }
        return 0;
    case 3:
        if (cmd == 6) {
            if (sync == 1) {
                if (result >= 0) {
                    D_003CABAC += D_003CAB94;
                    D_003CABA8 += D_003CAB94;
                    if (D_003CABA8 >= size) {
                        D_00285C04 = 4;
                    } else {
                        D_00285C04 = 2;
                    }
                } else if (result == -2) {
                    D_00285C04 = 0;
                    return -1;
                } else if (result == -3 || result == -4 || result == -5 || result == -8) {
                    D_00285C04 = 0;
                    return -3;
                } else {
                    D_00285C04 = 0;
                    return -2;
                }
            }
        } else {
            D_00285C04 = 2;
        }
        break;
    case 4:
        if (sync == -1) {
            if (sceMcClose(D_003CABA4) == 0) {
                D_00285C04 = 5;
            }
        }
        return 0;
    case 5:
        if (cmd == 3) {
            if (sync == 1) {
                D_00285C04 = 0;
                if (result == 0) {
                    return 1;
                }
                if (result == -2) {
                    return -1;
                }
                if (result == -4) {
                    return -3;
                }
                return -2;
            }
        } else {
            D_00285C04 = 4;
        }
        break;
    }
    return 0;
}
