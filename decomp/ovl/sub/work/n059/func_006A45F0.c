#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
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
typedef struct GlbData { s32 unk0; u16 unk4[983]; u8 unk7B2[983]; u8 unkB89[6]; u8 unkB8F; GlbRecB90 unkB90[6]; GlbRecBD8 unkBD8[45]; GlbRec1880 unk1880[11]; GlbRec1DA8 unk1DA8[11]; GlbRec22FC unk22FC[983]; GlbRecBC94 unkBC94[131]; u8 padBFA6[2]; GlbRecBFA8 unkBFA8[440]; GlbRecF6A8 unkF6A8[412]; GlbRec116D8 unk116D8[70]; GlbRec12024 unk12024[111]; u8 pad12F51; u8 unk12F52; u8 unk12F53; u16 unk12F54[4]; u16 unk12F5C; u8 unk12F5E; u8 pad12F5F; GlbRec12F60 unk12F60[5]; GlbRec12FB0 unk12FB0[270]; GlbRec144C8 unk144C8[270]; GlbRec1BAE8 unk1BAE8[270]; u8 playHour; u8 playMinute; u8 playSecond; u8 unk22463[270]; u8 unk22571; u8 unk22572; u8 unk22573; u8 unk22574; u8 unk22575; u8 unk22576; u8 unk22577; u8 unk22578; u8 pad22579; u16 unk2257A; s32 unk2257C[3]; s32 unk22588[3]; s32 unk22594[3]; s32 unk225A0[3]; u8 unk225AC; u8 unk225AD; u8 unk225AE; u8 unk225AF; u8 unk225B0; u8 pad225B1[3]; s32 unk225B4[175]; u16 unk22870; u16 unk22872; u16 unk22874; u8 pad22876[2]; s32 unk22878; s32 unk2287C; u8 unk22880[683]; u8 pad22B2B; s32 unk22B2C; s32 unk22B30; GlbRec22B34 unk22B34[27]; u8 unk22C78; u8 unk22C79[6]; u8 unk22C7F[6][2]; u8 pad22C8B; u16 unk22C8C[6][2]; u16 unk22CA4[6][2]; u16 unk22CBC[6][2]; u16 unk22CD4[6][2]; u16 unk22CEC[2]; u16 unk22CF0[6][2]; u16 unk22D08[2]; u16 unk22D0C[2]; u16 unk22D10[2]; u16 unk22D14[2]; u8 unk22D18; u8 pad22D19; u16 unk22D1A; u16 unk22D1C; u16 unk22D1E; u8 unk22D20; u8 unk22D21; u8 unk22D22; u8 unk22D23; u16 unk22D24; u8 pad22D26[2]; s32 unk22D28; s8 unk22D2C; u8 unk22D2D[6]; u8 pad22D33; s32 unk22D34[3]; } GlbData;
#define GLB_DATA ((GlbData *)0x01FDD000)
extern s32 Naibu_GetMsJyotaiIjyo(u8 no, s8 *dst);
typedef struct ZukanEnemyEntry { char *name; u16 id; s8 unk6; u8 pad7; } ZukanEnemyEntry;
extern ZukanEnemyEntry D_006ACD00[];
typedef struct ZukanModelAnim { u8 pad0[0xE]; s16 unkE; u8 pad10[0x18]; s16 anim; s16 nextAnim; s32 unk2C; f32 duration; s32 unk34; f32 speed; } ZukanModelAnim;
extern u8 D_006AAE50[];
extern u16 D_006AAEA8[];
extern s32 D_006AD8C8;
extern s8 D_006AD8CC;
extern u16 D_006AD8CE;
extern s32 D_006C6C80;
/* code */
/* Loads the idle motion that fits the enemy's weapon (or its fixed motion for a non-MS enemy) and starts it on the encyclopedia model; returns 1 when done. */
s32 func_006A45F0(s32 enemyNo)
{
    ZukanEnemyEntry *entry;
    GlbRec1BAE8 *ms;
    GlbRecBFA8 *weapon;
    ZukanModelAnim *model;
    u8 *data;
    s32 handle;
    s32 anim;
    s32 best;
    u32 kind;
    s32 i;
    if (D_006AD8C8 != enemyNo && D_006C6C80 != 0) {
        DISC_ReadCancel(D_006AD8CC);
        D_006C6C80 = 0;
    }
    if (D_006C6C80 == 0) {
        entry = &D_006ACD00[enemyNo];
        D_006AD8C8 = enemyNo;
        best = -1;
        kind = LDMS_CheckEnemyMS(GLB_DATA->unk12FB0[entry->id].unk2);
        ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[entry->id].unk2];
        if (kind < 2) {
            D_006AD8CE = 0x43C6;
            for (i = 0; i < 6; i++) {
                if (ms->unk22[i].type != 0xFFFF) {
                    weapon = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20];
                    if (weapon->unkE == 1 && best < (s16)weapon->unk2) {
                        switch (weapon->unkF) {
                        case 5:
                        case 6:
                        case 7:
                        case 8:
                        case 9:
                        case 10:
                            D_006AD8CE = 0x43C7;
                            break;
                        case 11:
                        case 12:
                            D_006AD8CE = 0x43C8;
                            break;
                        case 13:
                        case 14:
                            D_006AD8CE = 0x43C9;
                            break;
                        case 15:
                        case 16:
                            D_006AD8CE = 0x43CA;
                            break;
                        default:
                            continue;
                        }
                        best = (s16)weapon->unk2;
                    }
                }
            }
        } else if (kind == 2) {
            D_006AD8CE = D_006AAEA8[D_006AAE50[ms->unk3A[0] - 0x10C]];
        }
        D_006AD8CC = _DISC_RegistReadFile(D_006AD8CE, 4, 0xFFFFFFFF);
        if (D_006AD8CC >= 0) {
            D_006C6C80 = 1;
        }
    } else if (D_006C6C80 == 1) {
        if (DISC_ReadEndChk(D_006AD8CC) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(D_006AD8CE));
            data = FIFO_GetAddress(handle);
            if (LDMS_CheckEnemyMS(GLB_DATA->unk12FB0[D_006ACD00[enemyNo].id].unk2) != 2) {
                anim = B3D_SetAnimation((B3dChunkHeader *)(data + data[0xC]), 0x16);
            } else {
                anim = B3D_SetAnimation((B3dChunkHeader *)data, 0x16);
            }
            FIFO_OpenMemory(handle);
            model = (ZukanModelAnim *)B3D_GetModel(3);
            model->anim = anim;
            model->nextAnim = -1;
            model->unk2C = 0;
            model->unkE |= 2;
            model->duration = B3D_GetAnimationDuration(model->anim);
            model->speed = 1.0f;
            model->unk34 = 0;
            D_006AD8CE = 0xFFFF;
            D_006AD8CC = -1;
            D_006C6C80 = 0;
            return 1;
        }
    }
    return 0;
}
