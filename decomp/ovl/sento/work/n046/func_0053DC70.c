#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SEF_FuncRgst2(u16 kind, u8 unit, u8 target, u16 arg3, f32 *scale, u8 *color, u16 pattern, u16 delay, s16 arg8);
extern void func_00536820(u16 id, u16 value);
extern void func_00536938(u32 startType, u32 stopType, u16 time, u16 delay);
extern u8 D_0059B610[][4];
extern u8 D_0059B630[][4];
/* code */
/* Registers the repeated hit effects of technique `tech` on a unit (count, colour, timing and sounds from the effect record). */
void func_0053DC70(u8 flags, u8 unit, u16 tech, u8 repeat, u8 delay, u8 time)
{
    f32 scale[3];
    u8 color[4];
    s32 gap;
    s32 step;
    s32 kind;
    u16 effNo;
    GlbRecBFA8 *rec;
    u8 left;
    u8 total;
    u8 pattern;
    u32 colorNo;
    s32 i;

    effNo = GLB_DATA->unk22FC[tech & 0x7FFF].unk20;
    rec = &GLB_DATA->unkBFA8[effNo];
    kind = rec->unk14 & 0x1F;
    scale[0] = scale[1] = (s16)rec->unk18 / 10.0f;
    scale[2] = (s16)rec->unk16 / 10.0f;
    if (tech & 0x8000) {
        if (effNo >= 0xB9 && effNo < 0xCF) {
            effNo = (u16)(effNo + 0x115);
        } else if ((u16)(effNo - 0x17) < 0x16) {
            effNo = (u16)(effNo + 0x1A1);
        } else if (effNo == 0x193) {
            effNo = 0x1DA;
        }
    }
    left = rec->unk1B;
    step = 0;
    if (flags & 1) {
        gap = time; /* the last parameter is the wave interval; its variable then holds the start time */
        total = repeat;
        time = delay;
    } else {
        time = 10;
        total = rec->unk1A;
        if (rec->unkF == 0x24) {
            gap = 6;
        } else if (rec->unkF == 5 || rec->unkF == 7 || rec->unkF == 9 || rec->unkF == 11 || rec->unkF == 13 ||
                   rec->unkF == 15 || rec->unkF == 17 || rec->unkF == 19 || rec->unkF == 21 || rec->unkF == 23 ||
                   rec->unkF == 25 || rec->unkF == 31 || rec->unkF == 33) {
            gap = 6;
        } else {
            gap = 0x10;
        }
        if (kind == 2 || kind == 3) {
            step = (left < 3) ? 0 : 2;
        }
    }
    pattern = 0;
    total = total * left;
    colorNo = rec->unk14 >> 5;
    if (flags & 8) {
        left = 1;
        total = 1;
    }
    switch (kind) {
    case 0:
        color[0] = color[1] = color[2] = color[3] = 0;
        for (i = 0; i < total; i++) {
            SEF_FuncRgst2(0x34, unit, unit, effNo, scale, color, pattern, time, 1);
            pattern++;
            if (pattern >= rec->unk1B) {
                pattern = 0;
            }
            left--;
            if (left == 0) {
                if (flags & 2) {
                    func_00536820(0x10E, time);
                }
                if (flags & 4) {
                    func_00536938(3, 0, 0, time);
                }
                left = rec->unk1B;
                time += gap;
            }
            time += step;
        }
        break;
    case 1:
    case 2:
        if (colorNo == 15) {
            break;
        }
        color[0] = D_0059B630[colorNo][0];
        color[1] = D_0059B630[colorNo][1];
        color[2] = D_0059B630[colorNo][2];
        color[3] = D_0059B630[colorNo][3];
        for (i = 0; i < total; i++) {
            SEF_FuncRgst2(0x32, unit, unit, effNo, scale, color, pattern, time, 1);
            pattern++;
            if (pattern >= rec->unk1B) {
                pattern = 0;
            }
            left--;
            if (left == 0) {
                if (flags & 2) {
                    if (kind == 1) {
                        func_00536820(0x10F, time);
                    } else {
                        func_00536820(0x10F, time);
                    }
                }
                if (flags & 4) {
                    func_00536938(3, 0, 0, time);
                }
                left = rec->unk1B;
                time += gap;
            }
            if (step != 0) {
                func_00536820(0x10F, time);
            }
            time += step;
        }
        break;
    case 3:
    case 4:
        if (colorNo == 15) {
            break;
        }
        color[0] = D_0059B630[colorNo][0];
        color[1] = D_0059B630[colorNo][1];
        color[2] = D_0059B630[colorNo][2];
        color[3] = D_0059B630[colorNo][3];
        for (i = 0; i < total; i++) {
            SEF_FuncRgst2(0x33, unit, unit, effNo, scale, color, pattern, time, 1);
            pattern++;
            if (pattern >= rec->unk1B) {
                pattern = 0;
            }
            left--;
            if (left == 0) {
                if (flags & 2) {
                    if (kind == 4) {
                        func_00536820(0x111, time);
                    } else {
                        func_00536820(0x111, time);
                    }
                }
                if (flags & 4) {
                    func_00536938(3, 0, 0, time);
                }
                left = rec->unk1B;
                time += gap;
            }
            if (step != 0) {
                func_00536820(0x10F, time);
            }
            time += step;
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 16:
        if (colorNo == 15) {
            break;
        }
        color[0] = D_0059B610[colorNo][0];
        color[1] = D_0059B610[colorNo][1];
        color[2] = D_0059B610[colorNo][2];
        color[3] = D_0059B610[colorNo][3];
        for (i = 0; i < total; i++) {
            SEF_FuncRgst2(0x31, unit, unit, effNo, scale, color, pattern, time, 1);
            pattern++;
            if (pattern >= rec->unk1B) {
                pattern = 0;
            }
            left--;
            if (left == 0) {
                if (flags & 2) {
                    switch (kind) {
                    case 5:
                        func_00536820(0x113, time);
                        break;
                    case 6:
                        func_00536820(0x112, time);
                        break;
                    case 7:
                    case 16:
                        func_00536820(0x114, time);
                        break;
                    case 8:
                        func_00536820(0x10F, time);
                        break;
                    }
                }
                if (flags & 4) {
                    func_00536938(3, 0, 0, time);
                }
                left = rec->unk1B;
                time += gap;
            }
            if (step != 0) {
                switch (kind) {
                case 5:
                    func_00536820(0x113, time);
                    break;
                case 6:
                    func_00536820(0x112, time);
                    break;
                case 7:
                case 16:
                    func_00536820(0x114, time);
                    break;
                case 8:
                    func_00536820(0x10F, time);
                    break;
                }
            }
            time += step;
        }
        break;
    case 15:
    case 17:
        if (colorNo == 15) {
            break;
        }
        time = 1;
        color[0] = D_0059B610[colorNo][0];
        color[1] = D_0059B610[colorNo][1];
        color[2] = D_0059B610[colorNo][2];
        color[3] = D_0059B610[colorNo][3];
        for (i = 0; i < total; i++) {
            SEF_FuncRgst2(0x35, unit, unit, effNo, scale, color, pattern, time, 1);
            pattern++;
            if (pattern < rec->unk1B) {
            } else {
                pattern = 0;
            }
            left--;
            if (left == 0) {
                if (flags & 2) {
                    func_00536820(0x135, time);
                }
                if (flags & 4) {
                    func_00536938(3, 0, 0, time);
                }
                left = rec->unk1B;
                time += gap;
            }
            if (step != 0) {
                func_00536820(0x135, time);
            }
            time += step;
        }
        break;
    }
}
