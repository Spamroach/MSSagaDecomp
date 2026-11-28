#include "common.h"
#include "game_decls.h"
/* decls */
extern void *func_0011BFE8(void *frame, s32 unused);
/* code */
/* Marks a particle frame (sets flag bit 2 through func_0011BFE8). */
void B3D_ParticleSetMark(void *frame)
{
    func_0011BFE8(frame, 0);
}
