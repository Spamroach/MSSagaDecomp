#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpcEntry { u16 type; u16 cond; u16 flags; s16 id; s16 msNo; u8 padA[2]; f32 unkC; u8 pad10[4]; f32 radius; f32 pos[3]; u8 pad24[0xC]; f32 ofs[3]; u16 flags2; u8 pad3E[0xC]; s16 face0; u8 pad4C[4]; s16 face1; u8 pad52[0xC]; s16 obj0; s16 obj1; u8 pad62[0x20]; s8 objStart; s8 objNum; u8 pad84[0x28]; } FmapNpcEntry;
typedef struct FmapNpcBlock { u8 pad0[0x10]; u16 cond[4]; u8 pad18[0x18]; s16 entryNum; s16 gateNum; FmapNpcEntry entry[1]; } FmapNpcBlock;
extern HFaceAnimBuf *HFaceAnimGetBuf(s32 no);
extern void func_0052F780(s16 objNo, s32 arg1);
extern u8 FMAP_get_faceHandl[24];
/* code */
/* Releases the objects and face animations of every NPC of a list. */
void FMAP_NpcDelete(FmapNpcBlock *block)
{
    FmapNpcEntry *npc;
    s16 i;
    s16 j;

    npc = block->entry;
    for (i = 0; i < block->entryNum; i++) {
        switch (npc->type) {
        case 0:
        case 1:
        case 2:
            if (npc->objStart != -1) {
                for (j = 0; j < npc->objNum; j++) {
                    func_0052F780(j + npc->objStart, -1);
                }
                {
                    register s32 emptySlot __asm__("$2") = -1;
                    __asm__ ("" : "+r"(emptySlot));
                    npc->objStart = emptySlot;
                }
            }
            if (npc->obj0 != -1) {
                func_0052F780(npc->obj0, -1);
            }
            if (npc->obj1 != -1) {
                func_0052F780(npc->obj1, -1);
            }
            if (npc->face0 != -1) {
                HFaceAnimGetBuf(npc->face0)->flags = 0;
                FMAP_get_faceHandl[npc->face0] = 0;
                npc->face0 = -1;
            }
            if (npc->face1 != -1) {
                HFaceAnimGetBuf(npc->face1)->flags = 0;
                FMAP_get_faceHandl[npc->face1] = 0;
                npc->face1 = -1;
            }
            break;
        }
        switch (npc->type) {
        case 0:
        case 1:
        case 2:
            npc = (FmapNpcEntry *)((u8 *)npc + 0xAC);
            break;
        case 3:
            npc = (FmapNpcEntry *)((u8 *)npc + 8);
            break;
        }
    }
}
