#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefLocasWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3[3][2]; u8 pad9[3]; s32 unkC[3]; s16 unk18[3]; u8 pad1E[0x62]; } SefLocasWork;
extern SefLocasWork D_005F0B10[];
/* code */
/* Ends a unit's weapon locus (trail) display by clearing its active flag. */
void SEF_WeaponLocasDispEnd(u8 unit)
{
    SefLocasWork *work;

    work = &D_005F0B10[unit];
    work->unk0 &= 0xFD;
}
