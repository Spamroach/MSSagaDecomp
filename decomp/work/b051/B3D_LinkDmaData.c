#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dDmaMovie { s16 texture; u8 pad2[2]; void *data; s16 x; s16 y; s16 w; s16 h; u8 pad10[0x10]; } B3dDmaMovie;
typedef struct B3dDmaLink { u16 unk0; u16 flags; u8 pad4[4]; struct B3dDmaLink *next; u8 padC[8]; s32 unk14; s32 unk18; B3dDmaMovie movie; } B3dDmaLink;
extern B3dDmaLink *D_004430E8;
extern s32 D_00443118;
extern B3dDmaLink *D_00285E88;
extern void func_00121FE8(const char *fmt, ...);
/* code */
/* Marks a DMA data entry as used and links it into the draw list, ordered by handle. */
s32 B3D_LinkDmaData(s32 id)
{
    B3dDmaLink *entry;
    B3dDmaLink *prev;
    s32 i;

    if (id < 0 || id >= D_00443118) {
        func_00121FE8("B3D_LinkDmaData::handle error %d\n", id);
        return -1;
    }
    entry = &D_004430E8[id];
    if (entry->flags & 0x8000) {
        func_00121FE8("B3D_LinkDmaData::handle used error %d\n", id);
        return -1;
    }
    if (id == 0) {
        entry->next = D_00285E88;
        D_00285E88 = entry;
    } else {
        for (i = id - 1; i >= 0; i--) {
            prev = &D_004430E8[i];
            if (prev->flags & 0x8000) {
                entry->next = prev->next;
                prev->next = entry;
                break;
            }
        }
        if (i < 0) {
            entry->next = D_00285E88;
            D_00285E88 = entry;
        }
    }
    entry->flags |= 0x8000;
    return id;
}
