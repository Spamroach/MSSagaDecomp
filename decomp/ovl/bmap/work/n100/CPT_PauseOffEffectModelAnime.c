#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00596BF0;
extern void func_0055A520(s16 id, f32 speed);
/* code */
/* Resumes the animations of the cockpit effect models (ids 0x469-0x473, 0x491-0x49A) at normal speed. */
void CPT_PauseOffEffectModelAnime(void)
{
    func_0055A520(0x469, 1.0f);
    func_0055A520(0x46A, 1.0f);
    func_0055A520(0x46B, 1.0f);
    func_0055A520(0x46C, 1.0f);
    func_0055A520(0x46D, 1.0f);
    func_0055A520(0x46E, 1.0f);
    func_0055A520(0x46F, 1.0f);
    func_0055A520(0x470, 1.0f);
    func_0055A520(0x471, 1.0f);
    func_0055A520(0x472, 1.0f);
    func_0055A520(0x473, 1.0f);
    func_0055A520(0x491, 1.0f);
    func_0055A520(0x492, 1.0f);
    func_0055A520(0x493, 1.0f);
    func_0055A520(0x494, 1.0f);
    func_0055A520(0x495, 1.0f);
    func_0055A520(0x496, 1.0f);
    func_0055A520(0x497, 1.0f);
    func_0055A520(0x498, 1.0f);
    func_0055A520(0x499, 1.0f);
    func_0055A520(0x49A, 1.0f);
    D_00596BF0 = 0;
}
