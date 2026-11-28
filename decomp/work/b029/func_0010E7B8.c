#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 scePadRead(s32 port, s32 slot, u8 *rdata);
extern s32 scePadInfoMode(s32 port, s32 slot, s32 term, s32 offs);
extern s32 scePadSetMainMode(s32 port, s32 slot, s32 offs, s32 lock);
extern s32 scePadGetReqState(s32 port, s32 slot);
extern double sqrt(double x);
extern u8 D_004388C0[2][32];
extern u16 D_00438680[2];
extern s32 D_00438660[2][4];
extern s32 D_00438640[2][4];
extern volatile s32 D_00442CCC;
extern u8 D_00442CD6;
extern u16 sys_pad[2];
extern u16 sys_padTrig[2];
extern u16 sys_padRepeat[2];
extern u16 sys_padTrig2[2];
extern u16 sys_padRepeat2[2];
extern s16 sys_padL3X[2];
extern s16 sys_padL3Y[2];
extern s16 sys_padR3X[2];
extern s16 sys_padR3Y[2];
/* code */
/* Reads one controller port: buttons, trigger/repeat masks, normalized analog sticks, and DualShock mode setup on port 0. */
void func_0010E7B8(s32 port)
{
    u8 *rdata;
    s32 i;
    s32 bit;
    f32 lx, ly, rx, ry;
    f32 len;
    double a, b; /* |y| and |x| (then |major axis|) in double precision */

    rdata = D_004388C0[port];
    if (scePadRead(port, 0, rdata) == 0 || rdata[0] == 0xFF) {
        sys_pad[port] = 0;
        sys_padTrig[port] = 0;
        sys_padRepeat[port] = 0;
        sys_padTrig2[port] = 0;
        sys_padRepeat2[port] = 0;
        sys_padL3X[port] = 0;
        sys_padL3Y[port] = 0;
        sys_padR3X[port] = 0;
        sys_padR3Y[port] = 0;
        if (port == 0) {
            D_00442CD6 = 0;
        }
        return;
    }

    sys_pad[port] = ~((D_004388C0[port][2] << 8) | D_004388C0[port][3]);
    sys_padTrig2[port] = sys_pad[port] & ~D_00438680[port];
    sys_padRepeat2[port] = 0;
    for (i = 0, bit = 0x1000; i < 4; bit <<= 1, i++) {
        if (sys_padTrig2[port] & bit) {
            sys_padRepeat2[port] |= bit;
            D_00438660[port][i] = 30;
        } else if (sys_pad[port] & bit) {
            D_00438660[port][i] -= D_00442CCC;
            if (D_00438660[port][i] <= 0) {
                sys_padRepeat2[port] |= bit;
                D_00438660[port][i] = 5;
            }
        }
    }

    if ((D_004388C0[port][1] >> 4) == 7) {
        ly = D_004388C0[port][7] - 128.0f;
        lx = D_004388C0[port][6] - 128.0f;
        rx = D_004388C0[port][4] - 128.0f;
        ry = D_004388C0[port][5] - 128.0f;
        if (ly != 0.0f) {
            a = ly;
            if (a < 0) a = -a;
            b = lx;
            if (b < 0) b = -b;
            if (a / b >= 1.0) {
                len = sqrt(lx * 16384.0f * lx + ly * 16384.0f * ly);
                b = ly;
                if (b < 0) b = -b;
            } else {
                len = sqrt(lx * 16384.0f * lx + ly * 16384.0f * ly);
                b = lx;
                if (b < 0) b = -b;
            }
            len = b * 128.0 / len;
            lx *= len;
            ly *= len;
        }
        if (ry != 0.0f) {
            a = ry;
            if (a < 0) a = -a;
            b = rx;
            if (b < 0) b = -b;
            if (a / b >= 1.0) {
                len = sqrt(rx * 16384.0f * rx + ry * 16384.0f * ry);
                b = ry;
                if (b < 0) b = -b;
            } else {
                len = sqrt(rx * 16384.0f * rx + ry * 16384.0f * ry);
                b = rx;
                if (b < 0) b = -b;
            }
            len = b * 128.0 / len;
            rx *= len;
            ry *= len;
        }
        if (lx * lx + ly * ly <= 2738.0f) {
            lx = ly = 0.0f;
        }
        if (rx * rx + ry * ry <= 2738.0f) {
            rx = ry = 0.0f;
        }
        sys_padL3X[port] = lx;
        sys_padL3Y[port] = ly;
        sys_padR3X[port] = rx;
        sys_padR3Y[port] = ry;
        if (sys_padL3X[port] < -52.3259f) {
            if (!(sys_pad[port] & 0x2000)) {
                sys_pad[port] |= 0x8000;
            }
        } else if (sys_padL3X[port] > 52.3259f) {
            if (!(sys_pad[port] & 0x8000)) {
                sys_pad[port] |= 0x2000;
            }
        }
        if (sys_padL3Y[port] < -52.3259f) {
            if (!(sys_pad[port] & 0x4000)) {
                sys_pad[port] |= 0x1000;
            }
        } else if (sys_padL3Y[port] > 52.3259f) {
            if (!(sys_pad[port] & 0x1000)) {
                sys_pad[port] |= 0x4000;
            }
        }
    } else {
        sys_padL3X[port] = 0;
        sys_padL3Y[port] = 0;
        sys_padR3X[port] = 0;
        sys_padR3Y[port] = 0;
    }

    sys_padTrig[port] = sys_pad[port] & ~D_00438680[port];
    sys_padRepeat[port] = 0;
    for (i = 0, bit = 0x1000; i < 4; bit <<= 1, i++) {
        if (sys_padTrig[port] & bit) {
            sys_padRepeat[port] |= bit;
            D_00438640[port][i] = 30;
        } else if (sys_pad[port] & bit) {
            D_00438640[port][i] -= D_00442CCC;
            if (D_00438640[port][i] <= 0) {
                sys_padRepeat[port] |= bit;
                D_00438640[port][i] = 5;
            }
        }
    }
    D_00438680[port] = sys_pad[port];

    if (port == 0) {
        switch (D_00442CD6) {
        case 0:
            if (scePadInfoMode(0, 0, 1, 0) == 4) {
                D_00442CD6 = 1;
            }
            break;
        case 1:
            if (scePadInfoMode(0, 0, 2, 0) != 0) {
                if (scePadSetMainMode(0, 0, 1, 3) == 1) {
                    D_00442CD6 = 2;
                }
            }
            break;
        case 2:
            if (scePadGetReqState(0, 0) == 1) {
                D_00442CD6 = 0;
            }
            if (scePadGetReqState(0, 0) == 0) {
                D_00442CD6 = 0xFF;
            }
            break;
        }
    }
}
