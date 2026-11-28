#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00596BF0;
extern void func_0055A520(s16 id, f32 speed);
/* code */
/* Freezes the animations of the cockpit effect models (ids 0x469-0x473, 0x491-0x49A). */
void CPT_PauseOnEffectModelAnime(void)
{
    func_0055A520(0x469, 0.0f);
    func_0055A520(0x46A, 0.0f);
    func_0055A520(0x46B, 0.0f);
    func_0055A520(0x46C, 0.0f);
    func_0055A520(0x46D, 0.0f);
    func_0055A520(0x46E, 0.0f);
    func_0055A520(0x46F, 0.0f);
    func_0055A520(0x470, 0.0f);
    func_0055A520(0x471, 0.0f);
    func_0055A520(0x472, 0.0f);
    func_0055A520(0x473, 0.0f);
    func_0055A520(0x491, 0.0f);
    func_0055A520(0x492, 0.0f);
    func_0055A520(0x493, 0.0f);
    func_0055A520(0x494, 0.0f);
    func_0055A520(0x495, 0.0f);
    func_0055A520(0x496, 0.0f);
    func_0055A520(0x497, 0.0f);
    func_0055A520(0x498, 0.0f);
    func_0055A520(0x499, 0.0f);
    func_0055A520(0x49A, 0.0f);
    D_00596BF0 = 1;
}
