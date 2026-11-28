#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct GlbPartyRec { u8 charaNo; u8 unk1; u16 unk2; u16 unk4; u8 pad6[6]; } GlbPartyRec;
typedef struct GlbMsRec { char name[14]; u8 unkE; u8 unkF; s32 unk10; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u16 unk1E; u16 unk20[28]; u16 unk58[14]; u8 unk74; u8 unk75; u8 pad76[2]; } GlbMsRec;
typedef struct GlbItemPair { u16 kind; u16 item; } GlbItemPair;
typedef struct GlbCharaRec { char name[18]; u8 unk12[3]; u8 unk15; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u16 unk1E; u8 unk20; u8 unk21; GlbItemPair unk22[6]; GlbItemPair unk3A[6]; u16 unk52; u16 unk54; u16 unk56; u16 unk58; u16 unk5A; u16 unk5C; u16 unk5E[4]; u8 unk66; u8 unk67; u8 unk68; u8 unk69; u8 unk6A; u8 unk6B; u8 unk6C; u8 unk6D; u8 unk6E; u8 unk6F; u8 unk70; u8 pad71[3]; s32 unk74; s32 unk78; } GlbCharaRec;
typedef struct GlbItemRec { char name[30]; u8 unk1E; u8 unk1F; u16 unk20; u8 pad22[2]; s32 unk24; } GlbItemRec;
typedef struct GlbRec6 { u8 unk0; u8 unk1; u8 unk2; u8 unk3; u8 unk4; u8 unk5; } GlbRec6;
typedef struct GlbGameData { s32 unk0; u8 pad4[0xB85]; u8 unkB89; u8 padB8A[5]; u8 unkB8F; GlbPartyRec party[8]; u8 padBF0[0xC90]; GlbMsRec ms[11]; GlbCharaRec chara[11]; GlbItemRec item[983]; GlbRec6 unkBC94[131]; } GlbGameData;
#define GLB_DATA ((GlbGameData *)0x01FDD000)
/* code */
/* Puts the first character into party slot 0 with its default MS data. */
void func_0051A928(void *data)
{
    GlbGameData *glb = GLB_DATA;

    glb->party[0].charaNo = 0;
    glb->party[0].unk1 = glb->chara[0].unk15;
    glb->party[0].unk2 = glb->ms[0].unk14;
    glb->party[0].unk4 = glb->chara[0].unk16;
}
