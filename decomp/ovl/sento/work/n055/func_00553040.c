#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefPartEffect { u8 count; u8 mask; } SefPartEffect;
extern SefPartEffect D_0059CA50[];
extern SefPartEffect D_0059C958[];
extern SefPartEffect D_0059C790[];
extern s32 func_0053D8D8(u8 id);
extern s32 SEF_FuncRgst(u16 kind, u8 unit, u8 target, u16 arg3, u16 arg4, u16 arg5, s16 arg6);
/* code */
/* Registers the effects of a unit's equipped parts and of its MS; unlocks the effect data file when none were registered. */
void func_00553040(u8 no, u8 kind, u8 arg)
{
    GlbRec1DA8 *ms;
    GlbRec1BAE8 *teki;
    SefPartEffect *effect;
    s32 registered;
    s32 special;
    s32 i;
    s32 j;
    s32 next;
    u8 *parts;
    u8 *tekiParts;
    u16 part;

    special = 0;
    registered = 0;
    if (no < 6) {
        ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0];
        parts = (u8 *)&ms->unk52[6];
        /* the part index doubles as the effect counter; next keeps the slot */
        for (i = 0; i < 4; i = next) {
            next = i + 1;
            if (*(u16 *)(parts + (i << 1)) != 0xFFFF) {
                part = *(u16 *)(parts + (i << 1));
                if ((u16)(part - 0x16B) <= 8) {
                    special = 1;
                }
                for (i = 0; i < D_0059CA50[part - 0x15F].count; i++) {
                    registered = 1;
                    SEF_FuncRgst(kind, no, no, part, i, arg, 1);
                }
            }
        }
        effect = &D_0059C958[ms->unk52[0]];
        for (j = 0; j < effect->count; j++) {
            if (special != 1 || ((effect->mask >> j) & 1) == 0) {
                SEF_FuncRgst(kind, no, no, ms->unk52[0], j, arg, 1);
                registered = 1;
            }
        }
    } else {
        teki = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[no - 6].unk0].unk2];
        if (func_0053D8D8(no) == 0) {
            tekiParts = (u8 *)&teki->unk3A[6];
            for (i = 0; i < 4; i = next) {
                next = i + 1;
                if (*(u16 *)(tekiParts + (i << 1)) != 0xFFFF) {
                    part = *(u16 *)(tekiParts + (i << 1));
                    if ((u16)(part - 0x16B) <= 8) {
                        special = 1;
                    }
                    for (i = 0; i < D_0059CA50[part - 0x15F].count; i++) {
                        registered = 1;
                        SEF_FuncRgst(kind, no, no, part, i, arg, 1);
                    }
                }
            }
            effect = &D_0059C958[teki->unk3A[0]];
            for (j = 0; j < effect->count; j++) {
                if (special != 1 || ((effect->mask >> j) & 1) == 0) {
                    SEF_FuncRgst(kind, no, no, teki->unk3A[0], j, arg, 1);
                    registered = 1;
                }
            }
        } else {
            effect = &D_0059C790[teki->unk3A[0]];
            for (j = 0; j < effect->count; j++) {
                SEF_FuncRgst(kind, no, no, teki->unk3A[0], j, arg, 1);
            }
        }
    }
    if (registered == 0) {
        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x4162)));
        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x4162)));
    }
}
