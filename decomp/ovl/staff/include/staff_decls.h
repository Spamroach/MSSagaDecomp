#ifndef STAFF_DECLS_H
#define STAFF_DECLS_H

/* Declarations shared by the decompiled game code (maintained by tools/merge.py; edit freely,
 * but keep one declaration per name). */

#include "game_decls.h"

/* BEGIN */
extern s32 D_00519D80;
extern s32 STAFF_StaffrollIsEnd(void);
typedef struct StaffRollWork { s32 step; s32 unk4; s32 frame; s32 unkC; s32 unk10; s16 fade; s16 unk16; s8 unk18; s8 unk19; } StaffRollWork;
extern Task *D_00519D84;
extern Task *D_00519D88;
extern void func_00516C00(Task *task);
extern void STAFF_StartStaffroll(void);
extern void func_00516FD8(void);
extern void func_005173C0(void);
extern void func_005174C8(void);
extern void func_00517530(StaffRollWork *work);
extern void func_00517960(StaffRollWork *work);
extern void func_00517B58(s32 index, s32 texHandle, s32 primId);
extern void func_00517C80(s32 index);
extern s32 func_00517CF0(void);
extern void func_00517DA0(s32 index);
extern s32 func_00517E10(void);
extern void func_00517EC0(s8 fadeOut);
extern s32 func_00518068(void);
extern void func_00518088(void);
typedef struct B3d2DTexQuadPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 texture; } B3d2DTexQuadPrim;
extern s32 D_00519B80[];
extern s32 D_00519C10[];
typedef struct StaffLoadWork { s32 step; s32 readId; s32 fileId; } StaffLoadWork;
extern void func_00517D00(Task *task);
extern void func_00517E20(Task *task);
typedef struct StaffFadeWork { s32 mode; s32 alpha; s32 done; } StaffFadeWork;
extern Task *D_00519D8C;
extern void func_00517FD0(Task *task);
/* END */

#endif
