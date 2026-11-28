#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns 1 if the character can counterattack (kinds 0/2/4/6/7 without slot value 0x38), 0 if not, -1 for a bad number. */
s32 SentoNaibu_ChargeHangekiChk(u16 charNo)
{
    GlbRec12024 *chara;
    s32 i;

    if (charNo >= 0x6F) {
        return -1;
    }
    chara = &GLB_DATA->unk12024[charNo];
    switch (chara->unk1A) {
    case 0:
    case 2:
    case 4:
    case 6:
    case 7:
        for (i = 0; i < 3; i++) {
            if (chara->unk1C[i] == 0x38) {
                goto cannot;
            }
        }
        return 1;
    }
cannot:
    return 0;
}
