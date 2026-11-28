#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct HaichiInfo { s32 index; u8 bits; u8 shift; u8 type; } HaichiInfo;
extern void GetHaichiInfo(HaichiInfo *info, u16 id);
extern s32 *evtHensu;
/* code */
/* Stores `value` into event variable `id`: a single bit, a bit field, or a whole word
 * (note: long is 64 bits with this compiler). */
void SetValue(u16 id, long value)
{
    HaichiInfo info;
    s32 *word;

    GetHaichiInfo(&info, id);
    word = &evtHensu[info.index];
    if (info.bits == 1) {
        if (value == 0) {
            *word &= ~(1 << info.shift);
        } else {
            *word |= 1 << info.shift;
        }
    } else if (info.bits < 32) {
        *word &= ~(((1 << info.bits) - 1) << info.shift);
        *word |= (value & ((1 << info.bits) - 1)) << info.shift;
    } else {
        *word = value & 0xFFFFFFFFL;
    }
}
