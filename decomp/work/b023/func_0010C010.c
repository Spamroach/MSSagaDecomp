#include "common.h"
#include "game_decls.h"
/* decls */
extern u8 D_003D78C0[10];
/* code */
/* Releases the read entry with the given read id and frees the id; -1 if not found. */
s32 func_0010C010(s8 readId)
{
    DiscReadFile *file;
    s32 i;

    for (i = 0; i < 10; i++) {
        file = &D_003CABB0[i];
        if (file->handle == readId) {
            D_003D78C0[readId] = 0;
            file->fileId = 0xFFFF;
            file->handle = -1;
            D_003D7942 = 1;
            file->refCount = 0;
            file->unk8 = 0;
            file->flags = 0;
            file->unk5 = 0;
            file->unk6 = 0;
            file->unk7 = 0;
            file->unkC = 0;
            file->adxf = 0;
            return 0;
        }
    }
    return -1;
}
