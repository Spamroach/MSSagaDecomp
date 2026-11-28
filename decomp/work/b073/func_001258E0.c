#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfSystem { FsfFontSlot fonts[2]; FsfFontSlot *curSlot; FsfCurrent cur; u8 padC8[0x14]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfSystem;
extern FsfSystem D_004431C8;
typedef struct FsfFocus { s16 x; s16 y; u16 width; u8 pad6[2]; s16 unk8; u8 padA[2]; f32 posX; f32 posY; u8 pad14[4]; u16 clipEnable; u8 pad1A[2]; } FsfFocus;
typedef struct FsfDrawState { f32 size; f32 scale; FsfColor color; FsfFocus focus; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; u16 priority; u16 timing; u16 flags; u8 pad3E[2]; f32 zoom; s16 scaleX; s16 scaleY; FsfColor tint; } FsfDrawState;
typedef struct FsfDispRange { f32 left; f32 right; f32 top; f32 bottom; s32 unk10; f32 lineTop; f32 lineBottom; s32 charCount; } FsfDispRange;
typedef struct FsfDrawWork { FsfDrawState cur; FsfDrawState saved; FsfDispRange disp; u8 padB8[8]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfDrawWork;
extern void func_00125F98(s32 prim, f32 dx, f32 dy);
/* code */
/* Makes the current line at least the given height, shifting its glyphs according to the baseline mode. */
void func_001258E0(f32 height)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431C8.cur;
    FsfDispRange *disp = &work->disp;
    f32 bottom = disp->lineBottom;
    f32 grow = height - (bottom - disp->lineTop);
    s32 i;

    if (work->cur.baseLine == 0) {
        if (grow > 0.0f) {
            if (work->cur.flags & 0x800) {
                disp->lineBottom = bottom + grow;
                for (i = D_004431C8.primBusy - 2 - disp->unk10; i >= 0; i--) {
                    func_00125F98(D_004431C8.primId + disp->unk10 + i, 0.0f, grow);
                }
            } else {
                func_00125F98(D_004431C8.primId + D_004431C8.primBusy - 1, 0.0f, -grow);
            }
        } else if (grow < 0.0f) {
            func_00125F98(D_004431C8.primId + D_004431C8.primBusy - 1, 0.0f, -grow);
        }
    } else if (work->cur.baseLine == 1) {
        if (grow > 0.0f) {
            if (work->cur.flags & 0x800) {
                disp->lineBottom = bottom + grow;
                grow *= 0.5f;
                for (i = D_004431C8.primBusy - 2 - disp->unk10; i >= 0; i--) {
                    func_00125F98(D_004431C8.primId + disp->unk10 + i, 0.0f, grow);
                }
            } else {
                func_00125F98(D_004431C8.primId + D_004431C8.primBusy - 1, 0.0f, -grow * 0.5f);
            }
        } else if (grow < 0.0f) {
            func_00125F98(D_004431C8.primId + D_004431C8.primBusy - 1, 0.0f, -grow * 0.5f);
        }
    } else if (work->cur.baseLine == 2) {
        if (grow > 0.0f && (work->cur.flags & 0x800)) {
            disp->lineBottom = bottom + grow;
        }
    }
}
