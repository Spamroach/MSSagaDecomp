#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscFileRef {
    u16 fileNo;
    u16 refCount;
} DiscFileRef;
extern DiscFileRef D_003D78D0[20];
/* code */
/* Adds a reference to a file number in the reference table (new entry if absent); -1 if the table is full. */
s32 DISC_RegistReadOnly(u16 fileNo)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (D_003D78D0[i].fileNo == fileNo) {
            D_003D78D0[i].refCount++;
            return 0;
        }
        if (D_003D78D0[i].fileNo == 0xFFFF) {
            D_003D78D0[i].fileNo = fileNo;
            D_003D78D0[i].refCount = 1;
            return 0;
        }
    }
    return -1;
}
