#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct EvtHaichiInfo { s32 index; u8 bits; u8 shift; u8 kakucho; u8 pad7; } EvtHaichiInfo;
extern void GetHaichiInfo(EvtHaichiInfo *info, u16 id);
extern s32 *evtHensu;
/* code */
/* Writes value into the bit field of event variable id. */
void EvtSetHensu(s32 id, s32 value)
{
    EvtHaichiInfo info;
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
        *word = value;
    }
}
