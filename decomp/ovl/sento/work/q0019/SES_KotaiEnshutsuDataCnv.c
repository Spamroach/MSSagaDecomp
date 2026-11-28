#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoActHit { u8 result; u8 pad1[0xB]; } SentoActHit;
typedef struct SentoActResult { u8 chara[0xD]; u8 kind; u16 waza; u8 pad10[2]; u8 unk12; u8 pad13[0x15]; u8 unk28; u8 pad29[9]; u8 unk32; u8 pad33[0x35]; u8 unk68; SentoActHit hit[11]; u8 unkED[11][12]; u8 pad171[3]; s32 unk174[11][12]; s16 unk384[11][12]; u8 unk48C[11][12]; s32 hp[11][12]; s16 tp[11][12]; u8 pad828[0x420]; } SentoActResult;
typedef struct SentoActU8Table { u8 v[11][12]; } SentoActU8Table;
typedef struct SentoActS16Table { s16 v[11][12]; } SentoActS16Table;
typedef struct SentoActS32Table { s32 v[11][12]; } SentoActS32Table;
extern SentoActResult actionResult[];
extern u8 D_005E0CC8;
extern u8 D_005E0CC9;
extern u8 D_005E0CCA;
extern s32 SentoNaibu_GetNowCharge(u8 id);
extern u32 SES_EnshutsuSaiseDataCnv(void);
/* code */
/* Builds the action result of a unit swap (kotai) between two units and converts it into play data.
 * The per-unit tables are reached through their own pointers (set up before the fill loop). */
void SES_KotaiEnshutsuDataCnv(u8 unitA, u8 unitB)
{
    SentoActResult *result = actionResult;
    SentoActResult *next = result + 1;
    SentoActU8Table *hit = (SentoActU8Table *)result->hit;
    SentoActU8Table *unkED = (SentoActU8Table *)result->unkED;
    SentoActS32Table *unk174 = (SentoActS32Table *)result->unk174;
    SentoActS16Table *unk384 = (SentoActS16Table *)result->unk384;
    SentoActU8Table *charge = (SentoActU8Table *)result->unk48C;
    SentoActS32Table *hp = (SentoActS32Table *)result->hp;
    SentoActS16Table *tp = (SentoActS16Table *)result->tp;
    s32 i;
    s32 j;
    s32 none;

    D_005E0CC8 = unitB;
    D_005E0CC9 = unitA;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 12; j++) {
            hit->v[i][j] = 0xFF;
        }
    }
    result->chara[0] = unitA;
    result->kind = 7;
    result->chara[1] = unitB;
    none = -1;
    result->chara[2] = none;
    result->unk28 = none;
    result->unk68 = 0;
    result->unk32 = SentoNaibu_GetNowCharge(unitB);
    unk174->v[unitA][0] = 0;
    unk384->v[unitA][0] = 0;
    unkED->v[unitA][0] = result->unk28;
    hp->v[unitA][0] = Naibu_GetNowHp(unitB);
    tp->v[unitA][0] = Naibu_GetNowTp(unitB);
    charge->v[unitA][0] = result->unk32;
    hit->v[unitB][0] = 7;
    result->unk12 = 1;
    unk174->v[unitB][0] = 0;
    unk384->v[unitB][0] = 0;
    unkED->v[unitB][0] = 0;
    hp->v[unitB][0] = Naibu_GetNowHp(unitA);
    tp->v[unitB][0] = Naibu_GetNowTp(unitA);
    charge->v[unitB][0] = SentoNaibu_GetNowCharge(unitA);
    next->chara[0] = 0xFF;
    SES_EnshutsuSaiseDataCnv();
    D_005E0CCA = 1;
}
