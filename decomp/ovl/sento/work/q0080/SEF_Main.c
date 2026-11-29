#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefWork { u8 pad0[4]; s32 unk4; u16 type; u16 kind; u16 unkC; u8 padE[2]; s32 unk10; u16 arg3; u16 arg4; u16 delay; s16 arg6; f32 scale[3]; u8 color[4]; s16 model[30]; u8 unit; u8 target; u8 pad6A[10]; } SefWork;
extern u16 D_005ED178[100];
extern u8 D_005ED240;
extern SefWork D_005ED4A0[100];
extern s32 sef_effectMain(s32 no);
extern void func_005739C0(void);
extern void func_00574128(void);
/* code */
/* Runs every registered battle effect each frame and frees the ones that finished. */
void SEF_Main(void)
{
    s32 i;

    if (D_005ED240 != 0) {
        for (i = 0; i < 100; i++) {
            if (D_005ED178[i] != 0xFFFF) {
                if (D_005ED4A0[i].delay == 0) {
                    if (sef_effectMain(i) == 1) {
                        D_005ED178[i] = 0xFFFF;
                        if (--D_005ED240 == 0) {
                            break;
                        }
                    }
                } else {
                    D_005ED4A0[i].delay--;
                }
            }
        }
    }
    func_005739C0();
    func_00574128();
}
