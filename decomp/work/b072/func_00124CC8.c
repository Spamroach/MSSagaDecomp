#include "common.h"
#include "game_decls.h"
/* decls */
typedef union FsfColor { B3dRGBA rgba; u32 word; u8 channel[4]; } FsfColor;
typedef struct FsfFocus { s16 x; s16 y; u16 width; u8 pad6[2]; s16 unk8; u8 padA[2]; f32 posX; f32 posY; u8 pad14[4]; u16 clipEnable; u8 pad1A[2]; } FsfFocus;
typedef struct FsfDrawState { f32 size; f32 scale; FsfColor color; FsfFocus focus; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; u16 priority; u16 timing; u16 flags; u8 pad3E[2]; f32 zoom; s16 scaleX; s16 scaleY; FsfColor tint; } FsfDrawState;
typedef struct FsfCurrentWork { FsfImage *image; FsfCurrent cur; } FsfCurrentWork;
extern FsfCurrentWork D_004431E0;
extern FsfDrawState D_004431E4;
typedef struct TextTagStack {
    f32 size[4];
    u8 color[4][3];
    u8 align[4];
    u8 font[4];
    u8 colorNo[4];
    u8 sa[4];
    u8 ss[4];
    u8 tb[4];
    u8 bl[4];
    u16 pr[4];
    s8 sizeDepth;
    s8 colorDepth;
    s8 alignDepth;
    s8 fontDepth;
    s8 colorNoDepth;
    s8 saDepth;
    s8 ssDepth;
    s8 tbDepth;
    s8 blDepth;
    s8 prDepth;
    u8 pad4A[2];
    s32 changed;
} TextTagStack;
extern double atof(const char *str);
extern s32 atoi(const char *str);
extern void func_00125368(s32 tag, u8 *src, u8 *dst);
/* code */
/* Applies one "<XX=arg>" / "</XX>" text tag, pushing or popping the current text attribute; returns the text after the tag. */
u8 *func_00124CC8(u8 *text, TextTagStack *stack)
{
    u8 arg[64];
    FsfDrawState *attr = &D_004431E4;
    u32 tag;
    s32 i;

    tag = text[0] | (text[1] << 8) | (text[2] << 16) | (text[3] << 24);
    if (text[3] == '=' && text[4] != '>') {
        func_00125368(tag, text + 4, arg);
    }
    text += 4;
    stack->changed = 0;
    switch (tag) {
    case 0x3D4E463C: /* <FN= */
        stack->font[stack->fontDepth++] = attr->unk30;
        attr->unk30 = atoi((char *)arg);
        break;
    case 0x4E462F3C: /* </FN */
        attr->unk30 = stack->font[--stack->fontDepth];
        break;
    case 0x3D53463C: /* <FS= */
        stack->size[stack->sizeDepth++] = attr->scale;
        attr->scale = (f32)atof((char *)arg) / (f32)D_004431E0.image->info->fontSize;
        stack->changed = 1;
        break;
    case 0x3D43533C: /* <SC= */
        stack->size[stack->sizeDepth++] = attr->scale;
        attr->scale = (f32)atof((char *)arg);
        stack->changed = 1;
        break;
    case 0x43532F3C: /* </SC */
    case 0x53462F3C: /* </FS */
        attr->scale = stack->size[--stack->sizeDepth];
        stack->changed = 1;
        break;
    case 0x3D4C433C: /* <CL= */
        for (i = 0; i < 3; i++) {
            stack->color[stack->colorDepth][i] = attr->color.channel[i];
        }
        stack->colorDepth++;
        for (i = 0; i < 3; i++) {
            attr->color.channel[i] = atoi((char *)&arg[i * 4]);
        }
        stack->changed = 2;
        break;
    case 0x4C432F3C: /* </CL */
        stack->colorDepth--;
        for (i = 0; i < 3; i++) {
            attr->color.channel[i] = stack->color[stack->colorDepth][i];
        }
        stack->changed = 2;
        break;
    case 0x3D4C413C: /* <AL= */
        stack->align[stack->alignDepth++] = attr->color.rgba.a;
        attr->color.rgba.a = atoi((char *)arg);
        stack->changed = 2;
        break;
    case 0x4C412F3C: /* </AL */
        attr->color.rgba.a = stack->align[--stack->alignDepth];
        stack->changed = 2;
        break;
    case 0x3D4E433C: /* <CN= */
        stack->colorNo[stack->colorNoDepth++] = attr->canning;
        attr->canning = atoi((char *)arg);
        break;
    case 0x4E432F3C: /* </CN */
        attr->canning = stack->colorNo[--stack->colorNoDepth];
        break;
    case 0x3D41533C: /* <SA= */
        stack->sa[stack->saDepth++] = attr->spaceSizeAS;
        attr->spaceSizeAS = atoi((char *)arg);
        break;
    case 0x41532F3C: /* </SA */
        attr->spaceSizeAS = stack->sa[--stack->saDepth];
        break;
    case 0x3D53533C: /* <SS= */
        stack->ss[stack->ssDepth++] = attr->spaceSizeSJ;
        attr->spaceSizeSJ = atoi((char *)arg);
        break;
    case 0x53532F3C: /* </SS */
        attr->spaceSizeSJ = stack->ss[--stack->ssDepth];
        break;
    case 0x3D42543C: /* <TB= */
        stack->tb[stack->tbDepth++] = attr->tabSize;
        attr->tabSize = atoi((char *)arg);
        break;
    case 0x42542F3C: /* </TB */
        attr->tabSize = stack->tb[--stack->tbDepth];
        break;
    case 0x3D4C423C: /* <BL= */
        stack->bl[stack->blDepth++] = attr->baseLine;
        attr->baseLine = atoi((char *)arg);
        break;
    case 0x4C422F3C: /* </BL */
        attr->baseLine = stack->bl[--stack->blDepth];
        break;
    case 0x3D52503C: /* <PR= */
        stack->pr[stack->prDepth++] = attr->priority;
        attr->priority = atoi((char *)arg);
        break;
    case 0x52502F3C: /* </PR */
        attr->priority = stack->pr[--stack->prDepth];
        break;
    default:
        return text - 4;
    }
    while (*text++ != '>') {
    }
    return text;
}
