#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void FMAP_LDMS_RemoveModel(u8 no);
/* code */
/* Removes the loaded model of MS slot 1 once it has finished loading. */
void FMAP_MS_close(void)
{
    s16 i;

    for (i = 1; i < 2; i++) {
        switch (LDMS_GetMSStat(i)) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            FMAP_LDMS_RemoveModel(i);
            break;
        }
    }
}
