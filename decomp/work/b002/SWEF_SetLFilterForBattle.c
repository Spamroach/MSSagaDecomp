#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefLFilter {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} SwefLFilter;
extern SwefLFilter D_003CA910;
extern void *memset(void *dst, s32 c, u32 n);
/* code */
/* Sets the battle light filter from a copy of the given settings (marked active), or clears it when NULL. */
void SWEF_SetLFilterForBattle(SwefLFilter *filter)
{
    if (filter == NULL) {
        memset(&D_003CA910, 0, sizeof(SwefLFilter));
        return;
    }
    D_003CA910 = *filter;
    D_003CA910.unk10 = 1;
}
