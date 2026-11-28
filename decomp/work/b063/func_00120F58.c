#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_00121FE8(const char *fmt, ...);
/* code */
/* AnimationLoopCalc: wraps current into [start, end] in the direction of speed (debug-printf if it is outside on the wrong side). */
f32 func_00120F58(f32 start, f32 end, f32 current, f32 speed)
{
    f32 length = end - start;
    f32 result = current;
    f32 over;
    s32 loops;

    if (speed > 0.0f) {
        if (end < current) {
            over = current - end;
            if (length < over) {
                loops = over / length;
                over -= length * loops;
            } else if (over == length) {
                over = 0.0f;
            }
            result = start + over;
        } else if (current < start) {
            func_00121FE8("AnimationLoopCalc::current < start error \n");
            result = start;
        }
    } else if (speed < 0.0f) {
        if (current < start) {
            over = start - current;
            if (length < over) {
                loops = over / length;
                over -= length * loops;
            } else if (over == length) {
                over = 0.0f;
            }
            result = end - over;
        } else if (end < current) {
            func_00121FE8("AnimationLoopCalc::current > end error \n");
            result = end;
        }
    }
    return result;
}
