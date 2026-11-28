#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct GlbPartEntry { u16 type; u16 part; } GlbPartEntry;
typedef struct GlbRecB90 { u8 unk0; u8 unk1; u16 unk2; u16 unk4; u16 unk6; s32 unk8; } GlbRecB90;
typedef struct GlbRecBD8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u16 unk20[10]; u8 unk34[11]; u8 pad3F; s32 unk40; s32 unk44; } GlbRecBD8;
typedef struct GlbRec1880 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 unkF; s32 unk10; u16 unk14[6]; u16 unk20[28]; u16 unk58[14]; u8 unk74; u8 unk75; u16 unk76; } GlbRec1880;
typedef struct GlbRec1DA8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u8 unk20; u8 unk21; GlbPartEntry unk22[6]; GlbPartEntry unk3A[6]; u16 unk52[10]; u8 unk66[11]; u8 pad71[3]; s32 unk74; s32 unk78; } GlbRec1DA8;
typedef struct GlbRec22FC { u8 unk0; u8 pad1[0x1D]; u8 unk1E; u8 unk1F; u16 unk20; u8 pad22[2]; s32 unk24; } GlbRec22FC;
typedef struct GlbRecBC94 { u8 unk0; u8 unk1; u8 unk2; u8 unk3[2]; u8 unk5; } GlbRecBC94;
typedef struct GlbRecBFA8 { u8 unk0; u8 pad1; u16 unk2; u8 unk4; u8 unk5; u8 unk6; u8 unk7; u16 unk8; u16 unkA; u16 unkC; u8 unkE; u8 unkF; s32 unk10; u8 unk14; u8 pad15; u16 unk16; u16 unk18; u8 unk1A; u8 unk1B; u8 unk1C; u8 pad1D[3]; } GlbRecBFA8;
typedef struct GlbRecF6A8 { u8 unk0; u8 unk1; u16 unk2; u8 unk4; u8 pad5; u16 unk6; u16 unk8; u16 unkA; u16 unkC; u16 unkE; s32 unk10; } GlbRecF6A8;
typedef struct GlbRec116D8 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; } GlbRec116D8;
typedef struct GlbRec12024 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; u8 unk22; } GlbRec12024;
typedef struct GlbRec12F60 { u16 unk0; u16 unk2; s32 unk4; u8 unk8; u8 pad9; u16 unkA; s32 unkC; } GlbRec12F60;
typedef struct GlbRec12FB0 { u16 unk0; u16 unk2; u16 unk4; u16 unk6; u16 unk8; u8 unkA; u8 unkB; u16 unkC; u16 unkE; u8 unk10; u8 unk11; u8 unk12; u8 unk13; } GlbRec12FB0;
typedef struct GlbRec144C8 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 padF; u16 unk10[6]; u16 unk1C[28]; u16 unk54[14]; } GlbRec144C8;
typedef struct GlbRec1BAE8 { u8 unk0; u8 pad1[0x12]; u8 unk13; s32 unk14; u16 unk18[4]; u16 unk20; GlbPartEntry unk22[6]; u16 unk3A[10]; u8 unk4E[11]; u8 pad59[3]; s32 unk5C; s32 unk60; } GlbRec1BAE8;
typedef struct GlbRec22B34 { s32 unk0; s32 unk4; s32 unk8; } GlbRec22B34;
typedef struct GlbData {
    s32 unk0;
    u16 unk4[983];
    u8 unk7B2[983];
    u8 unkB89[6];
    u8 unkB8F;
    GlbRecB90 unkB90[6];
    GlbRecBD8 unkBD8[45];
    GlbRec1880 unk1880[11];
    GlbRec1DA8 unk1DA8[11];
    GlbRec22FC unk22FC[983];
    GlbRecBC94 unkBC94[131];
    u8 padBFA6[2];
    GlbRecBFA8 unkBFA8[440];
    GlbRecF6A8 unkF6A8[412];
    GlbRec116D8 unk116D8[70];
    GlbRec12024 unk12024[111];
    u8 pad12F51;
    u8 unk12F52;
    u8 unk12F53;
    u16 unk12F54[4];
    u16 unk12F5C;
    u8 unk12F5E;
    u8 pad12F5F;
    GlbRec12F60 unk12F60[5];
    GlbRec12FB0 unk12FB0[270];
    GlbRec144C8 unk144C8[270];
    GlbRec1BAE8 unk1BAE8[270];
    u8 playHour;
    u8 playMinute;
    u8 playSecond;
    u8 unk22463[270];
    u8 unk22571;
    u8 unk22572;
    u8 unk22573;
    u8 unk22574;
    u8 unk22575;
    u8 unk22576;
    u8 unk22577;
    u8 unk22578;
    u8 pad22579;
    u16 unk2257A;
    s32 unk2257C[3];
    s32 unk22588[3];
    s32 unk22594[3];
    s32 unk225A0[3];
    u8 unk225AC;
    u8 unk225AD;
    u8 unk225AE;
    u8 unk225AF;
    u8 unk225B0;
    u8 pad225B1[3];
    s32 unk225B4[175];
    u16 unk22870;
    u16 unk22872;
    u16 unk22874;
    u8 pad22876[2];
    s32 unk22878;
    s32 unk2287C;
    u8 unk22880[683];
    u8 pad22B2B;
    s32 unk22B2C;
    s32 unk22B30;
    GlbRec22B34 unk22B34[27];
    u8 unk22C78;
    u8 unk22C79[6];
    u8 unk22C7F[6][2];
    u8 pad22C8B;
    u16 unk22C8C[6][2];
    u16 unk22CA4[6][2];
    u16 unk22CBC[6][2];
    u16 unk22CD4[6][2];
    u16 unk22CEC[2];
    u16 unk22CF0[6][2];
    u16 unk22D08[2];
    u16 unk22D0C[2];
    u16 unk22D10[2];
    u16 unk22D14[2];
    u8 unk22D18;
    u8 pad22D19;
    u16 unk22D1A;
    u16 unk22D1C;
    u16 unk22D1E;
    u8 unk22D20;
    u8 unk22D21;
    u8 unk22D22;
    u8 unk22D23;
    u16 unk22D24;
    u8 pad22D26[2];
    s32 unk22D28;
    s8 unk22D2C;
    u8 unk22D2D[6];
    u8 pad22D33;
    s32 unk22D34[3];
} GlbData;
#define GLB_DATA ((GlbData *)0x01FDD000)
/* code */
/* Resets the whole global game data block (save data image at 0x01FDD000) to its new-game defaults. */
void GLB_InitGlbData(void)
{
    s32 i;
    s32 j;

    GLB_DATA->unk0 = 0;
    for (i = 0; i < 983; i++) {
        GLB_DATA->unk4[i] = 0xFFFF;
        GLB_DATA->unk7B2[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        GLB_DATA->unkB89[i] = 0xFF;
    }
    GLB_DATA->unkB8F = 0;
    for (i = 0; i < 6; i++) {
        GLB_DATA->unkB90[i].unk0 = 0xFF;
        GLB_DATA->unkB90[i].unk1 = 0;
        GLB_DATA->unkB90[i].unk2 = 0;
        GLB_DATA->unkB90[i].unk4 = 0;
        GLB_DATA->unkB90[i].unk6 = 0;
        GLB_DATA->unkB90[i].unk8 = 0;
    }
    for (i = 0; i < 45; i++) {
        GLB_DATA->unkBD8[i].unk0 = 0;
        GLB_DATA->unkBD8[i].unk12 = 0;
        GLB_DATA->unkBD8[i].unk13 = 0;
        GLB_DATA->unkBD8[i].unk14 = 0;
        GLB_DATA->unkBD8[i].unk15 = 0;
        GLB_DATA->unkBD8[i].unk16[0] = 0;
        GLB_DATA->unkBD8[i].unk16[1] = 0;
        GLB_DATA->unkBD8[i].unk16[2] = 0;
        GLB_DATA->unkBD8[i].unk16[3] = 0;
        GLB_DATA->unkBD8[i].unk16[4] = 0;
        GLB_DATA->unkBD8[i].unk20[0] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[1] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[2] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[3] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[4] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[5] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[6] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[7] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[8] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk20[9] = 0xFFFF;
        GLB_DATA->unkBD8[i].unk34[0] = 0;
        GLB_DATA->unkBD8[i].unk34[1] = 0;
        GLB_DATA->unkBD8[i].unk34[2] = 0;
        GLB_DATA->unkBD8[i].unk34[3] = 0;
        GLB_DATA->unkBD8[i].unk34[4] = 0;
        GLB_DATA->unkBD8[i].unk34[5] = 0;
        GLB_DATA->unkBD8[i].unk34[6] = 0;
        GLB_DATA->unkBD8[i].unk34[7] = 0;
        GLB_DATA->unkBD8[i].unk34[8] = 0;
        GLB_DATA->unkBD8[i].unk34[9] = 0;
        GLB_DATA->unkBD8[i].unk34[10] = 0;
        GLB_DATA->unkBD8[i].unk40 = 0;
        GLB_DATA->unkBD8[i].unk44 = 0;
    }
    for (i = 0; i < 11; i++) {
        GLB_DATA->unk1880[i].unk0 = 0;
        GLB_DATA->unk1880[i].unkE = 0;
        GLB_DATA->unk1880[i].unkF = 0;
        GLB_DATA->unk1880[i].unk10 = 0;
        GLB_DATA->unk1880[i].unk14[0] = 0;
        GLB_DATA->unk1880[i].unk14[1] = 0;
        GLB_DATA->unk1880[i].unk14[2] = 0;
        GLB_DATA->unk1880[i].unk14[3] = 0;
        GLB_DATA->unk1880[i].unk14[4] = 0;
        GLB_DATA->unk1880[i].unk14[5] = 0;
        for (j = 0; j < 28; j++) {
            GLB_DATA->unk1880[i].unk20[j] = 0xFFFF;
        }
        for (j = 0; j < 14; j++) {
            GLB_DATA->unk1880[i].unk58[j] = 0xFFFF;
        }
        GLB_DATA->unk1880[i].unk74 = 0;
        GLB_DATA->unk1880[i].unk75 = 0;
        GLB_DATA->unk1880[i].unk76 = 0;
    }
    for (i = 0; i < 11; i++) {
        GLB_DATA->unk1DA8[i].unk0 = 0;
        GLB_DATA->unk1DA8[i].unk12 = 0;
        GLB_DATA->unk1DA8[i].unk13 = 0;
        GLB_DATA->unk1DA8[i].unk14 = 0;
        GLB_DATA->unk1DA8[i].unk15 = 0;
        GLB_DATA->unk1DA8[i].unk16[0] = 0;
        GLB_DATA->unk1DA8[i].unk16[1] = 0;
        GLB_DATA->unk1DA8[i].unk16[2] = 0;
        GLB_DATA->unk1DA8[i].unk16[3] = 0;
        GLB_DATA->unk1DA8[i].unk16[4] = 0;
        for (j = 0; j < 6; j++) {
            GLB_DATA->unk1DA8[i].unk22[j].type = 0;
            GLB_DATA->unk1DA8[i].unk22[j].part = 0;
            GLB_DATA->unk1DA8[i].unk3A[j].type = 0;
            GLB_DATA->unk1DA8[i].unk3A[j].part = 0;
        }
        GLB_DATA->unk1DA8[i].unk20 = 0;
        GLB_DATA->unk1DA8[i].unk21 = 0;
        GLB_DATA->unk1DA8[i].unk52[0] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[1] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[2] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[3] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[4] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[5] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[6] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[7] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[8] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk52[9] = 0xFFFF;
        GLB_DATA->unk1DA8[i].unk66[0] = 0;
        GLB_DATA->unk1DA8[i].unk66[1] = 0;
        GLB_DATA->unk1DA8[i].unk66[2] = 0;
        GLB_DATA->unk1DA8[i].unk66[3] = 0;
        GLB_DATA->unk1DA8[i].unk66[4] = 0;
        GLB_DATA->unk1DA8[i].unk66[5] = 0;
        GLB_DATA->unk1DA8[i].unk66[6] = 0;
        GLB_DATA->unk1DA8[i].unk66[7] = 0;
        GLB_DATA->unk1DA8[i].unk66[8] = 0;
        GLB_DATA->unk1DA8[i].unk66[9] = 0;
        GLB_DATA->unk1DA8[i].unk66[10] = 0;
        GLB_DATA->unk1DA8[i].unk74 = 0;
        GLB_DATA->unk1DA8[i].unk78 = 0;
    }
    for (i = 0; i < 983; i++) {
        GLB_DATA->unk22FC[i].unk0 = 0;
        GLB_DATA->unk22FC[i].unk1E = 0;
        GLB_DATA->unk22FC[i].unk1F = 0;
        GLB_DATA->unk22FC[i].unk20 = 0;
        GLB_DATA->unk22FC[i].unk24 = 0;
    }
    for (i = 0; i < 131; i++) {
        GLB_DATA->unkBC94[i].unk0 = 0;
        GLB_DATA->unkBC94[i].unk1 = 0;
        GLB_DATA->unkBC94[i].unk2 = 0;
        for (j = 0; j < 2; j++) {
            GLB_DATA->unkBC94[i].unk3[j] = 0;
        }
        GLB_DATA->unkBC94[i].unk5 = 0;
    }
    for (i = 0; i < 440; i++) {
        GLB_DATA->unkBFA8[i].unk0 = 0;
        GLB_DATA->unkBFA8[i].unk2 = 0;
        GLB_DATA->unkBFA8[i].unk4 = 0;
        GLB_DATA->unkBFA8[i].unk5 = 0;
        GLB_DATA->unkBFA8[i].unk6 = 0;
        GLB_DATA->unkBFA8[i].unk7 = 0;
        GLB_DATA->unkBFA8[i].unk8 = 0;
        GLB_DATA->unkBFA8[i].unkA = 0;
        GLB_DATA->unkBFA8[i].unkC = 0;
        GLB_DATA->unkBFA8[i].unkE = 0;
        GLB_DATA->unkBFA8[i].unkF = 0;
        GLB_DATA->unkBFA8[i].unk10 = 0;
        GLB_DATA->unkBFA8[i].unk14 = 0;
        GLB_DATA->unkBFA8[i].unk16 = 0;
        GLB_DATA->unkBFA8[i].unk18 = 0;
        GLB_DATA->unkBFA8[i].unk1A = 0;
        GLB_DATA->unkBFA8[i].unk1B = 0;
        GLB_DATA->unkBFA8[i].unk1C = 0;
    }
    for (i = 0; i < 412; i++) {
        GLB_DATA->unkF6A8[i].unk0 = 0;
        GLB_DATA->unkF6A8[i].unk1 = 0;
        GLB_DATA->unkF6A8[i].unk2 = 0;
        GLB_DATA->unkF6A8[i].unk4 = 0;
        GLB_DATA->unkF6A8[i].unk6 = 0;
        GLB_DATA->unkF6A8[i].unk8 = 0;
        GLB_DATA->unkF6A8[i].unkA = 0;
        GLB_DATA->unkF6A8[i].unkC = 0;
        GLB_DATA->unkF6A8[i].unkE = 0xFFFF;
        GLB_DATA->unkF6A8[i].unk10 = 0;
    }
    for (i = 0; i < 70; i++) {
        GLB_DATA->unk116D8[i].unk0 = 0;
        GLB_DATA->unk116D8[i].unk18 = 0;
        GLB_DATA->unk116D8[i].unk19 = 0xFF;
        GLB_DATA->unk116D8[i].unk1A = 0;
        GLB_DATA->unk116D8[i].unk1B = 0;
        for (j = 0; j < 3; j++) {
            GLB_DATA->unk116D8[i].unk1C[j] = 0xFF;
        }
        GLB_DATA->unk116D8[i].unk1F = 0;
        GLB_DATA->unk116D8[i].unk20 = 0;
        GLB_DATA->unk116D8[i].unk21 = 0;
    }
    for (i = 0; i < 111; i++) {
        GLB_DATA->unk12024[i].unk0 = 0;
        GLB_DATA->unk12024[i].unk18 = 0;
        GLB_DATA->unk12024[i].unk19 = 0xFF;
        GLB_DATA->unk12024[i].unk1A = 0;
        GLB_DATA->unk12024[i].unk1B = 0;
        for (j = 0; j < 3; j++) {
            GLB_DATA->unk12024[i].unk1C[j] = 0xFF;
        }
        GLB_DATA->unk12024[i].unk1F = 0;
        GLB_DATA->unk12024[i].unk20 = 0;
        GLB_DATA->unk12024[i].unk21 = 0;
        GLB_DATA->unk12024[i].unk22 = 0;
    }
    GLB_DATA->unk12F52 = 0;
    GLB_DATA->unk12F53 = 0;
    GLB_DATA->unk12F54[0] = 0xFFFF;
    GLB_DATA->unk12F54[1] = 0xFFFF;
    GLB_DATA->unk12F54[2] = 0xFFFF;
    GLB_DATA->unk12F54[3] = 0xFFFF;
    GLB_DATA->unk12F5C = 0xFFFF;
    GLB_DATA->unk12F5E = 0;
    for (i = 0; i < 5; i++) {
        GLB_DATA->unk12F60[i].unk0 = 0xFFFF;
        GLB_DATA->unk12F60[i].unk2 = 0;
        GLB_DATA->unk12F60[i].unk4 = 0;
        GLB_DATA->unk12F60[i].unk8 = 0;
        GLB_DATA->unk12F60[i].unkA = 0;
        GLB_DATA->unk12F60[i].unkC = 0;
    }
    for (i = 0; i < 270; i++) {
        GLB_DATA->unk12FB0[i].unk0 = 0;
        GLB_DATA->unk12FB0[i].unk2 = 0;
        GLB_DATA->unk12FB0[i].unk4 = 0;
        GLB_DATA->unk12FB0[i].unk6 = 0xFFFF;
        GLB_DATA->unk12FB0[i].unk8 = 0xFFFF;
        GLB_DATA->unk12FB0[i].unkA = 0;
        GLB_DATA->unk12FB0[i].unkB = 0;
        GLB_DATA->unk12FB0[i].unkC = 0;
        GLB_DATA->unk12FB0[i].unkE = 0;
        GLB_DATA->unk12FB0[i].unk10 = 0;
        GLB_DATA->unk12FB0[i].unk11 = 0;
        GLB_DATA->unk12FB0[i].unk12 = 0;
        GLB_DATA->unk12FB0[i].unk13 = 0;
    }
    for (i = 0; i < 270; i++) {
        GLB_DATA->unk144C8[i].unk0 = 0;
        GLB_DATA->unk144C8[i].unkE = 0;
        GLB_DATA->unk144C8[i].unk10[0] = 0;
        GLB_DATA->unk144C8[i].unk10[1] = 0;
        GLB_DATA->unk144C8[i].unk10[2] = 0;
        GLB_DATA->unk144C8[i].unk10[3] = 0;
        GLB_DATA->unk144C8[i].unk10[4] = 0;
        GLB_DATA->unk144C8[i].unk10[5] = 0;
        for (j = 0; j < 28; j++) {
            GLB_DATA->unk144C8[i].unk1C[j] = 0xFFFF;
        }
        for (j = 0; j < 14; j++) {
            GLB_DATA->unk144C8[i].unk54[j] = 0xFFFF;
        }
    }
    for (i = 0; i < 270; i++) {
        GLB_DATA->unk1BAE8[i].unk0 = 0;
        GLB_DATA->unk1BAE8[i].unk14 = 0;
        GLB_DATA->unk1BAE8[i].unk13 = 0;
        GLB_DATA->unk1BAE8[i].unk18[0] = 100;
        GLB_DATA->unk1BAE8[i].unk18[1] = 100;
        GLB_DATA->unk1BAE8[i].unk18[2] = 100;
        GLB_DATA->unk1BAE8[i].unk18[3] = 100;
        GLB_DATA->unk1BAE8[i].unk22[0].type = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk22[1].type = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk22[2].type = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk22[3].type = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk22[4].type = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk22[5].type = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[0] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[1] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[2] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[3] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[4] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[5] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[6] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[7] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[8] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk3A[9] = 0xFFFF;
        GLB_DATA->unk1BAE8[i].unk4E[0] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[1] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[2] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[3] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[4] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[5] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[6] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[7] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[8] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[9] = 0;
        GLB_DATA->unk1BAE8[i].unk4E[10] = 0;
        GLB_DATA->unk1BAE8[i].unk5C = 0;
        GLB_DATA->unk1BAE8[i].unk60 = 0;
    }
    GLB_DATA->playHour = 0;
    GLB_DATA->playMinute = 0;
    GLB_DATA->playSecond = 0;
    for (i = 0; i < 270; i++) {
        GLB_DATA->unk22463[i] = 0;
    }
    GLB_DATA->unk22571 = 0;
    GLB_DATA->unk22572 = 0;
    GLB_DATA->unk22573 = 1;
    GLB_DATA->unk22574 = 0;
    GLB_DATA->unk22575 = 0;
    GLB_DATA->unk22577 = 1;
    GLB_DATA->unk22578 = 0;
    GLB_DATA->unk22576 = 3;
    GLB_DATA->unk225AC = 1;
    GLB_DATA->unk2257A = 0;
    for (i = 0; i < 3; i++) {
        GLB_DATA->unk2257C[i] = 0;
        GLB_DATA->unk22594[i] = 0;
        GLB_DATA->unk22D34[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        GLB_DATA->unk22588[i] = 0;
        GLB_DATA->unk225A0[i] = 0;
    }
    GLB_DATA->unk225AD = 0;
    GLB_DATA->unk225AE = 0;
    for (i = 0; i < 175; i++) {
        GLB_DATA->unk225B4[i] = 0;
    }
    GLB_DATA->unk22870 = 0;
    GLB_DATA->unk22872 = 0;
    GLB_DATA->unk22874 = 0;
    GLB_DATA->unk22878 = -1;
    GLB_DATA->unk2287C = -1;
    for (i = 0; i < 683; i++) {
        GLB_DATA->unk22880[i] = 1;
    }
    GLB_DATA->unk225AF = 0;
    GLB_DATA->unk225B0 = 0;
    GLB_DATA->unk22B2C = 0;
    GLB_DATA->unk22D28 = 0;
    GLB_DATA->unk22B30 = 0;
    for (i = 0; i < 27; i++) {
        GLB_DATA->unk22B34[i].unk0 = 0;
        GLB_DATA->unk22B34[i].unk4 = 0;
        GLB_DATA->unk22B34[i].unk8 = 0;
    }
    GLB_DATA->unk22C78 = 0;
    for (i = 0; i < 6; i++) {
        GLB_DATA->unk22C79[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            GLB_DATA->unk22C7F[i][j] = 0;
            GLB_DATA->unk22C8C[i][j] = 0;
            GLB_DATA->unk22CA4[i][j] = 0;
            GLB_DATA->unk22CBC[i][j] = 0;
            GLB_DATA->unk22CD4[i][j] = 0;
            GLB_DATA->unk22CF0[i][j] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        GLB_DATA->unk22CEC[i] = 0;
        GLB_DATA->unk22D08[i] = 0;
        GLB_DATA->unk22D0C[i] = 0;
        GLB_DATA->unk22D10[i] = 0;
        GLB_DATA->unk22D14[i] = 0;
    }
    GLB_DATA->unk22D18 = 0;
    GLB_DATA->unk22D1A = 100;
    GLB_DATA->unk22D1C = 0;
    GLB_DATA->unk22D1E = 100;
    GLB_DATA->unk22D20 = 0;
    GLB_DATA->unk22D21 = 0;
    GLB_DATA->unk22D22 = 0;
    GLB_DATA->unk22D23 = 0;
    GLB_DATA->unk22D24 = 1;
    GLB_DATA->unk22D2C = -1;
    for (i = 0; i < 6; i++) {
        GLB_DATA->unk22D2D[i] = 0;
    }
}
