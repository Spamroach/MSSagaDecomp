#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern s32 D_0052EE38;
extern s32 D_00543AC4;
extern s32 D_00543AC8;
extern s32 D_00543ACC;
extern char D_00543AD0[0x10] __attribute__((aligned(8)));
extern u8 D_00543B40[];
extern char *strcpy(char *dst, const char *src);
/* code */
/* Memory card check state machine: 0 = busy, 1 = save data can be made, 2 = no card, 3 = not enough free space. */
s32 func_0051DBF0(s32 port, s32 slot)
{
    s32 ret;

    switch (D_0052EE38) {
    case 0:
        MC_SetPort(port);
        MC_SetSlot(slot);
        D_0052EE38 = 1;
        break;
    case 1:
        if (MC_GetInfo(&D_00543AC4, &D_00543AC8, &D_00543ACC) == 1) {
            if (D_00543AC4 != 2) {
                D_0052EE38 = 0;
                return 2;
            }
            if (D_00543ACC == 0) {
                D_0052EE38 = 0;
                return 1;
            }
            strcpy(D_00543AD0, "/BASLUS-21270G*");
            D_0052EE38 = 2;
        }
        break;
    case 2:
        ret = MC_GetDir(D_00543AD0, 0x10, D_00543B40);
        if (ret == -1 || ret == -2) {
            D_0052EE38 = 0;
            return 2;
        }
        if (ret == -3) {
            printf("FREE = %d\n", D_00543AC8);
            printf("SECTOR_SIZE %d\n", 0x5E);
            if ((u32)D_00543AC8 < 0x5E) {
                D_0052EE38 = 0;
                return 3;
            }
            D_0052EE38 = 0;
            return 1;
        }
        if (ret > 0) {
            D_0052EE38 = 0;
            return 1;
        }
        break;
    }
    return 0;
}
