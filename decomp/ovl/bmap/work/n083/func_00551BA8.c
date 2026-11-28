#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvMainWork { u8 pad0[2]; s16 step; u8 pad4[0xA]; s16 mode; u32 flags; u8 pad14[0x4C]; s16 unk60; s16 unk62; u32 unk64; } CmmvMainWork;
extern s32 func_00551E48(CmmvMainWork *work);
extern void MEFFECT_Term(void);
extern void func_00555618(void);
/* code */
/* Final cleanup of the map main task: frees the encounter radar data, map effects, screen fade and the effect sub-system. */
void func_00551BA8(CmmvMainWork *work)
{
    func_00551E48(work);
    MEFFECT_Term();
    SWEF_FadeCancel();
    func_00555618();
}
