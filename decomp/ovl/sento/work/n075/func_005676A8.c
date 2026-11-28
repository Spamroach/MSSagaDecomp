#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfColor { u8 r; u8 g; u8 b; u8 a; } MsfColor;
typedef struct MsfFormPart { u8 pad0[0x15]; u8 alpha; u8 pad16[6]; } MsfFormPart;
typedef struct MsfSprite { u8 pad0[0xC]; u8 unkC; u8 padD; u8 unkE; } MsfSprite;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; u8 pad14[0x18]; MsfColor *colors; u8 pad30[4]; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 padA; s16 width; s16 height; } MsfForm;
typedef struct MsfMsgAnim { s8 state; s8 unk1; s8 phase; u8 pad3; s32 (*callback)(s32 msg, s32 phase, s32 result); MsfForm *form; MsfForm local; u8 pad1C[4]; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurMesh { u8 pad0[0x60]; MsfColor *colors; } MsfPgcurMesh;
typedef struct MsfPgcurObj { u8 pad0[4]; MsfPgcurMesh *mesh; } MsfPgcurObj;
typedef struct MsfPgcurAnim { u8 pad0[6]; s8 phase; u8 pad7[9]; MsfPgcurObj *obj; u8 pad14[0x10]; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgTable { u32 magic; u16 count; u16 width; u8 data[4]; } MsfMsgTable;
typedef s32 (*MsfInsertCallBack)(s32 msg, s32 text, u16 code, s32 index, char **str);
typedef struct MsfMsgContext { s32 msg; s32 camera; MsfMsgTable *tables[4]; s32 tableCount; MsfInsertCallBack insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 *textTop; u8 *textPtr; s16 baseX; s16 baseY; s16 offsetX; s16 offsetY; u8 pad44[4]; f32 unk48; f32 speed; s16 unk50; u8 unk52; u8 unk53; f32 fade; s32 unk58[4]; s16 unk68; u8 pad6A[2]; f32 curSpeed; f32 fadeIn; f32 fadeOut; s32 unk78; s16 autoTrigger[2][2]; s16 unk84; s16 lineGap; s16 unk88; u8 pad8A[2]; u8 unk8C; u8 pad8D[0xB]; u16 lineHeight; u8 pad9A[2]; s16 unk9C; s16 unk9E; s16 unkA0; s16 unkA2; s32 unkA4; s32 unkA8; s16 unkAC; u8 padAE[0x50]; s16 unkFE; s16 unk100; u8 pad102[6]; s32 unk108; s32 unk10C; s16 unk110; s16 unk112; s32 unk114; u8 pad118[0x6C]; s32 unk184; s16 status; s16 busy; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[0xE]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; s16 unk1AC; u8 pad1AE[0x22]; u8 unk1D0; u8 pad1D1[3]; u16 unk1D4; u8 pad1D6[0xE]; s32 trigger[9]; MsfMsgAnim anim; MsfPgcurAnim pgcur; u8 pad258[6]; s8 edcurPhase; u8 pad25F[9]; MsfForm *edcurForm; u8 pad26C[0x1E]; s8 slcurPhase; u8 pad28B[9]; MsfForm *unk294Form; u8 pad298[0x18]; } MsfMsgContext;
typedef struct MsfSystem { MsfMsgContext *ctx; s32 unk4; Task *task; } MsfSystem;
extern MsfSystem D_0059E098;
extern s32 D_005ECB30;
extern s32 MSM_AttrForm(MsfForm *form, s32 attr);
extern void MSF_UpdateForm(MsfForm *form, u32 flags);
extern MsfMsgContext *MSF_MsgGetContext(s32 msg);
extern s32 MSF_MsgOff(s32 msg);
extern s32 MSF_MsgSetPosition(s32 msg, s16 x, s16 y);
extern s32 MSF_MsgGetSizeMax(s32 msg, s32 unused, s16 *width, s16 *height);
extern s32 MSF_MsgSetRegionFlag(s32 msg, u16 flag);
extern s32 MSF_MsgGetLetterNum(s32 msg);
extern s32 func_00568F80(MsfMsgContext *ctx, u8 *text, u8 *work, s32 count, s32 *len, s32 flag);
extern void func_00567370(Task *task);
extern void func_00567440(MsfMsgContext *ctx);
extern s32 func_005676A8(MsfMsgContext *ctx);
extern void func_005677D8(MsfMsgContext *ctx, s32 reset);
extern s32 func_005678A0(MsfMsgContext *ctx);
extern void func_00567980(MsfMsgContext *ctx);
extern void func_0056A5A0(MsfMsgContext *ctx);
extern void func_00569848(MsfMsgContext *ctx);
extern s32 func_0056AC28(MsfMsgContext *ctx);
/* code */
/* Looks up the text of a message context in its "MD2" text tables; returns the text address or 0. */
s32 func_005676A8(MsfMsgContext *ctx)
{
    MsfMsgTable *table;
    u32 offset = 0;
    s32 text = 0;
    s32 index;
    s32 i;

    for (i = 0; i < ctx->tableCount; i++) {
        table = ctx->tables[i];
        if (table == NULL || table->magic != 0x32444D) {
            continue;
        }
        index = FSF_BSearchSJ_asm(ctx->text, table->data + table->count * table->width, table->count);
        if (index < 0) {
            continue;
        }
        if (table->width == 1) {
            offset = *(table->data + index);
        } else if (table->width == 2) {
            offset = ((u16 *)table->data)[index];
        } else if (table->width == 4) {
            offset = ((u32 *)table->data)[index];
        }
        text = (s32)((u8 *)table + offset);
        break;
    }
    return text;
}
