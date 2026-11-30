#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefLocasPoint { B3dV3d tip; B3dV3d root; } SefLocasPoint;
typedef struct SefLocasWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3[3][2]; u8 pad9[3]; s32 unkC[3]; u16 unk18[3]; u8 pad1E[2]; SefLocasPoint pt[4]; } SefLocasWork;
extern SefLocasWork D_005F0B10[];
extern void func_00573B48(s32 id);
extern void func_00573B68(s32 id);
extern s32 func_00573B90(void);
/* code */
/* Updates a unit's weapon locus (sword trail): samples blade nodes 0x96/0x97 and draws fading quads between the last samples. */
void func_00573BC8(s32 modelID)
{
    B3dAlignedMatrix ltm;
    WinQuadPrim *prim;
    s32 id;
    s32 user;
    u8 head;
    u8 cur;
    u8 prev;
    s8 count;
    s32 i;
    s32 alpha0;
    s32 alpha1;

    user = SES_GetModelUser(modelID);
    {
        SefLocasWork *work = &D_005F0B10[user];

        if (!(work->unk0 & 1)) {
            return;
        }
        if (work->unk0 & 2) {
            B3D_ModelGetLTM(user + 0x22, 0x96, &ltm);
            work->pt[work->unk2].tip.x = ltm.m.pos.x;
            work->pt[work->unk2].tip.y = ltm.m.pos.y;
            work->pt[work->unk2].tip.z = ltm.m.pos.z;
            B3D_ModelGetLTM(user + 0x22, 0x97, &ltm);
            work->pt[work->unk2].root.x = ltm.m.pos.x;
            work->pt[work->unk2].root.y = ltm.m.pos.y;
            work->pt[work->unk2].root.z = ltm.m.pos.z;
        }
        head = work->unk1;
        work->unk3[head][0] = work->unk2;
        count = 0;
        while (work->unk3[head][1] != 0xFF && count < 3) {
            prev = work->unk3[head][1];
            cur = work->unk3[head][0];
            if (work->unkC[head] == -1 && (work->unk0 & 2)) {
                id = func_00573B90();
                func_00573B48(id);
                prim = (WinQuadPrim *)B3D_Get2DDrawPrim(id);
                prim->unk8 = 0x4907;
                prim->unkD = prim->unkC = 3;
                prim->unkE = 0;
                prim->color[0].r = prim->color[1].r = prim->color[2].r = prim->color[3].r = 0xFF;
                prim->unkF = 2;
                prim->color[0].g = prim->color[1].g = prim->color[2].g = prim->color[3].g = 0xFF;
                prim->color[0].a = prim->color[1].a = 0x80;
                prim->color[2].a = prim->color[3].a = 0x40;
                prim->color[0].b = prim->color[1].b = prim->color[2].b = prim->color[3].b = 0xFF;
                prim->x[0] = work->pt[cur].tip.x;
                prim->y[0] = work->pt[cur].tip.y;
                prim->z[0] = work->pt[cur].tip.z;
                prim->x[1] = work->pt[cur].root.x;
                prim->y[1] = work->pt[cur].root.y;
                prim->z[1] = work->pt[cur].root.z;
                prim->x[2] = work->pt[prev].root.x;
                prim->y[2] = work->pt[prev].root.y;
                prim->z[2] = work->pt[prev].root.z;
                prim->x[3] = work->pt[prev].tip.x;
                prim->y[3] = work->pt[prev].tip.y;
                prim->z[3] = work->pt[prev].tip.z;
                prim->unk98 = -1;
                B3D_Link2DDrawPrim(id);
                work->unkC[head] = id;
                work->unk18[head] = 2;
            } else if (work->unk18[head] != 0) {
                if (work->unkC[head] != -1) {
                    prim = (WinQuadPrim *)B3D_Get2DDrawPrim(work->unkC[head]);
                    alpha0 = work->unk18[head] * 64.0f;
                    prim->color[0].a = prim->color[1].a = alpha0;
                    alpha1 = (work->unk18[head] - 1) * 64.0f;
                    prim->color[2].a = prim->color[3].a = alpha1;
                }
            } else if (work->unkC[head] != -1) {
                B3D_UnLink2DDrawPrim(work->unkC[head]);
                func_00573B68(work->unkC[head]);
                work->unkC[head] = -1;
                work->unk3[head][1] = 0xFF;
                work->unk3[head][0] = 0xFF;
            }
            work->unk18[head]--;
            if (head == 0) {
                head = 3;
            }
            head--;
            count++;
        }
        if (work->unk0 & 2) {
            if (++work->unk1 >= 3) {
                work->unk1 = 0;
            }
            work->unk3[work->unk1][1] = work->unk2;
            if (++work->unk2 >= 4) {
                work->unk2 = 0;
            }
        } else {
            for (i = 0; i < 3 && work->unkC[i] == -1; i++) {
            }
            if (i == 3) {
                work->unk0 &= 0xFE;
            }
        }
    }
}
