#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefLocasWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3[3][2]; u8 pad9[3]; s32 unkC[3]; s16 unk18[3]; u8 pad1E[0x62]; } SefLocasWork;
extern SefLocasWork D_005F0B10[];
/* code */
/* Starts a unit's weapon locus (trail) display and resets its three trail slots. */
void SEF_WeaponLocasDispStart(u8 unit)
{
    SefLocasWork *work;
    s32 i;

    work = &D_005F0B10[unit];
    work->unk0 = 3;
    work->unk1 = 0;
    work->unk2 = 0;
    for (i = 0; i < 3; i++) {
        work->unk3[i][1] = 0xFF;
        work->unk3[i][0] = 0xFF;
        work->unkC[i] = -1;
        work->unk18[i] = 0;
    }
}
