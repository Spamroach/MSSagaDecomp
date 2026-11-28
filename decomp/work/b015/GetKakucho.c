#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct EvtHaichiInfo { s32 index; u8 bits; u8 shift; u8 kakucho; u8 pad7; } EvtHaichiInfo;
extern void GetHaichiInfo(EvtHaichiInfo *info, u16 id);
/* code */
/* Returns the extension (sign/format) type of an event variable. */
s8 GetKakucho(u16 id)
{
    EvtHaichiInfo info;

    GetHaichiInfo(&info, id);
    return info.kakucho;
}
