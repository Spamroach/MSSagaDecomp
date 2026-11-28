#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_0();
extern Task *D_0059E1CC;
extern Task *D_0059E1C8;
typedef struct EvpfPachiChara { s32 charaNo; u8 pad4[0x64]; } EvpfPachiChara;
typedef struct EvpfPachiSlot { s32 handle; s16 state; u8 pad6[2]; u16 flags; u16 sleepTime; u8 padC[6]; s16 unk12; u8 pad14[8]; } EvpfPachiSlot;
typedef struct EvpfPachiWork { EvpfPachiChara chara[12]; u8 pad4E0[0x68]; EvpfPachiSlot slot[12]; } EvpfPachiWork;
typedef struct EvpfPakWork { void *data; f32 speed; f32 unk8; s32 unkC; u32 flags; B3dQuat quat; B3dV3d vec[3]; s16 charaNo; s16 unk4A; s16 unk4C; u8 pad4E[2]; } EvpfPakWork;
typedef struct EvpfPakData { u8 pad0[8]; f32 rate; u16 frames; u16 count; u16 code[1]; } EvpfPakData;
typedef struct EvpfPakMorph { B3dQuat qFrom; B3dQuat qTo; B3dV3d vFrom; B3dV3d vTo; f32 duration; f32 time; s32 flags; } EvpfPakMorph;
typedef struct EvpfPakModel { u8 pad0[0x448]; EvpfPakMorph morph[4]; } EvpfPakModel;
typedef struct RtQuatSlerpCache { B3dQuat raFrom; B3dQuat raTo; f32 omega; s32 nearlyZeroOm; } RtQuatSlerpCache;
extern void RtQuatSetupSlerpCache(B3dQuat *qpFrom, B3dQuat *qpTo, RtQuatSlerpCache *sCache);
#define RwV3dScaleMacro(o, a, s) MACRO_START { (o)->x = (a)->x * (s); (o)->y = (a)->y * (s); (o)->z = (a)->z * (s); } MACRO_STOP
#define RwV3dIncrementScaledMacro(o, a, s) MACRO_START { (o)->x += (a)->x * (s); (o)->y += (a)->y * (s); (o)->z += (a)->z * (s); } MACRO_STOP
#define RwSinMinusPiToPiMacro(result, x) MACRO_START { const f32 _x2 = (x) * (x); (result) = (x) + _x2 * (x) * (_x2 * (_x2 * (_x2 * (_x2 * (_x2 * 1.5896910e-10f + -2.5050760e-8f) + 2.7557314e-6f) + -1.9841270e-4f) + 8.3333338e-3f) + -0.16666667f); } MACRO_STOP
#define RtQuatSlerpMacro(qpResult, qpFrom, qpTo, rT, sCache) MACRO_START { if ((rT) <= 0.0f) { *(qpResult) = *(qpFrom); } else if (1.0f <= (rT)) { *(qpResult) = *(qpTo); } else { f32 rSclFrom = 1.0f - (rT); f32 rSclTo = (rT); if (!(sCache)->nearlyZeroOm) { rSclFrom *= (sCache)->omega; RwSinMinusPiToPiMacro(rSclFrom, rSclFrom); rSclTo *= (sCache)->omega; RwSinMinusPiToPiMacro(rSclTo, rSclTo); } RwV3dScaleMacro(&(qpResult)->imag, &(sCache)->raFrom.imag, rSclFrom); RwV3dIncrementScaledMacro(&(qpResult)->imag, &(sCache)->raTo.imag, rSclTo); (qpResult)->real = (sCache)->raFrom.real * rSclFrom + (sCache)->raTo.real * rSclTo; } } MACRO_STOP
#define RwV3dSubMacro(o, a, b) MACRO_START { (o)->x = (a)->x - (b)->x; (o)->y = (a)->y - (b)->y; (o)->z = (a)->z - (b)->z; } MACRO_STOP
#define PAK_V3D_LERP(o, a, b, s) MACRO_START { RwV3dSubMacro(o, b, a); (o)->x = (o)->x * (s) + (a)->x; (o)->y = (o)->y * (s) + (a)->y; (o)->z = (o)->z * (s) + (a)->z; } MACRO_STOP
extern B3dQuat D_005CCED8[];
extern B3dV3d D_005CCF58[][3];
extern void *func_0056CAB8(s32 charaNo, s32 index);
extern void func_0056BBE8(s32 handle);
extern void EVPF_PakStop(s32 now);
/* code */
/* Lip-sync pack player task: steps the mouth-shape track and blends the face model's morph channels. */
void func_0056BC28(Task *task)
{
    RtQuatSlerpCache cache;
    EvpfPakWork *work;
    EvpfPakData *data;
    EvpfPakModel *model;
    EvpfPakMorph *morph;
    B3dQuat *quat;
    B3dV3d *vec;
    EvpfPachiWork *pachi;
    u16 *code;
    u8 *shape;
    f32 duration;
    f32 time;
    f32 t;
    s32 hasHead;
    s32 count;
    s32 seg;
    s32 i;
    s32 fromShape;
    s32 toShape;
    u16 charaNo;
    u16 base;
    f32 rate;
    f32 now;

    work = (EvpfPakWork *)task->state;
    data = (EvpfPakData *)work->data;
    if (!(work->flags & 0x80000000)) {
        return;
    }
    hasHead = func_0056CAB8(work->charaNo, 0x10) != NULL;
    charaNo = work->charaNo;
    if (work->flags & 0x08000000) {
        if (!hasHead) {
            morph = ((EvpfPakModel *)func_0(work->unkC))->morph;
            morph->qFrom = D_005CCED8[0];
            morph->qTo = D_005CCED8[0];
            morph->time = morph->duration = 1.0f;
            for (i = 0; i < 3; i++) {
                morph = &((EvpfPakModel *)func_0(work->unkC))->morph[i + 1];
                morph->vFrom = D_005CCF58[0][i];
                morph->vTo = D_005CCF58[0][i];
                morph->time = morph->duration = 1.0f;
            }
        }
        return;
    }
    if (!(work->flags & 0x02000000) && D_0059E1CC != NULL) {
        pachi = (EvpfPachiWork *)D_0059E1CC->state;
        for (i = 0; i < 12; i++) {
            if ((s16)charaNo == pachi->chara[i].charaNo) {
                pachi->slot[i].flags |= 0x1000;
                base = pachi->slot[i].unk12;
                work->unk4C = base;
                if ((s16)base == -1) {
                    work->unk4C = 0;
                }
                work->flags |= 0x02000000;
                break;
            }
        }
    }
    if (!(work->flags & 0x10000000)) {
        rate = data->rate;
        if (work->speed <= work->unk8) {
            code = data->code;
            seg = data->count - 2;
        } else {
            seg = 0;
            i = 0;
            code = data->code;
            for (; i < data->count; i++) {
                time = code[i] / rate;
                if (work->unk8 <= time) {
                    break;
                }
                seg = i;
            }
            if (seg > data->count - 2) {
                seg = data->count - 2;
            }
        }
        duration = (code[seg + 1] - code[seg]) / rate;
        time = work->unk8 - code[seg] / rate;
        shape = (u8 *)&data->code[data->count];
        if (!(seg & 1)) {
            fromShape = shape[seg / 2] & 0xF;
            toShape = shape[seg / 2] >> 4;
        } else {
            toShape = shape[seg / 2 + 1] & 0xF;
            fromShape = shape[seg / 2] >> 4;
        }
    } else {
        duration = work->speed;
        time = work->unk8;
    }
    if (!hasHead) {
        work->flags |= 1;
    }

    /* head rotation channel */
    model = (EvpfPakModel *)func_0(work->unkC);
    morph = &model->morph[0];
    if (!(work->flags & 1)) {
        RtQuatSetupSlerpCache(&morph->qFrom, &morph->qTo, &cache);
        RtQuatSlerpMacro(&work->quat, &morph->qFrom, &morph->qTo, morph->time / morph->duration, &cache);
    }
    if (work->flags & 0x10000000) {
        quat = func_0056CAB8(work->charaNo, 0x10);
        morph->qFrom = work->quat;
        if (quat != NULL) {
            morph->qTo = *quat;
        } else {
            morph->qTo = D_005CCED8[0];
        }
    } else {
        if (!(work->flags & 1)) {
            morph->qFrom = work->quat;
        } else {
            morph->qFrom = D_005CCED8[fromShape + work->unk4C];
        }
        morph->qTo = D_005CCED8[toShape + work->unk4C];
    }
    morph->duration = duration;
    morph->time = time;
    t = time / duration;
    if (work->flags & 0x20000000) {
        RtQuatSetupSlerpCache(&morph->qFrom, &morph->qTo, &cache);
        RtQuatSlerpMacro(&work->quat, &morph->qFrom, &morph->qTo, t, &cache);
    }

    /* mouth morph channels */
    for (i = 0; i < 3; i++) {
        morph = &((EvpfPakModel *)func_0(work->unkC))->morph[i + 1];
        if (!(work->flags & 1)) {
            f32 s = morph->time / morph->duration;

            PAK_V3D_LERP(&work->vec[i], &morph->vFrom, &morph->vTo, s);
        }
        if (work->flags & 0x10000000) {
            vec = func_0056CAB8(work->charaNo, i + 0x11);
            morph->vFrom = work->vec[i];
            if (vec != NULL) {
                morph->vTo = *vec;
            } else {
                morph->vTo = D_005CCF58[0][i];
            }
        } else {
            if (!(work->flags & 1)) {
                morph->vFrom = work->vec[i];
            } else {
                morph->vFrom = D_005CCF58[fromShape + work->unk4C][i];
            }
            morph->vTo = D_005CCF58[toShape + work->unk4C][i];
        }
        morph->duration = duration;
        morph->time = time;
        if (work->flags & 0x20000000) {
            PAK_V3D_LERP(&work->vec[i], &morph->vFrom, &morph->vTo, t);
        }
    }

    work->unk8 += (s32)B3D_GetVSyncInterval() / 60.0f;
    if (work->speed < work->unk8) {
        if (work->flags & 0x10000000) {
            if (func_0056CAB8(work->charaNo, 0x10) == NULL) {
                func_0056BBE8(work->unkC);
            }
            SYS_DelTask(D_0059E1C8);
            D_0059E1C8 = NULL;
            return;
        }
        work->unk8 = work->speed;
        if (work->flags & 0x40000000) {
            work->unk8 = 0.0f;
        } else if (!(work->flags & 0x30000000)) {
            EVPF_PakStop(0);
            return;
        }
    }
    if (!(work->flags & 1)) {
        work->flags |= 1;
    }
    if (work->flags & 0x20000000) {
        work->flags = (work->flags & ~0x20000000) | 0x10000000;
        work->speed = 5.0f / data->rate;
        work->unk8 = 0.0f;
    }
}
