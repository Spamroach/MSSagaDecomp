#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscFileRef {
    u16 fileNo;
    u16 refCount;
} DiscFileRef;
extern DiscFileRef D_003D78D0[20];
/* code */
/* Drops a reference to a file number; when it reaches zero the entry is removed and the table compacted. */
s32 func_0010BF68(u16 fileNo)
{
    s32 i;
    s32 j;

    for (i = 0; i < 20; i++) {
        if (D_003D78D0[i].fileNo == fileNo) {
            if (--D_003D78D0[i].refCount == 0) {
                for (j = i; j < 19; j++) {
                    D_003D78D0[j].fileNo = D_003D78D0[j + 1].fileNo;
                    D_003D78D0[j].refCount = D_003D78D0[j + 1].refCount;
                }
                D_003D78D0[j].fileNo = 0xFFFF;
                D_003D78D0[j].refCount = 0;
            }
            return 0;
        }
    }
    return -1;
}
