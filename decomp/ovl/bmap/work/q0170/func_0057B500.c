#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void EVPF_PakStop(s32 now);
extern void func_0057B4C0(s32 handle);
extern B3dQuat D_005A5C48[];
extern Task *D_0059AD20;
typedef struct EvpfPakWork { void *data; f32 speed; f32 unk8; s32 unkC; u32 flags; B3dQuat quat; B3dV3d vec[3]; s16 charaNo; s16 unk4A; s16 unk4C; u8 pad4E[2]; } EvpfPakWork;
typedef struct EvpfPakMorph { B3dQuat qFrom; B3dQuat qTo; B3dV3d vFrom; B3dV3d vTo; f32 duration; f32 time; s32 flags; } EvpfPakMorph;
#define PAK_V3D_LERP(o, a, b, s) MACRO_START { B3dV3d *_o = (o); RwV3dSubMacro(_o, b, a); _o->x = _o->x * (s) + (a)->x; _o->y = _o->y * (s) + (a)->y; _o->z = _o->z * (s) + (a)->z; } MACRO_STOP
extern B3dV3d D_005A5CC8[][3];
extern void *func_0057C390(s32 charaNo, s32 key);
extern Task *D_0059AD24;
/* code */
/* Lip-sync pack player task: steps the mouth-shape track and blends the face model's morph channels. */
void func_0057B500(Task *task)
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
    s32 half;
    s32 i;
    s32 fromShape;
    s32 toShape;
    u16 charaNo;
    u16 base;
    f32 rate;

    work = (EvpfPakWork *)task->state;
    data = (EvpfPakData *)work->data;
    if (!(work->flags & 0x80000000)) {
        return;
    }
    hasHead = func_0057C390(work->charaNo, 0x10) != NULL;
    charaNo = work->charaNo;
    if (work->flags & 0x08000000) {
        if (!hasHead) {
            morph = ((EvpfPakModel *)LFaceAnimGetBuf(work->unkC))->morph;
            morph->qFrom = D_005A5C48[0];
            morph->qTo = D_005A5C48[0];
            morph->time = morph->duration = 1.0f;
            for (i = 0; i < 3; i++) {
                morph = &((EvpfPakModel *)LFaceAnimGetBuf(work->unkC))->morph[i + 1];
                morph->vFrom = D_005A5CC8[0][i];
                morph->vTo = D_005A5CC8[0][i];
                morph->time = morph->duration = 1.0f;
            }
        }
        return;
    }
    if (!(work->flags & 0x02000000) && D_0059AD24 != NULL) {
        pachi = (EvpfPachiWork *)D_0059AD24->state;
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
            count = data->count;
            seg = 0;
            i = 0;
            code = data->code;
            for (; i < count; i++) {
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
        duration = (data->code[seg + 1] - data->code[seg]) / rate;
        time = work->unk8 - data->code[seg] / rate;
        shape = (u8 *)&data->code[data->count];
        half = seg / 2;
        if (!(seg & 1)) {
            fromShape = shape[half] & 0xF;
            toShape = shape[half] >> 4;
        } else {
            fromShape = shape[half] >> 4;
            toShape = shape[half + 1] & 0xF;
        }
    } else {
        duration = work->speed;
        time = work->unk8;
    }
    if (!hasHead) {
        work->flags |= 1;
    }

    /* head rotation channel */
    model = (EvpfPakModel *)LFaceAnimGetBuf(work->unkC);
    morph = &model->morph[0];
    if (!(work->flags & 1)) {
        RtQuatSetupSlerpCache(&morph->qFrom, &morph->qTo, &cache);
        RtQuatSlerpMacro(&work->quat, &morph->qFrom, &morph->qTo, morph->time / morph->duration, &cache);
    }
    if (work->flags & 0x10000000) {
        quat = func_0057C390(work->charaNo, 0x10);
        morph->qFrom = work->quat;
        if (quat != NULL) {
            morph->qTo = *quat;
        } else {
            morph->qTo = D_005A5C48[0];
        }
    } else {
        if (!(work->flags & 1)) {
            morph->qFrom = work->quat;
        } else {
            morph->qFrom = D_005A5C48[fromShape + work->unk4C];
        }
        morph->qTo = D_005A5C48[toShape + work->unk4C];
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
        morph = &((EvpfPakModel *)LFaceAnimGetBuf(work->unkC))->morph[i + 1];
        if (!(work->flags & 1)) {
            f32 s = morph->time / morph->duration;

            PAK_V3D_LERP(&work->vec[i], &morph->vFrom, &morph->vTo, s);
        }
        if (work->flags & 0x10000000) {
            vec = func_0057C390(work->charaNo, i + 0x11);
            morph->vFrom = work->vec[i];
            if (vec != NULL) {
                morph->vTo = *vec;
            } else {
                morph->vTo = D_005A5CC8[0][i];
            }
        } else {
            if (!(work->flags & 1)) {
                morph->vFrom = work->vec[i];
            } else {
                morph->vFrom = D_005A5CC8[fromShape + work->unk4C][i];
            }
            morph->vTo = D_005A5CC8[toShape + work->unk4C][i];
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
            if (func_0057C390(work->charaNo, 0x10) == NULL) {
                func_0057B4C0(work->unkC);
            }
            SYS_DelTask(D_0059AD20);
            D_0059AD20 = NULL;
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
