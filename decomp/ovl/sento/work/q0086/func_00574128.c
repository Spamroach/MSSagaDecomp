#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefRec5F02D0 { u8 unk0; u8 delay; u8 life; u8 frame; u8 row; u8 indent; s16 prim; f32 offX; f32 offY; u8 pad10[4]; f32 vx; f32 vy; u8 pad1C[0x14]; } SefRec5F02D0;
extern SefRec5F02D0 D_005F02D0[44];
extern B3dV3d D_006015E0[];
extern B3dV3d D_00601668[];
extern u8 D_006016F0[];
extern void func_00576AD0(u8 side, u8 kind, B3dV3d *pos);
extern void func_005771C0(s16 handle);
/* code */
/* Animates the battle damage/message labels: delay, fade out, and placement next to their unit on screen. */
void func_00574128(void)
{
    B3dV3d screen;
    B3dV3d view;
    B3dV3d world;
    SefRec5F02D0 *rec;
    B3d2DDrawPrim *prim;
    u8 user;
    s32 alpha;
    s32 i;

    rec = D_005F02D0;
    for (i = 0; i < 44; i++) {
        if ((rec->unk0 & 1) && (rec->unk0 & 2)) {
            if (rec->delay == 0) {
                prim = B3D_Get2DDrawPrim(rec->prim);
                if (rec->life < 8) {
                    alpha = ~((7 - rec->life) << 5);
                    prim->color.a = alpha;
                    if (rec->life == 0) {
                        rec->unk0 &= 0xFC;
                        B3D_UnLink2DDrawPrim(rec->prim);
                        func_005771C0(rec->prim);
                        continue;
                    }
                    rec->vx = 0.0f;
                }
                if (rec->life == 8) {
                    prim->unkE = 0;
                }
                if (rec->frame != 0) {
                    prim->x += rec->vx;
                    prim->y += rec->vy;
                    rec->frame++;
                } else {
                    user = rec->unk0 >> 4;
                    SES_GetModelPosition(user, &world);
                    func_00576AD0(user, 1, &world);
                    B3D_WorldToScreenPos(&screen, &view, &world, 1, 3);
                    if (screen.y < 84.0f) {
                        screen.y = 84.0f;
                    } else if (screen.y > 311.0f) {
                        screen.y = 200.0f;
                    }
                    prim->unk8 |= 1;
                    if (rec->unk0 & 4) {
                        if (D_00601668[user].x == -1.0f) {
                            if (screen.x >= 358.0f) {
                                D_006016F0[user] = 2;
                            } else {
                                D_006016F0[user] = 1;
                            }
                            D_00601668[user].x = screen.x;
                            D_00601668[user].y = screen.y;
                            D_00601668[user].z = screen.z;
                        }
                        if (D_006016F0[user] == 1) {
                            rec->vx = -2.0f;
                            rec->offX = rec->indent + 16;
                        } else {
                            rec->vx = 2.0f;
                            rec->offX = -16 - rec->indent;
                        }
                        rec->offY = 48 - rec->row * 18;
                        prim->x = D_00601668[user].x + rec->offX;
                        prim->y = D_00601668[user].y + rec->offY;
                        prim->unk48 = D_00601668[user].z;
                    } else {
                        if (D_006015E0[user].x == -1.0f) {
                            D_006015E0[user].x = screen.x;
                            D_006015E0[user].y = screen.y;
                            D_006015E0[user].z = screen.z;
                        }
                        prim->x = D_006015E0[user].x;
                        prim->y = D_006015E0[user].y;
                        prim->unk48 = D_006015E0[user].z;
                        rec->offX = 0.0f;
                        rec->offY = 0.0f;
                    }
                    rec->frame++;
                }
                rec->life--;
            } else {
                rec->delay--;
            }
        }
        rec++;
    }
}
