#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; union { s16 unk40[4]; struct { s16 pad40[2]; s16 unk44[2]; }; }; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; f32 unk6C; f32 unk70; f32 unk74; s16 unk78; u8 pad7A[2]; union { s32 unk7C; f32 moveDistance; }; s32 unk80; s32 unk84; f32 unk88; s16 unk8C; s16 unk8E; s16 unk90; u8 pad92[2]; f32 unk94; s16 unk98; s16 unk9A[4]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; s16 unkF2; u8 unkF4; u8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; s16 unk106; s32 unk108; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapEvOp { u16 type; u16 arg; f32 f[4]; } FmapEvOp;
extern void func_00523820(void);
/* code */
/* Runs the NPC scripts of the map's events (command 0x10): move/turn/animate NPCs, waits, sounds, doors, map changes. */
void func_0052AF58(void)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapEvCmd *cmd;
    FmapEvCmd *next;
    FmapEvOp *op;
    FmapNpc *npc;
    FmapGatePoint *gate;
    s32 handle;
    s16 i;
    s32 done;   /* what the IsEnd checks return once the NPC has finished turning/moving */
    u16 flags;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (work->flags & 0x40) {
        return;
    }
    if (func_00534038(work->unk68) != 0) {
        return;
    }
    map = FMAP_maddress(work->unk68);
    for (handle = map->unk8C; func_00534038(handle) == 0; handle = func_00534040(handle)) {
        done = 1;
        cmd = ((FmapEvBlock *)func_00533FF8(handle))->cmd;
        while (1) {
            while (cmd->type != 0x10 && cmd->type != 0) {
                cmd = (FmapEvCmd *)func_0052ACC0((u16 *)cmd);
            }
            if (cmd->type == 0) {
                break;
            }
            next = cmd + 1;
            if (cmd->npcId != -1) {
                npc = (FmapNpc *)func_0052A270(map->unk88, -1, -1, cmd->npcId, -1);
                if (npc != NULL && !(npc->flags & 0x800) && FMAP_chkNpcLookAtIsEnd(npc) == done
                    && FMAP_chkNpcMoveIsEnd(npc) == done) {
                    while (1) {
                        op = (FmapEvOp *)((u8 *)cmd + (cmd->pc + sizeof(FmapEvCmd)));
                        if (op->type == 0xF0) {
                            break;
                        }
                        flags = npc->flags | 0x200;
                        npc->flags = flags;
                        if (cmd->wait > 0) {
                            cmd->wait--;
                            break;
                        }
                        if (op->type == 0x10) {
                            break;
                        }
                        if (op->type == 0xF1) {
                            cmd->pc = 0;
                        } else if (op->type == 0x20) {
                            if (npc->animWork[0] & 1) {
                                FMAP_setNpcAnime(npc, op->arg, 1, 1.0f, 999.0f);
                                npc->flags &= ~0x800;
                                cmd->pc += 4;
                            }
                            break;
                        } else if (op->type == 0x70) {
                            if (!(npc->animWork[0] & 1)) {
                                break;
                            }
                            if ((s16)op->arg != 0) {
                                npc->cond[1] &= 0x7FFF;
                            } else {
                                npc->cond[1] |= 0x8000;
                            }
                            cmd->pc += 4;
                        } else if (op->type == 0x30) {
                            if ((s16)op->arg != 0) {
                                cmd->wait = op->arg;
                                cmd->pc += 4;
                            }
                            break;
                        } else if (op->type == 0x42) {
                            gate = func_0052A3B8(map->unk88, cmd->npcId, -1);
                            npc->pos[0] = gate->pos[0];
                            npc->pos[1] = gate->pos[1];
                            npc->pos[2] = gate->pos[2];
                            flags = npc->flags | 0x200;
                            npc->flags = flags;
                            cmd->pc += 8;
                        } else if (op->type == 0x41) {
                            gate = func_0052A3B8(map->unk88, op->arg, -1);
                            npc->pos[0] = gate->pos[0];
                            npc->pos[1] = gate->pos[1];
                            npc->pos[2] = gate->pos[2];
                            flags = npc->flags | 0x200;
                            npc->flags = flags;
                            cmd->pc += 8;
                        } else if (op->type == 0x40) {
                            npc->pos[0] = op->f[0];
                            npc->pos[1] = op->f[1];
                            npc->pos[2] = op->f[2];
                            cmd->pc += 0x14;
                        } else if (op->type == 0x52) {
                            gate = func_0052A3B8(map->unk88, cmd->npcId, -1);
                            FMAP_setNpcMoveXZ(npc, gate->pos[0], gate->pos[2], op->f[0]);
                            npc->flags &= ~0x800;
                            if (FMAP_chkNpcMoveIsEnd(npc) != done) {
                                break;
                            }
                            cmd->pc += 8;
                        } else if (op->type == 0x51) {
                            gate = func_0052A3B8(map->unk88, op->arg, -1);
                            FMAP_setNpcMoveXZ(npc, gate->pos[0], gate->pos[2], op->f[0]);
                            npc->flags &= ~0x800;
                            if (FMAP_chkNpcMoveIsEnd(npc) != done) {
                                break;
                            }
                            cmd->pc += 8;
                        } else if (op->type == 0x50) {
                            FMAP_setNpcMoveXZ(npc, op->f[0], op->f[2], op->f[3]);
                            npc->flags &= ~0x800;
                            if (FMAP_chkNpcMoveIsEnd(npc) != done) {
                                break;
                            }
                            cmd->pc += 0x14;
                        } else if (op->type == 0x61) {
                            if (FMAP_setNpcLookAtNpc(npc, op->arg, op->f[0]) == 0) {
                                gate = func_0052A3B8(map->unk88, op->arg, -1);
                                FMAP_setNpcLookAtPos(npc, gate->pos[0], gate->pos[1], gate->pos[2], op->f[0]);
                            }
                            npc->flags &= ~0x800;
                            if (FMAP_chkNpcLookAtIsEnd(npc) != done) {
                                break;
                            }
                            cmd->pc += 8;
                        } else if (op->type == 0x55) {
                            gate = func_0052A3B8(map->unk88, cmd->npcId, -1);
                            FMAP_setNpcSlidXZ(npc, gate->pos[0], gate->pos[2], op->f[0]);
                            npc->flags &= ~0x800;
                            if (FMAP_chkNpcMoveIsEnd(npc) != done) {
                                break;
                            }
                            cmd->pc += 8;
                        } else if (op->type == 0x54) {
                            gate = func_0052A3B8(map->unk88, op->arg, -1);
                            FMAP_setNpcSlidXZ(npc, gate->pos[0], gate->pos[2], op->f[0]);
                            npc->flags &= ~0x800;
                            if (FMAP_chkNpcMoveIsEnd(npc) != done) {
                                break;
                            }
                            cmd->pc += 8;
                        } else if (op->type == 0x53) {
                            FMAP_setNpcSlidXZ(npc, op->f[0], op->f[2], op->f[3]);
                            npc->flags &= ~0x800;
                            if (FMAP_chkNpcMoveIsEnd(npc) != done) {
                                break;
                            }
                            cmd->pc += 0x14;
                        } else if (op->type == 0x58) {
                            gate = func_0052A3B8(map->unk88, cmd->npcId, -1);
                            FMAP_setNpcShiftXYZ(npc, gate->pos[0], gate->pos[1], gate->pos[2], op->f[0]);
                            npc->flags &= ~0x800;
                            if (FMAP_chkNpcMoveIsEnd(npc) != done) {
                                break;
                            }
                            cmd->pc += 8;
                        } else if (op->type == 0x57) {
                            gate = func_0052A3B8(map->unk88, op->arg, -1);
                            FMAP_setNpcShiftXYZ(npc, gate->pos[0], gate->pos[1], gate->pos[2], op->f[0]);
                            npc->flags &= ~0x800;
                            if (FMAP_chkNpcMoveIsEnd(npc) != done) {
                                break;
                            }
                            cmd->pc += 8;
                        } else if (op->type == 0x56) {
                            FMAP_setNpcShiftXYZ(npc, op->f[0], op->f[1], op->f[2], op->f[3]);
                            npc->flags &= ~0x800;
                            if (FMAP_chkNpcMoveIsEnd(npc) != done) {
                                break;
                            }
                            cmd->pc += 0x14;
                        } else if (op->type == 0x64) {
                            FMAP_setNpcLook(npc, op->f[0], op->f[1]);
                            npc->flags &= ~0x800;
                            if (FMAP_chkNpcLookAtIsEnd(npc) != done) {
                                break;
                            }
                            cmd->pc += 0xC;
                        } else if (op->type == 0x60) {
                            FMAP_setNpcLookAtPos(npc, op->f[0], op->f[1], op->f[2], op->f[3]);
                            npc->flags &= ~0x800;
                            if (FMAP_chkNpcLookAtIsEnd(npc) != done) {
                                break;
                            }
                            cmd->pc += 0x14;
                        } else if (op->type == 0xF2) {
                            if (func_005242B8(op->arg, (FmapChengInfo *)&work->unk1C) != 0) {
                                work->unk18 |= 1;
                                work->unk48[0] = op->arg;
                            }
                            cmd->pc += 4;
                        } else if (op->type == 0xF5) {
                            if (func_005242B8(work->unk106, (FmapChengInfo *)&work->unk1C) != 0) {
                                work->unk18 |= 1;
                                work->unk48[0] = work->unk106;
                            }
                            cmd->pc += 4;
                        } else if (op->type == 0xF3) {
                            work->unk18 |= 4;
                            for (i = 0; i < 1; i++) {
                                if (work->unk40[i] == -1) {
                                    break;
                                }
                            }
                            work->unk40[i] = op->arg;
                            cmd->pc += 4;
                        } else if (op->type == 0xF4) {
                            if ((s16)op->arg != 0) {
                                func_00520C28();
                            } else {
                                func_00520C38();
                            }
                            cmd->pc += 4;
                        } else if (op->type == 0xE0) {
                            FMAP_effect_town_ev_camera_set((s16)op->arg);
                            cmd->pc += 4;
                        } else if (op->type == 0xE6) {
                            if ((s16)op->arg != 0) {
                                work->flags |= 0x10;
                            } else {
                                func_00523820();
                                work->flags &= ~0x10;
                            }
                            cmd->pc += 4;
                        } else if (op->type == 0xE1) {
                            SNDDRV_StartSound(op->arg);
                            cmd->pc += 4;
                        } else if (op->type == 0xE2) {
                            SNDDRV_StopSound(op->arg);
                            cmd->pc += 4;
                        } else if (op->type == 0xE3) {
                            FMAP_IventOpenDoor(op->arg, NULL);
                            cmd->pc += 4;
                        } else if (op->type == 0xE4) {
                            func_0052AE28(op->arg, *(s16 *)&op->f[0]);
                            break;
                        } else if (op->type == 0xE5) {
                            func_0052AE28(op->arg, *(s16 *)&op->f[0]);
                            cmd->pc += 8;
                        }
                    }
                }
            }
            cmd = next;
        }
    }
}
