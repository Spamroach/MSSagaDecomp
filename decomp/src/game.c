#include "common.h"
#include "game_decls.h"

INCLUDE_ASM("asm/nonmatchings/game", _stack_size);

INCLUDE_ASM("asm/nonmatchings/game", _start);

INCLUDE_ASM("asm/nonmatchings/game", _exit);

INCLUDE_ASM("asm/nonmatchings/game", func_00100250);

/* from work/b000/FONT_LoadStart.c */
/* Registers the font loading task and resets its state; D_003C9B00 holds the task until loading ends. */
void FONT_LoadStart(void)
{
    Task *task = SYS_RgstTask(func_001002F0, 1, 0xFF);

    D_003C9B00 = (s32)task;
    *task->state = 0;
}

/* from work/b000/FONT_IsEndLoad.c */
/* Returns nonzero once the font loading task has finished. */
s32 FONT_IsEndLoad(void)
{
    return D_003C9B00 == 0;
}

/* from work/b000/FONT_Remove.c */
/* Unloads both game fonts. */
void FONT_Remove(void)
{
    FSF_RemoveFont(0);
    FSF_RemoveFont(1);
}

/* Font loading task (registered by FONT_LoadStart): loads fonts 13 and 12 in turn, then deletes itself. */
void func_001002F0(Task *task)
{
    u8 *state = task->state;

    switch (*state) {
    case 0:
        if (FSF_AddFont(13, 0, 0, 0xFFFFFFFF) != 0xFE) {
            *state = 1;
        }
        break;
    case 1:
        if (FSF_QueryFont(0)) {
            *state = 2;
        }
        break;
    case 2:
        if (FSF_AddFont(12, 1, 0, 0xFFFFFFFF) != 0xFE) {
            *state = 3;
        }
        break;
    case 3:
        if (FSF_QueryFont(1)) {
            SYS_DelTask(task);
            D_003C9B00 = 0;
        }
        break;
    }
}

/* from work/b000/nonmatching/GAME_Main.c */
/* NONMATCHING (toolchain, not source): every instruction gcc emits matches the original. The only
 * differences are r5900 short-loop padding nops added by Ps2EeAs to the two clearing loops in case 0
 * (face_charaNo, win_texHList): this Ps2EeAs pads a short loop to 6 instructions before the branch
 * (3 nops here), while the original binary has 5 (2 nops; same in all ~40 short loops of the original,
 * e.g. B3D_InitSystem). That makes the function 8 bytes longer, which then shifts two loop-alignment
 * nops (.p2align 3, at 0x001004EC and 0x0010072C) and all branch offsets / jump-table entries.
 * Re-checked (retry): hand-written .s tests show Ps2EeAs 1.9.25 pads any backward loop to 5 words before
 * the branch, in noreorder and reorder mode, with or without .p2align, with -no-nops too; the original
 * never has a 4-real-instruction loop with 1 nop (0 cases of that shape vs 45 unpadded ones), so its
 * assembler padded to 4 before the branch. Same project-wide issue as SYS_IsReadyDLL, func_00101BF0. */
/* Main game task: boots the game systems step by step, then runs the mode DLLs; also counts play time. */
void GAME_Main(Task *task)
{
    GameMainWork *work = (GameMainWork *)task->state;
    sceCdCLOCK clock;
    s32 i;
    u8 swap;
    u8 result;
    u32 now;

    switch (work->step) {
    case 0:
        SYS_SetValResetKyokaFlag(0);
        GAME_SYS_WORK->unk25AD = 0;
        GAME_SYS_WORK->unk25AE = 0;
        sceCdReadClock(&clock);
        RND_Randomize((clock.second << 26) | (clock.minute << 20) | (clock.hour << 15) | (clock.day << 10)
                      | (clock.month << 6) | (clock.year & 0x3F));
        SWEF_SwEffectReset();
        for (i = 0; i < 6; i++) {
            face_charaNo[i] = 0xFF;
        }
        for (i = 0; i < 79; i++) {
            win_texHList[i] = -1;
        }
        GAME_PlayTimeCountStop();
        D_003C9B10 = 0;
        work->step = 1;
        break;
    case 1:
        if (SNDDRV_RegistSndData_SYS(0x13E) == 0) {
            work->step = 2;
        }
        break;
    case 2:
        if (SNDDRV_RegistEndChk(0x13E) == 1) {
            work->step = 3;
        }
        break;
    case 3:
        work->readId = _DISC_RegistReadFile(0xB, 4, (u32)work->dllFile);
        if (work->readId != -1) {
            work->step = 4;
        }
        break;
    case 4:
        if (DISC_ReadEndChk((s8)work->readId) == 1) {
            SYS_MakeDLLFileInfo(work->dllFile);
            work->step = 5;
        }
        break;
    case 5:
        LDBN_TaskStart(0xFF);
        LDBN_SetBone(1);
        LDMS_Init();
        LDBA_Init();
        LDBE_Init();
        work->step = 6;
        break;
    case 6:
        if (LDBN_IsEnd() == 1) {
            LDBN_TaskClose();
            work->step = 7;
        }
        break;
    case 7:
        FONT_LoadStart();
        work->step = 8;
        break;
    case 8:
        if (FONT_IsEndLoad()) {
            work->step = 9;
            GAME_SYS_WORK->unk25AD = 0;
            GAME_SYS_WORK->unk25AE = 0;
            work->dll = D_00285720[0];
        }
        break;
    case 9:
        SYS_RgstDLL(&work->dll, 1, 0);
        work->step = 10;
        break;
    case 10:
        if (SYS_IsReadyDLL(&work->dll, 1) == 1) {
            work->step = D_00285740[GAME_SYS_WORK->unk25AE];
        }
        break;
    case 11:
        GAME_PlayTimeCountStop();
        D_003C9B10 = 0;
        SYS_VsyncWakeUp(2);
        B3D_VsyncCntSet(2);
        EvtInit(memhaichi, GAME_SYS_WORK->unk25B4);
        DLL_CALL_VOID();
        DLL_CALL_VOID();
        work->step = 12;
        break;
    case 12:
        if (func_0()) {
            DLL_CALL_VOID();
            DLL_CALL_VOID(0);
            for (i = 0; i < 6; i++) {
                if (win_texHList[i] != -1) {
                    B3D_DelTexture(win_texHList[i]);
                    B3D_DelTexture(win_texHList[i + 6]);
                    win_texHList[i] = -1;
                    win_texHList[i + 6] = -1;
                }
            }
            work->step = 13;
        }
        break;
    case 13:
        SYS_SetValResetKyokaFlag(1);
        swap = GAME_SYS_WORK->unk25AD;
        GAME_SYS_WORK->unk25AD = GAME_SYS_WORK->unk25AE;
        GAME_SYS_WORK->unk25AE = swap;
        DLL_CALL_VOID(D_00285747);
        D_00285747 = 1;
        work->step = 20;
        break;
    case 20:
        if (func_0()) {
            SYS_DelDLL(&work->dll, 1);
            work->dll = D_00285720[GAME_SYS_WORK->unk25AE];
            GAME_PlayTimeCountStart();
            work->step = 9;
        }
        break;
    case 14:
        GAME_PlayTimeCountStop();
        swap = GAME_SYS_WORK->unk25AD;
        GAME_SYS_WORK->unk25AD = GAME_SYS_WORK->unk25AE;
        GAME_SYS_WORK->unk25AE = swap;
        DLL_CALL_VOID();
        work->step = 21;
        break;
    case 21:
        if (func_0()) {
            SYS_DelDLL(&work->dll, 1);
            work->dll = D_00285720[GAME_SYS_WORK->unk25AE];
            work->step = 9;
        }
        break;
    case 15:
        swap = GAME_SYS_WORK->unk25AD;
        GAME_SYS_WORK->unk25AD = GAME_SYS_WORK->unk25AE;
        GAME_SYS_WORK->unk25AE = swap;
        DLL_CALL_VOID();
        work->step = 22;
        break;
    case 22:
        if (func_0() == 0) {
            SYS_DelDLL(&work->dll, 1);
            work->dll = D_00285720[GAME_SYS_WORK->unk25AE];
            work->step = 9;
        }
        break;
    case 16:
        swap = GAME_SYS_WORK->unk25AD;
        GAME_SYS_WORK->unk25AD = GAME_SYS_WORK->unk25AE;
        GAME_SYS_WORK->unk25AE = swap;
        DLL_CALL_VOID();
        work->step = 23;
        break;
    case 23:
        if (func_0() == 0) {
            SYS_DelDLL(&work->dll, 1);
            work->dll = D_00285720[GAME_SYS_WORK->unk25AE];
            work->step = 9;
        }
        break;
    case 17:
        swap = GAME_SYS_WORK->unk25AD;
        GAME_SYS_WORK->unk25AD = GAME_SYS_WORK->unk25AE;
        GAME_SYS_WORK->unk25AE = swap;
        DLL_CALL_VOID();
        work->step = 24;
        break;
    case 24:
        if (func_0() == 0) {
            SYS_DelDLL(&work->dll, 1);
            work->dll = D_00285720[GAME_SYS_WORK->unk25AE];
            work->step = 9;
        }
        break;
    case 18:
        swap = GAME_SYS_WORK->unk25AD;
        GAME_SYS_WORK->unk25AD = GAME_SYS_WORK->unk25AE;
        GAME_SYS_WORK->unk25AE = swap;
        DLL_CALL_VOID();
        work->step = 25;
        break;
    case 25:
        result = func_0();
        if (result >= 1 && result <= 3) {
            SYS_DelDLL(&work->dll, 1);
            work->dll = D_00285720[GAME_SYS_WORK->unk25AE];
            work->step = 9;
        }
        break;
    case 19:
        swap = GAME_SYS_WORK->unk25AD;
        GAME_SYS_WORK->unk25AD = GAME_SYS_WORK->unk25AE;
        GAME_SYS_WORK->unk25AE = swap;
        DLL_CALL_VOID();
        work->step = 26;
        break;
    case 26:
        if (func_0() == 1) {
            SYS_DelDLL(&work->dll, 1);
            work->dll = D_00285720[GAME_SYS_WORK->unk25AE];
            work->step = 9;
        }
        break;
    }

    /* Play time: accumulate elapsed vsyncs and carry them into seconds, minutes and hours (capped at 99:59). */
    if (D_003C9B04 && *(u16 *)&GAME_SYS_WORK->playHour != 0x3B63) {
        now = SYS_GetVsyncCnt();
        D_003C9B08 = now;
        if (now >= (u32)D_003C9B0C) {
            D_003C9B10 += now - D_003C9B0C;
        } else {
            D_003C9B10 += 0xFFFFFFFF - D_003C9B0C + now + 1;
        }
        D_003C9B0C = D_003C9B08;
        if (D_003C9B10 > 60) {
            D_003C9B10 -= 60;
            GAME_SYS_WORK->playSecond++;
        }
        if (GAME_SYS_WORK->playSecond == 60) {
            GAME_SYS_WORK->playSecond = 0;
            GAME_SYS_WORK->playMinute++;
            if (GAME_SYS_WORK->playMinute == 60) {
                GAME_SYS_WORK->playMinute = 0;
                GAME_SYS_WORK->playHour++;
            }
        }
    }
}

/* from work/t2.c */
/* Starts the play-time counter: both timestamps take the current vsync count. */
void GAME_PlayTimeCountStart(void)
{
    D_003C9B08 = D_003C9B0C = SYS_GetVsyncCnt();
    D_003C9B04 = 1;
}

/* from work/b000/GAME_PlayTimeCountStop.c */
/* Stops the play-time counter. */
void GAME_PlayTimeCountStop(void)
{
    D_003C9B04 = 0;
}

/* from work/b000/SWEF_SwEffectReset.c */
/* Forgets all screen-effect task handles. */
void SWEF_SwEffectReset(void)
{
    D_0028588C = NULL;
    D_00285890 = NULL;
    D_00285894 = NULL;
    D_00285898 = NULL;
    D_0028589C = NULL;
}

/* from work/b000/SWEF_SwEffectBoot.c */
/* Starts the switch-effect task (args[0] = effect type, args[1] = parameter) unless one is already running. */
void SWEF_SwEffectBoot(u16 *args)
{
    Task *task;
    SwefSwEffectWork *work;

    if (D_0028588C == NULL) {
        task = SYS_RgstTask(func_00101860, 0x1F8, 0x63);
        memset(task->state, 0, 0x1F8);
        D_0028588C = task;
        work = (SwefSwEffectWork *)task->state;
        work->type = args[0];
        work->typeEntry = &D_00285B68[work->type];
        work->unk48 = args[1];
        work->state = 0;
        if (D_003CA910.unk10 == 0) {
            func_0(*(u8 *)0x01FEFF52);
        }
    }
}

/* from work/b000/SWEF_SwEffectState.c */
/* Returns the switch-effect task's state, or 5 when no effect is running. */
s32 SWEF_SwEffectState(void)
{
    if (D_0028588C == NULL) {
        return 5;
    }
    return ((SwefSwEffectWork *)D_0028588C->state)->state;
}

/* from work/b000/SWEF_SwEffectTrigger.c */
/* Signals the running switch effect to proceed; returns 0 when no effect is running. */
s32 SWEF_SwEffectTrigger(void)
{
    if (D_0028588C == NULL) {
        return 0;
    }
    ((SwefSwEffectWork *)D_0028588C->state)->trigger = 1;
    return 1;
}

/* from work/b000/SWEF_SwEffectBreak.c */
/* Aborts the running switch effect: stops its sounds and tears the task down. */
void SWEF_SwEffectBreak(void)
{
    SwefSwEffectWork *work;

    if (D_0028588C != NULL) {
        work = (SwefSwEffectWork *)D_0028588C->state;
        SNDDRV_StopSound(0x105);
        SNDDRV_StopSound(*(u16 *)0x01FFF878);
        func_00101BC0(work);
    }
}

/* from work/b000/EDEF_EndEffectBoot.c */
/* Starts the end-of-scene effect task (4 bytes of cleared state) unless it is already running. */
void EDEF_EndEffectBoot(void)
{
    Task *task;

    if (D_00285890 == NULL) {
        task = SYS_RgstTask(func_00104C00, 4, 0x63);
        memset(task->state, 0, 4);
        D_00285890 = task;
    }
}

/* from work/b001/EDEF_EndEffectQuery.c */
/* Returns nonzero while the end-of-scene effect task is still running a fade. */
s32 EDEF_EndEffectQuery(void)
{
    s32 active;

    if (D_00285890 != NULL) {
        active = SWEF_FadeSync() != 0;
    } else {
        active = 0;
    }
    return active;
}

/* from work/b001/EDEF_EndEffectBreak.c */
/* Aborts the end-of-scene effect. */
void EDEF_EndEffectBreak(void)
{
    func_00104CF0(1);
}

/* from work/b001/SWEF_SetupColWnd.c */
/* NONMATCHING: identical to the original except the two hazard nops the original assembler put between
 * each `mtc1 $sN,$fM` and the dependent `cvt.s.w $fM,$fM` (int->float of x and y). This toolchain's
 * gas 2.9-ee does not insert them (cop1 moves treated as interlocked for r5900), so the function is 8
 * bytes short and the beqz offset differs. The whole original game segment has this nop in all 302
 * mtc1->dependent-FPU-use pairs, so it is a toolchain/flag issue, not a source difference. */
/* Sets up 2D draw primitive "id" as a flat colored window and links it into the draw list. */
s32 SWEF_SetupColWnd(s32 id, s32 unkC, u16 width, u16 height, B3dRGBA color, s16 x, s16 y, u8 unkE)
{
    B3d2DDrawPrim *prim;

    prim = B3D_Get2DDrawPrim(id);
    if (prim == NULL) {
        return 0;
    }
    prim->unkC = unkC;
    prim->unk8 = 0x889;
    prim->unkD = 1;
    prim->unkF = 3;
    prim->unk28 = -1;
    prim->color = color;
    prim->unkE = unkE;
    prim->unk2E = width;
    prim->unk30 = height;
    prim->unk38 = 1.0f;
    prim->x = x;
    prim->y = y;
    prim->unk48 = 65535.0f;
    prim->unk2C = prim->unk3C = prim->unk32 = prim->unk34 = prim->unk2A = 0;
    B3D_Link2DDrawPrim(id);
    return 1;
}

/* from work/b001/SWEF_RemoveColWnd.c */
/* Unlinks a colored window primitive; returns true when it was removed. */
s32 SWEF_RemoveColWnd(s32 id)
{
    return B3D_UnLink2DDrawPrim(id) == 1;
}

/* from work/b001/SWEF_FadeIn.c */
/* Starts a fade-in (negative fade speed); returns 1 if a fade is still busy. */
s32 SWEF_FadeIn(s16 speed, u16 frames, s32 color)
{
    if (SWEF_FadeSync() == 0) {
        func_00104FB8(D_00285898);
        func_00104D98(-speed, frames, color);
        return 0;
    }
    return 1;
}

/* from work/b001/SWEF_FadeOut.c */
/* Starts a fade-out; returns 1 if a fade is still busy. */
s32 SWEF_FadeOut(s16 speed, u16 frames, s32 color)
{
    if (SWEF_FadeSync() == 0) {
        func_00104FB8(D_00285898);
        func_00104D98(speed, frames, color);
        return 0;
    }
    return 1;
}

/* from work/b001/SWEF_FadeSync.c */
/* Returns nonzero while a fade is in progress (fade task alive or fade window not fully opaque). */
s32 SWEF_FadeSync(void)
{
    B3d2DDrawPrim *prim;

    if (D_00285894 != NULL) {
        return 1;
    }
    if (D_00285898 == NULL) {
        return 0;
    }
    prim = B3D_Get2DDrawPrim(0x6B5);
    if (prim != NULL && prim->color.a != 0xFF) {
        return 1;
    }
    return 0;
}

/* from work/b001/SWEF_FadePause.c */
/* Pauses (pause != 0) or resumes the active fade task; returns 0 if no fade is active. */
s32 SWEF_FadePause(s32 pause)
{
    Task *task;

    if ((task = D_00285894) == NULL && (task = D_00285898) == NULL) {
        return 0;
    }
    if (pause) {
        *(u16 *)(task->state + 4) |= 0x8000;
    } else {
        *(u16 *)(task->state + 4) &= 0x7FFF;
    }
    return 1;
}

/* from work/b001/SWEF_FadeCancel.c */
/* Kills both fade tasks if they exist. */
void SWEF_FadeCancel(void)
{
    if (D_00285894 != NULL) {
        func_00104FB8(D_00285894);
    }
    if (D_00285898 != NULL) {
        func_00104FB8(D_00285898);
    }
}

/* from work/b001/SWEF_BlurMake.c */
/* Creates the screen blur task (once) for the given camera and initialises its work area. */
s32 SWEF_BlurMake(s32 camera)
{
    Task *task;
    SwefBlurWork *work;
    SwefRaster *raster;

    if (D_0028589C != NULL) {
        return 1;
    }
    task = SYS_RgstTask(func_00105038, sizeof(SwefBlurWork), 0x63);
    memset(task->state, 0, sizeof(SwefBlurWork));
    work = (SwefBlurWork *)task->state;
    D_0028589C = task;
    B3D_GetCamera(camera);
    work->camera = camera;
    work->width = 0x200;
    work->height = 0x1C0;
    work->raster = raster = RpSkyGetDisplayBufferRaster();
    work->rasterWidth = raster->width;
    work->rasterHeight = raster->height;
    work->unk34 = 5;
    work->unk38 = 6;
    work->unk68 = 1;
    work->r = work->g = work->b = work->a = 0xFF;
    work->unk44 = work->unk48 = work->unk3C = work->unk40 = 1.0f;
    work->centerX = (s16)work->width / 2;
    work->centerY = (s16)work->height / 2;
    return 1;
}

/* from work/b001/SWEF_BlurRemove.c */
/* Unlinks the blur DMA packet and deletes the blur task. */
void SWEF_BlurRemove(void)
{
    B3dDmaData *dma;

    if (D_0028589C != NULL) {
        dma = B3D_GetDmaData(4);
        if (dma->flags & 0x8000) {
            dma->unkC = 0;
            dma->flags &= ~7;
            dma->unk10 = 0;
            B3D_UnLinkDmaData(4);
        }
        SYS_DelTask(D_0028589C);
        D_0028589C = NULL;
    }
}

/* from work/b001/SWEF_BlurQuery.c */
/* Returns whether the blur DMA packet is active. */
s32 SWEF_BlurQuery(void)
{
    if (D_0028589C == NULL) {
        return 0;
    }
    return B3D_GetDmaData(4)->flags & 1;
}

/* from work/b002/SWEF_BlurStart.c */
/* Starts a blur effect from preset type 0-16 (0-8 simple presets, 9-16 full presets). */
s32 SWEF_BlurStart(u32 type)
{
    SwefBlurPreset *preset;
    s32 simple;
    s32 mode;
    s32 subMode;

    if (D_0028589C == NULL || type > 16) {
        return 0;
    }
    simple = type < 9;
    if (simple) {
        preset = (SwefBlurPreset *)&D_002858B8[type];
        mode = 5;
        subMode = 6;
    } else {
        preset = &D_002859E8[type - 9];
        mode = 2;
        subMode = 2;
        if (preset->unk2C == 0.0f) {
            mode = 5;
            subMode = 6;
        }
    }
    SWEF_BlurParam_Blend(preset->blend[0], preset->blend[1], preset->blend[2]);
    if (!simple && preset->unk2C == 0.0f) {
        SWEF_BlurParam_Shake(preset->unkC, preset->unk10);
        SWEF_BlurParam_Emit(0.0f, 0.0f, 0, 0);
    } else {
        SWEF_BlurParam_Shake(0.0f, 0.0f);
        SWEF_BlurParam_Emit(preset->unkC, preset->unk10, 0x100, 0xE0);
    }
    SWEF_BlurParam_BlendMode(mode, subMode);
    SWEF_BlurParam_Wind(preset->wind[0], preset->wind[1], preset->wind[2]);
    if (!simple) {
        SWEF_BlurParam_Rotate(0x100, 0xE0, preset->unk20, preset->unk24);
        SWEF_BlurParam_Color(preset->r, preset->g, preset->b, preset->a);
    } else {
        SWEF_BlurParam_Rotate(0, 0, 0.0f, 0.0f);
        SWEF_BlurParam_Color(0xFF, 0xFF, 0xFF, 0xFF);
    }
    return 1;
}

/* from work/b002/SWEF_BlurStop.c */
/* Stops the active blur effect: type 0-2 picks a fade rate, 0 clears the blend at once. */
s32 SWEF_BlurStop(u32 type)
{
    f32 fade;

    if (D_0028589C == NULL) {
        return 0;
    }
    if (type >= 3) {
        return 0;
    }
    fade = D_002859D8[type];
    if (fade == 0.0f) {
        SWEF_BlurParam_Blend(0.0f, 0.0f, 0.0f);
    } else {
        ((SwefBlurParam *)D_0028589C->state)->unk20 = fade;
    }
    return 1;
}

/* from work/b002/SWEF_BlurStopFade.c */
/* Lets the active blur effect fade out by setting its third blend factor to 0.996. */
s32 SWEF_BlurStopFade(void)
{
    if (D_0028589C == NULL) {
        return 0;
    }
    ((SwefBlurParam *)D_0028589C->state)->unk20 = 0.996f;
    return 1;
}

/* from work/b002/SWEF_BlurParam_Blend.c */
/* Sets the three blur blend factors of the active blur effect. */
s32 SWEF_BlurParam_Blend(f32 blend0, f32 blend1, f32 blend2)
{
    SwefBlurParam *param;

    if (D_0028589C == NULL) {
        return 0;
    }
    param = (SwefBlurParam *)D_0028589C->state;
    param->unk18 = blend0;
    param->unk1C = blend1;
    param->unk20 = blend2;
    return 1;
}

/* from work/b002/SWEF_BlurParam_Shake.c */
/* Sets the shake amounts of the active blur effect. */
s32 SWEF_BlurParam_Shake(f32 shakeX, f32 shakeY)
{
    SwefBlurParam *param;

    if (D_0028589C == NULL) {
        return 0;
    }
    param = (SwefBlurParam *)D_0028589C->state;
    param->unk24 = shakeX;
    param->unk28 = shakeY;
    return 1;
}

/* from work/b002/SWEF_BlurParam_Emit.c */
/* Sets the emit scale and the emit position of the active blur effect; the position is turned into
 * left/right and top/bottom weights (0..2) relative to the screen size stored in the parameters. */
s32 SWEF_BlurParam_Emit(f32 scaleX, f32 scaleY, s32 x, s32 y)
{
    SwefBlurParam *param;
    s32 height;

    if (D_0028589C == NULL) {
        return 0;
    }
    param = (SwefBlurParam *)D_0028589C->state;
    param->unk2C = scaleX;
    param->unk30 = scaleY;
    if (x < 0) {
        param->unk3C = 0.0f;
        param->unk40 = 2.0f;
    } else if (x >= param->unk10) {
        param->unk40 = 0.0f;
        param->unk3C = 2.0f;
    } else {
        param->unk3C = (f32)x * 2.0f / (f32)param->unk10;
        param->unk40 = 2.0f - param->unk3C;
    }
    if (y < 0) {
        param->unk44 = 0.0f;
        param->unk48 = 2.0f;
    } else if (y >= (height = param->unk12)) {
        param->unk48 = 0.0f;
        param->unk44 = 2.0f;
    } else {
        param->unk44 = (f32)y * 2.0 / (f32)height;
        param->unk48 = 2.0 - param->unk44;
    }
    return 1;
}

/* from work/b002/SWEF_BlurParam_BlendMode.c */
/* Sets the blend mode of the active blur effect; modes 5-8 also set the additive flag. */
s32 SWEF_BlurParam_BlendMode(s32 mode, s32 subMode)
{
    SwefBlurParam *param;

    if (D_0028589C == NULL) {
        return 0;
    }
    param = (SwefBlurParam *)D_0028589C->state;
    param->unk38 = subMode;
    param->unk34 = mode;
    if (mode < 9) {
        if (mode < 5) {
            param->unk68 = 0;
        } else {
            param->unk68 = 1;
        }
    } else {
        param->unk68 = 0;
    }
    return 1;
}

/* from work/b002/SWEF_BlurParam_Rotate.c */
/* Sets the rotation centre and rotation amounts of the active blur effect. */
s32 SWEF_BlurParam_Rotate(s32 centerX, s32 centerY, f32 rotate0, f32 rotate1)
{
    SwefBlurParam *param;

    if (D_0028589C == NULL) {
        return 0;
    }
    param = (SwefBlurParam *)D_0028589C->state;
    param->unk4C = rotate0;
    param->unk50 = rotate1;
    param->unk54 = centerX;
    param->unk56 = centerY;
    return 1;
}

/* from work/b002/SWEF_BlurParam_Wind.c */
/* Sets the wind (drift) vector of the active blur effect. */
s32 SWEF_BlurParam_Wind(f32 windX, f32 windY, f32 windZ)
{
    SwefBlurParam *param;

    if (D_0028589C == NULL) {
        return 0;
    }
    param = (SwefBlurParam *)D_0028589C->state;
    param->unk58 = windX;
    param->unk5C = windY;
    param->unk60 = windZ;
    return 1;
}

/* from work/b002/SWEF_BlurParam_Color.c */
/* Sets the RGBA tint of the active blur effect. */
s32 SWEF_BlurParam_Color(u8 r, u8 g, u8 b, u8 a)
{
    SwefBlurParam *param;

    if (D_0028589C == NULL) {
        return 0;
    }
    param = (SwefBlurParam *)D_0028589C->state;
    param->unk64 = r;
    param->unk65 = g;
    param->unk66 = b;
    param->unk67 = a;
    return 1;
}

/* from work/b002/SWEF_BlurParam_GetBlend.c */
/* Returns the first blend factor of the active blur effect (0 when none is active). */
f32 SWEF_BlurParam_GetBlend(void)
{
    if (D_0028589C == NULL) {
        return 0.0f;
    }
    return ((SwefBlurParam *)D_0028589C->state)->unk18;
}

/* from work/b002/SWEF_SetLFilterForBattle.c */
/* Sets the battle light filter from a copy of the given settings (marked active), or clears it when NULL. */
void SWEF_SetLFilterForBattle(SwefLFilter *filter)
{
    if (filter == NULL) {
        memset(&D_003CA910, 0, sizeof(SwefLFilter));
        return;
    }
    D_003CA910 = *filter;
    D_003CA910.unk10 = 1;
}

/* from work/b003/SWEF_GetLFilterForBattle.c */
/* Returns the battle light filter (or NULL when not set) and reports its blend mode through mode. */
SwefLFilter *SWEF_GetLFilterForBattle(s32 *mode)
{
    if (D_003CA910.unk10 == 0) {
        return NULL;
    }
    if (mode != NULL) {
        if (((u8 *)&D_003CA910)[0x21] == 0) {
            *mode = 1;
        } else {
            *mode = 3;
        }
    }
    return &D_003CA910;
}

/* from work/b003/func_00101860.c */
/* Switch-effect task: runs the current phase handler until it reports that the frame is done. */
void func_00101860(Task *task)
{
    SwefSwEffectWork *work;

    do {
        work = (SwefSwEffectWork *)task->state;
    } while (D_00285B80[work->phase](work) != 1);
}

/* from work/b003/func_001018C0.c */
/* Switch-effect start phase: sets up the null texture, the frame-buffer capture and the blur. */
s32 func_001018C0(SwefSwEffectWork *work)
{
    B3dDmaPacket *dma;
    B3dDmaPacket *packet;
    s32 found;
    s32 i;

    switch (work->step) {
    case 0:
        SNDDRV_StartSound(0x105);
        found = 0;
        for (i = 0; i < 2; i++) {
            if (EvtGetHairetsu(0x66, i) == 1) {
                found = 1;
                break;
            }
        }
        if (*(u8 *)0x01FFFD21 != 0 || found) {
            work->unk46 = -1;
        } else {
            work->unk46 = work->unk48;
            *(s32 *)0x01FFF878 = work->unk46;
        }
        B3D_MakeNullTexture(0x18, 0x200, 0x1C0, 1, 1, 0x4B);
        func_00104B90();
        work->step++;
        break;
    case 1:
        work->state = 1;
        dma = (B3dDmaPacket *)B3D_GetDmaData(4);
        dma->flags |= 7;
        dma->unk4 = 3;
        dma->unk18 = D_003CA740;
        dma->unk14 = 0x102;
        dma->callback = B3D_MakeFrameBufToTextureRasterPacketCB;
        dma->unk1C = 0x4B;
        dma->unk10 = 0;
        B3D_LinkDmaData(4);
        func_0(work, 0x6BF, 0x17, 0x4B, 0, D_003B3428, 0, 0, 1, 0);
        work->sprite->u[0] = work->sprite->u[3] = -0.5f;
        work->sprite->u[1] = work->sprite->u[2] = 511.5f;
        work->sprite->v[0] = work->sprite->v[1] = -0.5f;
        work->sprite->v[3] = work->sprite->v[2] = 447.5f;
        work->sprite->unkD = 1;
        work->unk34 = 1;
        work->step++;
        break;
    case 2:
        packet = (B3dDmaPacket *)B3D_GetDmaData(4);
        packet->unk10 = 0;
        packet->callback = NULL;
        packet->flags &= ~7;
        B3D_UnLinkDmaData(4);
        /* the original passes a second argument (0) that SWEF_BlurMake does not take */
        ((s32 (*)(s32, s32))SWEF_BlurMake)(0x17, 0);
        SWEF_BlurStart(0);
        if (work->typeEntry->unk3 == 3 || work->typeEntry->unk3 == 4) {
            SWEF_BlurParam_Blend(0.8f, 1.0f, 1.0f);
        }
        work->unk54 = D_003B3438;
        if (work->typeEntry->unk3 == 2) {
            work->unk54 = D_003B3440;
        }
        work->unk4C = work->unk54;
        work->unk50 = work->unk54;
        work->state = 2;
        work->phase = 2;
        work->step = 0;
        break;
    }
    return 1;
}

/* from work/b003/func_00101B90.c */
/* Switch-effect end phase: tears the effect down on its first step; always finishes the frame. */
s32 func_00101B90(SwefSwEffectWork *work)
{
    if (work->step == 0) {
        func_00101BC0(work);
    }
    return 1;
}

/* from work/b003/func_00101BC0.c */
/* Shuts the switch effect down: releases its resources and deletes its task. */
void func_00101BC0(SwefSwEffectWork *work)
{
    func_00104BD0();
    SYS_DelTask(D_0028588C);
    D_0028588C = NULL;
}

/* from work/b004/func_00101BF0.c */
/* Matching note, case 5: the original stores color.b, color.a, color.r, color.g in that order. With four
 * plain stores sched1 issues `li 0xFF` in the same cycle as the `lbu` of gray, so the alpha store is ready
 * one cycle before the gray stores (load latency 2) and goes first (a,b,r,g) whatever the statement order.
 * The b and a stores are therefore written through a volatile-qualified lvalue: two volatile references
 * always conflict in this gcc's alias analysis, which keeps a after b; b still goes first because it ends
 * gray's life, and a precedes r and g because it ends the constant's. The generated instructions are the
 * same `sb`s. This is a scheduling aid, not something the original source is known to contain. */
/* Per-frame state machine of the grid puzzle: setup, slide animation, completion and exit. */
s32 func_00101BF0(GridPuzzleWork *work)
{
    B3d2DDrawPrim *prim;
    B3dRGBA color;
    s32 i;
    s32 idx;
    u8 gray;
    s16 fromX, toX, fromY, toY;
    s16 newX, newY;
    s16 fill;
    f32 t;

    work->moveY[0] = 0;
    work->moveX[0] = 0;
    switch (work->state) {
    case 0:
    case 6:
        work->active = 1;
        func_00103A20((GridPuzzleTrailWork *)work);
        func_00102688(work->unk38);
        func_00102D78(work->unk38);
        D_00285878 = 0;
        D_00285880 = 0;
        for (i = 0; i < D_003C9CA4; i++) {
            D_003CA6F8[i] = -1;
        }
        D_00285888 = 0;
        for (i = 1; i >= 0; i--) {
            work->unk6C[i] = 0;
        }
        for (i = 47; i >= 0; i--) {
            work->unk70[i] = 0;
        }
        for (i = 0; i < 2; i++) {
            work->posX[i] = D_003C9CA8[0][i * 2];
            work->posY[i] = D_003C9CA8[1][i * 2 + 1];
        }
        work->step = 0;
        work->blend = 1.0f;
        work->state++;
        break;
    case 1:
    case 7:
        func_001035E8();
        work->blend = work->blend - 1.0f;
        if (work->blend < 1e-5f) {
            work->blend = 0.0f;
        }
        for (i = 0; i < 2; i++) {
            t = work->blend;
            idx = work->step * 4 + i * 2;
            fromX = D_003C9CA8[0][idx];
            toX = D_003C9CA8[0][idx + 1];
            fromY = D_003C9CA8[1][idx];
            toY = D_003C9CA8[1][idx + 1];
            newX = fromX * t + toX * (1.0f - t);
            newY = fromY * t + toY * (1.0f - t);
            work->moveX[i] = newX - work->posX[i];
            work->moveY[i] = newY - work->posY[i];
            if ((work->moveX[i] < 0 ? -work->moveX[i] : work->moveX[i]) < 4) {
                work->moveX[i] = 0;
            }
            if ((work->moveY[i] < 0 ? -work->moveY[i] : work->moveY[i]) < 4) {
                work->moveY[i] = 0;
            }
            work->posX[i] += work->moveX[i];
            work->posY[i] += work->moveY[i];
        }
        for (i = 0; i < D_003C9CA4 && D_003CA6F8[i] >= 0; i++) {
            D_00285878 |= 1UL << D_003CA6F8[i];
        }
        if (work->step < D_003C9CA4) {
            B3D_Get2DDrawPrim(0x6C0)->unk2C = (work->step + 1) * 2;
        }
        if (work->blend == 0.0f) {
            work->blend = 1.0f;
            work->step++;
            if (work->step >= D_003C9CA4) {
                fill = -1;
                for (i = 1; i >= 0; i--) {
                    work->unk6C[i] = fill;
                }
                work->state++;
            }
        }
        break;
    case 2:
    case 8:
        func_001035E8();
        if (D_00285888 >= D_003C9CA4) {
            work->state++;
        }
        break;
    case 3:
    case 9:
        if (D_00285880 == (1UL << D_003C9CA4) - 1) {
            if (work->unk1F6 == 0) {
                prim = B3D_Get2DDrawPrim(0x6C9);
                gray = prim->color.r;
                color.r = gray;
                color.g = gray;
                color.b = gray;
                color.a = 0xFF;
                SWEF_SetupColWnd(0x6B4, 0x17, 0x200, 0x1C0, color, 0, 0, 2);
                func_0(work, 1);
                work->unk34 = 0;
                work->unk40 = 3;
            }
            ((void (*)(GridPuzzleWork *))func_00103B08)(work);
            for (i = 0; i < 2; i++) {
                func_00103FE0(work, i);
            }
            for (i = 0; i < D_003C9CA4; i++) {
                func_00104538(work, i);
                func_00104B50((MenuPanel *)work, i);
            }
            work->active = 0;
            work->state++;
        }
        break;
    case 4:
    case 10:
        if (work->unk1F6 == 0) {
            SWEF_BlurRemove();
            work->unk40 = 4;
        }
        work->state++;
        /* fall through */
    case 5:
    case 11:
        if (work->unk1F2 != 0) {
            if (work->unk1F6 == 0) {
                prim = B3D_Get2DDrawPrim(0x6B4);
                gray = prim->color.r;
                work->color.r = gray;
                work->color.g = gray;
                ((volatile B3dRGBA *)&work->color)->b = gray;
                ((volatile B3dRGBA *)&work->color)->a = 0xFF;
                SWEF_RemoveColWnd(0x6B4);
                work->unk38 = D_00285B7C;
                work->unk1F6 = 1;
                work->state = 6;
            } else {
                work->state = 0;
                work->unk3C = 1;
            }
        }
        break;
    }
    if (work->active != 0) {
        for (i = 0; i < 2; i++) {
            func_00103B30(work, i);
        }
        for (i = 0; i < D_003C9CA4; i++) {
            func_00104060(work, i);
            func_00104560(work, i);
        }
    }
    if (work->soundStarted == 0) {
        i = SNDDRV_GetStat(0x105);
        if (i == 1 || i == 2) {
            return 1;
        }
        if (work->sound >= 0) {
            SNDDRV_StartSound(work->sound);
        }
        work->soundStarted = 1;
    }
    return 1;
}

/* from work/b004/func_001022D0.c */
/* Returns 1 if any of the four walls around grid cell (x, y) is open (-1). */
s32 func_001022D0(s32 x, s32 y)
{
    if (x <= D_003C9CA0 - 1 && D_003C9B40[y][x] == -1) {
        return 1;
    }
    if (y <= D_003C9CA1 - 1 && D_003C9B80[y][x] == -1) {
        return 1;
    }
    if (x > 0 && D_003C9B40[y][x - 1] == -1) {
        return 1;
    }
    if (y > 0 && D_003C9B80[y - 1][x] == -1) {
        return 1;
    }
    return 0;
}

/* from work/b004/func_001023C8.c */
/* ORs flags into the wall byte on side dir (1..4) of grid cell (x, y). */
void func_001023C8(s32 x, s32 y, s32 dir, s32 flags)
{
    switch (dir) {
    case 1:
        D_003C9B40[y][x] |= flags;
        break;
    case 2:
        D_003C9B80[y][x] |= flags;
        break;
    case 3:
        D_003C9B40[y][x - 1] |= flags;
        break;
    case 4:
        D_003C9B80[y - 1][x] |= flags;
        break;
    }
}

/* from work/b004/func_00102488.c */
/* Steps a grid position (x, y) one cell in direction dir (1:+x, 2:+y, 3:-x, 4:-y). */
void func_00102488(s32 *x, s32 *y, s32 dir)
{
    switch (dir) {
    case 1:
        *x += 1;
        break;
    case 2:
        *y += 1;
        break;
    case 3:
        *x -= 1;
        break;
    case 4:
        *y -= 1;
        break;
    }
}

/* from work/b004/func_00102500.c */
/* Sets the wall byte on side dir (1..4) of grid cell (x, y). */
void func_00102500(s32 x, s32 y, s32 dir, s32 value)
{
    switch (dir) {
    case 1:
        D_003C9B40[y][x] = value;
        break;
    case 2:
        D_003C9B80[y][x] = value;
        break;
    case 3:
        D_003C9B40[y][x - 1] = value;
        break;
    case 4:
        D_003C9B80[y - 1][x] = value;
        break;
    }
}

/* from work/b005/func_001025A0.c */
/* Returns the wall/edge byte next to grid cell (x, y) in direction dir (1-4), -2 off the grid, -3 bad dir. */
s32 func_001025A0(s32 x, s32 y, s32 dir)
{
    switch (dir) {
    case 1:
        if (x <= D_003C9CA0 - 1) {
            return D_003C9B40[y][x];
        } else {
            return -2;
        }
    case 2:
        if (y <= D_003C9CA1 - 1) {
            return D_003C9B80[y][x];
        } else {
            return -2;
        }
    case 3:
        if (x > 0) {
            return D_003C9B40[y][x - 1];
        } else {
            return -2;
        }
    case 4:
        if (y > 0) {
            return D_003C9B80[y - 1][x];
        } else {
            return -2;
        }
    }
    return -3;
}

/* from work/b005/func_00102688.c */
/* Sets up the maze grid: copies a preset layout or carves a random maze by random walk with dead-end restarts. */
void func_00102688(MazeSetupInfo *info)
{
    s32 x;
    s32 y;
    s32 dir;
    s32 wall;   /* wall byte, then open-side count, then the second passage side */
    s32 walls;  /* preset index, then closed-side count, then the first passage side */
    s32 firstDir;
    s32 tmp;

    D_003C9CA0 = info->width;
    D_003C9CA1 = info->height;
    D_003C9CA2 = (D_003C9CA0 + 0x1FF) / D_003C9CA0;
    D_003C9CA3 = (D_003C9CA1 + 0x1BF) / D_003C9CA1;
    D_003C9CA4 = D_003C9CA0 * D_003C9CA1;

    if (info->preset != 0) {
        walls = info->preset - 1;
        *(MazeWallGrid *)D_003C9B40 = *D_00285858[walls].horiz;
        *(MazeWallGrid *)D_003C9B80 = *D_00285858[walls].vert;
        return;
    }

    for (y = 0; y <= D_003C9CA1; y++) {
        for (x = 0; x <= D_003C9CA0; x++) {
            D_003C9B40[y][x] = -1;
            D_003C9B80[y][x] = -1;
        }
    }
    for (x = 1; x <= D_003C9CA0 - 1; x += 2) {
        D_003C9B40[0][x] = 0;
        if (D_003C9CA1 & 1) {
            D_003C9B40[D_003C9CA1][x] = 0;
        } else {
            D_003C9B40[D_003C9CA1][x - 1] = 0;
        }
    }
    for (y = 0; y <= D_003C9CA1 - 1; y++) {
        if (y & 1) {
            D_003C9B80[y][0] = 0;
        } else {
            D_003C9B80[y][D_003C9CA0] = 0;
        }
    }

    D_003C9BF0 = 0;
    D_003C9BF4 = 0;
    D_003C9BF8 = -1;
    D_003C9BFC = -1;
    firstDir = -1;
    for (;;) {
        if (func_001022D0(D_003C9BF0, D_003C9BF4)) do {
            do {
                dir = (RND_Godo0() >> 30) + 1;
                wall = func_001025A0(D_003C9BF0, D_003C9BF4, dir);
            } while (wall != -1);
            func_00102500(D_003C9BF0, D_003C9BF4, dir, dir);
            D_003C9C04 = dir;
            if (D_003C9BF8 != wall) {
                func_001023C8(D_003C9BF8, D_003C9BFC, D_003C9C00, dir << 4);
            } else if (firstDir == -1) {
                firstDir = dir;
            }
            D_003C9BF8 = D_003C9BF0;
            D_003C9BFC = D_003C9BF4;
            D_003C9C00 = D_003C9C04;
            func_00102488(&D_003C9BF0, &D_003C9BF4, dir);
        } while (func_001022D0(D_003C9BF0, D_003C9BF4));
        func_001023C8(D_003C9BF8, D_003C9BFC, D_003C9C00, firstDir << 4);

        for (y = 1; y <= D_003C9CA1 - 1; y++) {
            for (x = 1; x <= D_003C9CA0 - 1; x++) {
                wall = 0;
                walls = 0;
                for (dir = 1; dir < 5; dir++) {
                    if (func_001025A0(x, y, dir) == -1) {
                        wall++;
                    }
                    if (func_001025A0(x, y, dir) > 0) {
                        walls++;
                    }
                }
                if (walls == 2 && wall == walls) {
                    break;
                }
            }
            if (x <= D_003C9CA0 - 1) {
                break;
            }
        }
        if (y > D_003C9CA1 - 1) {
            break;
        }

        if (func_001025A0(x, y, 1) > 0) {
            walls = 1;
            if (func_001025A0(x, y, 2) > 0) {
                wall = 2;
            } else if (func_001025A0(x, y, 3) > 0) {
                wall = 3;
            } else {
                wall = 4;
            }
        } else if (func_001025A0(x, y, 2) > 0) {
            wall = 4;
            walls = 2;
            if (func_001025A0(x, y, 3) > 0) {
                wall = 3;
            }
        } else {
            walls = 3;
            wall = 4;
        }
        if ((func_001025A0(x, y, walls) & 0xF) != (walls + 1) % 4 + 1) {
            tmp = walls;
            walls = wall;
            wall = tmp;
        }
        firstDir = wall;
        func_00102500(x, y, walls, func_001025A0(x, y, walls) & 0xF);
        D_003C9BF8 = D_003C9BF0 = x;
        D_003C9BFC = D_003C9BF4 = y;
        D_003C9C04 = D_003C9C00 = (walls + 1) % 4 + 1;
        func_00102488(&D_003C9BF8, &D_003C9BFC, walls);
    }
}

/* from work/b006/func_00102D78.c */
/* Clears the maze marks, places the start (preset or random edge cell) and walks the route ahead, then sets the screen points. */
void func_00102D78(MazeSetupInfo *info)
{
    s32 col;        /* column index, then the start direction */
    s32 row;        /* row index, then the start cell bits */
    s32 startBits;
    s32 stepBits;
    s32 step;
    s32 endBits;
    s8 *points;

    for (row = 0; row <= D_003C9CA1 - 1; row++) {
        for (col = 0; col <= D_003C9CA0 - 1; col++) {
            D_003C9BC0[row][col] = 0;
        }
    }

    if (info->preset != 0) {
        points = (s8 *)D_00285858[info->preset - 1].unk8;
        D_003C9BF0 = points[0];
        D_003C9BF4 = points[1];
        D_003C9C00 = points[2];
        D_003C9C04 = points[3];
        D_003C9BF8 = D_003C9BF0;
        D_003C9BFC = D_003C9BF4;
        startBits = func_001025A0(D_003C9BF0, D_003C9BF4, D_003C9C04) & 0xF0;
        func_00102500(D_003C9BF0, D_003C9BF4, D_003C9C04, startBits);
        func_00102488(&D_003C9BF0, &D_003C9BF4, D_003C9C04);
        D_003C9C04 = startBits >> 4;
        D_003C9C88 = points[4];
        D_003C9C8C = points[5];
        D_003C9C98 = points[6];
        D_003C9C9C = points[7];
        D_003C9C90 = D_003C9C88;
        D_003C9C94 = D_003C9C8C;
        endBits = func_001025A0(D_003C9C88, D_003C9C8C, D_003C9C9C) & 0xF0;
        func_00102500(D_003C9C88, D_003C9C8C, D_003C9C9C, endBits);
        func_00102488(&D_003C9C88, &D_003C9C8C, D_003C9C9C);
        D_003C9C9C = endBits >> 4;
    } else {
        if ((s32)RND_Godo0() < 0) {
            D_003C9BF0 = (RND_Godo0() >> 16) * (D_003C9CA0 + 1) >> 16;
            D_003C9BF4 = (RND_Godo0() >> 31) * D_003C9CA1;
        } else {
            D_003C9BF0 = (RND_Godo0() >> 31) * D_003C9CA0;
            D_003C9BF4 = ((RND_Godo0() >> 16) * (D_003C9CA1 - 1) >> 16) + 1;
        }
        if ((D_003C9CA1 & 1) && D_003C9BF0 == D_003C9CA0 && (D_003C9BF4 == 0 || D_003C9BF4 == D_003C9CA1)) {
            D_003C9BF0 = (RND_Godo0() >> 16) * D_003C9CA0 >> 16;
        } else if (!(D_003C9CA1 & 1) && D_003C9BF0 == 0 && D_003C9BF4 == D_003C9CA1) {
            D_003C9BF0 = ((RND_Godo0() >> 16) * D_003C9CA0 >> 16) + 1;
        } else if (!(D_003C9CA1 & 1) && D_003C9BF0 == D_003C9CA0 && D_003C9BF4 == 0) {
            D_003C9BF0 = (RND_Godo0() >> 16) * D_003C9CA0 >> 16;
        }
        D_003C9BF8 = D_003C9BF0;
        D_003C9BFC = D_003C9BF4;
        do {
            col = (RND_Godo0() >> 30) + 1;
            row = func_001025A0(D_003C9BF0, D_003C9BF4, col);
        } while ((row & 0xF) != col);
        func_00102500(D_003C9BF0, D_003C9BF4, col, row & 0xF0);
        func_00102488(&D_003C9BF0, &D_003C9BF4, col);
        D_003C9C00 = col;
        row = (row & 0xF0) >> 4;
        D_003C9C04 = row;
        D_003C9C88 = D_003C9BF0;
        D_003C9C8C = D_003C9BF4;
        *(MazeWallGrid *)D_003C9C08 = *(MazeWallGrid *)D_003C9B40;
        D_003C9C9C = row;
        *(MazeWallGrid *)D_003C9C48 = *(MazeWallGrid *)D_003C9B80;
        for (step = 0; step < D_003C9CA4; step++) {
            D_003C9C90 = D_003C9C88;
            D_003C9C94 = D_003C9C8C;
            D_003C9C98 = D_003C9C9C;
            stepBits = func_001025A0(D_003C9C88, D_003C9C8C, D_003C9C9C) & 0xF0;
            func_00102500(D_003C9C88, D_003C9C8C, D_003C9C9C, stepBits);
            func_00102488(&D_003C9C88, &D_003C9C8C, D_003C9C9C);
            D_003C9C9C = stepBits >> 4;
        }
        *(MazeWallGrid *)D_003C9B40 = *(MazeWallGrid *)D_003C9C08;
        *(MazeWallGrid *)D_003C9B80 = *(MazeWallGrid *)D_003C9C48;
    }

    D_003C9CA8[0][0] = D_003C9BF8 * D_003C9CA2;
    D_003C9CA8[1][0] = D_003C9BFC * D_003C9CA3;
    D_003C9CA8[0][1] = D_003C9BF0 * D_003C9CA2;
    D_003C9CA8[1][1] = D_003C9BF4 * D_003C9CA3;
    D_003C9CA8[0][2] = D_003C9C90 * D_003C9CA2;
    D_003C9CA8[1][2] = D_003C9C94 * D_003C9CA3;
    D_003C9CA8[0][3] = D_003C9C88 * D_003C9CA2;
    D_003C9CA8[1][3] = D_003C9C8C * D_003C9CA3;
    D_003C9CA8[2][0] = 65535.0f;
    D_003C9CA8[2][1] = 65535.0f;
    D_003C9CA8[2][2] = 65535.0f;
    D_003C9CA8[2][3] = 65535.0f;
    D_00285870 = 2;
}

/* from work/b007/func_001035E8.c */
/* Advances both route heads one step, marks newly enclosed grid cells and appends the step to the path buffers. */
s32 func_001035E8(void)
{
    s32 bits;
    s32 bits2;
    s32 row;
    s32 col;
    s32 ret;

    D_003C9BF8 = D_003C9BF0;
    D_003C9BFC = D_003C9BF4;
    D_003C9C00 = D_003C9C04;
    bits = func_001025A0(D_003C9BF0, D_003C9BF4, D_003C9C04) & 0xF0;
    func_00102500(D_003C9BF0, D_003C9BF4, D_003C9C04, bits);
    func_00102488(&D_003C9BF0, &D_003C9BF4, D_003C9C04);
    D_003C9C90 = D_003C9C88;
    D_003C9C94 = D_003C9C8C;
    D_003C9C04 = bits >> 4;
    D_003C9C98 = D_003C9C9C;
    bits2 = func_001025A0(D_003C9C88, D_003C9C8C, D_003C9C9C) & 0xF0;
    func_00102500(D_003C9C88, D_003C9C8C, D_003C9C9C, bits2);
    func_00102488(&D_003C9C88, &D_003C9C8C, D_003C9C9C);
    D_003C9C9C = bits2 >> 4;
    for (row = 0; row <= D_003C9CA1 - 1; row++) {
        for (col = 0; col <= D_003C9CA0 - 1; col++) {
            if (D_003C9BC0[row][col] == 0
                && !(D_003C9B40[row][col] & 0xF)
                && !(D_003C9B40[row + 1][col] & 0xF)
                && !(D_003C9B80[row][col] & 0xF)
                && !(D_003C9B80[row][col + 1] & 0xF)) {
                D_003CA6F8[D_00285888] = row * D_003C9CA0 + col;
                D_003C9BC0[row][col] = 1;
                D_00285888++;
            }
            if (D_003C9BC0[row][col] > 0 && D_003C9BC0[row][col] < 9) {
                D_003C9BC0[row][col]++;
            }
        }
    }
    if (D_00285870 < D_003C9CA4 * 2) {
        D_003C9CA8[0][D_00285870 * 2] = D_003C9BF8 * D_003C9CA2;
        D_003C9CA8[1][D_00285870 * 2] = D_003C9BFC * D_003C9CA3;
        D_003C9CA8[2][D_00285870 * 2] = 65535.0f;
        D_003C9CA8[0][D_00285870 * 2 + 1] = D_003C9BF0 * D_003C9CA2;
        D_003C9CA8[1][D_00285870 * 2 + 1] = D_003C9BF4 * D_003C9CA3;
        D_003C9CA8[2][D_00285870 * 2 + 1] = 65535.0f;
        D_003C9CA8[0][(D_00285870 + 1) * 2] = D_003C9C90 * D_003C9CA2;
        D_003C9CA8[1][(D_00285870 + 1) * 2] = D_003C9C94 * D_003C9CA3;
        D_003C9CA8[2][(D_00285870 + 1) * 2] = 65535.0f;
        D_003C9CA8[0][(D_00285870 + 1) * 2 + 1] = D_003C9C88 * D_003C9CA2;
        D_003C9CA8[1][(D_00285870 + 1) * 2 + 1] = D_003C9C8C * D_003C9CA3;
        D_003C9CA8[2][(D_00285870 + 1) * 2 + 1] = 65535.0f;
        D_00285870 += 2;
        ret = 0;
    } else {
        ret = 1;
    }
    return ret;
}

/* from work/b007/nonmatching/func_00103A20.c */
/* Sets up and links 2D draw primitive 0x6C0 with the object's color and the D_003C9CA8 buffers. */
s32 func_00103A20(GridPuzzleTrailWork *work)
{
    B3d2DStripPrim *prim;
    s32 i;

    prim = (B3d2DStripPrim *)B3D_Get2DDrawPrim(0x6C0);
    prim->unkC = 0x17;
    prim->unk8 = 0xA805;
    prim->unkE = 0x80;
    prim->unkF = 3;
    prim->unkD = 3;
    for (i = 0; i < 2; i++) {
        prim->colors[i] = work->color;
        prim->colors[i].a = 0x40;
    }
    prim->unk2C = 0;
    prim->unk20 = D_003C9CA8[0];
    prim->unk24 = D_003C9CA8[1];
    prim->unk28 = D_003C9CA8[2];
    B3D_Link2DDrawPrim(0x6C0);
    if (work->unk38->unk3 == 0) {
        for (i = 1; i >= 0; i--) {
            prim->colors[i].a = 0;
        }
    }
    return 1;
}

/* from work/b007/func_00103B08.c */
/* Unlinks 2D draw primitive 0x6C0; returns 1 when that succeeded. */
s32 func_00103B08(void)
{
    return B3D_UnLink2DDrawPrim(0x6C0) == 1;
}

INCLUDE_ASM("asm/nonmatchings/game", func_00103B30);

/* from work/b007/func_00103DE8.c */
/* Sets up the cursor sprite 0x6C1+index and its three trail line primitives for one player. */
s32 func_00103DE8(GridPuzzleWork *work, s32 index)
{
    B3d2DDrawPrim *prim;
    B3d2DLinePrim *line;
    s32 alpha;
    s32 i;
    s32 j;
    B3d2DLinePrim *vtx; /* the prim shifted by 4 bytes per vertex: vtx->color[0] is line->color[j] */
    s32 base;

    prim = B3D_Get2DDrawPrim(index + 0x6C1);
    prim->unkC = 0x17;
    prim->unk8 = 0x801;
    prim->unkE = 0x84;
    prim->unkF = 3;
    prim->unkD = 3;
    prim->unk28 = -1;
    prim->color = D_003B3480;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = 65535.0f;
    prim->unk30 = prim->unk2E = 0x10;
    prim->unk34 = prim->unk32 = 8;
    prim->unk38 = 1.0f;
    B3D_Link2DDrawPrim(index + 0x6C1);
    if (((s8 *)work->unk38)[3] == 0) {
        prim->unk48 = 32768.0f;
    }
    alpha = 0xFF;
    base = index * 3 + 0x6C3;
    for (i = 0; i < 3; i++) {
        line = (B3d2DLinePrim *)B3D_Get2DDrawPrim(base + i);
        line->unkC = 0x17;
        line->unk8 = 0x8805;
        line->unkF = prim->unkF;
        line->unkE = prim->unkE - 1;
        line->unkD = 1;
        for (j = 0; j < 2; j++) {
            vtx = (B3d2DLinePrim *)((u8 *)line + j * 4);
            vtx->color[0].r = 0xFF;
            vtx->color[0].g = 0xFF;
            vtx->color[0].b = 0xFF;
            vtx->color[0].a = alpha;
            if (((s8 *)work->unk38)[3] == 0) {
                line->color[j].a = alpha / 2;
            }
            line->z[j] = 65535.0f;
            if (j == 0) {
                alpha -= 0x55;
                if (alpha < 0) {
                    alpha = 0;
                }
            }
        }
        B3D_Link2DDrawPrim(base + i);
    }
    return 1;
}

/* from work/b008/func_00103FE0.c */
/* Removes the slot's 2D draw prims (0x6C1 + slot, then three at 0x6C3 + slot*3); 1 if all were linked. */
s32 func_00103FE0(GridPuzzleWork *work, s32 slot)
{
    s32 i;
    s32 base;

    if (B3D_UnLink2DDrawPrim(slot + 0x6C1) != 1) {
        return 0;
    }
    base = slot * 3 + 0x6C3;
    for (i = 0; i < 3; i++) {
        if (B3D_UnLink2DDrawPrim(base + i) != 1) {
            return 0;
        }
    }
    return 1;
}

/* from work/b008/nonmatching/func_00104060.c */
/* Per-frame fade state machine of one grid cell's quad prim (0x6C9 + slot). */
void func_00104060(GridPuzzleWork *work, s32 slot)
{
    B3d2DQuadPrim *prim;
    s32 state;
    s32 alpha;
    s32 i;
    s32 j;
    u8 *target;

    state = work->unk70[slot];
    prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(slot + 0x6C9);
    switch (state) {
    case 0:
        func_00104380(work, slot);
        state++;
    case 1:
        if (GRID_MODE(work) == 0) {
            alpha = prim->colors[0].a;
            alpha -= 0x10;
            if (alpha < 0xBC) {
                alpha = 0xBC;
            }
            for (i = 0; i < 4; i++) {
                prim->colors[i].a = alpha;
            }
        }
        if (!((D_00285878 >> slot) & 1)) {
            break;
        }
        if (GRID_MODE(work) == 3 || GRID_MODE(work) == 4) {
            for (i = 0; i < 4; i++) {
                memset(&prim->colors[i], 0, 4);
            }
        }
        state++;
    case 2:
        prim->unk8 |= 1;
        alpha = prim->colors[0].a;
        if (GRID_MODE(work) == 1 || GRID_MODE(work) == 2) {
            alpha += 0x20;
            if (alpha >= 0x80) {
                alpha = 0x7F;
                state++;
            }
        } else if (GRID_MODE(work) == 0) {
            alpha -= 0x20;
            if (alpha < 0) {
                alpha = 0;
                state = 4;
            }
        } else if (GRID_MODE(work) == 3) {
            alpha += 0x10;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        } else if (GRID_MODE(work) == 4) {
            alpha = 0xFF;
        }
        for (i = 0; i < 4; i++) {
            prim->colors[i].a = alpha;
        }
        break;
    case 3:
        target = (u8 *)&work->color;
        for (i = 0; i < 4; i++) {
            B3dRGBA *color = &prim->colors[i];
            u8 *rgb = (u8 *)color;
            for (j = 0; j < 3; j++) {
                if (rgb[j] != 0) {
                    rgb[j] = (target[j] * ((target[j] - 1 + rgb[j] * 8) / target[j] - 1)) / 8;
                }
            }
            if (color->r == 0) {
                alpha = prim->colors[i].a;
                alpha += 0x20;
                if (alpha >= 0x100) {
                    alpha = 0xFF;
                    state = 4;
                }
                prim->colors[i].a = alpha;
            }
        }
        break;
    case 4:
        D_00285880 |= 1UL << slot;
        break;
    case -1:
        prim->unk8 &= ~1;
        for (i = 0; i < 4; i++) {
            prim->colors[i] = work->color;
        }
        state = 1;
        break;
    }
    work->unk70[slot] = state;
}

/* from work/b008/func_00104380.c */
/* Sets up and links the slot's grid-cell quad prim (0x6C9 + slot) in the object's color. */
s32 func_00104380(GridPuzzleWork *work, s32 slot)
{
    B3d2DQuadPrim *prim;
    s32 i;

    prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(slot + 0x6C9);
    prim->unkC = 0x17;
    prim->unk8 = 0x4804;
    prim->unkF = 3;
    prim->unkE = 0x81;
    prim->unkD = 1;
    prim->unk98 = -1;
    for (i = 0; i < 4; i++) {
        prim->colors[i] = work->color;
    }
    prim->x[0] = (slot % D_003C9CA0) * D_003C9CA2;
    prim->y[0] = (slot / D_003C9CA0) * D_003C9CA3;
    prim->x[1] = prim->x[0] + D_003C9CA2;
    prim->y[1] = prim->y[0];
    prim->x[2] = prim->x[0] + D_003C9CA2;
    prim->y[2] = prim->y[0] + D_003C9CA3;
    prim->x[3] = prim->x[0];
    prim->y[3] = prim->y[0] + D_003C9CA3;
    prim->q[3] = 65535.0f;
    prim->q[2] = 65535.0f;
    prim->q[1] = 65535.0f;
    prim->q[0] = 65535.0f;
    B3D_Link2DDrawPrim(slot + 0x6C9);
    if (GRID_MODE(work) == 0) {
        prim->unk8 |= 1;
        prim->q[3] = 32768.0f;
        prim->q[2] = 32768.0f;
        prim->q[1] = 32768.0f;
        prim->q[0] = 32768.0f;
    }
    return 1;
}

/* from work/b008/func_00104538.c */
/* Removes the slot's single 2D draw prim (id 0x6C9 + slot); returns whether it was linked. */
s32 func_00104538(GridPuzzleWork *work, s32 slot)
{
    return B3D_UnLink2DDrawPrim(slot + 0x6C9) == 1;
}

/* from work/b008/nonmatching/func_00104560.c */
/* Per-frame clear animation of one grid cell's quad prim (0x6F9 + slot): drop (mode 3) or flip (mode 4). */
void func_00104560(GridPuzzleWork *work, s32 slot)
{
    B3d2DQuadPrim *prim;
    s32 state;
    s32 i;
    s32 alpha;
    f32 top;
    s16 row;
    s16 center;
    s8 half;
    f32 halfWidth;

    state = work->unkD0[slot];
    prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(slot + 0x6F9);
    if (!(GRID_MODE(work) == 3 || GRID_MODE(work) == 4)) {
        return;
    }
    switch (state) {
    case 0:
        func_00104960(work, slot);
        state++;
    case 1:
        if (!((D_00285878 >> slot) & 1)) {
            break;
        }
        work->unk130[slot] = 0;
        state++;
    case 2:
        prim->unk8 |= 1;
        if (GRID_MODE(work) == 3) {
            row = (slot / D_003C9CA0) * D_003C9CA3;
            work->unk130[slot]++;
            top = row + (work->unk130[slot] - work->unk130[slot] * work->unk130[slot] * 0.75f);
            prim->y[0] = top;
            prim->y[1] = top;
            prim->y[2] = top + D_003C9CA3;
            prim->y[3] = top + D_003C9CA3;
            if (top < -D_003C9CA3) {
                state++;
            }
        } else if (GRID_MODE(work) == 4) {
            alpha = cosf(work->unk130[slot] * (3.141592f / 32.0f)) * 255.0f;
            if (alpha >= 0) {
                for (i = 0; i < 4; i++) {
                    prim->colors[i].a = alpha;
                }
            }
            center = (slot % D_003C9CA0) * D_003C9CA2 + D_003C9CA2 / 2;
            half = D_003C9CA2 / 2;
            halfWidth = half * cosf(work->unk130[slot]++ * (3.141592f / 32.0f));
            prim->x[0] = center - halfWidth;
            prim->x[1] = center + halfWidth;
            prim->x[2] = center + halfWidth;
            prim->x[3] = center - halfWidth;
            if (halfWidth < 0.0f) {
                state++;
            }
        }
        break;
    case 3:
        D_00285880 |= 1UL << slot;
        break;
    case -1:
        prim->unk8 &= ~1;
        prim->y[0] = (slot / D_003C9CA0) * D_003C9CA3;
        prim->y[1] = prim->y[0];
        prim->y[2] = prim->y[0] + D_003C9CA3;
        prim->y[3] = prim->y[0] + D_003C9CA3;
        for (i = 0; i < 4; i++) {
            prim->y[i] -= 0.5f;
        }
        state = 1;
        break;
    }
    work->unkD0[slot] = state;
}

/* from work/b009/func_00104960.c */
/* Sets up panel cell "index"'s quad primitive (grid position from the cell size) and links it. */
s32 func_00104960(MenuPanel *panel, s32 index)
{
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    f32 left;
    f32 top;

    prim = B3D_Get2DDrawPrim(index + 0x6F9);
    quad = (B3d2DDrawQuad *)prim;
    prim->unkC = 0x17;
    prim->unk8 = 0x4804;
    prim->unkF = 3;
    prim->unkE = 0x82;
    prim->unkD = 1;
    quad->unk98 = 0x4B;
    for (i = 0; i < 4; i++) {
        quad->colors[i] = D_003B3480;
    }
    quad->x[0] = left = (index % D_003C9CA0) * D_003C9CA2;
    quad->y[0] = top = (index / D_003C9CA0) * D_003C9CA3;
    quad->x[1] = left + D_003C9CA2;
    quad->y[1] = top;
    quad->x[2] = left + D_003C9CA2;
    quad->y[2] = top + D_003C9CA3;
    quad->x[3] = left;
    quad->y[3] = top + D_003C9CA3;
    quad->z[0] = quad->z[1] = quad->z[2] = quad->z[3] = 65535.0f;
    for (i = 0; i < 4; i++) {
        quad->u[i] = quad->x[i];
        quad->v[i] = quad->y[i];
        quad->x[i] -= 0.5f;
        quad->y[i] -= 0.5f;
    }
    B3D_Link2DDrawPrim(index + 0x6F9);
    return 1;
}

/* from work/b009/func_00104B50.c */
/* Removes panel slot "index"'s draw primitive for panel kinds 3 and 4; returns true when done. */
s32 func_00104B50(MenuPanel *panel, s32 index)
{
    if ((u32)(panel->info->kind - 3) >= 2) {
        return 1;
    }
    return B3D_UnLink2DDrawPrim(index + 0x6F9) == 1;
}

/* from work/b009/func_00104B90.c */
/* Creates camera 0x17 (used by the screen fade windows) if it does not exist yet. */
void func_00104B90(void)
{
    if (*(s32 *)B3D_GetCamera(0x17) == 0) {
        B3D_CreateCamera(0x17);
        ((B3dCamera *)B3D_GetCamera(0x17))->unk20 = 3;
    }
}

/* from work/b009/func_00104BD0.c */
/* Deletes camera 0x17 (used by the screen fade windows) if it exists. */
void func_00104BD0(void)
{
    if (*(s32 *)B3D_GetCamera(0x17) != 0) {
        B3D_DelCamera(0x17);
    }
}

/* from work/b009/func_00104C00.c */
/* End-of-scene effect task: runs the current step handler until one returns 1. */
void func_00104C00(Task *task)
{
    EdefEndWork *work;

    do {
        work = (EdefEndWork *)task->state;
    } while (D_00285B90[work->step](work) != 1);
}

/* from work/b009/func_00104C60.c */
/* End effect step 0: creates the fade camera, starts a fade-out and moves to step 2. */
s32 func_00104C60(EdefEndWork *work)
{
    if (work->timer == 0) {
        D_002858A0 = 0x17;
        func_00104B90();
        SWEF_FadeOut(6, 1, 0);
        work->timer = 0;
        work->step = 2;
    }
    return 1;
}

/* from work/b009/func_00104CC0.c */
/* End effect step 1: ends the effect. */
s32 func_00104CC0(EdefEndWork *work)
{
    if (work->timer == 0) {
        func_00104CF0(0);
    }
    return 1;
}

/* from work/b009/func_00104CF0.c */
/* Ends the end-of-scene effect; mode 1 also removes the fade camera and cancels fades. */
void func_00104CF0(s32 mode)
{
    if (mode == 1) {
        D_002858A0 = 3;
        func_00104BD0();
        SWEF_FadeCancel();
    }
    if (D_00285890 != NULL) {
        SYS_DelTask(D_00285890);
        D_00285890 = NULL;
    }
}

/* from work/b009/func_00104D48.c */
/* End effect step 2: waits for the fade-out to finish, then moves to step 1. */
s32 func_00104D48(EdefEndWork *work)
{
    if (work->timer == 0) {
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        work->timer = 0;
        work->step = 1;
        return 0;
    }
    return 1;
}

/* from work/b009/func_00104D98.c */
/* Starts a fade task (speed < 0: fade in) and sets up its full-screen black or white window. */
void func_00104D98(s16 speed, u16 frames, s32 color)
{
    Task *task;
    SwefFadeWork *work;
    s32 alpha;
    B3dRGBA rgba;

    D_002858A0 = 0x17;
    func_00104B90();
    task = SYS_RgstTask(func_00104EB0, sizeof(SwefFadeWork), 0x63);
    memset(task->state, 0, sizeof(SwefFadeWork));
    work = (SwefFadeWork *)task->state;
    work->speed = speed;
    work->count = 0;
    work->flags = 0;
    alpha = speed < 0 ? 0xFF : 0;
    if (color == 0) {
        *(u32 *)&rgba = alpha << 24;
    } else {
        *(u32 *)&rgba = (alpha << 24) | 0xFFFFFF;
    }
    SWEF_SetupColWnd(speed < 0 ? 0x6B4 : 0x6B5, D_002858A0, 0x200, 0x1C0, rgba, 0, 0, 1);
    if (speed < 0) {
        D_00285894 = task;
    } else {
        D_00285898 = task;
    }
}

/* from work/b009/func_00104EB0.c */
#ifndef ABS
#define ABS(x) ((x) >= 0 ? (x) : -(x))
#endif
/* Fade task: steps the fade window's alpha by speed each frame until it reaches its target. */
void func_00104EB0(Task *task)
{
    SwefFadeWork *work;
    B3d2DDrawPrim *prim;
    s32 step;
    s32 target;

    work = (SwefFadeWork *)task->state;
    if (work->delay == 0) {
        work->delay++;
        return;
    }
    prim = B3D_Get2DDrawPrim(work->speed < 0 ? 0x6B4 : 0x6B5);
    if (prim == NULL) {
        return;
    }
    step = ABS(work->speed);
    target = work->speed < 0 ? 0 : 0xFF;
    if (step >= ABS(prim->color.a - target)) {
        if (work->speed >= 0) {
            prim->color.a = 0xFF;
        } else {
            func_00104FB8(task);
        }
    } else if (!(work->flags & 0x8000)) {
        work->count++;
        prim->color.a += work->speed;
    }
}

/* from work/b009/func_00104FB8.c */
/* Ends a fade task: removes its window, clears its slot and deletes the fade camera. */
void func_00104FB8(Task *task)
{
    SwefFadeWork *work;

    if (task != NULL) {
        work = (SwefFadeWork *)task->state;
        SWEF_RemoveColWnd(work->speed < 0 ? 0x6B4 : 0x6B5);
        if (work->speed < 0) {
            D_00285894 = NULL;
        } else {
            D_00285898 = NULL;
        }
        SYS_DelTask(task);
        D_002858A0 = 3;
        func_00104BD0();
    }
}

/* from work/b010/func_00105038.c */
/* Blur task body: runs the current state handler until one returns 1. */
void func_00105038(Task *task)
{
    while (D_00285BA0[*(s16 *)task->state](task->state) != 1) {
    }
}

/* from work/b010/func_00105098.c */
/* Blur state "init": builds the GS scissor packet and the screen quad, then hooks the blur draw callbacks into DMA slot 4. */
s32 func_00105098(SwefBlurState *blur)
{
    SwefBlurGsPacket *pkt;
    SwefBlurDmaData *dma;
    SwefBlurCamera **camera;
    s32 right;
    s32 bottom;
    s32 i;
    long clampU;    /* GS CLAMP_1: MAXU field */
    long clampV;    /* GS CLAMP_1: MAXV field plus WMS = WMT = 2 (region clamp) */

    right = blur->width - 1;
    bottom = blur->height - 1;
    memset(D_003CA8B0, 0, sizeof(D_003CA8B0));
    clampV = ((long)bottom << 34) | 0xA;
    clampU = (long)right << 14;
    pkt = D_003CA8B0;
    for (i = 0; i < 1; i++) {
        s32 qwc = 2;    /* set before the other tag fields (constant order matters) */
        pkt->id = 0x70;
        pkt->addr = 0;
        pkt->qwc = qwc;
        pkt->nloop = 1;
        pkt->eop = 1;
        pkt->nreg = 1;
        pkt->regs0 = 0xE;
        if (pkt == D_003CA8B0) {
            pkt->data = clampU | clampV;
        } else {
            pkt->data = 0;
        }
        pkt->reg = 8;
        pkt++;
    }
    camera = B3D_GetCamera(blur->camera);
    {
        SwefBlurRect rect = { 0, 0, blur->width, blur->height };
        func_00105258(*camera, &rect, blur->rasterWidth, blur->rasterHeight);
    }
    dma = (SwefBlurDmaData *)B3D_GetDmaData(4);
    dma->unk4 = blur->camera;
    dma->unk18 = D_003CA8B0;
    dma->unk14 = 0x102;
    dma->unkC = func_001055F8;
    dma->unk10 = func_00105630;
    dma->flags |= 7;
    B3D_LinkDmaData(4);
    blur->paused = 0;
    blur->state = 1;
    return 0;
}

/* from work/b010/func_00105258.c */
/* Sets a blur vertex colour to opaque white. */
#define SWEF_BLUR_SET_WHITE(vtx) \
    do { \
        (vtx)->r = 255.0f; \
        (vtx)->g = 255.0f; \
        (vtx)->b = 255.0f; \
        (vtx)->a = 255.0f; \
    } while (0)
/* Builds the four screen-quad vertices the blur effect draws the frame buffer with (UVs from the given texture size). */
void func_00105258(SwefBlurCamera *camera, SwefBlurRect *rect, u32 texWidth, u32 texHeight)
{
    f32 rectW;
    f32 rectH;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    f32 depth;
    f32 rhw0;
    f32 rhw1;
    f32 rhw2;
    f32 rhw3;
    SwefBlurVertex *vtx0;
    SwefBlurVertex *vtx1;
    SwefBlurVertex *vtx2;
    SwefBlurVertex *vtx3;

    rectW = rect->w;
    rectH = rect->h;
    u0 = 0.5f / texWidth;
    v0 = 0.5f / texHeight;
    u1 = (rectW + 0.5f) / texWidth;
    v1 = (rectH + 0.5f) / texHeight;
    depth = D_004F1068;

    /* top left */
    vtx0 = &D_003CA7B0[0];
    vtx0->x = 0.0f;
    vtx0->y = 0.0f;
    vtx0->z = depth;
    vtx0->q = camera->nearPlane;
    rhw0 = 1.0f / camera->nearPlane;
    vtx0->u = u0;
    vtx0->v = v0;
    vtx0->rhw = rhw0;
    SWEF_BLUR_SET_WHITE(vtx0);

    /* bottom left */
    vtx1 = &D_003CA7B0[1];
    vtx1->x = 0.0f;
    vtx1->y = 448.0f;
    vtx1->z = depth;
    vtx1->q = camera->nearPlane;
    rhw1 = 1.0f / camera->nearPlane;
    vtx1->u = u0;
    vtx1->v = v1;
    vtx1->rhw = rhw1;
    SWEF_BLUR_SET_WHITE(vtx1);

    /* bottom right */
    vtx2 = &D_003CA7B0[2];
    vtx2->y = 448.0f;
    vtx2->x = 512.0f;
    vtx2->z = depth;
    vtx2->q = camera->nearPlane;
    rhw2 = 1.0f / camera->nearPlane;
    vtx2->v = v1;
    vtx2->u = u1;
    vtx2->rhw = rhw2;
    SWEF_BLUR_SET_WHITE(vtx2);

    /* top right */
    vtx3 = &D_003CA7B0[3];
    vtx3->x = 512.0f;
    vtx3->z = depth;
    vtx3->y = 0.0f;
    vtx3->q = camera->nearPlane;
    rhw3 = 1.0f / camera->nearPlane;
    vtx3->u = u1;
    vtx3->v = v0;
    vtx3->rhw = rhw3;
    SWEF_BLUR_SET_WHITE(vtx3);
}

/* from work/b010/func_001054B0.c */
/* Blur state "run": decays the blur parameters each frame, jitters the shake offsets and turns the DMA off once faded. */
s32 func_001054B0(SwefBlurState *blur)
{
    B3dDmaData *dma;
    s32 i;

    if (blur->paused == 0 && blur->unk18 != 0.0f) {
        blur->unk18 *= blur->unk1C;
        blur->unk1C *= blur->unk20;
        blur->unk2C *= blur->unk30;
        blur->unk4C *= blur->unk50;
        blur->unk58 *= blur->unk5C;
        blur->unk24 *= blur->unk28;
        if (blur->unk24 != 0.0f) {
            for (i = 0; i < 2; i++) {
                blur->shake[i] = (RND_Godo0() >> 1) % 101 - 50;
            }
        }
        dma = B3D_GetDmaData(4);
        dma->flags |= 7;
        if (blur->unk18 < 0.005f) {
            blur->unk18 = 0.0f;
            dma->flags &= 0xFFF8;
        }
    }
    return 1;
}

/* from work/b010/func_001055F8.c */
/* DMA callback of the blur effect: passes the blur task's data at offset 0x14 to the hook in D_004F1074. */
void func_001055F8(void)
{
    D_004F1074(2, D_0028589C->state + 0x14);
}

/* from work/b011/func_00105630.c */
/* Draws the blurred screen copy as a rotated, scaled, tinted quad (blur task draw callback). */
void func_00105630(void)
{
    SwefBlurDrawWork *work;
    f32 corner[4][4];
    u8 color[4];
    f32 matrix[4][4];
    f32 out[4];
    s32 saved[8];
    f32 shakeU;
    f32 shakeV;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 centerU;
    f32 centerV;
    s32 value;
    u32 rasterW;
    u32 rasterH;
    f32 swingU;
    f32 swingV;
    RwIm2DVertexSky *vertex;
    s32 i;
    s32 k;

    work = (SwefBlurDrawWork *)D_0028589C->state;
    if (work->alpha < 0.005f) {
        return;
    }
    if (work->keepAlpha != 0) {
        for (i = 0; i < 3; i++) {
            color[i] = work->color[i];
        }
        value = work->color[3] * work->alpha;
        if (value > 255) {
            value = 255;
        }
        color[3] = value;
    } else {
        for (i = 0; i < 4; i++) {
            value = work->color[i] * work->alpha;
            if (value > 255) {
                value = 255;
            }
            color[i] = value;
        }
    }
    for (i = 0; i < 4; i++) {
        vertex = &D_003CA7B0[i];
        do { /* colour set block (macro-style); its loop notes keep the counter decrement after the stores */
            vertex->r = color[0];
            vertex->g = color[1];
            vertex->b = color[2];
            vertex->a = color[3];
        } while (0);
    }
    shakeU = shakeV = 0.0f;
    if (work->shake != 0.0f) {
        shakeU = work->shakeX * work->shake * 0.01f;
        shakeV = work->shakeY * work->shake * 0.01f;
    }
    rasterW = work->rasterWidth;
    rasterH = work->rasterHeight;
    left = 0.5f / rasterW + work->scale * work->scaleLeft;
    top = 0.5f / rasterH + work->scale * work->scaleTop;
    right = (work->width + 0.5f) / rasterW - work->scale * work->scaleRight;
    bottom = (work->height + 0.5f) / rasterH - work->scale * work->scaleBottom;
    left += shakeU;
    right += shakeU;
    top += shakeV;
    bottom += shakeV;
    centerU = (work->centerX + 0.5f) / rasterW;
    centerV = (work->centerY + 0.5f) / rasterH;
    left -= centerU;
    right -= centerU;
    top -= centerV;
    bottom -= centerV;
    corner[0][0] = left;
    corner[0][1] = top;
    corner[0][2] = 1.0f;
    corner[0][3] = 1.0f;
    corner[1][0] = left;
    corner[1][1] = bottom;
    corner[1][2] = 1.0f;
    corner[1][3] = 1.0f;
    corner[2][0] = right;
    corner[2][1] = bottom;
    corner[2][2] = 1.0f;
    corner[2][3] = 1.0f;
    corner[3][0] = right;
    corner[3][1] = top;
    corner[3][2] = 1.0f;
    corner[3][3] = 1.0f;
    if (work->swingRadius != 0.0f) {
        swingU = sinf(work->swingAngle) * work->swingRadius;
        swingV = cosf(work->swingAngle) * work->swingRadius;
        centerU += swingU;
        centerV += swingV;
    }
    sceVu0UnitMatrix(matrix);
    sceVu0RotMatrixZ(matrix, matrix, work->rotation * 6.283184f);
    for (k = 0; k < 4; k++) {
        vertex = &D_003CA7B0[k];
        sceVu0ApplyMatrix(out, matrix, corner[k]);
        vertex->u = out[0] + centerU;
        vertex->v = out[1] + centerV;
    }
    ourGlobals.fpRenderStateGet(9, &saved[0]);
    ourGlobals.fpRenderStateSet(9, (void *)2);
    ourGlobals.fpRenderStateGet(14, &saved[1]);
    ourGlobals.fpRenderStateSet(14, (void *)0);
    ourGlobals.fpRenderStateGet(6, &saved[2]);
    ourGlobals.fpRenderStateSet(6, (void *)0);
    ourGlobals.fpRenderStateGet(8, &saved[3]);
    ourGlobals.fpRenderStateSet(8, (void *)0);
    ourGlobals.fpRenderStateGet(1, &saved[4]);
    ourGlobals.fpRenderStateSet(1, work->raster);
    ourGlobals.fpRenderStateGet(12, &saved[5]);
    ourGlobals.fpRenderStateSet(12, (void *)1);
    ourGlobals.fpRenderStateGet(10, &saved[6]);
    ourGlobals.fpRenderStateSet(10, (void *)work->unk34);
    ourGlobals.fpRenderStateGet(11, &saved[7]);
    ourGlobals.fpRenderStateSet(11, (void *)work->unk38);
    ourGlobals.fpIm2DRenderIndexedPrimitive(3, D_003CA7B0, 4, D_002858A8, 6);
    ourGlobals.fpRenderStateSet(2, (void *)work->unk14);
    ourGlobals.fpRenderStateSet(9, (void *)saved[0]);
    ourGlobals.fpRenderStateSet(14, (void *)saved[1]);
    ourGlobals.fpRenderStateSet(6, (void *)saved[2]);
    ourGlobals.fpRenderStateSet(8, (void *)saved[3]);
    ourGlobals.fpRenderStateSet(1, (void *)saved[4]);
    ourGlobals.fpRenderStateSet(12, (void *)saved[5]);
    ourGlobals.fpRenderStateSet(10, (void *)saved[6]);
    ourGlobals.fpRenderStateSet(11, (void *)saved[7]);
}

/* from work/b011/BITIO_PutBitInit.c */
/* Starts bit writing into buf (MSB first, 32-bit words). */
void BITIO_PutBitInit(u32 *buf)
{
    D_003CA940 = buf;
    D_003CA944 = 0;
    D_003CA948 = 0;
    D_003CA94C = 32;
}

/* from work/b011/BITIO_PutBit.c */
/* Writes one bit; flushes the word when full. */
void BITIO_PutBit(u32 bit)
{
    D_003CA94C--;
    D_003CA944 |= bit << D_003CA94C;
    if (D_003CA94C <= 0) {
        *D_003CA940++ = D_003CA944;
        D_003CA94C = 32;
        D_003CA948 += 4;
        D_003CA944 = 0;
    }
}

/* from work/b011/BITIO_PutBits.c */
/* Writes the low n bits of value, MSB first. */
void BITIO_PutBits(s32 value, s32 n)
{
    if (n >= D_003CA94C) {
        s32 rest = n - D_003CA94C;
        D_003CA944 |= (value >> rest) & ((1 << D_003CA94C) - 1);
        *D_003CA940++ = D_003CA944;
        D_003CA94C = 32;
        D_003CA948 += 4;
        D_003CA944 = 0;
        n = rest;
    }
    D_003CA94C -= n;
    D_003CA944 |= (value & ((1 << n) - 1)) << D_003CA94C;
}

/* from work/b011/BITIO_PutCnt.c */
/* Returns the number of bytes written so far. */
s32 BITIO_PutCnt(void)
{
    return D_003CA948;
}

/* from work/b011/BITIO_GetBitInit.c */
/* Starts bit reading from buf (MSB first, 32-bit words). */
void BITIO_GetBitInit(u32 *buf)
{
    D_003CA950 = buf;
    D_003CA954 = *D_003CA950++;
    D_003CA958 = 0;
    D_003CA95C = 32;
}

/* from work/b011/BITIO_GetBit.c */
/* Reads one bit; loads the next word when empty. */
s32 BITIO_GetBit(void)
{
    s32 bit;

    D_003CA95C--;
    bit = (D_003CA954 >> D_003CA95C) & 1;
    if (D_003CA95C <= 0) {
        D_003CA954 = *D_003CA950++;
        D_003CA95C = 32;
        D_003CA958 += 4;
    }
    return bit;
}

/* from work/b011/BITIO_GetBits.c */
/* Reads n bits, MSB first. */
s32 BITIO_GetBits(s32 n)
{
    s32 value = 0;

    if (n >= D_003CA95C) {
        value = D_003CA954 & ((1 << D_003CA95C) - 1);
        n -= D_003CA95C;
        D_003CA954 = *D_003CA950++;
        D_003CA958 += 4;
        D_003CA95C = 32;
        value <<= n;
        if (n <= 0) {
            return value;
        }
    }
    D_003CA95C -= n;
    return value | ((D_003CA954 >> D_003CA95C) & (s32)((1L << n) - 1));
}

/* from work/b011/BITIO_GetCnt.c */
/* Returns the number of bytes read so far. */
s32 BITIO_GetCnt(void)
{
    return D_003CA958;
}

/* from work/b012/nonmatching/SYS_InitDLL.c */
/* Builds the free list of DLL entries, sets up the DLL heap and starts the SN DLL system. */
void SYS_InitDLL(void)
{
    s32 i;

    D_003CAB60 = NULL;
    D_003CAB64 = D_003CA960;
    for (i = 0; i < 31; i++) {
        D_003CA960[i].next = &D_003CA960[i + 1];
    }
    D_003CA960[31].next = NULL;
    func_00106788((SysDllBlock *)dll_buf, 0x210000);
    snInitDllSystem(NULL);
}

/* from work/b012/nonmatching/SYS_EndDLL.c */
/* Marks every registered DLL for release and lets SYS_DLLMain free them. */
void SYS_EndDLL(void)
{
    SysDllNode *node;

    for (node = D_003CAB60; node != NULL; node = node->next) {
        node->release = 1;
    }
    SYS_DLLMain();
}

/* from work/b012/SYS_RgstDLL.c */
/* Registers DLLs for loading; one already marked for release is kept and moved to the end of the list. */
void SYS_RgstDLL(s32 *ids, s32 count, u8 resident)
{
    SysDllNode *node;
    SysDllNode *found;
    SysDllNode *foundPrev;
    SysDllNode *last;
    s32 i;

    for (i = 0; i < count; i++) {
        found = NULL;
        last = NULL;
        for (node = D_003CAB60; node != NULL; node = last->next) {
            if (node->id == ids[i]) {
                if (node->release == 1) {
                    foundPrev = last;
                    node->release = 0;
                    found = node;
                } else {
                    PS2_SysError3("SYS_RGSTDLL::DLL NIJU TOROKU ERROR", node->id, 0, 0, 0);
                }
            }
            last = node;
        }
        if (found == NULL) {
            if (D_003CAB64 == NULL) {
                PS2_SysError3("SYS_RGSTDLL::DLL TOROKU OVER ERROR", ids[i], 0, 0, 0);
            }
            node = D_003CAB64;
            D_003CAB64 = node->next;
            node->state = 0;
            node->release = 0;
            node->id = ids[i];
            node->resident = resident;
            node->buf = NULL;
            if (D_003CAB60 != NULL) {
                last->next = node;
            } else {
                D_003CAB60 = node;
            }
            node->next = NULL;
        } else {
            if (found->next != NULL) {
                if (found == D_003CAB60) {
                    D_003CAB60 = found->next;
                } else {
                    foundPrev->next = found->next;
                }
                last->next = found;
                found->next = NULL;
            }
        }
    }
}

/* from work/b012/SYS_DelDLL.c */
/* Marks registered DLLs for release; SYS_DLLMain unloads them later. */
void SYS_DelDLL(s32 *ids, s32 count)
{
    SysDllNode *node;
    s32 i;

    for (i = 0; i < count; i++) {
        for (node = D_003CAB60; node != NULL; node = node->next) {
            if (node->id == ids[i]) {
                if (node->release == 0) {
                    node->release = 1;
                } else {
                    PS2_SysError3("SYS_DELDLL::DLL NIJU TOROKU ERROR", node->id, 0, 0, 0);
                }
                break;
            }
        }
        if (node == NULL) {
            PS2_SysError3("SYS_DELDLL::DLL MITOROKU ERROR", ids[i], 0, 0, 0);
        }
    }
}

/* from work/b012/SYS_IsReadyDLL.c */
/* Returns 1 when every listed DLL is loaded and linked, 0 while one is still loading. */
s32 SYS_IsReadyDLL(s32 *ids, s32 count)
{
    SysDllNode *node;
    s32 i;

    for (i = 0; i < count; i++) {
        for (node = D_003CAB60; node != NULL; node = node->next) {
            if (node->id == ids[i]) {
                if (node->state != 2) {
                    return 0;
                }
                break;
            }
        }
        if (node == NULL) {
            PS2_SysError3("SYS_ISREADYDLL::DLL MITOROKU ERROR", ids[i], 0, 0, 0);
        }
    }
    return 1;
}

/* from work/b012/SYS_DLLMain.c */
/* DLL manager tick: unloads DLLs marked for release, then starts reads and links finished loads. */
void SYS_DLLMain(void)
{
    SysDllNode *node;
    SysDllNode *prev;
    SysDllNode *next;
    s32 handle;
    s32 err;
    u8 state;

    prev = NULL;
    node = D_003CAB60;
    while (node != NULL) {
        if (node->release == 1) {
            if (node->state == 1) {
                if (DISC_ReadEndChk(node->readId) == 1) {
                    handle = FIFO_GetHandle(DISC_GetFifoId(node->id));
                    FIFO_OpenMemory(handle);
                    FIFO_FreeMemory(handle);
                } else {
                    DISC_ReadCancel(node->readId);
                }
                if (node->resident == 0) {
                    func_00106860(node->buf);
                }
            } else if (node->state == 2) {
                snDllUnload(node->buf);
                if (node->resident == 0) {
                    func_00106860(node->buf);
                } else if (node->resident == 1) {
                    handle = FIFO_GetHandle(DISC_GetFifoId(node->id));
                    FIFO_UnLockMemory(handle);
                    FIFO_OpenMemory(handle);
                    FIFO_FreeMemory(handle);
                }
            }
            if (prev == NULL) {
                D_003CAB60 = node->next;
            } else {
                prev->next = node->next;
            }
            next = node->next;
            node->next = D_003CAB64;
            D_003CAB64 = node;
            node = next;
        } else {
            prev = node;
            node = node->next;
        }
    }

    for (node = D_003CAB60; node != NULL; node = node->next) {
        switch (node->state) {
        case 0:
            if (node->resident == 0) {
                if (node->buf == NULL) {
                    node->buf = func_001067C0(SYS_GetDLLFileSize(node->id));
                    if (node->buf == NULL) {
                        PS2_SysError3("SYS_DLLMAIN::DLL BUFFER MALLOC FAILED", node->id, 0, 0, 0);
                    }
                }
                node->readId = _DISC_RegistReadFile(node->id, 4, (u32)node->buf);
            } else if (node->resident == 1) {
                node->readId = _DISC_RegistReadFile(node->id, 4, 0xFFFFFFFF);
            }
            if (node->readId != -1) {
                state = 1;
                goto set_state;
            }
            break;
        case 1:
            if (DISC_ReadEndChk(node->readId) == 1) {
                if (node->resident == 1) {
                    FIFO_LockMemory(FIFO_GetHandle(DISC_GetFifoId(node->id)));
                }
                err = snDllLoaded(node->buf, 0);
                if (err != 0) {
                    PS2_SysError3("SNDLLLOADED ERROR", err, 0, 0, 0);
                }
                state = 2;
            set_state:
                node->state = state;
            }
            break;
        case 2:
            break;
        }
    }
}

/* from work/b012/nonmatching/SYS_ResizeDLLBuf.c */
/* Drops every DLL entry and resets the DLL heap to one free block of the given size. */
void SYS_ResizeDLLBuf(s32 size)
{
    SysDllBlock *block;
    s32 i;

    D_003CAB60 = NULL;
    D_003CAB64 = D_003CA960;
    for (i = 0; i < 31; i++) {
        D_003CA960[i].next = &D_003CA960[i + 1];
    }
    D_003CA960[31].next = NULL;
    block = D_003CAB68.next;
    block->size = size;
    block->prev = &D_003CAB68;
    block->used = 0;
    block->next = &D_003CAB68;
    D_003CAB68.prev = D_003CAB68.next;
}

/* from work/b012/func_00106788.c */
/* Sets up the DLL heap: one free block covering the whole buffer, linked to the list head. */
void func_00106788(SysDllBlock *buf, s32 size)
{
    buf->size = size;
    buf->used = 0;
    buf->next = &D_003CAB68;
    buf->prev = &D_003CAB68;
    D_003CAB68.used = 1;
    D_003CAB68.next = buf;
    D_003CAB68.prev = buf;
    D_003CAB68.size = 16;
}

/* from work/b012/func_001067C0.c */
/* Allocates size bytes (rounded to 128, plus a 128-byte header) from the DLL heap, first fit; NULL if full. */
void *func_001067C0(s32 size)
{
    SysDllBlock *block;
    SysDllBlock *rest;
    s32 need;

    size = (size + 0x7F) & ~0x7F;
    need = size + 0x80;
    for (block = D_003CAB68.next; block != &D_003CAB68; block = block->next) {
        if (block->used == 0 && block->size >= need) {
            if (block->size - need >= 0x80) {
                rest = (SysDllBlock *)((u8 *)block + need);
                rest->used = 0;
                rest->size = block->size - need;
                block->size = need;
                block->used = 1;
                block->next->prev = rest;
                rest->next = block->next;
                rest->prev = block;
                block->next = rest;
            } else {
                block->used = 1;
            }
            return (u8 *)block + 0x80;
        }
    }
    return NULL;
}

/* from work/b012/func_00106860.c */
/* Frees a DLL heap allocation, merging the block with free neighbours. */
void func_00106860(void *buf)
{
    SysDllBlock *block = (SysDllBlock *)((u8 *)buf - 0x80);

    if (block->prev->used == 0) {
        block->prev->next = block->next;
        block->next->prev = block->prev;
        block->prev->size += block->size;
        block = block->prev;
    }
    if (block->next->used == 0) {
        block->size += block->next->size;
        block->next->next->prev = block;
        block->next = block->next->next;
    }
    block->used = 0;
}

/* from work/b012/SYS_MakeDLLFileInfo.c */
/* Rounds the eight DLL file sizes up to 128 bytes and stores them in the DLL file table. */
void SYS_MakeDLLFileInfo(s32 *sizes)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        sizes[i] = (sizes[i] + 0x7F) & ~0x7F;
        dll_fileInfo[i].size = sizes[i];
    }
}

/* from work/b012/SYS_GetDLLFileSize.c */
/* Returns the buffer size of the DLL with the given id from the DLL file table (0 if unknown). */
s32 SYS_GetDLLFileSize(s32 id)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (dll_fileInfo[i].id == id) {
            return dll_fileInfo[i].size;
        }
    }
    return 0;
}

/* from work/b013/nonmatching/PS_DecSucc.c */
/* Decodes a run/stride packed image: fills dst with a fill byte, writes strided runs, then replaces
   the remaining fill bytes with literal bytes. Returns the decoded size. */
s32 PS_DecSucc(u8 *dst, u8 *src)
{
    s32 size;
    s32 fill;
    s32 offsetBits;
    s32 stepBits;
    s32 lenBits;
    u32 runCount;
    u32 *words;
    u8 *p;
    s32 offset;
    s32 i;
    s32 step;
    s32 len;
    s32 value;

    size = *(s32 *)(src + 8);
    BITIO_GetBitInit((u32 *)(src + 0xC));
    fill = BITIO_GetBits(8);
    offsetBits = BITIO_GetBits(8);
    stepBits = BITIO_GetBits(8);
    lenBits = BITIO_GetBits(8);
    runCount = BITIO_GetBits(16);

    fill *= 0x01010101;
    words = (u32 *)dst;
    for (i = size / 4; i > 0; i--) {
        *words++ = fill;
    }
    p = (u8 *)words;
    fill &= 0xFF;
    for (i = size & 3; i > 0; i--) {
        *p++ = fill;
    }

    offset = 0;
    for (i = 0; i < runCount; i++) {
        offset += BITIO_GetBits(offsetBits);
        p = dst + offset;
        step = BITIO_GetBits(stepBits) + 1;
        len = BITIO_GetBits(lenBits) + 1;
        value = BITIO_GetBits(8);
        for (; len != 0; len--) {
            *p = value;
            p += step;
        }
    }

    p = dst;
    for (i = size; i > 0; i--, p++) {
        if (*p == fill) {
            *p = BITIO_GetBits(8);
        }
    }
    return size;
}

/* from work/b013/nonmatching/EVTHI_StartEvent.c */
/* Clears the event function slots and starts event number idx of an event file. */
void EVTHI_StartEvent(u8 *file, u8 idx)
{
    EvtFuncInfo *info = gEvtFuncInfo;
    s32 i;

    for (i = 0; i < 18; i++, info++) {
        info->unk0 = 0;
        info->state = 0;
    }
    gEvtStat = 0;
    D_003CAB80 = 0;
    EvtStart(func_00106DC0(file, idx));
}

/* from work/b013/EVTHI_RestartEvent.c */
/* Starts event number idx of an event file without clearing the function slots. */
void EVTHI_RestartEvent(u8 *file, u8 idx)
{
    gEvtStat = 0;
    D_003CAB80 = 0;
    EvtStart(func_00106DC0(file, idx));
}

/* from work/b013/EVTHI_EventMain.c */
/* Runs the event script for one frame; returns 1 when the event has finished. */
s32 EVTHI_EventMain(void)
{
    s32 done;
    s32 result;

    switch (gEvtStat) {
    case 0:
        done = 0;
        for (;;) {
            result = EvtMain();
            if (result == 1) {
                if (D_003CAB80 != 0) {
                    gEvtStat = 4;
                } else if (func_00106D38() == result) {
                    gEvtStat = 2;
                } else {
                    done = 1;
                }
                break;
            }
            if (result == 0) {
                if (D_003CAB80 != 0) {
                    gEvtStat = 3;
                } else if (func_00106D38() == 1) {
                    gEvtStat = 1;
                } else {
                    evtWaitFlag = 0;
                }
                break;
            }
        }
        break;
    case 1:
        if (func_00106D78() == 1) {
            gEvtStat = 0;
            evtWaitFlag = 0;
        }
        done = 0;
        break;
    case 2:
        done = func_00106D78() == 1;
        break;
    case 3:
        if (--D_003CAB84 <= 0) {
            D_003CAB80 = 0;
            evtWaitFlag = 0;
            gEvtStat = 0;
        }
        done = 0;
        break;
    case 4:
        if (--D_003CAB84 <= 0) {
            D_003CAB80 = 0;
            done = 1;
            break;
        }
        done = 0;
        break;
    }
    return done;
}

/* from work/b013/EVTHI_SetSleepCnt.c */
/* Puts the event script to sleep for the given number of frames. */
s32 EVTHI_SetSleepCnt(s32 frames)
{
    D_003CAB80 = 1;
    D_003CAB84 = frames;
    return 0;
}

/* from work/b013/func_00106D38.c */
/* Returns 1 if any event function slot is still running (state 1). */
s32 func_00106D38(void)
{
    s32 i;

    for (i = 0; i < 18; i++) {
        if (gEvtFuncInfo[i].state == 1) {
            return 1;
        }
    }
    return 0;
}

/* from work/b013/func_00106D78.c */
/* Clears finished event function slots (state 2); returns 1 when none is still running. */
s32 func_00106D78(void)
{
    s32 busy = 0;
    EvtFuncInfo *info = gEvtFuncInfo;
    s32 i;

    for (i = 0; i < 18; i++, info++) {
        if (info->state == 1) {
            busy = 1;
        } else if (info->state == 2) {
            info->state = 0;
        }
    }
    return busy ^ 1;
}

/* from work/b013/func_00106DC0.c */
/* Returns the address of event number idx inside an event file (offset table at +0xC, word aligned). */
u8 *func_00106DC0(u8 *file, u8 idx)
{
    return file + (((u32 *)(file + 0xC))[idx] >> 2 << 2);
}

/* from work/b013/EvtInit.c */
/* Initializes the event interpreter with its work area and variable table. */
void EvtInit(s32 work, s32 hensu)
{
    D_003CAB88 = work;
    evtHensu = hensu;
    EvtFunc = 0;
    ExVarFunc = 0;
}

/* from work/b013/EvtStart.c */
/* Starts interpreting the event script at the given address. */
void EvtStart(u8 *script)
{
    D_003CAB8C = script;
    D_003CAB90 = 0;
}

/* from work/b014/EvtMain.c */
/* Event script interpreter: runs commands from the event program counter until a wait or end command. */
s32 EvtMain(void)
{
    EvtOperand dst;
    EvtOperand src1;
    EvtOperand src2;
    EvtOperand src3;
    s32 args[8];
    s32 op;
    s32 tmp;
    s32 value;
    s32 kakucho;
    s32 count;
    u8 *ptr;
    s32 flag;
    long expA;
    long expB;

    for (;;) {
        if (evtWaitFlag != 0) {
            return 0;
        }
        D_003CAB90 += GetValue(D_003CAB90, &op, &tmp);
        switch (op) {
        case 0x00:
            evtWaitFlag++;
            return 0;
        case 0x01:
        case 0x02:
            D_003CAB90 = D_003CAB90 + GetValue(D_003CAB90, &value, &tmp) + value;
            break;
        case 0x03:
        case 0x04:
            if (flag == 1) {
                flag = 0;
                D_003CAB90 = D_003CAB90 + GetValue(D_003CAB90, &value, &tmp) + value;
            } else {
                value = GetValue(D_003CAB90, &value, &tmp);
                D_003CAB90 += value;
            }
            break;
        case 0x0A:
        case 0x0B:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            if (dst.idType == 2) {
                tmp = 0;
            } else {
                tmp = GetKakucho(dst.id);
            }
            kakucho = 0;
            if (src1.idType != 2) {
                kakucho = GetKakucho(src1.id);
            }
            expA = ExpValue(dst.value, tmp);
            expB = ExpValue(src1.value, kakucho);
            value = ((EvtCompareFunc)DaishoHikaku)(expA, tmp, expB, kakucho);
            flag = value == 0;
            break;
        case 0x0C:
        case 0x0D:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            if (dst.idType == 2) {
                tmp = 0;
            } else {
                tmp = GetKakucho(dst.id);
            }
            kakucho = 0;
            if (src1.idType != 2) {
                kakucho = GetKakucho(src1.id);
            }
            expA = ExpValue(dst.value, tmp);
            expB = ExpValue(src1.value, kakucho);
            value = ((EvtCompareFunc)DaishoHikaku)(expA, tmp, expB, kakucho);
            flag = value != 2;
            break;
        case 0x0E:
        case 0x0F:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            if (dst.idType == 2) {
                tmp = 0;
            } else {
                tmp = GetKakucho(dst.id);
            }
            kakucho = 0;
            if (src1.idType != 2) {
                kakucho = GetKakucho(src1.id);
            }
            expA = ExpValue(dst.value, tmp);
            expB = ExpValue(src1.value, kakucho);
            value = ((EvtCompareFunc)DaishoHikaku)(expA, tmp, expB, kakucho);
            flag = value == 1;
            break;
        case 0x10:
        case 0x11:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            if (dst.idType == 2) {
                tmp = 0;
            } else {
                tmp = GetKakucho(dst.id);
            }
            kakucho = 0;
            if (src1.idType != 2) {
                kakucho = GetKakucho(src1.id);
            }
            expA = ExpValue(dst.value, tmp);
            expB = ExpValue(src1.value, kakucho);
            value = ((EvtCompareFunc)DaishoHikaku)(expA, tmp, expB, kakucho);
            flag = value != 0;
            break;
        case 0x1E:
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
            count = 0;
            D_003CAB90 += GetData(D_003CAB90, &dst);
            value = dst.id;
            for (; count < op - 0x1E; count++) {
                D_003CAB90 += GetData(D_003CAB90, &src1);
                args[count] = src1.value;
            }
            ((EvtCommandFunc)EvtFunc)(value, args, count);
            break;
        case 0x28:
        case 0x29:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, src1.value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, src1.value);
            }
            break;
        case 0x2A:
        case 0x2B:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            dst.value += src1.value;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, dst.value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, dst.value);
            }
            break;
        case 0x2C:
        case 0x2D:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            dst.value -= src1.value;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, dst.value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, dst.value);
            }
            break;
        case 0x2E:
        case 0x2F:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            D_003CAB90 += GetData(D_003CAB90, &src2);
            value = src1.value * src2.value;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, value);
            }
            break;
        case 0x30:
        case 0x31:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            D_003CAB90 += GetData(D_003CAB90, &src2);
            value = src1.value / src2.value;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, value);
            }
            break;
        case 0x32:
        case 0x33:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            D_003CAB90 += GetData(D_003CAB90, &src2);
            value = src1.value % src2.value;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, value);
            }
            break;
        case 0x3C:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            dst.value++;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, dst.value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, dst.value);
            }
            break;
        case 0x3D:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            dst.value--;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, dst.value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, dst.value);
            }
            break;
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4A:
        case 0x4B:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            ptr = ((EvtExVarFunc)ExVarFunc)(dst.value, 0);
            if (op == 0x46 || op == 0x47) {
                memcpy(ptr, &src1.value, 1);
            } else if (op == 0x48 || op == 0x49) {
                memcpy(ptr, &src1.value, 2);
            } else {
                memcpy(ptr, &src1.value, 4);
            }
            break;
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            D_003CAB90 += GetData(D_003CAB90, &src2);
            D_003CAB90 += GetData(D_003CAB90, &src3);
            ptr = ((EvtExVarFunc)ExVarFunc)(dst.value, src1.value) + src2.value;
            if (op == 0x4C || op == 0x4D) {
                memcpy(ptr, &src3.value, 1);
            } else if (op == 0x4E || op == 0x4F) {
                memcpy(ptr, &src3.value, 2);
            } else {
                memcpy(ptr, &src3.value, 4);
            }
            break;
        case 0x5A:
        case 0x5B:
        case 0x5C:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            ptr = ((EvtExVarFunc)ExVarFunc)(src1.value, 0);
            value = 0;
            if (op == 0x5A) {
                memcpy(&value, ptr, 1);
            } else if (op == 0x5B) {
                memcpy(&value, ptr, 2);
            } else {
                memcpy(&value, ptr, 4);
            }
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, value);
            }
            break;
        case 0x5E:
        case 0x5F:
        case 0x60:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            D_003CAB90 += GetData(D_003CAB90, &src2);
            D_003CAB90 += GetData(D_003CAB90, &src3);
            ptr = ((EvtExVarFunc)ExVarFunc)(src1.value, src2.value) + src3.value;
            value = 0;
            if (op == 0x5E) {
                memcpy(&value, ptr, 1);
            } else if (op == 0x5F) {
                memcpy(&value, ptr, 2);
            } else {
                memcpy(&value, ptr, 4);
            }
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, value);
            }
            break;
        case 0x7F:
            return 1;
        default:
            printf(D_003B35F0, op);
            for (;;) {
            }
        }
    }
}

/* from work/b015/EvtSet_EvtFunc.c */
/* Registers the event command callback. */
void EvtSet_EvtFunc(EvtCallback func)
{
    EvtFunc = func;
}

/* from work/b015/EvtSet_ExVarFunc.c */
/* Registers the external-variable callback. */
void EvtSet_ExVarFunc(EvtCallback func)
{
    ExVarFunc = func;
}

/* from work/b015/EvtGetHensu.c */
/* Reads event variable id: extracts its bit field and applies its extension type (sign extend, -1/-2 sentinels). */
s32 EvtGetHensu(s32 id)
{
    EvtHaichiInfo info;
    s32 value;
    s32 mask;
    s32 allBits = -1;
    s8 kakucho;

    GetHaichiInfo(&info, id);
    value = evtHensu[info.index];
    value >>= info.shift;
    if (info.bits == 1) {
        return value & 1;
    }
    if (info.bits < 32) {
        value &= (1 << info.bits) - 1;
    }
    mask = (1 << info.bits) - 1;
    value &= mask;
    kakucho = info.kakucho;
    if (kakucho == 0) {
        if ((value >> (info.bits - 1)) & 1) {
            value |= allBits << info.bits;
        }
    } else if (kakucho == 1) {
        /* raw unsigned field */
    } else if (kakucho == 2) {
        if (mask == value) {
            value = allBits;
        }
    } else if (kakucho == 3) {
        if (mask == value) {
            value = -1;
        } else if (mask - 1 == value) {
            value = -2;
        }
    }
    return value;
}

/* from work/b015/EvtGetHairetsu.c */
/* Reads element index of event array id (elements may straddle 32-bit words) and applies its extension type. */
s32 EvtGetHairetsu(u16 id, s32 index)
{
    EvtHaichiInfo info;
    u32 bitPos;
    s32 bit;
    s32 split;
    u8 *src;
    u32 word;
    s32 i;
    s32 shift;
    s32 value;
    u8 width;
    s32 part;
    s32 high = -1;
    s8 kakucho;

    /* empty loop left by a compiled-out check: the scheduler moves no code across it */
    do {
    } while (0);
    GetHaichiInfo((HaichiInfo *)&info, id);
    bitPos = info.bits * index;
    bit = bitPos & 0x1F;
    src = (u8 *)&evtHensu[info.index + (bitPos >> 5)];
    if (info.bits + bit > 32) {
        split = 1;
    } else {
        split = 0;
    }
    if (info.bits == 1) {
        shift = 0;
        word = 0;
        for (i = 0; i < 4; i++, shift += 8) {
            word |= *src++ << shift;
        }
        return (word >> bit) & 1;
    }
    if (!split) {
        shift = 0;
        word = 0;
        for (i = 0; i < 4; i++, shift += 8) {
            word |= *src++ << shift;
        }
        part = (1 << info.bits) - 1;
        value = (word >> bit) & part;
    } else {
        width = 32 - bit;
        shift = 0;
        word = 0;
        for (i = 0; i < 4; i++, shift += 8) {
            word |= *src++ << shift;
        }
        value = (word & (((1 << width) - 1) << bit)) >> bit;
        part = width;
        width = info.bits - part;
        shift = 0;
        word = 0;
        for (i = 0; i < 4; i++, shift += 8) {
            word |= *src++ << shift;
        }
        value |= (word & ((1 << width) - 1)) << part;
    }
    kakucho = info.kakucho;
    if (kakucho == 0) {
        if ((value >> (info.bits - 1)) & 1) {
            value |= high << info.bits;
        }
    } else if (kakucho == 1) {
        /* raw unsigned field */
    } else if (kakucho == 2) {
        if (high == value) {
            value = high;
        } else {
            value &= high;
        }
    } else if (kakucho == 3) {
        if (high == value) {
            value = -1;
        } else if (value == 0) {
            value = -2;
        } else {
            value &= high;
        }
    }
    return value;
}

/* from work/b015/EvtSetHensu.c */
/* Writes value into the bit field of event variable id. */
void EvtSetHensu(s32 id, s32 value)
{
    EvtHaichiInfo info;
    s32 *word;

    GetHaichiInfo(&info, id);
    word = &evtHensu[info.index];
    if (info.bits == 1) {
        if (value == 0) {
            *word &= ~(1 << info.shift);
        } else {
            *word |= 1 << info.shift;
        }
    } else if (info.bits < 32) {
        *word &= ~(((1 << info.bits) - 1) << info.shift);
        *word |= (value & ((1 << info.bits) - 1)) << info.shift;
    } else {
        *word = value;
    }
}

/* from work/b015/EvtSetHairetsu.c */
/* Writes value into element index of event array id (elements may straddle two 32-bit words). */
void EvtSetHairetsu(u16 id, s32 index, s32 value)
{
    EvtHaichiInfo info;
    u32 bitPos;
    s32 bit;
    s32 split;
    s32 *word;
    s32 width;
    s32 lowWidth;
    s32 lo;
    s32 hi;

    /* empty loop left by a compiled-out check: the scheduler moves no code across it */
    do {
    } while (0);
    GetHaichiInfo((HaichiInfo *)&info, id);
    bitPos = info.bits * index;
    bit = bitPos & 0x1F;
    if (info.bits + bit > 32) {
        split = 1;
    } else {
        split = 0;
    }
    word = &evtHensu[info.index + (bitPos >> 5)];
    if (info.bits == 1) {
        if (value == 0) {
            *word &= ~(1 << bit);
        } else {
            *word |= 1 << bit;
        }
    } else if (info.bits < 32) {
        if (!split) {
            *word &= ~(((1 << info.bits) - 1) << bit);
            *word |= (value & ((1 << info.bits) - 1)) << bit;
        } else {
            lo = word[0];
            hi = word[1];
            width = 32 - bit;
            word[0] = (lo & ~(((1 << width) - 1) << bit)) | ((value & ((1 << width) - 1)) << bit);
            lowWidth = width;
            width = info.bits - width;
            word[1] = (hi & ~((1 << width) - 1)) | ((value & (((1 << width) - 1) << lowWidth)) >> lowWidth);
        }
    } else {
        *word = value;
    }
}

/* from work/b015/GetData.c */
/* Decodes one script operand at pos (constant, variable or array element) and returns its encoded length. */
s32 GetData(s32 pos, EvtOperand *op)
{
    s32 cur;
    s32 index;

    cur = pos + GetValue(pos, &op->id, &op->idType);
    if (op->idType == 0) {
        GetRealData(cur, op->id, &op->value);
        return cur - pos;
    }
    if (op->idType == 1) {
        cur += GetValue(cur, &op->index, &op->indexType);
        if (op->indexType == 0) {
            GetRealData(cur, op->index, &index);
            op->index = index;
        }
        op->value = EvtGetHairetsu(op->id, op->index);
    } else {
        op->value = op->id;
    }
    return cur - pos;
}

/* from work/b015/DaishoHikaku.c */
/* Compares two values whose types say signed (0) or unsigned (1): returns 0 if equal, 1 if a > b, 2 if a < b. */
s32 DaishoHikaku(s32 a, s32 aType, s32 b, s32 bType)
{
    if (aType == bType) {
        if (bType == 1) {
            if ((u32)a == (u32)b) {
                return 0;
            }
            return ((u32)a > (u32)b) ? 1 : 2;
        }
        if (a == b) {
            return 0;
        }
        return (a > b) ? 1 : 2;
    }
    if (aType == 1) {
        if (b < 0) {
            return 1;
        }
        if ((u32)a == (u32)b) {
            return 0;
        }
        return ((u32)a > (u32)b) ? 1 : 2;
    }
    if (bType == 1) {
        if (a < 0) {
            return 2;
        }
        if ((u32)a == (u32)b) {
            return 0;
        }
        return ((u32)a > (u32)b) ? 1 : 2;
    }
    if (a != b) {
        return (a > b) ? 1 : 2;
    }
    return 0;
}

/* from work/b015/GetKakucho.c */
/* Returns the extension (sign/format) type of an event variable. */
s8 GetKakucho(u16 id)
{
    EvtHaichiInfo info;

    GetHaichiInfo(&info, id);
    return info.kakucho;
}

/* from work/b015/GetValue.c */
/* Decodes a 1/2/4-byte variable-length value from the event script at pos; stores it and its data type, returns its length. */
s32 GetValue(s32 pos, s32 *value, s32 *type)
{
    u8 byte;
    u8 head;
    s32 i;
    s32 len;

    byte = D_003CAB8C[pos++];
    if ((byte >> 6) == 3) {
        if ((byte >> 5) == 6) {
            *value = byte;
            head = byte;
            byte = D_003CAB8C[pos];
            *value = (head << 8) + byte;
            *type = GetDataType(*value);
            *value &= 0xFFFF3FFF;
            return 2;
        } else {
            *value = byte;
            for (i = 2; i >= 0; i--) {
                *value = (*value << 8) + D_003CAB8C[pos++];
            }
            *type = GetDataType(*value);
            if (((*value >> 28) & 3) != 3) {
                *value &= 0x1FFFFFFF;
            }
            len = 4;
        }
    } else if (byte >> 7) {
        *value = byte;
        head = byte;
        byte = D_003CAB8C[pos];
        *value = (head << 8) + byte;
        *type = GetDataType(*value);
        *value &= 0xFFFF7FFF;
        return 2;
    } else {
        *value = byte;
        *type = GetDataType(*value);
        len = 1;
    }
    return len;
}

/* from work/b015/GetDataType.c */
/* Returns the data type of an event variable id (2 for ids above 0xBFFF, else the top bit of its layout entry). */
s32 GetDataType(u32 id)
{
    EvtHaichiEntry *entry;

    if (id < 0xC000) {
        entry = &D_003CAB88[id];
        return entry->flags >> 15;
    }
    return 2;
}

/* from work/b015/GetRealData.c */
/* Reads event variable id into *out, like EvtGetHensu but with its own (high-bit mask based) handling of the extension types. */
void GetRealData(s32 pos, s32 id, s32 *out)
{
    EvtHaichiInfo info;
    s32 high;
    s8 kakucho;

    GetHaichiInfo(&info, id);
    *out = evtHensu[info.index] >> info.shift;
    if (info.bits == 1) {
        *out &= 1;
        return;
    }
    if (info.bits < 32) {
        *out &= (1 << info.bits) - 1;
        high = ((1 << (32 - info.bits)) - 1) << info.bits;
        kakucho = info.kakucho;
        if (kakucho == 0) {
            if ((*out >> (info.bits - 1)) & 1) {
                *out |= high;
            }
        } else if (kakucho == 1) {
            /* raw unsigned field */
        } else if (kakucho == 2) {
            if (high == *out) {
                *out = high;
            } else {
                *out &= high;
            }
        } else if (kakucho == 3) {
            if (high == *out) {
                *out = -1;
            } else if (high - 1 == *out) {
                *out = -2;
            } else {
                *out &= high;
            }
        }
    }
}

/* from work/b016/ExpValue.c */
/* Widens a 32-bit value to a 64-bit long, sign-extending from bit 15 for type 3 and from bit 31
 * otherwise (note: long is 64 bits with this compiler; long long is 128). */
long ExpValue(s32 value, s8 type)
{
    unsigned long high = 0xFFFFFFFF00000000L;
    unsigned long low = 0xFFFFFFFFL;

    if (type == 3) {
        if (value & 0x8000) {
            return value | high;
        }
        return value & low;
    }
    if (value < 0) {
        return value | high;
    }
    return value & low;
}

/* from work/b016/SetValue.c */
/* Stores `value` into event variable `id`: a single bit, a bit field, or a whole word
 * (note: long is 64 bits with this compiler). */
void SetValue(u16 id, long value)
{
    HaichiInfo info;
    s32 *word;

    GetHaichiInfo(&info, id);
    word = &evtHensu[info.index];
    if (info.bits == 1) {
        if (value == 0) {
            *word &= ~(1 << info.shift);
        } else {
            *word |= 1 << info.shift;
        }
    } else if (info.bits < 32) {
        *word &= ~(((1 << info.bits) - 1) << info.shift);
        *word |= (value & ((1 << info.bits) - 1)) << info.shift;
    } else {
        *word = value & 0xFFFFFFFFL;
    }
}

/* from work/b016/GetHaichiInfo.c */
/* Decodes entry `id` of the event variable layout table into word index, bit width, bit shift and type. */
void GetHaichiInfo(HaichiInfo *info, u16 id)
{
    HaichiEntry *entry = &D_003CAB88[id];
    s32 i;

    info->index = 0;
    for (i = 3; i >= 0; i--) {
        info->index <<= 8;
        info->index += entry->index[i];
    }
    if (!(entry->flags & 0x8000)) {
        info->shift = (entry->flags & 0x1F00) >> 8;
    } else {
        info->shift = ((entry->flags & 0x1FE0) >> 5) + 1;
    }
    info->bits = (entry->flags & 0x1F) + 1;
    info->type = (entry->flags & 0x6000) >> 13;
}

/* from work/b016/MC_Init.c */
/* Initialises the memory card library and clears the save/load size. */
void MC_Init(void)
{
    sceMcInit();
    D_003CABAC = 0;
}

/* from work/b016/MC_SetPort.c */
/* Selects the memory card port. */
void MC_SetPort(s32 port)
{
    D_003CAB9C = port;
}

/* from work/b016/MC_GetPort.c */
/* Returns the selected memory card port. */
s32 MC_GetPort(void)
{
    return D_003CAB9C;
}

/* from work/b016/MC_SetSlot.c */
/* Selects the memory card slot. */
void MC_SetSlot(s32 slot)
{
    D_003CABA0 = slot;
}

/* from work/b016/MC_GetSlot.c */
/* Returns the selected memory card slot. */
s32 MC_GetSlot(void)
{
    return D_003CABA0;
}

/* from work/b016/MC_InitSLSize.c */
/* Clears the save/load size counter. */
void MC_InitSLSize(void)
{
    D_003CABAC = 0;
}

/* from work/b016/MC_GetSLSize.c */
/* Returns the save/load size counter. */
s32 MC_GetSLSize(void)
{
    return D_003CABAC;
}

/* from work/b016/MC_GetInfo.c */
/* Polled memory card info query: starts sceMcGetInfo on the selected port/slot, then returns 1 once it
 * has finished with a card present (result not -1/-2), 0 while busy or otherwise. */
s32 MC_GetInfo(s32 *type, s32 *free, s32 *format)
{
    s32 cmd;
    s32 result;
    s32 state;

    state = sceMcSync(1, &cmd, &result);
    switch (D_00285BE8) {
    case 0:
        if (state == -1 && sceMcGetInfo(D_003CAB9C, D_003CABA0, type, free, format) == 0) {
            D_00285BE8 = 1;
        }
        break;
    case 1:
        if (cmd != 1) {
            D_00285BE8 = 0;
            break;
        }
        if (state == cmd) {
            D_00285BE8 = 0;
            if (result == -1 || result == -2) {
                return 0;
            }
            return 1;
        }
        break;
    }
    return 0;
}

/* from work/b016/MC_CheckConnect.c */
/* Polled check for a memory card change on the selected port/slot: 1 = same card, -1 = new card,
 * -2 = no card, 0 while the query is still running. */
s32 MC_CheckConnect(void)
{
    s32 cmd;
    s32 result;
    s32 state;

    state = sceMcSync(1, &cmd, &result);
    switch (D_00285BEC) {
    case 0:
        if (state == -1 && sceMcGetInfo(D_003CAB9C, D_003CABA0, NULL, NULL, NULL) == 0) {
            D_00285BEC = 1;
        }
        break;
    case 1:
        if (cmd == 1) {
            if (state == cmd) {
            D_00285BEC = 0;
            if (result == 0) {
                return 1;
            }
            if (result == -1 || result == -2) {
                return -1;
            }
            return -2;
            }
        } else {
            D_00285BEC = 0;
        }
        break;
    }
    return 0;
}

/* from work/b017/MC_GetDir.c */
/* Polled memory card directory listing: returns entry count, negative error code, or 0 while busy. */
s32 MC_GetDir(const char *name, s32 maxent, void *table)
{
    s32 cmd;
    s32 result;
    s32 sync;

    sync = sceMcSync(1, &cmd, &result);
    switch (D_00285BF0) {
    case 0:
        if (sync == -1) {
            FlushCache(0);
            if (sceMcGetDir(D_003CAB9C, D_003CABA0, name, 0, maxent, table) == 0) {
                D_00285BF0 = 1;
            }
        }
        return 0;
    case 1:
        if (cmd == 0xD) {
            if (sync == 1) {
                D_00285BF0 = 0;
                if (result > 0) {
                    return result;
                }
                if (result == 0 || result == -4) {
                    return -3;
                }
                if (result == -6) {
                    return -4;
                }
                if (result == -2) {
                    return -1;
                }
                return -2;
            }
        } else {
            D_00285BF0 = 0;
        }
        break;
    }
    return 0;
}

/* from work/b017/MC_Format.c */
/* Polled memory card format: starts sceMcFormat, then returns 1 on success, -1 on failure, 0 while busy. */
s32 MC_Format(void)
{
    s32 cmd;
    s32 result;
    s32 sync;

    sync = sceMcSync(1, &cmd, &result);
    switch (D_00285BF4) {
    case 0:
        if (sync == -1 && sceMcFormat(D_003CAB9C, D_003CABA0) == 0) {
            D_00285BF4 = 1;
        }
        return 0;
    case 1:
        if (cmd == 0x10) {
            if (sync == 1) {
                D_00285BF4 = 0;
                return (result == 0) ? 1 : -1;
            }
        } else {
            D_00285BF4 = 0;
        }
        break;
    }
    return 0;
}

/* from work/b017/MC_MkDir.c */
/* Polled memory card mkdir: 1 = created (or exists), negative = error code, 0 while busy. */
s32 MC_MkDir(const char *name)
{
    s32 cmd;
    s32 result;
    s32 sync;

    sync = sceMcSync(1, &cmd, &result);
    switch (D_00285BF8) {
    case 0:
        if (sync == -1) {
            FlushCache(0);
            if (sceMcMkdir(D_003CAB9C, D_003CABA0, name) == 0) {
                D_00285BF8 = 1;
            }
        }
        return 0;
    case 1:
        if (cmd == 0xB) {
            if (sync == 1) {
                D_00285BF8 = 0;
                if (result == 0 || result == -4) {
                    return 1;
                }
                if (result == -2) {
                    return -1;
                }
                if (result == -3) {
                    return -3;
                }
                return -2;
            }
        } else {
            D_00285BF8 = 0;
        }
        break;
    }
    return 0;
}

/* from work/b017/MC_Delete.c */
/* Polled memory card file delete: 1 = deleted, negative = error code, 0 while busy. */
s32 MC_Delete(const char *name)
{
    s32 cmd;
    s32 result;
    s32 sync;

    sync = sceMcSync(1, &cmd, &result);
    switch (D_00285BFC) {
    case 0:
        if (sync == -1) {
            FlushCache(0);
            if (sceMcDelete(D_003CAB9C, D_003CABA0, name) == 0) {
                D_00285BFC = 1;
            }
        }
        return 0;
    case 1:
        if (cmd == 0xF) {
            if (sync == 1) {
                D_00285BFC = 0;
                if (result == 0) {
                    return 1;
                }
                if (result == -2) {
                    return -1;
                }
                if (result == -4 || result == -6) {
                    return -3;
                }
                return -2;
            }
        } else {
            D_00285BFC = 0;
        }
        break;
    }
    return 0;
}

/* from work/b017/MC_SetFileInfo.c */
/* Polled memory card file-info update: 1 on success, -1 on failure, 0 while busy. */
s32 MC_SetFileInfo(const char *name, const char *info, u32 valid)
{
    s32 cmd;
    s32 result;
    s32 sync;

    sync = sceMcSync(1, &cmd, &result);
    switch (D_00285C00) {
    case 0:
        if (sync == -1) {
            FlushCache(0);
            if (sceMcSetFileInfo(D_003CAB9C, D_003CABA0, name, info, valid) == 0) {
                D_00285C00 = 1;
            }
        }
        return 0;
    case 1:
        if (cmd == 0xE) {
            if (sync == 1) {
                D_00285C00 = 0;
                return (result == 0) ? 1 : -1;
            }
        } else {
            D_00285C00 = 0;
        }
        break;
    }
    return 0;
}

/* from work/b017/MC_Write.c */
/* Polled memory card file write (open, write in 1KB chunks, close): 1 when done, negative on error, 0 while busy. */
s32 MC_Write(const char *name, u8 *buf, u32 size)
{
    s32 cmd;
    s32 result;
    s32 sync;

    sync = sceMcSync(1, &cmd, &result);
    switch (D_00285C04) {
    case 0:
        if (sync == -1) {
            FlushCache(0);
            if (sceMcOpen(D_003CAB9C, D_003CABA0, name, 0x203) == 0) {
                D_00285C04 = 1;
            }
        }
        return 0;
    case 1:
        if (cmd == 2) {
            if (sync == 1) {
                if (result >= 0) {
                    D_003CABA4 = result;
                    D_00285C04 = cmd;
                    D_003CABA8 = 0;
                } else if (result == -2) {
                    D_00285C04 = 0;
                    return -1;
                } else if (result == -3 || result == -4 || result == -5 || result == -7) {
                    D_00285C04 = 0;
                    return -3;
                } else {
                    D_00285C04 = 0;
                    return -2;
                }
            }
        } else {
            D_00285C04 = 0;
        }
        break;
    case 2:
        if (sync == -1) {
            if (size - D_003CABA8 < 0x400) {
                D_003CAB94 = size & 0x3FF;
            } else {
                D_003CAB94 = 0x400;
            }
            FlushCache(0);
            if (sceMcWrite(D_003CABA4, buf + D_003CABA8, D_003CAB94) == 0) {
                D_00285C04 = 3;
            }
        }
        return 0;
    case 3:
        if (cmd == 6) {
            if (sync == 1) {
                if (result >= 0) {
                    D_003CABAC += D_003CAB94;
                    D_003CABA8 += D_003CAB94;
                    if (D_003CABA8 >= size) {
                        D_00285C04 = 4;
                    } else {
                        D_00285C04 = 2;
                    }
                } else if (result == -2) {
                    D_00285C04 = 0;
                    return -1;
                } else if (result == -3 || result == -4 || result == -5 || result == -8) {
                    D_00285C04 = 0;
                    return -3;
                } else {
                    D_00285C04 = 0;
                    return -2;
                }
            }
        } else {
            D_00285C04 = 2;
        }
        break;
    case 4:
        if (sync == -1) {
            if (sceMcClose(D_003CABA4) == 0) {
                D_00285C04 = 5;
            }
        }
        return 0;
    case 5:
        if (cmd == 3) {
            if (sync == 1) {
                D_00285C04 = 0;
                if (result == 0) {
                    return 1;
                }
                if (result == -2) {
                    return -1;
                }
                if (result == -4) {
                    return -3;
                }
                return -2;
            }
        } else {
            D_00285C04 = 4;
        }
        break;
    }
    return 0;
}

/* from work/b018/MC_Read.c */
/* Polled memory card file read (open, read in 1KB chunks, close): 1 when done, negative on error, 0 while busy. */
s32 MC_Read(const char *name, u8 *buf, u32 size)
{
    s32 cmd;
    s32 result;
    s32 sync;

    sync = sceMcSync(1, &cmd, &result);
    switch (D_00285C08) {
    case 0:
        if (sync == -1) {
            FlushCache(0);
            if (sceMcOpen(D_003CAB9C, D_003CABA0, name, 1) == 0) {
                D_00285C08 = 1;
            }
        }
        return 0;
    case 1:
        if (cmd == 2) {
            if (sync == 1) {
                if (result >= 0) {
                    D_003CABA4 = result;
                    D_00285C08 = cmd;
                    D_003CABA8 = 0;
                } else if (result == -2) {
                    D_00285C08 = 0;
                    return -1;
                } else if (result == -4 || result == -5) {
                    D_00285C08 = 0;
                    return -4;
                } else if (result == -3 || result == -7) {
                    D_00285C08 = 0;
                    return -3;
                } else {
                    D_00285C08 = 0;
                    return -2;
                }
            }
        } else {
            D_00285C08 = 0;
        }
        break;
    case 2:
        if (sync == -1) {
            if (size - D_003CABA8 < 0x400) {
                D_003CAB98 = size & 0x3FF;
            } else {
                D_003CAB98 = 0x400;
            }
            FlushCache(0);
            if (sceMcRead(D_003CABA4, buf + D_003CABA8, D_003CAB98) == 0) {
                D_00285C08 = 3;
            }
        }
        return 0;
    case 3:
        if (cmd == 5) {
            if (sync == 1) {
                if (result >= 0) {
                    D_003CABAC += D_003CAB98;
                    D_003CABA8 += D_003CAB98;
                    if (D_003CABA8 >= size) {
                        D_00285C08 = 4;
                    } else {
                        D_00285C08 = 2;
                    }
                } else if (result == -2) {
                    D_00285C08 = 0;
                    return -1;
                } else if (result == -3) {
                    D_00285C08 = 0;
                    return -4;
                } else if (result == -4 || result == -5) {
                    D_00285C08 = 0;
                    return -3;
                } else {
                    D_00285C08 = 0;
                    return -2;
                }
            }
        } else {
            D_00285C08 = 0;
        }
        break;
    case 4:
        if (sync == -1) {
            if (sceMcClose(D_003CABA4) == 0) {
                D_00285C08 = 5;
            }
        }
        return 0;
    case 5:
        if (cmd == 3) {
            if (sync == 1) {
                D_00285C08 = 0;
                if (result == 0) {
                    return 1;
                }
                if (result == -2) {
                    return -1;
                }
                if (result == -4) {
                    return -3;
                }
                return -2;
            }
        } else {
            D_00285C08 = 4;
        }
        break;
    }
    return 0;
}

void user_error(void) {
}

INCLUDE_ASM("asm/nonmatchings/game", DISC_VsyncCbFunc);

/* from work/b018/DISC_SysInit.c */
/* Initializes the disc system: ADX file system and partition, the read file tables and the disc semaphore. */
void DISC_SysInit(s32 arg)
{
    DiscDvdFsParam fsParam;
    s8 loaded[1];
    s32 i;
    s32 fileBase;

    memset(&fsParam, 0, sizeof(fsParam));
    fsParam.unk8 = 0xFF;
    fsParam.unkC = 1;
    fsParam.unk0 = 0;
    fsParam.unk4 = 0;
    fsParam.unk10 = 0;
    ADXPS2_SetupDvdFs(&fsParam);
    memset(&D_003D7948, 0, sizeof(D_003D7948));
    D_003D7948.name = D_003B3878;
    D_003D7948.unk4 = 0x20;
    D_003D7948.bufSize = 0x668;
    D_003D7948.buf = malloc(0x668);
    ADXPS2_LoadFcacheDvd(&D_003D7948);
    ADXPS2_SetOutputDebugLevel(2);
    D_00437D60 = 0;
    ADXM_SetupThrd(NULL);
    AddIntcHandler(2, DISC_VsyncCbFunc, 0);
    EnableIntc(2);
    ADXPS2_SetupVoice(2, 0);
    ADXT_Init();
    for (i = 0; i < 1; i++) {
        ADXF_LoadPartitionNw(i, afsname[i], NULL, &D_003CAC78[i].work);
        D_003CAC78[i].id = i;
        loaded[i] = 0;
    }
    do {
        ADXM_ExecMain();
        for (i = 0; i < 1; i++) {
            if (ADXF_GetPtStat(i) == 3) {
                loaded[i] = 1;
            }
        }
        for (i = 0; i < 1; i++) {
            if (!loaded[i]) {
                break;
            }
        }
    } while (i != 1);
    fileBase = 0;
    for (i = 0; i < 1; i++) {
        DiscPtInfo *info = &D_003CAC78[i].work;
        fileBase += info->numFiles;
        D_003CAC78[i].count = fileBase;
    }
    for (i = 9; i >= 0; i--) {
        D_003CABB0[i].fileId = 0xFFFF;
        D_003CABB0[i].handle = -1;
        D_003CABB0[i].refCount = 0;
        D_003CABB0[i].unk8 = 0;
        D_003CABB0[i].flags = 0;
        D_003CABB0[i].unk5 = 0;
        D_003CABB0[i].unk6 = 0;
        D_003CABB0[i].unk7 = 0;
        D_003CABB0[i].unkC = 0;
        D_003CABB0[i].adxf = 0;
    }
    for (i = 9; i >= 0; i--) {
        D_003D78C0[i] = 0;
    }
    for (i = 19; i >= 0; i--) {
        D_003D78D0[i].fileNo = 0xFFFF;
        D_003D78D0[i].refCount = 0;
    }
    for (i = 0; i >= 0; i--) {
        D_003D78B8[i].adr = 0;
        D_003D78B8[i].flag = 0;
    }
    D_003D793C = 0;
    D_003D7940 = 10;
    D_003D7941 = 0;
    D_003D7942 = 0;
    D_00437D64 = 0;
    D_003D7920.maxCount = 1;
    D_003D7920.initCount = 1;
    D_003D7938 = CreateSema(&D_003D7920);
}

/* from work/b018/nonmatching/DISC_SoundInit.c */
/* Resets the disc sound stream slots and sound state. */
void DISC_SoundInit(void)
{
    s32 i;

    for (i = 1; i >= 0; i--) {
        D_003D7958[i].unk0 = 0xFFFF;
        D_003D7958[i].unk4 = 0;
        D_003D7958[i].unk2 = 0;
        D_003D7958[i].unkC = 0;
    }
    for (i = 5; i >= 0; i--) {
        D_00437D48[i] = 0;
    }
    D_00437D44 = 0;
    D_00437D40 = 2;
    cross_task = NULL;
    D_00437D65 = 0;
}

/* from work/b018/DISC_SetMaxReadNum.c */
/* Sets the maximum number of simultaneous disc reads (1..10); returns -1 when out of range. */
s32 DISC_SetMaxReadNum(s32 num)
{
    if ((u32)(num - 1) < 10) {
        D_003D7940 = num;
        return 0;
    }
    return -1;
}

/* from work/b018/nonmatching/_DISC_RegistReadFile.c */
/* Registers a file for reading (or bumps the reference count of an already registered one); returns its handle. */
s8 _DISC_RegistReadFile(u16 fileId, u8 type, u32 arg2)
{
    s32 i;
    s32 j;
    s32 used;
    s8 freeIdx;
    s32 handle;
    s32 kind; /* one variable for both the entry's file kind and the requested kind's class */

    if (func_0010BE78(arg2) == -2) {
        return -2;
    }
    freeIdx = -1;
    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].fileId == fileId) {
            if (D_003CABB0[i].unk7 >= 2) {
                return -1;
            }
            kind = D_003CABB0[i].flags & 0xF;
            if (kind == type && D_003CABB0[i].unk8 == arg2) {
                if (arg2 == 0xFFFFFFFF && D_003CABB0[i].unk6 == 2) {
                    FIFO_CloseMemory(FIFO_GetHandle(D_003CABB0[i].fileId + 0x6590));
                }
                D_003CABB0[i].refCount++;
                return D_003CABB0[i].handle;
            }
        } else if (D_003CABB0[i].fileId == 0xFFFF && freeIdx == -1) {
            freeIdx = i;
        }
    }
    if (freeIdx < 0) {
        return -1;
    }
    kind = (u8)func_0010C7A0(type);
    if (kind == 1) {
        used = 0;
        for (j = 0; j < 20; j++) {
            if (D_003D78D0[j].fileNo != 0xFFFF) {
                used++;
            }
        }
        if (used >= 20) {
            return -1;
        }
    }
    D_003CABB0[freeIdx].refCount = 1;
    D_003CABB0[freeIdx].fileId = fileId;
    D_003CABB0[freeIdx].unk8 = arg2;
    D_003CABB0[freeIdx].unk5 = 1;
    D_003CABB0[freeIdx].flags |= type;
    handle = func_0010BEB8();
    if (handle == -1) {
        while (1) {
        }
    }
    D_003CABB0[freeIdx].handle = handle;
    return handle;
}

/* from work/b019/DISC_RegistTenkai.c */
/* Registers a file for decompression (mode 0) or reopens an already expanded one (mode 1). */
s32 DISC_RegistTenkai(u16 fileNo, u8 mode, u32 adr)
{
    DiscReadFile *file;
    s32 i;
    s32 j;
    s32 freeSlot;
    s32 status;
    s32 readId;
    u8 initial; /* the 1 stored into a new entry; kept in a variable of its own, set before the loop */

    for (i = 0, initial = 1; i < 20; i++) {
        if (fileNo != D_003D78D0[i].fileNo) {
            continue;
        }
        if (mode == 1) {
            FIFO_OpenMemory(FIFO_GetHandle(D_003D78D0[i].fileNo));
            func_0010BF68(fileNo);
            return 0;
        }
        if (mode != 0) {
            continue;
        }
        freeSlot = -1;
        for (j = 0, file = D_003CABB0; j < 10; j++, file++) {
            if (file->fileId == fileNo) {
                status = func_0010C7A0(file->flags);
                if (file->unk8 == adr && status == 0) {
                    switch (file->unk7) {
                    case 0:
                    case 1:
                        file->refCount++;
                        func_0010BF68(fileNo);
                        return file->handle;
                    case 2:
                    case 3:
                    case 4:
                        return -1;
                    }
                }
            } else if (file->fileId == 0xFFFF && freeSlot < 0) {
                freeSlot = j;
            }
        }
        if (freeSlot < 0) {
            return -3;
        }
        readId = func_0010BEB8();
        if (readId == -1) {
            for (;;) {
            }
        }
        file = &D_003CABB0[freeSlot];
        file->fileId = fileNo;
        file->refCount = initial;
        D_003CABB0[freeSlot].unk8 = adr;
        file->unk5 = initial;
        file->handle = readId;
        file->flags |= 4;
        func_0010BF68(fileNo);
        return file->handle;
    }
    return -2;
}

/* from work/b019/DISC_ReadEndChk.c */
/* Checks whether a read request finished; 1 done, 0 busy, -1 unknown id, -2 table full. */
s32 DISC_ReadEndChk(s8 readId)
{
    DiscReadFile *file;
    s32 i;
    s32 j;
    s32 status;
    u32 refNo;
    u16 fileNo;

    if ((u8)readId > 10) {
        for (;;) {
        }
    }
    for (i = 0, file = D_003CABB0; i < 10; i++, file++) {
        if (file->fileId == 0xFFFF) {
            continue;
        }
        if (file->handle != readId) {
            continue;
        }
        status = func_0010C7A0(file->flags);
        if (status == 1) {
            if (file->unk5 == 3) {
                if ((file->flags & 0xF) == 2) {
                    /* Count a reference to the expanded file in the reference table. */
                    refNo = D_003CABB0[i].fileId;
                    for (j = 0; j < 20; j++) {
                        if (D_003D78D0[j].fileNo == (u16)refNo) {
                            D_003D78D0[j].refCount++;
                            break;
                        }
                        if (D_003D78D0[j].fileNo == 0xFFFF) {
                            D_003D78D0[j].fileNo = refNo;
                            D_003D78D0[j].refCount = 1;
                            break;
                        }
                    }
                    if (j >= 20) {
                        return -2;
                    }
                }
            } else {
                return 0;
            }
            if (--file->refCount == 0) {
                func_0010C010(file->handle);
            }
            return 1;
        } else if (status == 0) {
            if (file->unk6 == 2) {
                if (file->unk8 == 0xFFFFFFFF) {
                    fileNo = file->fileId;
                    if (FIFO_CheckID(fileNo + 0x6590, 0) != 1) {
                        file->unk6 = 0;
                        if (FIFO_CheckID(fileNo, 0) != 1) {
                            file->unk5 = 1;
                        } else {
                            return 0;
                        }
                        goto busy;
                    }
                }
            } else {
                return 0;
            }
            if (--file->refCount == 0) {
                func_0010C010(file->handle);
            }
            return 1;
        } else {
            for (;;) {
            }
        }
    busy:
        return 0;
    }
    return -1;
}

/* from work/b019/DISC_ReadCancel.c */
/* Cancels a read request; 1 accepted, -1 unknown id, -2 nothing to cancel. */
s32 DISC_ReadCancel(s8 readId)
{
    DiscReadFile *file;
    s32 i;
    s32 slot;

    if ((u8)readId > 10) {
        for (;;) {
        }
    }
    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].handle == readId) {
            break;
        }
    }
    if (i == 10) {
        return -1;
    }
    slot = i;
    /* Another request on the same file: just mark this one cancelled.
     * (The break has to stay on the line of its if: a line note between them changes the code.) */
    for (i = 0; i < 10; i++) {
        if (slot == i) {
            continue;
        }
        if (D_003CABB0[slot].fileId == 0xFFFF) break;
        if (D_003CABB0[slot].fileId == D_003CABB0[i].fileId) {
            D_003CABB0[slot].unk7 = 1;
            return 1;
        }
    }
    file = &D_003CABB0[slot];
    if (file->refCount == 1) {
        file->unk7 = 2;
        return 1;
    }
    if (file->refCount >= 2) {
        file->unk7 = 1;
        file->refCount--;
        if (file->flags & 4) {
            if (file->unk6 == 2 && D_003CABB0[slot].unk8 == 0xFFFFFFFF) {
                DISC_GetFifoId(file->fileId);
                FIFO_OpenMemory(FIFO_GetHandle(file->fileId + 0x6590));
            }
        }
        return 1;
    }
    return -2;
}

/* from work/b019/DISC_CancelChk.c */
/* Returns the cancel state of a read request: 0 cancelling, 1 done/cancelled, -1 still idle. */
s32 DISC_CancelChk(s8 readId)
{
    s32 i;

    if ((u8)readId > 10) {
        for (;;) {
        }
    }
    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].fileId == 0xFFFF) {
            continue;
        }
        if (D_003CABB0[i].handle != readId) {
            continue;
        }
        switch (D_003CABB0[i].unk7) {
        case 2:
        case 3:
            return 0;
        case 0:
            return -1;
        case 1:
        case 4:
            return 1;
        }
    }
    return 1;
}

/* from work/b019/DISC_RegistFileNum.c */
/* Counts the leading used entries of the read-file table. */
s32 DISC_RegistFileNum(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].fileId == 0xFFFF) {
            break;
        }
    }
    return i;
}

/* from work/b019/DISC_GetFifoId.c */
/* Converts a file number to its FIFO id, or -1 when out of range. */
s32 DISC_GetFifoId(u16 fileNo)
{
    if (fileNo > 0x6590) {
        return -1;
    }
    return fileNo + 0x6590;
}

/* from work/b019/DISC_RegistAdr.c */
/* Registers an address in the first free slot; returns the slot or -1. */
s32 DISC_RegistAdr(s32 adr)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        if (D_003D78B8[i].adr == 0) {
            D_003D78B8[i].adr = adr;
            D_003D78B8[i].flag = 0;
            return i;
        }
    }
    return -1;
}

/* from work/b019/DISC_RegistAdr_FlagHenko.c */
/* Changes the flag of a registered address slot; -1 if the slot is empty. */
s32 DISC_RegistAdr_FlagHenko(s8 slot, s8 flag)
{
    DiscRegistAdr *entry = &D_003D78B8[slot];

    if (entry->adr == 0) {
        return -1;
    }
    entry->flag = flag;
    return 1;
}

/* from work/b019/DISC_GetRegistAdr.c */
/* Returns the address registered in a slot. */
s32 DISC_GetRegistAdr(s8 slot)
{
    return D_003D78B8[slot].adr;
}

/* from work/b019/DISC_FreeRegistAdr.c */
/* Clears a registered address slot. */
void DISC_FreeRegistAdr(s8 slot)
{
    D_003D78B8[slot].adr = 0;
    D_003D78B8[slot].flag = 0;
}

/* from work/b019/DISC_SetMasterVolume.c */
/* Stores the disc/sound master volume. */
void DISC_SetMasterVolume(s32 volume)
{
    D_00437D44 = volume;
}

/* from work/b019/DISC_SetMaxStreamNo.c */
/* Stores the maximum number of audio streams. */
void DISC_SetMaxStreamNo(s32 maxNo)
{
    D_00437D40 = maxNo;
}

/* from work/b020/nonmatching/DISC_RegistBGM.c */
/* Takes a free stream slot for a BGM, creating its ADXT handle; returns the slot or -1. */
s32 DISC_RegistBGM(u16 soundId)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unk0 == 0xFFFF && D_003D7958[i].unkC == 0) {
            D_003D7958[i].unkC = ADXT_Create(2, D_003D7978[i], 0x301E4);
            if (D_003D7958[i].unkC == 0) {
                for (;;) {
                }
            }
            D_003D7958[i].unk2 = 0;
            D_003D7958[i].unk8 = 0;
            ADXT_SetNumRetry(-1);
            ADXT_SetReloadTime(D_003D7958[i].unkC, 1.0f, 2, 48000);
            D_003D7958[i].unk0 = soundId;
            D_003D7958[i].unk4 = 2;
            D_00437D48[i * 3] = 0;
            D_00437D48[i * 3 + 1] = 0;
            D_00437D48[i * 3 + 2] = 0;
            return i;
        }
    }
    return -1;
}

/* from work/b020/nonmatching/DISC_RegistSE.c */
/* Takes a free stream slot for a sound effect stream (loop mode from "data"); returns the slot, -1 or -2. */
s32 DISC_RegistSE(u16 soundId, u32 data)
{
    s32 i;
    u16 mode;
    s32 state;

    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unk0 == 0xFFFF && D_003D7958[i].unkC == 0) {
            switch (data) {
            case 0:
                return -2;
            case 0xFFFFFFFF:
                mode = 1;
                state = 2;
                break;
            default:
                mode = 2;
                state = 2;
                break;
            }
            D_003D7958[i].unk8 = data;
            D_003D7958[i].unkC = ADXT_Create(2, D_003D7978[i], 0x301E4);
            if (D_003D7958[i].unkC == 0) {
                for (;;) {
                }
            }
            D_003D7958[i].unk4 = state;
            D_003D7958[i].unk2 = mode;
            D_003D7958[i].unk0 = soundId;
            ADXT_SetNumRetry(-1);
            ADXT_SetOutVol(D_003D7958[i].unkC, D_00285C18[SNDDRV_GetSoundNo(soundId)]);
            D_00437D48[i * 3] = 0;
            D_00437D48[i * 3 + 1] = 0;
            D_00437D48[i * 3 + 2] = 0;
            return i;
        }
    }
    return -1;
}

/* from work/b020/DISC_SeReadMachi.c */
/* Returns 1 while the stream slot holding sound "soundId" is still waiting for its data, else 0. */
s32 DISC_SeReadMachi(u16 soundId)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unk0 == soundId) {
            if (FIFO_CheckID(D_003D7958[i].unk0 + 0x6590, 0) == 1 && D_003D7958[i].unk2 != 0 && D_003D7958[i].unk4 == 2) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

/* from work/b020/DISC_GetStreamStat.c */
/* Returns the play state of a stream slot (-1 = unused), asking ADX for the state while it plays. */
s32 DISC_GetStreamStat(s32 slot)
{
    s32 state;
    s32 adxStat;

    if (D_003D7958[slot].unkC == 0) {
        return -1;
    }
    if (D_003D7958[slot].unk0 == 0xFFFF) {
        return -1;
    }
    state = D_003D7958[slot].unk4;
    if (state == 1) {
        return 3;
    }
    if (state == 4) {
        adxStat = ADXT_GetStat(D_003D7958[slot].unkC);
        if (adxStat == 3) {
            return 4;
        }
        if (adxStat == 6) {
            return 8;
        }
        return 2;
    }
    return state;
}

/* from work/b020/nonmatching/DISC_StreamStartBGM.c */
/* Starts playback of the BGM registered in a stream slot at its sound's volume (hangs on a bad slot). */
s32 DISC_StreamStartBGM(u32 slot)
{
    s32 soundNo;

    if (slot >= 2) {
        for (;;) {
        }
    }
    if (D_003D7958[slot].unk0 != 0xFFFF) {
        D_003D7958[slot].unk4 = 3;
        soundNo = SNDDRV_GetSoundNo(D_003D7958[slot].unk0);
        ADXT_SetOutVol(D_003D7958[slot].unkC, D_00285C18[soundNo]);
        D_00437D48[slot * 3] = 0;
        D_00437D48[slot * 3 + 1] = 0;
        D_00437D48[slot * 3 + 2] = 0;
        return 1;
    }
    return -1;
}

/* from work/b020/DISC_StreamStartSE.c */
/* Starts sound "soundId" on the first created but unused stream slot; returns the slot or -1. */
s32 DISC_StreamStartSE(s32 soundId)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unkC != 0 && D_003D7958[i].unk0 == 0xFFFF) {
            D_003D7958[i].unk0 = soundId;
            D_003D7958[i].unk4 = 3;
            return i;
        }
    }
    return -1;
}

/* from work/b020/nonmatching/DISC_StreamPause.c */
/* Pauses (sw != 0) or resumes a stream slot's playback (hangs on a bad slot number). */
s32 DISC_StreamPause(u32 slot, s32 sw)
{
    if (slot >= 2) {
        for (;;) {
        }
    }
    if (D_003D7958[slot].unk0 != 0xFFFF) {
        if (sw == 0) {
            D_003D7958[slot].unk4 = 4;
        } else {
            D_003D7958[slot].unk4 = 5;
        }
        ADXT_Pause(D_003D7958[slot].unkC, sw);
        return 1;
    }
    return -1;
}

/* from work/b020/nonmatching/DISC_StreamEnd.c */
/* Requests the end of a stream slot's playback; returns 0 if no handle, -1 if unused, else 1. */
s32 DISC_StreamEnd(u32 slot)
{
    if (slot >= 2) {
        for (;;) {
        }
    }
    if (D_003D7958[slot].unkC == 0) {
        return 0;
    }
    if (D_003D7958[slot].unk0 != 0xFFFF) {
        D_003D7958[slot].unk4 = 6;
        return 1;
    }
    return -1;
}

/* from work/b020/DISC_CrossFadeBGM.c */
/* Registers a looping BGM on a free stream slot and starts the cross-fade task towards it; returns the slot or -1. */
s32 DISC_CrossFadeBGM(u16 soundId)
{
    s32 i;
    DiscCrossFadeWork *work;

    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unk0 == 0xFFFF) {
            D_003D7958[i].unkC = ADXT_Create(2, D_003D7978[i], 0x301E4);
            D_003D7958[i].unk2 = 0;
            D_003D7958[i].unk8 = 0;
            ADXT_SetLpFlg(D_003D7958[i].unkC, 1);
            ADXT_SetNumRetry(-1);
            D_003D7958[i].unk0 = soundId;
            D_003D7958[i].unk4 = 2;
            if (cross_task != NULL) {
                SYS_DelTask(cross_task);
            }
            cross_task = SYS_RgstTask(func_0010C280, 0x10, 0xFF);
            work = (DiscCrossFadeWork *)cross_task->state;
            work->unkC = -500;
            work->unk0 = (i + 1) % 2;
            work->unk8 = D_00437D44;
            work->unk4 = i;
            D_003D7958[i].unk4 = 3;
            return i;
        }
    }
    return -1;
}

/* from work/b020/DISC_SeAllStop.c */
/* Mutes and stops the playback of every stream slot. */
void DISC_SeAllStop(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        ADXT_SetOutVol(D_003D7958[i].unkC, -960);
        ADXT_Stop(D_003D7958[i].unkC);
    }
}

/* from work/b020/DISC_GetSePlayNum.c */
/* Counts the stream slots with mode 0 whose ADX playback is active (not stopped or finished). */
s32 DISC_GetSePlayNum(void)
{
    s32 i;
    s32 count;
    s32 stat;

    count = 0;
    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unkC != 0 && D_003D7958[i].unk2 == 0) {
            stat = ADXT_GetStat(D_003D7958[i].unkC);
            if (stat != 0 && stat != 5) {
                count++;
            }
        }
    }
    return count;
}

/* from work/b021/DISC_StreamFadeIn.c */
/* Sets a stream slot's start volume and starts fading it toward vol (relative to its table volume) over frames. */
s32 DISC_StreamFadeIn(u32 slot, s32 frames, s32 startVol, s32 vol)
{
    s32 adxt;
    s32 soundNo;
    s32 endVol;
    s32 curVol;
    s32 scale;
    s32 step;

    if (slot >= 2) {
        for (;;) {
        }
    }
    if (D_003D7958[slot].unk0 == 0xFFFF) {
        return -1;
    }
    adxt = D_003D7958[slot].unkC;
    if (adxt == 0 || D_00437D48[slot * 3] > 0) {
        return -1;
    }
    if (startVol > 0) {
        curVol = ADXT_GetOutVol(adxt);
    } else {
        curVol = startVol;
    }
    if (curVol < -400) {
        curVol = -400;
    }
    soundNo = SNDDRV_GetSoundNo(D_003D7958[slot].unk0);
    if (vol > 0) {
        endVol = D_00285C18[soundNo];
    } else {
        scale = (vol + 1000) / 10;
        endVol = (D_00285C18[soundNo] + 1000) * scale / 100 - 1000;
    }
    if (frames != 0) {
        step = abs((curVol - endVol) / frames);
    } else {
        frames = 1;
        step = abs(curVol - endVol);
    }
    ADXT_SetOutVol(D_003D7958[slot].unkC, curVol);
    D_00437D48[slot * 3] = frames;
    D_00437D48[slot * 3 + 1] = step;
    D_00437D48[slot * 3 + 2] = 1;
    return 0;
}

/* from work/b021/nonmatching/DISC_StreamFadeOut.c */
/* NONMATCHING: the C output is identical to the original except the R5900 short-loop padding of the
 * hang loop `for (;;) {}` (bad slot number): the original has 4 nops before `b .`, this toolchain's
 * assembler (Ps2EeAs and GNU as alike) pads that loop with 5 nops, so the function is 4 bytes longer
 * and the branch offsets around the loop differ by one. Not fixable from C. */
/* Starts fading a playing stream slot's volume toward target (or its table volume) over frames; -1 if it cannot. */
s32 DISC_StreamFadeOut(u32 slot, u32 frames, s32 target, s32 mode)
{
    s32 adxt;
    s32 vol;
    s32 endVol;
    s32 distance;
    s32 soundNo;

    if (slot >= 2) {
        for (;;) {
        }
    }
    if (D_003D7958[slot].unk0 == 0xFFFF) {
        return -1;
    }
    adxt = D_003D7958[slot].unkC;
    if (adxt == 0) {
        return -1;
    }
    if (D_003D7958[slot].unk4 != 4) {
        return -1;
    }
    vol = ADXT_GetOutVol(adxt);
    if (target > 0) {
        soundNo = SNDDRV_GetSoundNo(D_003D7958[slot].unk0);
        endVol = D_00285C18[soundNo];
    } else {
        endVol = target;
    }
    distance = func_0010C8C0(vol, endVol);
    D_00437D48[slot * 3] = frames;
    D_00437D48[slot * 3 + 1] = distance / frames;
    D_00437D48[slot * 3 + 2] = mode + 2;
    return 0;
}

/* from work/b021/DISC_SetChannel.c */
/* Switches the ADX output between mono and stereo. */
void DISC_SetChannel(s32 mono)
{
    ADXT_SetOutputMono(mono);
}

/* from work/b021/nonmatching/DISC_SetVol.c */
/* NONMATCHING: the C output is identical to the original except the R5900 short-loop padding of the
 * hang loop `for (;;) {}` (bad slot number): the original has 4 nops before `b .`, this toolchain's
 * assembler (Ps2EeAs and GNU as alike) pads that loop with 5 nops, so the function is 4 bytes longer
 * and the branch offsets around the loop differ by one. Not fixable from C. */
/* Sets a stream slot's volume scaled by its sound's volume table entry; -1 on failure (hangs on a bad slot number). */
s32 DISC_SetVol(u32 slot, s32 vol)
{
    s32 soundNo;
    s32 scale;

    if (slot >= 2) {
        for (;;) {
        }
    }
    if (D_003D7958[slot].unk0 != 0xFFFF) {
        soundNo = SNDDRV_GetSoundNo(D_003D7958[slot].unk0);
        if (soundNo != -1) {
            scale = (vol + 1000) / 10;
            ADXT_SetOutVol(D_003D7958[slot].unkC, (D_00285C18[soundNo] + 1000) * scale / 100 - 1000);
            return 0;
        }
    }
    return -1;
}

/* from work/b021/nonmatching/DISC_GetVol.c */
/* NONMATCHING: the C output is identical to the original except the R5900 short-loop padding of the
 * hang loop `for (;;) {}` (bad slot number): the original has 4 nops before `b .`, this toolchain's
 * assembler (Ps2EeAs and GNU as alike) pads that loop with 5 nops, so the function is 4 bytes longer
 * and the branch offsets around the loop differ by one. Not fixable from C. */
/* Returns the output volume of a stream slot, -1 if the slot is empty (hangs on a bad slot number). */
s32 DISC_GetVol(u32 slot)
{
    if (slot >= 2) {
        for (;;) {
        }
    }
    return (D_003D7958[slot].unk0 != 0xFFFF) ? ADXT_GetOutVol(D_003D7958[slot].unkC) : -1;
}

/* from work/b021/nonmatching/DISC_SetPan.c */
/* NONMATCHING: the C output is identical to the original except the R5900 short-loop padding of the
 * hang loop `for (;;) {}` (bad slot number): the original has 4 nops before `b .`, this toolchain's
 * assembler (Ps2EeAs and GNU as alike) pads that loop with 5 nops, so the function is 4 bytes longer
 * and the branch offsets around the loop differ by one. Not fixable from C. */
/* Sets the pan of one output channel of a stream slot; -1 if the slot is empty (hangs on a bad slot number). */
s32 DISC_SetPan(u32 slot, s32 pan, s32 channel)
{
    if (slot >= 2) {
        for (;;) {
        }
    }
    if (D_003D7958[slot].unk0 != 0xFFFF) {
        ADXT_SetOutPan(D_003D7958[slot].unkC, channel, pan);
        return 0;
    }
    return -1;
}

/* from work/b021/DISC_DelSeData.c */
/* Destroys the stream slot playing sound data "dataId" and releases its FIFO memory. */
void DISC_DelSeData(u16 dataId)
{
    DiscSoundSlot *slot;
    s32 i;
    s32 fifoId;
    s32 handle;

    slot = D_003D7958;
    for (i = 0; i < 2; i++, slot++) {
        if (slot->unk0 == dataId) {
            fifoId = slot->unk0 + 0x6590;
            if (FIFO_CheckID(fifoId, 0) == 1) {
                ADXT_Destroy(slot->unkC);
                slot->unk0 = 0xFFFF;
                slot->unkC = 0;
                handle = FIFO_GetHandle(fifoId);
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
                return;
            }
        }
    }
}

/* from work/b021/DISC_GetPtId.c */
/* Finds the table that holds entry *index, stores its id and makes *index relative to it; -1 if none. */
s32 DISC_GetPtId(u16 *index, u8 *id)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        if (D_003CAC78[i].count >= *index) {
            *id = D_003CAC78[i].id;
            if (i > 0) {
                *index -= D_003CAC78[i - 1].count;
            }
            return 0;
        }
    }
    return -1;
}

/* from work/b021/DISC_GetVolumeTbl.c */
/* Returns the volume table entry for a sound number. */
s16 DISC_GetVolumeTbl(s16 soundNo)
{
    return D_00285C18[soundNo];
}

/* from work/b021/nonmatching/DISC_SetVolumeTbl.c */
/* NONMATCHING: the C output is identical to the original except the R5900 short-loop padding of the
 * hang loop `for (;;) {}` (bad slot number): the original has 4 nops before `b .`, this toolchain's
 * assembler (Ps2EeAs and GNU as alike) pads that loop with 5 nops, so the function is 4 bytes longer
 * and the branch offsets around the loop differ by one. Not fixable from C. */
/* Sets the volume table entry of a sound number (-960..0; hangs on an out-of-range volume). */
void DISC_SetVolumeTbl(s16 soundNo, s32 volume)
{
    if ((u32)(volume + 960) <= 960) {
        D_00285C18[soundNo] = volume;
        return;
    }
    for (;;) {
    }
}

/* from work/b021/nonmatching/DISC_GetPlayTime.c */
/* NONMATCHING: the C output is identical to the original except the R5900 short-loop padding of the
 * hang loop `for (;;) {}` (bad slot number): the original has 4 nops before `b .`, this toolchain's
 * assembler (Ps2EeAs and GNU as alike) pads that loop with 5 nops, so the function is 4 bytes longer
 * and the branch offsets around the loop differ by one. Not fixable from C. */
/* Returns the play time of a stream slot as a float (hangs on a bad slot number). */
f32 DISC_GetPlayTime(u32 slot)
{
    if (slot >= 2) {
        for (;;) {
        }
    }
    return ADXT_GetTimeReal(D_003D7958[slot].unkC);
}

/* from work/b021/DISC_IsReadyPlayStart.c */
/* Returns whether the ADX stream of a slot is ready to start playing. */
s32 DISC_IsReadyPlayStart(s32 slot)
{
    return ADXT_IsReadyPlayStart(D_003D7958[slot].unkC);
}

/* from work/b022/nonmatching/DISC_Reset.c */
/* Steps the disc system reset: releases all read files and stops all streams; returns 1 once both are done. */
s32 DISC_Reset(void)
{
    s32 i;

    switch (D_00437D64) {
    case 0:
        for (i = 9; i >= 0; i--) {
            if (D_003CABB0[i].fileId != 0xFFFF) {
                D_003CABB0[i].unk7 = 2;
                D_003CABB0[i].refCount = 1;
            }
        }
        D_00437D64 = 1;
        break;
    case 1:
        for (i = 9; i >= 0; i--) {
            if (D_003CABB0[i].fileId != 0xFFFF) {
                break;
            }
        }
        if (i < 0) {
            for (i = 9; i >= 0; i--) {
                D_003CABB0[i].fileId = 0xFFFF;
                D_003CABB0[i].handle = -1;
                D_003CABB0[i].refCount = 0;
                D_003CABB0[i].unk8 = 0;
                D_003CABB0[i].flags = 0;
                D_003CABB0[i].unk5 = 0;
                D_003CABB0[i].unk6 = 0;
                D_003CABB0[i].unk7 = 0;
                D_003CABB0[i].unkC = 0;
                D_003CABB0[i].adxf = 0;
                D_003D78C0[i] = 0;
            }
            for (i = 19; i >= 0; i--) {
                D_003D78D0[i].fileNo = 0xFFFF;
                D_003D78D0[i].refCount = 0;
            }
            for (i = 0; i >= 0; i--) {
                D_003D78B8[i].adr = 0;
                D_003D78B8[i].flag = 0;
            }
            D_003D793C = 0;
            D_003D7940 = 10;
            D_003D7941 = 0;
            D_003D7942 = 0;
            D_00437D64 = 2;
        }
        break;
    case 2:
        break;
    }
    switch (D_00437D65) {
    case 0:
        if (cross_task != NULL) {
            SYS_DelTask(cross_task);
            cross_task = NULL;
        }
        for (i = 1; i >= 0; i--) {
            if (D_003D7958[i].unk0 != 0xFFFF) {
                if (D_003D7958[i].unk4 == 4) {
                    if (DISC_StreamFadeOut(i, 5, -0x3C0, 1) < 0) {
                        break;
                    }
                } else {
                    D_003D7958[i].unk4 = 6;
                }
            }
        }
        if (i < 0) {
            D_00437D65 = 1;
        }
        break;
    case 1:
        for (i = 1; i >= 0; i--) {
            if (D_003D7958[i].unk0 != 0xFFFF) {
                break;
            }
        }
        if (i < 0) {
            for (i = 1; i >= 0; i--) {
                D_003D7958[i].unk0 = 0xFFFF;
                D_003D7958[i].unk4 = 0;
                D_003D7958[i].unk2 = 0;
                D_003D7958[i].unkC = 0;
            }
            for (i = 5; i >= 0; i--) {
                D_00437D48[i] = 0;
            }
            D_00437D44 = 0;
            D_00437D40 = 2;
            D_00437D65 = 2;
        }
        break;
    case 2:
        break;
    }
    if (D_00437D64 == 2 && D_00437D65 == 2) {
        D_00437D64 = 0;
        D_00437D65 = 0;
        return 1;
    }
    return 0;
}

/* from work/b022/DISC_Main.c */
/* Per-frame disc system update: runs the read, stream and sound sub-updates. */
void DISC_Main(void)
{
    func_0010B280();
    func_0010C3D8();
    func_0010C658();
    func_0010B430();
    func_0010B8B8();
    func_0010BAE8();
    if (D_003D7942 != 0) {
        func_0010C0A0();
    }
}

/* from work/b022/func_0010B280.c */
/* Advances every registered read file: stops its ADXF read, opens its FIFO memory, or closes it once the read has stopped. */
void func_0010B280(void)
{
    s32 i;
    s32 handle;
    s32 step;

    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].fileId == 0xFFFF) {
        } else if (D_003CABB0[i].unk7 == 2) {
            step = D_003CABB0[i].unk5;
            switch (step) {
            case 2:
                ADXF_StopNw(D_003CABB0[i].adxf);
                step = 3;
                D_003CABB0[i].unk7 = step;
                break;
            case 3:
                if (D_003CABB0[i].unk6 == 0) {
                    FIFO_OpenMemory(FIFO_GetHandle(D_003CABB0[i].fileId));
                } else if (D_003CABB0[i].unk6 == 2) {
                    if (D_003CABB0[i].unk8 == 0xFFFFFFFF && func_0010C7F0(D_003CABB0[i].fileId) != 0) {
                        DISC_GetFifoId(D_003CABB0[i].fileId);
                        FIFO_OpenMemory(FIFO_GetHandle(D_003CABB0[i].fileId + 0x6590));
                    }
                } else {
                    break;
                }
            case 1:
                func_0010C010(D_003CABB0[i].handle);
                break;
            }
        } else if (D_003CABB0[i].unk7 == 3 && ADXF_GetStat(D_003CABB0[i].adxf) == 1) {
            ADXF_Close(D_003CABB0[i].adxf);
            handle = FIFO_GetHandle(D_003CABB0[i].fileId);
            FIFO_UnLockMemory(handle);
            FIFO_FreeMemory(handle);
            func_0010C010(D_003CABB0[i].handle);
            D_003D7941--;
        }
    }
}

/* from work/b022/func_0010B430.c */
/* Starts ADXF reads for registered files waiting to be read, as long as read slots and FIFO memory are free. */
s32 func_0010B430(void)
{
    DiscPtInfo *hdr;
    s32 i;
    s32 j;
    u16 fileId;
    s32 type;
    u32 kind;
    s32 size;
    s32 found;
    s32 ptid;
    s32 adxf;
    s32 handle;
    u32 freeSize;
    u32 remain;
    void *addr;

    i = 0;
    freeSize = FIFO_KaihoKanoSize();
    do {
        if (D_003D7940 <= D_003D7941) {
            return 0;
        }
        if (D_003CABB0[i].fileId != 0xFFFF && D_003CABB0[i].unk5 == 1 && D_003CABB0[i].unk7 < 2) {
            fileId = D_003CABB0[i].fileId;
            type = D_003CABB0[i].flags & 0xF;
            kind = (u8)func_0010C7A0(type);
            if (kind < 2) {
                if (kind == 0 && D_003CABB0[i].unk8 == 0xFFFFFFFF && func_0010C7F0(fileId) != 0) {
                    D_003CABB0[i].unk6 = 2;
                    D_003CABB0[i].unk5 = 3;
                    if (type == 0xC) {
                        func_0010C010(D_003CABB0[i].handle);
                    } else {
                        FIFO_CloseMemory(FIFO_GetHandle(fileId + 0x6590));
                    }
                } else {
                    size = ((s32 (*)())func_0010C820)(fileId, kind);
                    if (size != 0) {
                        if (type == 0xA) {
                            func_0010C010(D_003CABB0[i].handle);
                        } else {
                            D_003CABB0[i].unkC = size << 11;
                            D_003CABB0[i].unk5 = 3;
                            D_003CABB0[i].unk6 = 0;
                            FIFO_CloseMemory(FIFO_GetHandle(fileId));
                        }
                    } else {
                        if (!(D_003CABB0[i].flags & 0x70)) {
                            found = 0;
                            for (j = 0; j < 1; j++) {
                                if (fileId <= D_003CAC78[j].count) {
                                    ptid = (s8)D_003CAC78[j].id;
                                    if (j > 0) {
                                        fileId -= D_003CAC78[j - 1].count;
                                    }
                                    found = 1;
                                    break;
                                }
                            }
                            if (found) {
                                adxf = ADXF_OpenAfs(ptid, fileId);
                                hdr = &D_003CAC78[j].work;
                                size = hdr->fileSize[fileId];
                                D_003CABB0[i].flags |= 0x10;
                            } else {
                                for (;;) {
                                }
                            }
                        } else if (D_003CABB0[i].flags & 0x10) {
                            found = 0;
                            for (j = 0; j < 1; j++) {
                                if (fileId <= D_003CAC78[j].count) {
                                    ptid = (s8)D_003CAC78[j].id;
                                    if (j > 0) {
                                        fileId -= D_003CAC78[j - 1].count;
                                    }
                                    found = 1;
                                    break;
                                }
                            }
                            if (found) {
                                adxf = ADXF_OpenAfs(ptid, fileId);
                                if (adxf == 0) {
                                    for (;;) {
                                    }
                                }
                                hdr = &D_003CAC78[j].work;
                                size = hdr->fileSize[fileId];
                            } else {
                                for (;;) {
                                }
                            }
                        }
                        size <<= 11;
                        remain = freeSize - size;
                        if (remain > 0x37FFFF) {
                            handle = FIFO_GetMemory(fileId, size);
                            D_003CABB0[i].unkC = size;
                            if (handle != -1) {
                                if (FIFO_LockMemory(handle) == -1) {
                                    /* error path that sets only locals nobody reads afterwards */
                                    j = 0;
                                    found = 1;
                                }
                                freeSize = remain;
                                addr = FIFO_GetAddress(handle);
                                ADXF_ReadNw(adxf, size >> 11, addr);
                                D_003CABB0[i].adxf = adxf;
                                D_003CABB0[i].unk5 = 2;
                                D_003D7941++;
                            }
                        } else {
                            ADXF_Close(adxf);
                        }
                    }
                }
            }
        }
        i++;
    } while (i < 10);
    return 0;
}

/* from work/b023/func_0010B8B8.c */
/* Polls the ADX file reads in progress and finishes (closes, unlocks or retries) the ones that ended. */
s32 func_0010B8B8(void)
{
    s32 i;
    s32 j;
    s32 stat;
    s32 type;
    s32 handle;
    u8 *retry;

    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].fileId == 0xFFFF) {
            continue;
        }
        if (D_003CABB0[i].unk5 != 2) {
            continue;
        }
        if (D_003CABB0[i].unk7 >= 2) {
            continue;
        }
        stat = ADXF_GetStat(D_003CABB0[i].adxf);
        if (stat == 1) {
            D_003CABB0[i].unk5 = 1;
        } else if (stat == 3) {
            D_003D7941--;
            ADXF_Close(D_003CABB0[i].adxf);
            type = D_003CABB0[i].flags & 0xF;
            func_0010C7A0(type);
            D_003CABB0[i].unk5 = 3;
            D_003CABB0[i].adxf = 0;
            handle = FIFO_GetHandle(D_003CABB0[i].fileId);
            FIFO_UnLockMemory(handle);
            if (type == 10) {
                func_0010C010(D_003CABB0[i].handle);
            } else if (type == 2) {
                D_003CABB0[i].unk6 = 2;
                for (j = 0; j < D_003CABB0[i].refCount; j++) {
                    FIFO_CloseMemory(handle);
                }
            } else {
                FIFO_CloseMemory(handle);
            }
        } else if (stat == 4) {
            ADXF_Close(D_003CABB0[i].adxf);
            if (D_003CABB0[i].flags & 0x10) {
                D_003CABB0[i].unk5 = 1;
                FIFO_UnLockMemory(handle);
                FIFO_FreeMemory(handle);
            } else if (D_003CABB0[i].flags & 0x20) {
                retry = &D_003D78C0[(u8)D_003CABB0[i].handle];
                if (++*retry >= 5) {
                    *retry = 1;
                    D_003CABB0[i].flags |= 0x10;
                }
                D_003CABB0[i].unk5 = 1;
                handle = FIFO_GetHandle(D_003CABB0[i].fileId);
                FIFO_UnLockMemory(handle);
                FIFO_FreeMemory(handle);
            }
        }
    }
    return 0;
}

/* from work/b023/func_0010BAE8.c */
/* Unpacks (or copies) the files that finished loading into their destination buffers; returns 1 once over 0x17FFFF bytes were done this call. */
s32 func_0010BAE8(void)
{
    char *magic[3] = { "CMP0", "RLN0", "SD0" };
    struct {
        u8 value;
    } state = { 0 };
    s32 i;
    s32 j;
    s8 type;
    u32 size;
    u32 total;
    u32 next;
    u32 adr;
    s32 work;
    s32 handle;
    u8 *dst;
    PsDecHeader *src;
    s32 fifoId;
    s32 slot;

    total = 0;
    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].fileId == 0xFFFF) {
            continue;
        }
        if (D_003CABB0[i].unk5 != 3) {
            continue;
        }
        if (D_003CABB0[i].unk6 != 0) {
            continue;
        }
        if (D_003CABB0[i].unk7 >= 2) {
            continue;
        }
        if ((s8)func_0010C7A0(D_003CABB0[i].flags) != 0) {
            continue;
        }
        src = FIFO_GetAddress(FIFO_GetHandle(D_003CABB0[i].fileId));
        if (src == NULL) {
            for (;;) {
            }
        }
        for (j = 0; j < 3; j++) {
            if (strncmp((char *)src, magic[j], 4) == 0) {
                size = src->size;
                type = j;
                break;
            }
        }
        if (j >= 3) {
            size = D_003CABB0[i].unkC;
            type = 3;
        }
        adr = D_003CABB0[i].unk8;
        if (adr == 0xFFFFFFFF) {
            fifoId = D_003CABB0[i].fileId + 0x6590;
            work = FIFO_GetMemory(fifoId, size);
            if (work == -1) {
                continue;
            }
            work = FIFO_GetHandle(fifoId);
            FIFO_LockMemory(work);
            dst = FIFO_GetAddress(work);
        } else {
            slot = func_0010BE78(adr);
            if (slot >= 0) {
                if ((u8)D_003D78B8[slot].flag == 1) {
                    continue;
                }
                D_003D78B8[slot].flag = 1;
                dst = (u8 *)D_003D78B8[slot].adr;
            } else {
                dst = (u8 *)D_003CABB0[i].unk8;
            }
        }
        handle = FIFO_GetHandle(D_003CABB0[i].fileId);
        FIFO_LockMemory(handle);
        src = FIFO_GetAddress(handle);
        switch (type) {
        case 0:
            PS_DecZero(dst, src);
            break;
        case 1:
            PS_DecRunlen(dst, src);
            break;
        case 2:
            PS_DecSlide(dst, src);
            break;
        case 3:
            memcpy(dst, src, size);
            break;
        }
        state.value = 2;
        D_003CABB0[i].unk6 = state.value;
        next = total + size;
        FIFO_UnLockMemory(handle);
        FIFO_OpenMemory(handle);
        if (adr == 0xFFFFFFFF) {
            FIFO_UnLockMemory(work);
            if ((D_003CABB0[i].flags & 0xF) == 12) {
                func_0010C010(D_003CABB0[i].handle);
            } else {
                for (j = 0; j < D_003CABB0[i].refCount; j++) {
                    FIFO_CloseMemory(work);
                }
            }
        }
        total = next;
        if (next > 0x17FFFF) {
            return 1;
        }
    }
    return 0;
}

/* from work/b023/func_0010BE78.c */
/* Validates a registered-address handle (0xFFFFFFF0/1): returns its slot, -2 if unregistered, -1 if not a handle. */
s32 func_0010BE78(u32 handle)
{
    s32 slot;

    if (handle + 0x10 >= 2) {
        return -1;
    }
    slot = *(u8 *)handle & 0xF;
    if (D_003D78B8[slot].adr == 0) {
        return -2;
    }
    return slot;
}

/* from work/b023/func_0010BEB8.c */
/* Claims the first free read id (of 10); returns it or -1. */
s32 func_0010BEB8(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        if (D_003D78C0[i] == 0) {
            D_003D78C0[i] = 1;
            return i;
        }
    }
    return -1;
}

/* from work/b023/DISC_RegistReadOnly.c */
/* Adds a reference to a file number in the reference table (new entry if absent); -1 if the table is full. */
s32 DISC_RegistReadOnly(u16 fileNo)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (D_003D78D0[i].fileNo == fileNo) {
            D_003D78D0[i].refCount++;
            return 0;
        }
        if (D_003D78D0[i].fileNo == 0xFFFF) {
            D_003D78D0[i].fileNo = fileNo;
            D_003D78D0[i].refCount = 1;
            return 0;
        }
    }
    return -1;
}

/* from work/b023/func_0010BF68.c */
/* Drops a reference to a file number; when it reaches zero the entry is removed and the table compacted. */
s32 func_0010BF68(u16 fileNo)
{
    s32 i;
    s32 j;

    for (i = 0; i < 20; i++) {
        if (D_003D78D0[i].fileNo == fileNo) {
            if (--D_003D78D0[i].refCount == 0) {
                for (j = i; j < 19; j++) {
                    D_003D78D0[j].fileNo = D_003D78D0[j + 1].fileNo;
                    D_003D78D0[j].refCount = D_003D78D0[j + 1].refCount;
                }
                D_003D78D0[j].fileNo = 0xFFFF;
                D_003D78D0[j].refCount = 0;
            }
            return 0;
        }
    }
    return -1;
}

/* from work/b023/func_0010C010.c */
/* Releases the read entry with the given read id and frees the id; -1 if not found. */
s32 func_0010C010(s8 readId)
{
    DiscReadFile *file;
    s32 i;

    for (i = 0; i < 10; i++) {
        file = &D_003CABB0[i];
        if (file->handle == readId) {
            D_003D78C0[readId] = 0;
            file->fileId = 0xFFFF;
            file->handle = -1;
            D_003D7942 = 1;
            file->refCount = 0;
            file->unk8 = 0;
            file->flags = 0;
            file->unk5 = 0;
            file->unk6 = 0;
            file->unk7 = 0;
            file->unkC = 0;
            file->adxf = 0;
            return 0;
        }
    }
    return -1;
}

/* from work/b023/func_0010C0A0.c */
/* Compacts the read-file table, moving used entries down over free ones. */
void func_0010C0A0(void)
{
    s32 i;
    s32 j;
    s32 used;
    u16 fileId;
    s64 freeId; /* has to be 64-bit: a 32-bit one is merged with the compared 0xFFFF by the compiler */

    used = 0;
    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].fileId != 0xFFFF) {
            used = 1;
            break;
        }
    }
    if (used) {
        for (i = 0; i < 9; i++) {
            fileId = D_003CABB0[i].fileId;
            freeId = 0xFFFF;
            if (fileId == 0xFFFF) {
                for (j = i + 1; j < 10; j++) {
                    if (D_003CABB0[j].fileId != 0xFFFF) {
                        break;
                    }
                }
                if (j == 10) {
                    break;
                }
                D_003CABB0[i].fileId = D_003CABB0[j].fileId;
                D_003CABB0[i].handle = D_003CABB0[j].handle;
                D_003CABB0[i].refCount = D_003CABB0[j].refCount;
                D_003CABB0[i].unk8 = D_003CABB0[j].unk8;
                D_003CABB0[i].flags = D_003CABB0[j].flags;
                D_003CABB0[i].unk5 = D_003CABB0[j].unk5;
                D_003CABB0[i].unk6 = D_003CABB0[j].unk6;
                D_003CABB0[i].unk7 = D_003CABB0[j].unk7;
                D_003CABB0[i].unkC = D_003CABB0[j].unkC;
                D_003CABB0[i].adxf = D_003CABB0[j].adxf;
                D_003CABB0[j].fileId = freeId;
                D_003CABB0[j].handle = -1;
                D_003CABB0[j].refCount = 0;
                D_003CABB0[j].unk8 = 0;
                D_003CABB0[j].flags = 0;
                D_003CABB0[j].unk5 = 0;
                D_003CABB0[j].unk6 = 0;
                D_003CABB0[j].unk7 = 0;
                D_003CABB0[j].unkC = 0;
                D_003CABB0[j].adxf = 0;
            }
        }
        D_003D7942 = 0;
    }
}

/* from work/b024/func_0010C280.c */
/* Cross-fade task: fades the old stream out and the new one in, then stops the old one and ends. */
void func_0010C280(Task *task)
{
    SndCrossFadeWork *work;
    s32 fromVol;
    s32 toVol;

    work = (SndCrossFadeWork *)task->state;
    fromVol = work->fromVol - 2;
    if (fromVol >= -960) {
        work->fromVol = fromVol;
    } else {
        if (D_003D7958[work->fromChan].unkC != 0) {
            D_003D7958[work->fromChan].unk4 = 7;
            ADXT_Stop(D_003D7958[work->fromChan].unkC);
        }
        work->fromVol = -960;
    }
    toVol = work->toVol + 10;
    if (toVol <= D_00437D44) {
        work->toVol = toVol;
    } else {
        work->toVol = D_00437D44;
    }
    if (D_003D7958[work->fromChan].unkC != 0) {
        ADXT_SetOutVol(D_003D7958[work->fromChan].unkC, work->fromVol);
    }
    ADXT_SetOutVol(D_003D7958[work->toChan].unkC, work->toVol);
    if (work->toVol == D_00437D44) {
        if (D_003D7958[work->fromChan].unkC != 0) {
            D_003D7958[work->fromChan].unk4 = 7;
            ADXT_Stop(D_003D7958[work->fromChan].unkC);
        }
        SYS_DelTask(cross_task);
        cross_task = NULL;
    }
}

/* from work/b024/func_0010C3D8.c */
/* Starts stream channels that are ready to play (AFS or memory source) and steps their volume fades. */
void func_0010C3D8(void)
{
    s32 i;
    s32 pt;
    s32 id;
    s32 handle;
    u16 fileNo;
    s8 bank;
    s32 frames;
    s32 *pFrames;
    s32 *pTarget;
    s32 *pMode;

    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unkC == 0) {
            continue;
        }
        if (D_003D7958[i].unk4 == 3) {
            if (D_003D7958[i].unk2 == 0) {
                fileNo = D_003D7958[i].unk0;
                for (pt = 0; pt < 1; pt++) {
                    if (fileNo <= D_003CAC78[pt].count) {
                        bank = D_003CAC78[pt].id;
                        if (pt > 0) {
                            fileNo -= D_003CAC78[pt - 1].count;
                        }
                        break;
                    }
                }
                if (pt >= 1) {
                    while (1) {
                    }
                }
                ADXT_StartAfs(D_003D7958[i].unkC, bank, fileNo);
                D_003D7958[i].unk4 = 4;
            } else {
                if (D_003D7958[i].unk2 == 1) {
                    id = D_003D7958[i].unk0 + 0x6590;
                    handle = FIFO_GetHandle(id);
                    if (FIFO_CheckIDLock(id) == 0) {
                        FIFO_LockMemory(handle);
                    }
                    D_003D7958[i].unk8 = (s32)FIFO_GetAddress(handle);
                }
                ADXT_StartMem(D_003D7958[i].unkC, D_003D7958[i].unk8);
                D_003D7958[i].unk4 = 4;
            }
        } else if (D_003D7958[i].unk4 == 4) {
            pFrames = &D_00437D48[i * 3];
            frames = *pFrames;
            if (frames != 0) {
                pTarget = &D_00437D48[i * 3 + 1];
                pMode = &D_00437D48[i * 3 + 2];
                *pFrames = frames - 1;
                ADXT_SetOutVol(D_003D7958[i].unkC,
                               func_0010CAE8(ADXT_GetOutVol(D_003D7958[i].unkC), *pTarget, *pMode != 0));
                if (*pFrames == 0 && *pMode == 3) {
                    *pFrames = 0;
                    *pTarget = 0;
                    D_003D7958[i].unk4 = 6;
                    *pMode = 0;
                }
            }
        }
    }
}

/* from work/b024/func_0010C658.c */
/* Advances the state of both stream channels: stops finished/faded ones and frees stopped ones. */
void func_0010C658(void)
{
    s32 i;
    s32 stat;

    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unkC != 0) {
            if (D_003D7958[i].unk4 == 7) {
                if (D_003D7958[i].unk2 == 1) {
                    FIFO_UnLockMemory(FIFO_GetHandle(D_003D7958[i].unk0 + 0x6590));
                }
                ADXT_Destroy(D_003D7958[i].unkC);
                D_003D7958[i].unk0 = 0xFFFF;
                D_003D7958[i].unk4 = 0;
                D_003D7958[i].unkC = 0;
            } else if (D_003D7958[i].unk4 == 4) {
                stat = ADXT_GetStat(D_003D7958[i].unkC);
                if (stat == 5 || stat == 0) {
                    D_003D7958[i].unk4 = 7;
                    ADXT_SetOutVol(D_003D7958[i].unkC, -960);
                } else if (stat == 6) {
                    D_003D7958[i].unk4 = 3;
                }
            } else if (D_003D7958[i].unk4 == 6) {
                ADXT_SetOutVol(D_003D7958[i].unkC, -960);
                D_003D7958[i].unk4 = 7;
            }
        }
    }
}

/* from work/b024/func_0010C7A0.c */
/* Maps the low nibble of a code to a channel index (0..2), or -1 if unknown. */
s32 func_0010C7A0(s32 code)
{
    switch (code & 0xF) {
    case 4:
    case 12:
        return 0;
    case 2:
    case 10:
        return 1;
    case 1:
        return 2;
    }
    return -1;
}

/* from work/b024/func_0010C7F0.c */
/* Returns whether the sound data with the given number is resident in the FIFO. */
s32 func_0010C7F0(u16 soundNo)
{
    return FIFO_CheckID(soundNo + 0x6590, 0) == 1;
}

/* from work/b024/func_0010C820.c */
/* Returns the size entry of a resident sound file from the disc partition table (0 if not resident). */
u16 func_0010C820(u16 soundNo)
{
    u16 size;
    s32 i;
    DiscPtInfo *info;

    size = 0;
    if (FIFO_CheckID(soundNo, 0) == 1) {
        for (i = 0; i < 1; i++) {
            if (soundNo <= D_003CAC78[i].count) {
                info = &D_003CAC78[i].work;
                size = info->fileSize[soundNo];
                break;
            }
        }
    }
    return size;
}

/* from work/b024/func_0010C8C0.c */
/* Distance between two volume levels on a piecewise scale: x1 in [-30,0], x4/3 in [-60,-31], x1/5 below. */
s32 func_0010C8C0(s32 volA, s32 volB)
{
    s32 hi;
    s32 lo;
    s32 dist;
    s32 result;

    if (volA >= volB) {
        hi = volA;
        lo = volB;
    } else {
        hi = volB;
        lo = volA;
    }
    if (hi >= -30 && hi <= 0) {
        if (lo >= -30 && lo <= 0) {
            return abs(hi - lo);
        }
        if (lo >= -60 && lo < -30) {
            result = abs(hi + 30) + abs(-31 - lo) * 1.3333333333333333;
        } else {
            dist = abs(hi + 30) + 40.0;
            result = dist + abs(-60 - lo) * 0.2;
        }
    } else if (hi >= -60 && hi < -30) {
        if (lo >= -60 && lo < -30) {
            result = abs(hi - lo) * 1.3333333333333333;
        } else {
            dist = abs(hi + 60) * 1.3333333333333333;
            result = dist + abs(-60 - lo) * 0.2;
        }
    } else {
        return abs(hi - lo) * 0.2;
    }
    return result;
}

/* from work/b025/nonmatching/func_0010CAE8.c */
/* Moves a level value up (mode 0) or down (mode 1) by an amount, at a slower rate in its lower bands; returns the new value. */
s32 func_0010CAE8(s32 level, s32 amount, s32 mode)
{
    f32 rest = amount;

    if (mode == 0) {
        if (level >= -30 && level <= 0) {
            level += amount;
        } else if (level >= -60 && level <= -31) {
            while (rest > 0.0f && level < -31) {
                rest -= 1.3333334f;
                level++;
            }
            while (rest > 0.0f) {
                rest -= 1.0f;
                level++;
            }
        } else {
            while (rest > 0.0f && level < -61) {
                rest -= 0.2f;
                level++;
            }
            while (rest > 0.0f && level < -31) {
                rest -= 1.3333334f;
                level++;
            }
            while (rest > 0.0f) {
                rest -= 1.0f;
                level++;
            }
        }
    } else if (mode == 1) {
        if (level >= -30 && level <= 0) {
            while (rest > 0.0f && level >= -29) {
                rest -= 1.0f;
                level--;
            }
            while (rest > 0.0f && level >= -59) {
                rest -= 1.3333334f;
                level--;
            }
        } else if (level >= -60 && level <= -31) {
            while (rest > 0.0f && level >= -59) {
                rest -= 1.3333334f;
                level--;
            }
            while (rest > 0.0f) {
                rest -= 0.2f;
                level--;
            }
        } else if (level >= -999 && level <= -61) {
            while (rest > 0.0f && level >= -998) {
                rest -= 0.2f;
                level--;
            }
        }
    }
    return level;
}

/* from work/b025/nonmatching/PS_DecZero.c */
/* Decodes a zero-run compressed block (alternating zero-run and literal counts) into dst; returns bytes written. */
s32 PS_DecZero(u8 *dst, PsDecHeader *src)
{
    s32 remain = src->size;
    u8 *out = dst;
    u8 *in = (u8 *)src + 0xC;
    s32 count;

    for (;;) {
        count = *in++;
        if (count != 0) {
            remain -= count;
            if (count > 20) {
                while ((s32)out & 3) {
                    *out++ = 0;
                    count--;
                }
                count -= 16;
                do {
                    *(u32 *)out = 0;
                    count -= 16;
                    out += 4;
                    *(u32 *)out = 0;
                    out += 4;
                    *(u32 *)out = 0;
                    out += 4;
                    *(u32 *)out = 0;
                    out += 4;
                } while (count >= 0);
                count += 16;
            }
            while (count > 0) {
                *out++ = 0;
                count--;
            }
            if (remain <= 0) {
                return out - dst;
            }
        }
        count = *in++;
        if (count != 0) {
            remain -= count;
            count -= 8;
            while (count > 0) {
                count -= 8;
                *out++ = *in++;
                *out++ = *in++;
                *out++ = *in++;
                *out++ = *in++;
                *out++ = *in++;
                *out++ = *in++;
                *out++ = *in++;
                *out++ = *in++;
            }
            count += 8;
            while (count > 0) {
                *out++ = *in++;
                count--;
            }
            if (remain <= 0) {
                return out - dst;
            }
        }
    }
    return out - dst;
}

/* from work/b025/PS_DecZerosBegin.c */
/* Starts a streaming zero-run decode of a block into dst and feeds the first len bytes. */
s32 PS_DecZerosBegin(u8 *dst, PsDecHeader *src, s32 len)
{
    D_00437D68.dst = dst;
    D_00437D68.state = 1;
    D_00437D68.srcPos = 0xC;
    D_00437D68.outPos = 0;
    D_00437D68.unk10 = src->unk4;
    D_00437D68.total = src->size;
    return func_0010D5C0(&D_00437D68, src, len);
}

/* from work/b025/PS_DecZerosContinue.c */
/* Feeds the next len bytes of a block to the streaming zero-run decoder. */
s32 PS_DecZerosContinue(void *src, s32 len)
{
    return func_0010D5C0(&D_00437D68, src, len);
}

/* from work/b025/PS_DecRunlen.c */
/* Decodes a run-length compressed block into dst; returns the number of bytes written. */
s32 PS_DecRunlen(u8 *dst, PsDecHeader *src)
{
    s32 pos = 0;
    s32 total = src->size;
    u8 *in;
    u8 count;
    s8 ctrl;

    if (total > 0) {
        in = (u8 *)src + 0xC;
        do {
            ctrl = *in++;
            if (ctrl < 0) {
                count = 2 - ctrl;
                func_0010DF10(dst + pos, *in, count);
                pos += count;
                in++;
            } else {
                count = ctrl + 1;
                while (count != 0) {
                    dst[pos] = *in++;
                    count--;
                    pos++;
                }
            }
        } while (pos < total);
    }
    return pos;
}

/* from work/b025/PS_DecRunlensBegin.c */
/* Starts a streaming run-length decode of a block into dst and feeds the first len bytes. */
s32 PS_DecRunlensBegin(u8 *dst, PsDecHeader *src, s32 len)
{
    D_00437D88.state = 0;
    D_00437D88.dst = dst;
    D_00437D88.srcPos = 0xC;
    D_00437D88.ctrl = 0;
    D_00437D88.count = 0;
    D_00437D88.outPos = 0;
    D_00437D88.unk14 = src->unk4;
    D_00437D88.total = src->size;
    return func_0010D738(&D_00437D88, src, len);
}

/* from work/b025/PS_DecRunlensContinue.c */
/* Feeds the next len bytes of a block to the streaming run-length decoder. */
s32 PS_DecRunlensContinue(void *src, s32 len)
{
    return func_0010D738(&D_00437D88, src, len);
}

/* from work/b026/nonmatching/PS_DecSlide.c */
/* Decodes a sliding-window (LZ) compressed block into dst; returns the decoded size. */
s32 PS_DecSlide(u8 *dst, PsDecHeader *src)
{
    s32 total = src->size;
    s32 remain = total;
    u8 *in = (u8 *)src + 0xC;
    u8 *out = dst;
    u8 *ref;
    u32 flags;
    u32 lo;
    u32 hi;
    s32 bits;
    s32 n;

    for (;;) {
        flags = *in++;
        for (bits = 8; bits > 0; bits--) {
            if (flags == 0) {
                break;
            }
            if (flags & 1) {
                lo = *in++;
                hi = *in++;
                n = lo & 0xF;
                if (n == 2) {
                    /* long literal run: (hi << 4 | lo >> 4) + 18 bytes */
                    n = (hi << 4) + (lo >> 4) + 18;
                    remain -= n;
                    n -= 16;
                    while (n >= 0) {
                        n -= 16;
                        *out++ = *in++; *out++ = *in++; *out++ = *in++; *out++ = *in++;
                        *out++ = *in++; *out++ = *in++; *out++ = *in++; *out++ = *in++;
                        *out++ = *in++; *out++ = *in++; *out++ = *in++; *out++ = *in++;
                        *out++ = *in++; *out++ = *in++; *out++ = *in++; *out++ = *in++;
                    }
                    n += 16;
                    while (n > 0) {
                        *out++ = *in++;
                        n--;
                    }
                } else if (n == 1) {
                    /* byte fill: (lo >> 4) + 3 copies of hi */
                    n = (lo >> 4) + 3;
                    remain -= n;
                    while (n > 0) {
                        *out++ = hi;
                        n--;
                    }
                } else if (n == 0) {
                    /* long back reference: next byte + 16 bytes */
                    n = *in++ + 16;
                    remain -= n;
                    ref = out - ((hi << 4) + (lo >> 4));
                    n -= 4;
                    while (n >= 0) {
                        n -= 4;
                        *out++ = *ref++; *out++ = *ref++; *out++ = *ref++; *out++ = *ref++;
                    }
                    n += 4;
                    while (n > 0) {
                        *out++ = *ref++;
                        n--;
                    }
                } else {
                    /* short back reference of n bytes */
                    ref = out - ((hi << 4) + (lo >> 4));
                    remain -= n;
                    while (n > 0) {
                        *out++ = *ref++;
                        n--;
                    }
                }
            } else {
                *out++ = *in++;
                remain--;
            }
            flags >>= 1;
        }
        if (bits >= remain) {
            break;
        }
        remain -= bits;
        while (bits > 0) {
            *out++ = *in++;
            bits--;
        }
    }
    while (remain > 0) {
        *out++ = *in++;
        remain--;
    }
    return total;
}

/* from work/b026/PS_DecSlidesBegin.c */
/* Starts a streaming sliding-window decode of a block into dst and feeds the first len bytes. */
s32 PS_DecSlidesBegin(u8 *dst, PsDecHeader *src, s32 len)
{
    s32 total;
    D_00437DA8.state = 0;
    D_00437DA8.unk4 = 0;
    D_00437DA8.unkC = src->unk4;
    total = src->size;
    D_00437DA8.dst = dst;
    D_00437DA8.total = total;
    D_00437DA8.srcPos = 0xC;
    D_00437DA8.unk1C = 0;
    D_00437DA8.unk1E = 0;
    D_00437DA8.unk1 = 0;
    D_00437DA8.unk2 = 0;
    D_00437DA8.unk20 = 0;
    D_00437DA8.outPos = 0;
    return func_0010D8F8(&D_00437DA8, src, len);
}

/* from work/b026/PS_DecSlidesContinue.c */
/* Feeds the next len bytes of a block to the streaming sliding-window decoder. */
s32 PS_DecSlidesContinue(void *src, s32 len)
{
    return func_0010D8F8(&D_00437DA8, src, len);
}

/* from work/b026/func_0010D5C0.c */
/* Streaming zero-run decoder: consumes up to len bytes of src from the saved state; returns -outPos while it needs more input, outPos when done. */
s32 func_0010D5C0(PsDecZerosWork *work, void *src, s32 len)
{
    s32 n;

    switch (work->state) {
    default:
        while (work->outPos < work->total) {
    case 1:
            work->state = 1;
            if (len <= 0) {
                goto suspend;
            }
            len--;
            n = ((u8 *)src)[work->srcPos++];
            func_0010DF10(work->dst + work->outPos, 0, n);
            work->outPos += n;
    case 2:
            work->state = 2;
            if (len <= 0) {
                goto suspend;
            }
            len--;
            work->count = ((u8 *)src)[work->srcPos++];
    case 3:
            work->state = 3;
            if (len <= 0) {
                goto suspend;
            }
            n = len;
            if (work->count < len) {
                n = work->count;
            }
            len -= n;
            work->count -= n;
            while (n != 0) {
                n--;
                work->dst[work->outPos++] = ((u8 *)src)[work->srcPos++];
            }
            if (work->count > 0) {
                goto suspend;
            }
        }
    }
    return work->outPos;
suspend:
    return -work->outPos;
}

/* from work/b026/func_0010D738.c */
/* Streaming run-length decoder: consumes up to len bytes of src from the saved state; returns -outPos while it needs more input, outPos when done. */
s32 func_0010D738(PsDecRunlensWork *work, void *src, s32 len)
{
    s32 n;

    switch (work->state) {
    default:
        while (work->outPos < work->total) {
    case 0:
            work->state = 0;
            if (len <= 0) {
                goto suspend;
            }
            len--;
            work->ctrl = ((u8 *)src)[work->srcPos++];
    case 1:
            work->state = 1;
            if (len <= 0) {
                goto suspend;
            }
            if ((s8)work->ctrl < 0) {
                work->count = (u16)(2 - (s8)work->ctrl);
                len--;
                work->value = ((u8 *)src)[work->srcPos++];
                goto fill;
            }
            work->count = (u16)((s8)work->ctrl + 1);
    case 3:
            work->state = 3;
            if (work->count > len) {
                n = len;
            } else {
                n = work->count;
            }
            len -= n;
            work->count -= n;
            while (n != 0) {
                n--;
                work->dst[work->outPos++] = ((u8 *)src)[work->srcPos++];
            }
            if (work->count > 0) {
                goto suspend;
            }
            continue;
    case 2:
        fill:
            work->state = 2;
            if (len <= 0) {
                goto suspend;
            }
            func_0010DF10(work->dst + work->outPos, work->value, work->count);
            work->outPos += work->count;
            work->count = 0;
        }
    }
    return work->outPos;
suspend:
    return -work->outPos;
}

/* from work/b027/func_0010D8F8.c */
/* Decompresses up to `avail` input bytes; returns the output size when done, or minus the bytes written so far. */
s32 func_0010D8F8(LzWork *w, u8 *src, s32 avail)
{
    u16 code;
    s32 n;

top:
    if (w->state == 0 && avail >= 25) {
        avail--;
        w->flags = src[w->srcPos++];
        for (w->bit = 0; w->bit < 8; w->bit++) {
            if (!((w->flags >> w->bit) & 1)) {
                avail--;
                w->dst[w->dstPos++] = src[w->srcPos++];
            } else {
                avail -= 2;
                code = src[w->srcPos++];
                code |= src[w->srcPos++] << 8;
                w->code = code;
                switch (w->code & 0xF) {
                case 0:
                    w->count = src[w->srcPos++] + 16;
                    w->dist = w->code >> 4;
                    avail--;
                    while (w->count > 0) {
                        *(w->dst + w->dstPos) = *(w->dst + w->dstPos - w->dist);
                        w->dstPos++;
                        w->count--;
                    }
                    break;
                case 1:
                    w->count = ((w->code >> 4) & 0xF) + 3;
                    func_0010DF10(w->dst + w->dstPos, w->code >> 8, w->count);
                    w->dstPos += w->count;
                    w->count = 0;
                    break;
                case 2:
                    w->state = 7;
                    w->count = (w->code >> 4) + 18;
                    if (avail < w->count + (8 - w->bit) * 3) {
                        goto dispatch;
                    }
                    while (w->count != 0) {
                        avail--;
                        w->dst[w->dstPos++] = src[w->srcPos++];
                        w->count--;
                    }
                    break;
                default:
                    w->count = w->code & 0xF;
                    w->dist = w->code >> 4;
                    while (w->count > 0) {
                        *(w->dst + w->dstPos) = *(w->dst + w->dstPos - w->dist);
                        w->dstPos++;
                        w->count--;
                    }
                    break;
                }
            }
            if (w->dstPos >= w->dstSize) {
                return w->dstPos;
            }
        }
        w->bit = 0;
        w->state = 0;
        goto top;
    }
dispatch:
    switch (w->state) {
    case 0:
    default:
        w->state = 0;
        if (avail <= 0) {
            goto suspend;
        }
        avail--;
        w->flags = src[w->srcPos++];
    case 1:
    state1:
        w->state = 1;
        if (avail <= 0) {
            goto suspend;
        }
        if (!((w->flags >> w->bit) & 1)) {
    case 8:
            w->state = 8;
            avail--;
            w->dst[w->dstPos++] = src[w->srcPos++];
            break;
        }
    case 2:
        w->state = 2;
        if (avail <= 0) {
            goto suspend;
        }
        avail--;
        w->code = src[w->srcPos++];
    case 3:
        w->state = 3;
        if (avail <= 0) {
            goto suspend;
        }
        avail--;
        w->code |= src[w->srcPos++] << 8;
    case 4:
        w->state = 4;
        if (avail <= 0) {
            goto suspend;
        }
        switch (w->code & 0xF) {
        case 0:
            w->count = src[w->srcPos++] + 16;
            w->dist = w->code >> 4;
            while (w->count > 0) {
                *(w->dst + w->dstPos) = *(w->dst + w->dstPos - w->dist);
                w->dstPos++;
                w->count--;
            }
            break;
        case 1:
            w->count = ((w->code >> 4) & 0xF) + 3;
            func_0010DF10(w->dst + w->dstPos, w->code >> 8, w->count);
            w->dstPos += w->count;
            w->count = 0;
            break;
        case 2:
            w->state = 7;
            w->count = (w->code >> 4) + 18;
        state7:
            if (avail < w->count) {
                n = avail;
            } else {
                n = w->count;
            }
            w->count -= n;
            avail -= n;
            while (n != 0) {
                n--;
                w->dst[w->dstPos++] = src[w->srcPos++];
            }
            if (w->count > 0) {
                goto suspend;
            }
            break;
        default:
            w->count = w->code & 0xF;
            w->dist = w->code >> 4;
            while (w->count != 0) {
                *(w->dst + w->dstPos) = *(w->dst + w->dstPos - w->dist);
                w->dstPos++;
                w->count--;
            }
            break;
        }
        break;
    case 7:
        goto state7;
    }
    w->state = 0;
    w->bit++;
    if (w->dstPos >= w->dstSize) {
        return w->dstPos;
    }
    if (w->bit < 8) {
        goto state1;
    }
    w->bit = 0;
    goto top;
suspend:
    return -w->dstPos;
}

/* from work/b027/nonmatching/func_0010DF10.c */
/* Fills n bytes at dst with value (memset). */
void *func_0010DF10(void *dst, u8 value, s32 n)
{
    u8 *p = dst;

    while (n > 0) {
        *p = value;
        n--;
        p++;
    }
    return dst;
}

/* from work/b027/RND_Godo0.c */
/* Advances LCG stream 0 and returns its new value. */
u32 RND_Godo0(void)
{
    return D_00437DD0.lcg[0] = D_00437DD0.lcg[0] * 0x10DCD + 1;
}

/* from work/b027/func_0010DF60.c */
/* Advances LCG stream `stream` and returns its new value. */
s32 func_0010DF60(s32 stream)
{
    return D_00437DD0.lcg[stream] = D_00437DD0.lcg[stream] * D_003B3930[stream & 7] + 1;
}

/* from work/b027/func_0010DFA0.c */
/* Regenerates the 521-word lagged-Fibonacci table (x[i] ^= x[i-32]). */
void func_0010DFA0(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        D_00437DD0.table[i] ^= D_00437DD0.table[i + 489];
    }
    for (i = 32; i < 521; i++) {
        D_00437DD0.table[i] ^= D_00437DD0.table[i - 32];
    }
}

/* from work/b027/RND_M.c */
/* Returns the next word of the lagged-Fibonacci table, regenerating it when exhausted. */
u32 RND_M(void)
{
    if (++D_00437DD0.index >= 521) {
        func_0010DFA0();
        D_00437DD0.index = 0;
    }
    /* table[index], written relative to the start of the work area as the original does */
    return D_00437DD0.lcg[D_00437DD0.index + 16];
}

/* from work/b027/nonmatching/RND_Randomize.c */
/* Seeds the generator: fills the table from an LCG and reseeds the 15 LCG streams. */
void RND_Randomize(u32 seed)
{
    s32 i;
    s32 bit;
    u32 bits;

    for (i = 0; i < 17; i++) {
        for (bit = 0; bit < 32; bit++) {
            seed = seed * 0x5D588B65 + 1;
            bits = (bits << 1) | (seed >> 31);
        }
        D_00437DD0.table[i] = bits;
    }
    D_00437DD0.table[16] = (D_00437DD0.table[16] & 0xFF800000)
                         | ((D_00437DD0.table[15] & 0x7FFFFF) ^ (D_00437DD0.table[0] >> 9));
    for (i = 17; i < 521; i++) {
        D_00437DD0.table[i] = (D_00437DD0.table[i - 17] << 23) ^ (D_00437DD0.table[i - 16] >> 9)
                            ^ D_00437DD0.table[i - 1];
    }
    func_0010DFA0();
    D_00437DD0.index = 0;
    for (i = 0; i < 15; i++) {
        D_00437DD0.lcg[i] = RND_M();
    }
}

/* from work/b027/RND_Get.c */
/* Returns a random number from LCG stream `stream`, or from the main table for stream >= 15. */
s32 RND_Get(s32 stream)
{
    if (stream < 15) {
        return func_0010DF60(stream);
    }
    return RND_M();
}

/* from work/b027/RND_GetBuf.c */
/* Returns the generator state buffer and its size (for saving). */
s32 RND_GetBuf(void **buf)
{
    *buf = &D_00437DD0;
    return sizeof(RndWork);
}

/* from work/b027/main.c */
/* Program entry: runs constructors, initializes the game and enters the main loop. */
int main(void)
{
    func_0010E1F8();
    func_0010E618();
    return 0;
}

/* from work/b028/func_0010E1F8.c */
/* Program start-up: clears system state, reboots the IOP and loads its modules, opens the pads and initializes all subsystems. */
void func_0010E1F8(void)
{
    B3dSystemConfig config;
    s32 port;
    s32 i;

    D_00442CC0 = 0;
    D_00442CC4 = 0;
    D_00442CCC = 0;
    D_00442CC8 = 1;
    D_00442CD6 = 0;
    D_00442CD4 = 0;
    D_00442CD0 = 0;
    D_00442CD7 = 0;
    D_00442CD8 = 0;
    D_00442CD9 = 0;
    for (port = 0; port < 2; port++) {
        for (i = 0; i < 4; i++) {
            D_00438640[port][i] = 0;
            D_00438660[port][i] = 0;
        }
    }
    sceSifInitRpc(0);
    sceCdInit(0);
    sceCdMmode(2);
    while (!sceSifRebootIop("cdrom0:\\IOP\\IOPRP280.IMG;1"));
    while (!sceSifSyncIop());
    sceSifInitRpc(0);
    sceFsReset();
    sceSifLoadFileReset();
    sceSifInitIopHeap();
    sceCdInit(0);
    sceCdMmode(2);
    func_0010F4F0("cdrom0:\\IOP\\SIO2MAN.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\PADMAN.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\MCMAN.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\MCSERV.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\LIBSD.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\SDRDRV.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\MODHSYN.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\MODMIDI.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\MODMSIN.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\CDVDSTM.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\CRI_ADXI.IRX;1", "spucore=1");
    func_0010F4F0("cdrom0:\\IOP\\RPGSND.IRX;1", "");
    scePadInit(0);
    scePadPortOpen(0, 0, D_004386C0[0]);
    scePadPortOpen(1, 0, D_004386C0[1]);
    SYS_InitTask();
    FIFO_Init((u8 *)0x780000, 0x9DD000);
    func_0010F930();
    MC_Init();
    SNDDRV_Init(0);
    DISC_SysInit(D_00285E10);
    DISC_SoundInit();
    DISC_SetChannel(0);
    MOVIE_InitSystem();
    config.unk0 = 0xD;
    config.unk4 = 0x119;
    config.unk8 = 0x67;
    config.unkC = 0;
    config.unk10 = 0xB5;
    config.unk14 = 0x15A;
    config.unk18 = 0x12;
    config.unk1C = 0x19;
    config.unk20 = 0x729;
    config.unk24 = 0x32;
    config.unk2C = 0x100;
    config.unk28 = 6;
    B3D_GetWorkSize(&config);
    B3D_InitSystem((void *)0x728000, &config, 0x4C, 0x100000);
    FSF_Init();
    SYS_InitDLL();
    *SYS_RgstTask(GAME_Main, 0x40, 0xFF)->state = 0;
    AddIntcHandler(2, func_0010F800, 0);
    EnableIntc(2);
}

/* from work/b028/func_0010E540.c */
/* Boot-time init: task system, FIFO, movie, 3D, fonts, disc, then registers the main game task. */
void func_0010E540(void)
{
    B3dSystemConfig config;

    SYS_InitTask();
    FIFO_Init(0x780000, 0x9DD000);
    MOVIE_InitSystem();
    config.unk0 = 0xD;
    config.unk4 = 0x119;
    config.unk8 = 0x67;
    config.unkC = 0;
    config.unk10 = 0xB5;
    config.unk14 = 0x15A;
    config.unk18 = 0x12;
    config.unk1C = 0x19;
    config.unk20 = 0x729;
    config.unk24 = 0x32;
    config.unk2C = 0x100;
    config.unk28 = 6;
    B3D_InitSystem((void *)0x728000, &config, 0x4C, 0x100000);
    FSF_Init();
    DISC_SetChannel(0);
    *SYS_RgstTask(GAME_Main, 0x40, 0xFF)->state = 0;
}

/* from work/b028/func_0010E618.c */
/* Main loop: runs all subsystems each frame and handles the soft-reset pad combo (shut down and reinitialize). */
void func_0010E618(void)
{
    s32 result;
    s32 next;  /* state to switch to */

    for (;;) {
        switch (D_00442CD4) {
        case 0:
            func_0010FE60();
            ADXM_ExecMain();
            func_0010E7B8(0);
            func_0010E7B8(1);
            SNDDRV_Main();
            DISC_Main();
            FSF_Man();
            func_0010F1F8();
            SYS_DLLMain();
            MOVIE_Main();
            B3D_Main();
            B3D_ShowRaster();
            if ((sys_pad[0] & 0x90F) == 0x90F) {
                if (D_00442CD8 == 1 && D_00442CD7 == 0) {
                    D_00442CD7 = 1;
                    D_00442CD4 = 1;
                }
            } else {
                D_00442CD7 = 0;
            }
            break;
        case 1:
            SYS_EndDLL();
            next = 3;
            D_00442CD4 = next;
            break;
        case 3:
            if (SNDDRVN_Reset() == 1) {
                next = 4;
                D_00442CD4 = next;
            }
            break;
        case 4:
            DISC_Main();
            ADXM_ExecMain();
            result = DISC_Reset();
            if (result == 1) {
                SND_Reset();
                MOVIE_TermSystem();
                FSF_Exit();
                B3D_TermSystem();
                func_0010E540();
                D_00442CD8 = 0;
                D_00442CD9 = result;
                D_00442CD4 = 0;
            }
            break;
        }
    }
}

/* from work/b029/func_0010E7B8.c */
/* Reads one controller port: buttons, trigger/repeat masks, normalized analog sticks, and DualShock mode setup on port 0. */
void func_0010E7B8(s32 port)
{
    u8 *rdata;
    s32 i;
    s32 bit;
    f32 lx, ly, rx, ry;
    f32 len;
    double a, b; /* |y| and |x| (then |major axis|) in double precision */

    rdata = D_004388C0[port];
    if (scePadRead(port, 0, rdata) == 0 || rdata[0] == 0xFF) {
        sys_pad[port] = 0;
        sys_padTrig[port] = 0;
        sys_padRepeat[port] = 0;
        sys_padTrig2[port] = 0;
        sys_padRepeat2[port] = 0;
        sys_padL3X[port] = 0;
        sys_padL3Y[port] = 0;
        sys_padR3X[port] = 0;
        sys_padR3Y[port] = 0;
        if (port == 0) {
            D_00442CD6 = 0;
        }
        return;
    }

    sys_pad[port] = ~((D_004388C0[port][2] << 8) | D_004388C0[port][3]);
    sys_padTrig2[port] = sys_pad[port] & ~D_00438680[port];
    sys_padRepeat2[port] = 0;
    for (i = 0, bit = 0x1000; i < 4; bit <<= 1, i++) {
        if (sys_padTrig2[port] & bit) {
            sys_padRepeat2[port] |= bit;
            D_00438660[port][i] = 30;
        } else if (sys_pad[port] & bit) {
            D_00438660[port][i] -= D_00442CCC;
            if (D_00438660[port][i] <= 0) {
                sys_padRepeat2[port] |= bit;
                D_00438660[port][i] = 5;
            }
        }
    }

    if ((D_004388C0[port][1] >> 4) == 7) {
        ly = D_004388C0[port][7] - 128.0f;
        lx = D_004388C0[port][6] - 128.0f;
        rx = D_004388C0[port][4] - 128.0f;
        ry = D_004388C0[port][5] - 128.0f;
        if (ly != 0.0f) {
            a = ly;
            if (a < 0) a = -a;
            b = lx;
            if (b < 0) b = -b;
            if (a / b >= 1.0) {
                len = sqrt(lx * 16384.0f * lx + ly * 16384.0f * ly);
                b = ly;
                if (b < 0) b = -b;
            } else {
                len = sqrt(lx * 16384.0f * lx + ly * 16384.0f * ly);
                b = lx;
                if (b < 0) b = -b;
            }
            len = b * 128.0 / len;
            lx *= len;
            ly *= len;
        }
        if (ry != 0.0f) {
            a = ry;
            if (a < 0) a = -a;
            b = rx;
            if (b < 0) b = -b;
            if (a / b >= 1.0) {
                len = sqrt(rx * 16384.0f * rx + ry * 16384.0f * ry);
                b = ry;
                if (b < 0) b = -b;
            } else {
                len = sqrt(rx * 16384.0f * rx + ry * 16384.0f * ry);
                b = rx;
                if (b < 0) b = -b;
            }
            len = b * 128.0 / len;
            rx *= len;
            ry *= len;
        }
        if (lx * lx + ly * ly <= 2738.0f) {
            lx = ly = 0.0f;
        }
        if (rx * rx + ry * ry <= 2738.0f) {
            rx = ry = 0.0f;
        }
        sys_padL3X[port] = lx;
        sys_padL3Y[port] = ly;
        sys_padR3X[port] = rx;
        sys_padR3Y[port] = ry;
        if (sys_padL3X[port] < -52.3259f) {
            if (!(sys_pad[port] & 0x2000)) {
                sys_pad[port] |= 0x8000;
            }
        } else if (sys_padL3X[port] > 52.3259f) {
            if (!(sys_pad[port] & 0x8000)) {
                sys_pad[port] |= 0x2000;
            }
        }
        if (sys_padL3Y[port] < -52.3259f) {
            if (!(sys_pad[port] & 0x4000)) {
                sys_pad[port] |= 0x1000;
            }
        } else if (sys_padL3Y[port] > 52.3259f) {
            if (!(sys_pad[port] & 0x1000)) {
                sys_pad[port] |= 0x4000;
            }
        }
    } else {
        sys_padL3X[port] = 0;
        sys_padL3Y[port] = 0;
        sys_padR3X[port] = 0;
        sys_padR3Y[port] = 0;
    }

    sys_padTrig[port] = sys_pad[port] & ~D_00438680[port];
    sys_padRepeat[port] = 0;
    for (i = 0, bit = 0x1000; i < 4; bit <<= 1, i++) {
        if (sys_padTrig[port] & bit) {
            sys_padRepeat[port] |= bit;
            D_00438640[port][i] = 30;
        } else if (sys_pad[port] & bit) {
            D_00438640[port][i] -= D_00442CCC;
            if (D_00438640[port][i] <= 0) {
                sys_padRepeat[port] |= bit;
                D_00438640[port][i] = 5;
            }
        }
    }
    D_00438680[port] = sys_pad[port];

    if (port == 0) {
        switch (D_00442CD6) {
        case 0:
            if (scePadInfoMode(0, 0, 1, 0) == 4) {
                D_00442CD6 = 1;
            }
            break;
        case 1:
            if (scePadInfoMode(0, 0, 2, 0) != 0) {
                if (scePadSetMainMode(0, 0, 1, 3) == 1) {
                    D_00442CD6 = 2;
                }
            }
            break;
        case 2:
            if (scePadGetReqState(0, 0) == 1) {
                D_00442CD6 = 0;
            }
            if (scePadGetReqState(0, 0) == 0) {
                D_00442CD6 = 0xFF;
            }
            break;
        }
    }
}

/* from work/b029/SYS_IsReset.c */
/* Returns the soft-reset request flag. */
u8 SYS_IsReset(void)
{
    return D_00442CD9;
}

/* from work/b029/SYS_SetValResetKyokaFlag.c */
/* Sets the flag that permits (kyoka) a soft reset. */
void SYS_SetValResetKyokaFlag(u8 allow)
{
    D_00442CD8 = allow;
}

/* from work/b029/SYS_VsyncWakeUp.c */
/* Sets the vsync wake-up interval value. */
void SYS_VsyncWakeUp(s32 val)
{
    D_00442CC8 = val;
}

/* from work/b029/SYS_GetVsyncVal.c */
/* Returns the vsync wake-up interval value. */
s32 SYS_GetVsyncVal(void)
{
    return D_00442CC8;
}

/* from work/b029/SYS_GetVsyncCnt.c */
/* Returns the vsync counter (incremented by the vsync handler). */
s32 SYS_GetVsyncCnt(void)
{
    return D_00442CC0;
}

/* from work/b030/nonmatching/SYS_InitTask.c */
/* Resets the task system: empty run list, all task slots on the free list, fresh task heap. */
void SYS_InitTask(void)
{
    s32 i;

    D_00438BF8 = 0;
    D_00438BF0 = 0;
    D_00438BF4 = D_00438900;
    for (i = 0; i < 45; i++) {
        D_00438900[i].next = &D_00438900[i + 1];
        D_00438900[i].func = 0;
    }
    D_00438900[45].func = 0;
    D_00438900[45].next = 0;
    func_0010F538();
}

/* from work/b030/nonmatching/func_0010F1F8.c */
/* Runs every registered task once per frame (tasks registered meanwhile run in extra passes),
 * compacting the task heap after each one. */
void func_0010F1F8(void)
{
    SysTask *list[46];
    SysTask *task;
    s32 count;
    s32 i;

    if (D_00438BF0 == 0) {
        return;
    }
    D_00438BF8 = 0;
    count = 0;
    for (task = D_00438BF0; task != 0; task = task->next) {
        task->status = 0;
        list[count++] = task;
    }
    for (;;) {
        for (i = 0; i < count; i++) {
            task = list[i];
            if (task->func != 0 && task->status == 0) {
                task->func((Task *)task);
                if (task->status == 0) {
                    task->status = 1;
                }
                func_0010F6A0();
                func_0010F7B8();
            }
        }
        if (D_00438BF8 == 0) {
            break;
        }
        D_00438BF8 = 0;
        count = 0;
        for (task = D_00438BF0; task != 0; task = task->next) {
            if (task->status == 2) {
                list[count++] = task;
                task->status = 0;
            }
        }
    }
}

/* from work/b030/SYS_RgstTask.c */
/* Takes a free task slot, gives it a work buffer of `size` bytes and links it into the run list
 * sorted by priority (higher first). */
Task *SYS_RgstTask(void (*func)(Task *task), s32 size, s32 priority)
{
    SysTask *task;
    SysTask *cur;
    SysTask *prev;
    s32 linked;
    u16 prio = priority;

    if (D_00438BF4 == 0) {
        PS2_SysError2("SYS_RGSTTASK::TASK RGST OVER");
    }
    task = D_00438BF4;
    D_00438BF4 = task->next;
    task->state = func_0010F580(task, size);
    if (task->state == 0) {
        PS2_SysError3("SYS_RGSTTASK::TASK BUFFER OVER", size, 0, 0, 0);
    }
    task->priority = prio;
    task->func = func;
    task->status = 2;
    if (D_00438BF0 == 0) {
        D_00438BF0 = task;
        task->next = 0;
    } else {
        linked = 0;
        prev = 0;
        for (cur = D_00438BF0; cur != 0; prev = cur, cur = cur->next) {
            if (task->priority >= cur->priority) {
                task->next = cur;
                if (prev == 0) {
                    D_00438BF0 = task;
                } else {
                    prev->next = task;
                }
                linked = 1;
                break;
            }
        }
        if (!linked) {
            task->next = prev->next;
            prev->next = task;
        }
    }
    D_00438BF8 = 1;
    return (Task *)task;
}

/* from work/b030/nonmatching/SYS_DelTask.c */
/* Frees a task's work buffer, unlinks it from the run list and returns its slot to the free list. */
void SYS_DelTask(Task *task)
{
    SysTask *node = (SysTask *)task;
    SysTask *prev;
    SysTask *cur;

    func_0010F620(node->state);
    prev = 0;
    for (cur = D_00438BF0; cur != node; cur = cur->next) {
        prev = cur;
    }
    if (prev == 0) {
        D_00438BF0 = node->next;
    } else {
        prev->next = node->next;
    }
    node->func = 0;
    node->next = D_00438BF4;
    D_00438BF4 = node;
}

/* from work/b030/func_0010F4F0.c */
/* Loads an IOP module, retrying until it succeeds (the argument string is the path itself). */
void func_0010F4F0(const char *path, const char *args)
{
    while (sceSifLoadModule(path, strlen(args) + 1, args) < 0) {
    }
}

/* from work/b030/func_0010F538.c */
/* Initializes the task heap: a sentinel block plus one free 0x2000-byte block, linked in a ring. */
void func_0010F538(void)
{
    D_00438C00.prev = &D_00438BE0;
    D_00438C00.size = 0x2000;
    D_00438C00.next = &D_00438BE0;
    D_00438C00.owner = 0;
    D_00438BE0.size = 0x10;
    D_00438BE0.next = &D_00438C00;
    D_00438BE0.prev = &D_00438C00;
    D_00438BE0.owner = (void *)0xFFFFFFFF;
}

/* from work/b030/func_0010F580.c */
/* Allocates a task work buffer from the task heap (first fit, split when the rest is big enough). */
u8 *func_0010F580(SysTask *owner, s32 size)
{
    SysMemBlock *blk;
    SysMemBlock *rest;

    size = ((size + 3) & ~3) + sizeof(SysMemBlock);
    for (blk = D_00438BE0.next; blk != &D_00438BE0; blk = blk->next) {
        if (blk->owner == 0 && blk->size >= size) {
            if ((u32)(blk->size - size) >= 0x14) {
                rest = (SysMemBlock *)((u8 *)blk + size);
                rest->owner = 0;
                rest->size = blk->size - size;
                blk->size = size;
                blk->owner = owner;
                blk->next->prev = rest;
                rest->next = blk->next;
                rest->prev = blk;
                blk->next = rest;
            } else {
                blk->owner = owner;
            }
            return (u8 *)(blk + 1);
        }
    }
    return 0;
}

/* from work/b030/func_0010F620.c */
/* Frees a task work buffer, merging its block with free neighbours. */
void func_0010F620(u8 *buffer)
{
    SysMemBlock *blk = (SysMemBlock *)buffer - 1;
    SysMemBlock *next;

    if (blk->prev->owner == 0) {
        blk->prev->next = blk->next;
        blk->next->prev = blk->prev;
        blk->prev->size += blk->size;
        blk = blk->prev;
    }
    next = blk->next;
    if (next->owner == 0) {
        blk->size += next->size;
        next->next->prev = blk;
        blk->next = blk->next->next;
    }
    blk->owner = 0;
}

/* from work/b030/func_0010F6A0.c */
/* Compacts the task heap: slides used blocks down over free ones and leaves one free block at the end. */
void func_0010F6A0(void)
{
    SysMemBlock *last = &D_00438BE0;
    SysMemBlock *blk;
    SysMemBlock *next;
    SysMemBlock *dst;
    s32 used = 0;
    s32 gap = 0;
    s32 size;
    s32 len;

    for (blk = D_00438BE0.next; blk != &D_00438BE0; ) {
        if (blk->owner != 0) {
            if (gap != 0) {
                dst = (SysMemBlock *)((u8 *)blk - gap);
                next = blk->next;
                memmove(dst, blk, blk->size);
                len = dst->size;
                dst->prev = last;
                dst->next = (SysMemBlock *)((u8 *)dst + len);
                last = dst;
                used += len;
                size = len;
                blk = next;
            } else {
                last = blk;
                used += blk->size;
                size = blk->size;
                blk = blk->next;
            }
        } else {
            gap += blk->size;
            blk = blk->next;
        }
    }
    if (used != 0 && used != 0x2000) {
        blk = (SysMemBlock *)((u8 *)&D_00438C00 + used);
        blk->next = &D_00438BE0;
        blk->prev = (SysMemBlock *)((u8 *)blk - size);
        blk->size = 0x2000 - used;
        blk->owner = 0;
        D_00438BE0.prev = blk;
    }
}

/* from work/b030/func_0010F7B8.c */
/* After compaction, points each owning task's state at its (possibly moved) work buffer. */
void func_0010F7B8(void)
{
    SysMemBlock *blk;

    for (blk = D_00438BE0.next; blk != &D_00438BE0 && blk->owner != 0; blk = blk->next) {
        ((SysTask *)blk->owner)->state = (u8 *)(blk + 1);
    }
}

INCLUDE_ASM("asm/nonmatchings/game", func_0010F800);

/* from work/b030/nonmatching/PS2_SysError.c */
/* Fatal error: hang forever. */
void PS2_SysError(const char *msg)
{
    for (;;) {
    }
}

/* from work/b031/nonmatching/PS2_SysError2.c */
/* Fatal error trap (variadic): hangs forever. */
void PS2_SysError2(const char *fmt, ...)
{
    for (;;)
        ;
}

/* from work/b031/nonmatching/PS2_SysError3.c */
/* Fatal error trap: hangs forever. */
void PS2_SysError3(const char *message, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    for (;;)
        ;
}

/* from work/b031/nonmatching/func_0010F930.c */
/* Marks every thread slot as free. */
void func_0010F930(void)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        D_00442C00[i].threadId = -1;
    }
}

/* from work/b031/nonmatching/SYS_ThreadCreate.c */
/* Creates and starts a thread in a free slot, with a 4KB stack and a wake-up semaphore; returns its id. */
s32 SYS_ThreadCreate(void *entry, s32 priority, s32 interval, void *arg)
{
    SysThreadParam thread;
    DiscSemaParam sema;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_00442C00[i].threadId == -1) {
            break;
        }
    }
    if (i == 8) {
        PS2_SysError2(D_003B3B60);
    }
    thread.entry = entry;
    thread.stack = D_0043AC00[i];
    thread.initPriority = priority;
    thread.stackSize = 0x1000;
    thread.gpReg = _gp;
    D_00442C00[i].interval = interval;
    D_00442C00[i].countdown = interval;
    D_00442C00[i].runCnt = 0;
    sema.maxCount = 1;
    D_00442C00[i].signaled = 0;
    sema.initCount = 0;
    D_00442C00[i].semaId = CreateSema(&sema);
    D_00442C00[i].threadId = CreateThread(&thread);
    StartThread(D_00442C00[i].threadId, arg);
    return D_00442C00[i].threadId;
}

/* from work/b031/SYS_ThreadSleep.c */
/* Blocks the calling thread on its slot's semaphore. */
void SYS_ThreadSleep(void)
{
    s32 id;
    s32 i;

    id = GetThreadId();
    for (i = 0; i < 8; i++) {
        if (id == D_00442C00[i].threadId) {
            WaitSema(D_00442C00[i].semaId);
        }
    }
}

/* from work/b031/SYS_ThreadExitDelete.c */
/* Frees the calling thread's slot and exits/deletes the thread. */
void SYS_ThreadExitDelete(void)
{
    s32 id;
    s32 i;

    id = GetThreadId();
    for (i = 0; i < 8; i++) {
        if (id == D_00442C00[i].threadId) {
            D_00442C00[i].threadId = -1;
            DeleteSema(D_00442C00[i].semaId);
        }
    }
    ExitDeleteThread();
}

/* from work/b031/SYS_ThreadTerminateDelete.c */
/* Frees the slot of the given thread and terminates/deletes it. */
void SYS_ThreadTerminateDelete(s32 threadId)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (threadId == D_00442C00[i].threadId) {
            D_00442C00[i].threadId = -1;
            DeleteSema(D_00442C00[i].semaId);
            TerminateThread(threadId);
            DeleteThread(threadId);
        }
    }
}

/* from work/b031/nonmatching/SYS_GetRunCnt.c */
/* Returns and clears the run counter of the calling thread's slot. */
s32 SYS_GetRunCnt(void)
{
    s32 id;
    s32 i;
    s32 count;

    id = GetThreadId();
    for (i = 0; i < 8; i++) {
        if (id == D_00442C00[i].threadId) {
            break;
        }
    }
    DIntr();
    count = D_00442C00[i].runCnt;
    D_00442C00[i].runCnt = 0;
    EIntr();
    return count;
}

/* from work/b031/func_0010FCC0.c */
/* Interrupt handler: once every unthrottled (interval 0) thread is waiting, wakes them all. */
void func_0010FCC0(void)
{
    DiscSemaParam status;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_00442C00[i].threadId == -1 || D_00442C00[i].interval != 0) {
            continue;
        }
        iReferSemaStatus(D_00442C00[i].semaId, &status);
        if (status.numWaitThreads == 0) {
            break;
        }
    }
    if (i == 8) {
        for (i = 0; i < 8; i++) {
            if (D_00442C00[i].threadId != -1 && D_00442C00[i].interval == 0) {
                iSignalSema(D_00442C00[i].semaId);
            }
        }
    }
}

/* from work/b031/func_0010FD90.c */
/* Interrupt handler: counts down each interval thread and wakes it when its interval elapses. */
void func_0010FD90(void)
{
    DiscSemaParam status;
    SysThreadSlot *slot;
    s32 i;

    for (i = 0; i < 8; i++) {
        slot = &D_00442C00[i];
        if (slot->threadId != -1 && slot->interval != 0) {
            if (slot->countdown > 0) {
                slot->countdown--;
            }
            if (slot->countdown == 0) {
                slot->countdown = slot->interval;
                slot->runCnt++;
                iReferSemaStatus(slot->semaId, &status);
                if (slot->signaled == 0 || status.numWaitThreads != 0) {
                    slot->signaled = 1;
                    iSignalSema(slot->semaId);
                }
            }
        }
    }
}

/* from work/b031/func_0010FE60.c */
/* Waits one vsync, then enough more vsyncs to reach the requested frame count. */
void func_0010FE60(void)
{
    s32 i;

    MOVIE_VSyncWait();
    for (i = 0; i < D_00442CC8 - D_00442CD0; i++) {
        MOVIE_VSyncWait();
    }
    D_00442CD0 = 0;
}

/* from work/b031/nonmatching/SNDDRV_Init.c */
/* Resets the sound driver's handle tables and initializes the sound library. */
s32 SNDDRV_Init(s32 mode)
{
    SndDrvSlot *slot;
    s32 i;

    for (i = 0; i < 34; i++) {
        D_00442D00[i] = 0xFFFF;
    }
    slot = D_00442D48;
    for (i = 0; i < 5; i++) {
        slot->unk0 = 0xFFFF;
        slot->unk2 = 0xFFFF;
        slot->unk4 = 0;
        slot++;
    }
    D_00442D44 = 0;
    return SND_Init(mode);
}

/* from work/b032/SNDDRV_Main.c */
/* Per-frame sound driver update: runs the driver sub-steps, then the SE/sound core. */
void SNDDRV_Main(void)
{
    func_001110A8();
    func_00111250();
    func_001112F8();
    func_00111380();
    SND_Main();
}

/* from work/b032/SNDDRV_RegistSndData_SYS.c */
/* Registers the data of a system sound: a streamed BGM file or the system HD/BD bank. */
s32 SNDDRV_RegistSndData_SYS(u16 id)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0) {
        handle = DISC_RegistBGM(sndFileTbl[id]);
        if (handle < 0) {
            return -1;
        }
    } else if (family == 1) {
        return -2;
    } else if (family == 2) {
        handle = SND_RegistHDBD_SYS(0);
        if (handle < 0) {
            return -1;
        }
        handle += 0x13E;
    } else {
        return -2;
    }
    return func_00110F30(id, handle);
}

/* from work/b032/SNDDRV_RegistSndData_USR.c */
/* Registers the data of a user sound: a streamed SE file or a user HD/BD bank. */
s32 SNDDRV_RegistSndData_USR(u16 id, u32 addr, u32 bd)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 1) {
        handle = DISC_RegistSE(sndFileTbl[id], addr ? addr : 0xFFFFFFFF);
        if (handle < 0) {
            return -1;
        }
        handle += 0x8B;
    } else if (family == 2) {
        handle = SND_RegistHDBD_USR(addr, bd);
        if (handle < 0) {
            return -1;
        }
        handle += 0xFC;
    } else {
        return -2;
    }
    return func_00110F30(id, handle);
}

/* from work/b032/SNDDRV_RegistEndChk.c */
/* Checks whether loading of a registered sound has finished (1 done, 0 busy, -1 error). */
s32 SNDDRV_RegistEndChk(u16 id)
{
    s32 handle;
    s32 family;
    s32 stat;

    handle = func_00110FC0(id);
    if (handle < 0) {
        return -1;
    }
    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        stat = DISC_GetStreamStat(handle);
        if (stat == 2) {
            return 1;
        }
        if (stat == 8) {
            return -1;
        }
        return 0;
    } else if (family == 2) {
        return SND_RegistEndChk(handle);
    }
    return -1;
}

/* from work/b032/SNDDRV_DelSndData.c */
/* Releases the data registered for a sound (streamed SE data or an HD/BD bank). */
s32 SNDDRV_DelSndData(u16 id)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0) {
        return 0;
    } else if (family == 1) {
        DISC_DelSeData(id);
        return 0;
    } else if (family == 2) {
        handle = func_00110FC0(id);
        if (func_00111040(id) > 0) {
            return -1;
        }
        SND_DeleteHDBD(handle);
        return 0;
    }
    return -1;
}

/* from work/b032/nonmatching/SNDDRV_StartSound.c */
/* NONMATCHING: the C output is identical to the original except the R5900 short-loop padding of the
 * hang loop(s) `for (;;) {}` (six here): the original has 4 nops before `b .`, this toolchain's
 * Ps2EeAs pads each such loop with 5 nops, so the function grows and the branch offsets around the
 * loops differ (same issue as work/b021/nonmatching/DISC_GetVol.c). Not fixable from C.
 * b032 retry: probed Ps2EeAs 1.9.25 directly with hand-written .s (work/b032/scratch/v.s): any
 * backward b/beq/bne loop is padded to 6 instructions before the branch, whatever the body
 * (real ops, explicit nops, .set noreorder, filled delay slot, .p2align nops inside the loop all
 * count toward the 6); the original's assembler stopped at 5. Only a `j` escapes the padding, and
 * gcc never emits `j` for a local loop. So no C shape can reproduce the 4-nop loops. */
/* Starts a sound: streamed BGM/stream (registering the BGM first if needed) or a sound effect. */
s32 SNDDRV_StartSound(u16 id)
{
    s32 family;
    s32 handle;
    s32 seNo;
    s32 voice;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0) {
        handle = func_00110FC0(id);
        if (handle >= 0) {
            if (DISC_StreamStartBGM(handle) != 0) {
                return 0;
            }
            for (;;) {
            }
        }
        handle = DISC_RegistBGM(sndFileTbl[id]);
        if (handle < 0) {
            return -1;
        }
        if (DISC_StreamStartBGM(handle) != 0) {
            if (func_00110F30(id, handle) == 0) {
                return 0;
            }
            for (;;) {
            }
        }
        for (;;) {
        }
    } else if (family == 1) {
        handle = func_00110FC0(id);
        if (handle >= 0) {
            if (DISC_StreamStartBGM(handle) != 0) {
                return 0;
            }
            for (;;) {
            }
        }
        for (;;) {
        }
    } else if (family == 2) {
        if (func_00111098() == 0) {
            return -1;
        }
        seNo = id - 0xFC;
        voice = SND_StartSE(seNo, seNo);
        if (voice >= 0 && func_00110F30(id, voice + 0x1CA) == 0) {
            return 0;
        }
        return -1;
    }
    return -1;
}

/* from work/b032/SNDDRV_GetStat.c */
/* Returns the play state of a sound (stream states are mapped to the driver's 0/1/2/4/5 codes). */
s32 SNDDRV_GetStat(u16 id)
{
    s32 handle;
    s32 family;

    handle = func_00110FC0(id);
    if (handle < 0) {
        return 0;
    }
    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        switch (DISC_GetStreamStat(handle)) {
        case 0:
            return 0;
        case 2:
        case 3:
            return 1;
        case 4:
        case 5:
            return 2;
        case 7:
            return 4;
        case 1:
        case 6:
        case 8:
            return 5;
        }
    } else if (family == 2) {
        return SND_GetStat(handle);
    }
    return 5;
}

/* from work/b032/SNDDRV_StopSound.c */
/* Stops a sound: streams fade out over 15 frames, sound effects stop at once. */
s32 SNDDRV_StopSound(u16 id)
{
    s32 handle;
    s32 family;
    s32 ret;

    handle = func_00110FC0(id);
    if (handle < 0) {
        return -1;
    }
    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        ret = DISC_StreamFadeOut(handle, 0xF, -0x12C, 1);
        return (ret < 0) ? -1 : 1;
    } else if (family == 2) {
        SND_StopSE(handle);
        return 0;
    }
    return -1;
}

/* from work/b032/nonmatching/SNDDRV_EndSound.c */
/* NONMATCHING: the C output is identical to the original except the R5900 short-loop padding of the
 * hang loop(s) `for (;;) {}` (one here): the original has 4 nops before `b .`, this toolchain's
 * Ps2EeAs pads each such loop with 5 nops, so the function grows and the branch offsets around the
 * loops differ (same issue as work/b021/nonmatching/DISC_GetVol.c). Not fixable from C.
 * b032 retry: probed Ps2EeAs 1.9.25 directly with hand-written .s (work/b032/scratch/v.s): any
 * backward b/beq/bne loop is padded to 6 instructions before the branch, whatever the body
 * (real ops, explicit nops, .set noreorder, filled delay slot, .p2align nops inside the loop all
 * count toward the 6); the original's assembler stopped at 5. Only a `j` escapes the padding, and
 * gcc never emits `j` for a local loop. So no C shape can reproduce the 4-nop loops. */
/* Ends a sound immediately and releases its stream slot (streams) or stops it (sound effects). */
s32 SNDDRV_EndSound(u16 id)
{
    s32 handle;
    s32 family;

    handle = func_00110FC0(id);
    if (handle < 0) {
        return -1;
    }
    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        if (DISC_StreamEnd(handle) >= 0) {
            return func_00111040(id);
        }
        for (;;) {
        }
    } else if (family == 2) {
        SND_StopSE(handle);
        return 0;
    }
    return -1;
}

/* from work/b032/SNDDRV_SetVolume.c */
/* Sets the volume (0..127) of a sound; stream volumes are converted to the stream's scale. */
s32 SNDDRV_SetVolume(u16 id, u32 vol)
{
    s32 handle;
    s32 family;

    if (vol >= 0x80) {
        return -1;
    }
    handle = func_00110FC0(id);
    if (handle < 0) {
        return -1;
    }
    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        return DISC_SetVol(handle, func_00111160(vol));
    }
    if (family == 2) {
        return SND_SetVolume(handle, vol);
    }
    return -1;
}

/* from work/b032/SNDDRV_GetVolume.c */
/* Returns the volume (0..127) of a sound: the live stream volume or the table volume. */
s32 SNDDRV_GetVolume(u16 id)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        handle = func_00110FC0(id);
        if (handle >= 0) {
            return func_001111E8(DISC_GetVol(handle));
        }
        return func_001111E8(DISC_GetVolumeTbl(handle));
    }
    return SND_GetVolumeTbl(id - 0xFC);
}

/* from work/b032/SNDDRV_GetFileId.c */
/* Returns the disc file id of a streamed sound, or -1 for sound effects. */
s32 SNDDRV_GetFileId(u16 id)
{
    if ((u32)SNDDRVN_GetPlayFml(id) < 2) {
        return sndFileTbl[id];
    }
    return -1;
}

/* from work/b033/SNDDRV_GetSoundNo.c */
/* Looks up the sound number whose file id equals dataId; -1 if none. */
s32 SNDDRV_GetSoundNo(u16 dataId)
{
    s32 i;

    for (i = 0; i < 0xFC; i++) {
        if (sndFileTbl[i] == dataId) {
            return i;
        }
    }
    return -1;
}

/* from work/b033/SNDDRV_StreamFade.c */
/* Fades streamed sound id from startVol to endVol (registering a BGM if needed). */
s32 SNDDRV_StreamFade(u16 id, s32 frames, s32 startVol, s32 endVol, s8 stop)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        if (endVol >= startVol) {
            handle = func_00110FC0(id);
            if (handle < 0) {
                if (family != 0) {
                    return -1;
                }
                handle = SNDDRV_RegistSndData_SYS(id);
                if (handle < 0) {
                    return -1;
                }
                func_00110F30(id, handle);
            }
            return DISC_StreamFadeIn(handle, frames, func_00111160(startVol), func_00111160(endVol));
        } else {
            handle = func_00110FC0(id);
            if (handle < 0) {
                return -1;
            }
            return DISC_StreamFadeOut(handle, frames, func_00111160(endVol), stop);
        }
    }
    return -1;
}

/* from work/b033/SNDDRV_FadeOut.c */
/* Fades out sound id: streams via DISC, SPU sounds via SND. */
s32 SNDDRV_FadeOut(u16 id, s32 frames)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        handle = func_00110FC0(id);
        if (handle < 0) {
            return -1;
        }
        return DISC_StreamFadeOut(handle, frames, -0x12C, 1);
    }
    if (family == 2) {
        return SND_FadeOut(frames);
    }
    return -1;
}

/* from work/b033/SNDDRV_Panpot.c */
/* Sets the pan of streamed sound id (streamed SEs are always centred). */
s32 SNDDRV_Panpot(u16 id, s32 arg1, s32 pan)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0) {
        handle = func_00110FC0(id);
        if (handle < 0) {
            return -1;
        }
        return DISC_SetPan(handle, arg1, pan);
    }
    if (family == 1) {
        handle = func_00110FC0(id);
        if (handle < 0) {
            return -1;
        }
        return DISC_SetPan(handle, arg1, 0);
    }
    return -1;
}

/* from work/b033/SNDDRV_ReadAdxData.c */
/* Reserves a free ADX preload slot (id, handle, state triples) for streamed SE id; 1 on success. */
s32 SNDDRV_ReadAdxData(u16 id)
{
    s32 family;
    s32 i;

    family = SNDDRVN_GetPlayFml(id);
    if (family != 0) {
        if (family == 2) {
            return -1;
        }
        if (family == 1) {
            for (i = 0; i < 5; i++) {
                if (((SndDrvSlotWords *)D_00442D48)->word[i * 3 + 2] == 0) {
                    ((SndDrvSlotWords *)D_00442D48)->word[i * 3] = id;
                    ((SndDrvSlotWords *)D_00442D48)->word[i * 3 + 1] = 0xFFFF;
                    ((SndDrvSlotWords *)D_00442D48)->word[i * 3 + 2] = 1;
                    return 1;
                }
            }
        }
    }
    return -1;
}

/* from work/b033/SNDDRV_ReadAdxDataEndChk.c */
/* Returns 1 when every ADX preload slot is either free (0) or finished loading (3). */
s32 SNDDRV_ReadAdxDataEndChk(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_00442D48[i].unk4 != 0 && D_00442D48[i].unk4 != 3) {
            return 0;
        }
    }
    return 1;
}

/* from work/b033/SNDDRV_DelAdxData_All.c */
/* Releases every occupied ADX preload slot. */
void SNDDRV_DelAdxData_All(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_00442D48[i].unk0 != 0xFFFF) {
            SNDDRV_DelAdxData(D_00442D48[i].unk0);
        }
    }
}

/* from work/b033/SNDDRV_DelAdxData.c */
/* Frees the ADX preload slot of sound id (stops it first if it is still playing). */
void SNDDRV_DelAdxData(u16 id)
{
    s32 i;
    s32 stat;
    s32 fifoId;
    s32 handle;

    for (i = 0; i < 5; i++) {
        if (((SndDrvSlotWords *)D_00442D48)->word[i * 3] == id) {
            stat = SNDDRV_GetStat(id);
            if (stat != 0 && stat != 4) {
                SNDDRV_StopSound(id);
                ((SndDrvSlotWords *)D_00442D48)->word[i * 3 + 2] = 4;
                return;
            }
            fifoId = DISC_GetFifoId(sndFileTbl[id]);
            if (FIFO_CheckID(fifoId, 0) == 1) {
                handle = FIFO_GetHandle(fifoId);
                if (FIFO_CheckIDLock(fifoId) > 0) {
                    FIFO_UnLockMemory(handle);
                }
                if (FIFO_CheckIDClose(fifoId) > 0) {
                    FIFO_OpenMemory(handle);
                }
            }
            ((SndDrvSlotWords *)D_00442D48)->word[i * 3] = 0xFFFF;
            ((SndDrvSlotWords *)D_00442D48)->word[i * 3 + 1] = 0xFFFF;
            ((SndDrvSlotWords *)D_00442D48)->word[i * 3 + 2] = 0;
            return;
        }
    }
}

/* from work/b033/SNDDRVN_GetPlayFml.c */
/* Classifies a sound id: 0 = BGM stream, 1 = streamed SE, 2 = SPU SE, -1 = invalid. */
s32 SNDDRVN_GetPlayFml(u16 id)
{
    if (id < 0x8B) {
        return 0;
    }
    if ((u32)(id - 0x8B) < 0x71) {
        return 1;
    }
    if ((u32)(id - 0xFC) < 0x43) {
        return 2;
    }
    return -1;
}

/* from work/b033/SNDDRV_GetHandle.c */
/* Returns the stream/voice handle registered for sound id. */
s32 SNDDRV_GetHandle(u16 id)
{
    return func_00110FC0(id);
}

/* from work/b033/SNDDRVN_StreamPause.c */
/* Pauses or resumes the stream playing sound id (streamed families only). */
s32 SNDDRVN_StreamPause(u16 id, s32 pause)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        handle = func_00110FC0(id);
        if (handle < 0) {
            return -1;
        }
        return DISC_StreamPause(handle, pause);
    }
    return -1;
}

/* from work/b033/SNDDRV_GetPlayTime.c */
/* Returns the play position of streamed sound id in frames (30/s), or -1. */
f32 SNDDRV_GetPlayTime(u16 id)
{
    s32 family;
    s32 handle;
    f32 time;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        handle = func_00110FC0(id);
        if (handle >= 0) {
            time = DISC_GetPlayTime(handle);
            if (time >= 0.0f) {
                return (time / 100.0f) * 30.0f;
            }
        }
    }
    return -1.0f;
}

/* from work/b034/SNDDRV_IsReadyPlayStart.c */
/* Returns whether the stream started for sound id is ready to play (-1 if it is not a stream). */
s32 SNDDRV_IsReadyPlayStart(u16 id)
{
    s32 handle;

    if ((u32)SNDDRVN_GetPlayFml(id) >= 2) {
        return -1;
    }
    handle = func_00110FC0(id);
    if (handle < 0) {
        return -1;
    }
    return DISC_IsReadyPlayStart(handle);
}

/* from work/b034/SNDDRV_AllStopADXSE.c */
/* Stops every ADX sound effect slot that is still playing. */
void SNDDRV_AllStopADXSE(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_00442D48[i].unk0 != 0xFFFF) {
            s32 stat = SNDDRV_GetStat(D_00442D48[i].unk0);
            if (stat != 0 && stat != 4) {
                SNDDRV_StopSound(D_00442D48[i].unk0);
            }
        }
    }
}

/* from work/b034/SNDDRV_EndChkAllStopADXSE.c */
/* Returns 1 once every ADX sound effect slot is idle or stopped, else 0. */
s32 SNDDRV_EndChkAllStopADXSE(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_00442D48[i].unk0 != 0xFFFF) {
            s32 stat = SNDDRV_GetStat(D_00442D48[i].unk0);
            if (stat != 0 && stat != 4) {
                return 0;
            }
        }
    }
    return 1;
}

/* from work/b034/nonmatching/SNDDRVN_Reset.c */
/* Clears the stream slot table and the ADX sound effect slots. */
s32 SNDDRVN_Reset(void)
{
    s32 i;
    SndAdxSeSlot *slot;
    u16 *words = (u16 *)D_00442D00;
    u16 none = 0xFFFF;

    for (i = 33; i >= 0; i--) {
        words[i] = none;
    }
    slot = D_00442D48;
    for (i = 0; i < 5; i++) {
        slot->id = 0xFFFF;
        slot->readId = 0xFFFF;
        slot->state = 0;
        slot++;
    }
    D_00442D44 = 0;
    return 1;
}

/* from work/b034/func_00110F30.c */
/* Registers a stream handle for sound id in the stream slot table (0 if registered or already there, -1 if full). */
s32 func_00110F30(u16 id, u16 handle)
{
    s32 i;

    for (i = 0; i < 17; i++) {
        if (((SndStreamSlot *)D_00442D00)[i].id == id) {
            return 0;
        }
    }
    for (i = 0; i < 17; i++) {
        if (((SndStreamSlot *)D_00442D00)[i].id == 0xFFFF) {
            ((SndStreamSlot *)D_00442D00)[i].id = id;
            ((SndStreamSlot *)D_00442D00)[i].handle = handle;
            D_00442D44++;
            return 0;
        }
    }
    return -1;
}

/* from work/b034/func_00110FC0.c */
/* Returns the stream handle registered for sound id, mapped to its channel range (-1 if none). */
s32 func_00110FC0(u16 id)
{
    s32 i;
    s32 handle;

    for (i = 0; i < 17; i++) {
        if (((SndStreamSlot *)D_00442D00)[i].id == id) {
            handle = ((SndStreamSlot *)D_00442D00)[i].handle;
            if (handle < 0x8B) {
                return handle;
            }
            if (handle < 0xFC) {
                return handle - 0x8B;
            }
            if (handle == 0x13E) {
                return 0;
            }
            if (handle < 0x1CA) {
                return handle - 0x13F;
            }
            return handle - 0x1CA;
        }
    }
    return -1;
}

/* from work/b034/func_00111040.c */
/* Removes sound id from the stream slot table (0 on success, -1 if it was not there). */
s32 func_00111040(u16 id)
{
    s32 i;

    for (i = 0; i < 17; i++) {
        if (((SndStreamSlot *)D_00442D00)[i].id == id) {
            ((SndStreamSlot *)D_00442D00)[i].id = 0xFFFF;
            ((SndStreamSlot *)D_00442D00)[i].handle = 0xFFFF;
            D_00442D44--;
            return 0;
        }
    }
    return -1;
}

/* from work/b034/func_00111098.c */
/* Returns whether the stream slot count is within the table size. */
s32 func_00111098(void)
{
    return (u32)D_00442D44 < 17;
}

/* from work/b034/func_001110A8.c */
/* Frees the stream slots of finished streams (status 4) in the low and high handle ranges. */
void func_001110A8(void)
{
    s32 i;

    if (D_00442D44 != 0) {
        for (i = 0; i < 17; i++) {
            if (((SndStreamSlot *)D_00442D00)[i].id != 0xFFFF) {
                u16 handle = ((SndStreamSlot *)D_00442D00)[i].handle;
                s32 id = ((SndStreamSlot *)D_00442D00)[i].id;
                if (handle < 0xFC || (u32)(handle - 0x1CA) < 0x13E) {
                    if (SNDDRV_GetStat(id) == 4) {
                        func_00111040(id);
                    }
                }
            }
        }
    }
}

/* from work/b034/func_00111160.c */
/* Converts a 0..127 volume to the stream attenuation (0 = -960, 127 = 0). */
s32 func_00111160(s32 volume)
{
    if (volume == 0) {
        return -960;
    }
    if (volume == 127) {
        return 0;
    }
    return (s32)((960.0 - volume * 7.6) * -1.0);
}

/* from work/b034/func_001111E8.c */
/* Converts a stream attenuation back to a 0..127 volume (-960 = 0, 0 = 127). */
s32 func_001111E8(s32 vol)
{
    if (vol == 0) {
        return 127;
    }
    if (vol == -960) {
        return 0;
    }
    return (s32)((vol + 960) / 7.6);
}

/* from work/b034/func_00111250.c */
/* Starts the disc read of every ADX sound effect slot waiting to load (state 1 -> 2). */
void func_00111250(void)
{
    s32 i;
    s32 readId;

    for (i = 0; i < 5; i++) {
        if (D_00442D48[i].unk4 == 1) {
            readId = _DISC_RegistReadFile(sndFileTbl[D_00442D48[i].unk0], 4, 0xFFFFFFFF);
            if (readId >= 0) {
                D_00442D48[i].unk2 = readId;
                D_00442D48[i].unk4 = 2;
            }
        }
    }
}

/* from work/b035/func_001112F8.c */
/* Marks sound slots whose disc read (state 2) has finished as loaded (state 3). */
void func_001112F8(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_00442D48[i].unk4 == 2 && DISC_ReadEndChk((s8)D_00442D48[i].unk2)) {
            D_00442D48[i].unk2 = 0xFFFF;
            D_00442D48[i].unk4 = 3;
        }
    }
}

/* from work/b035/func_00111380.c */
/* Releases the FIFO memory of sound slots being freed (state 4) once their sound has stopped, then resets them. */
void func_00111380(void)
{
    s32 i;
    s32 stat;
    s32 fifoId;
    s32 handle;
    u16 state;
    SndDrvSlot *slot = D_00442D48;

    for (i = 0; i < 5; i++, slot++) {
        state = slot->unk4;
        if (state == 4) {
            stat = SNDDRV_GetStat(slot->unk0);
            if (stat == 0 || stat == state) {
                fifoId = DISC_GetFifoId(sndFileTbl[slot->unk0]);
                if (FIFO_CheckID(fifoId, 0) == 1) {
                    handle = FIFO_GetHandle(fifoId);
                    if (FIFO_CheckIDLock(fifoId) > 0) {
                        FIFO_UnLockMemory(handle);
                    }
                    if (FIFO_CheckIDClose(fifoId) > 0) {
                        FIFO_OpenMemory(handle);
                    }
                    slot->unk0 = 0xFFFF;
                } else {
                    slot->unk0 = 0xFFFF;
                }
                slot->unk2 = 0xFFFF;
                slot->unk4 = 0;
            }
        }
    }
}

/* from work/b035/nonmatching/SND_ExecRPC.c */
/* Calls sound IOP RPC function `cmd` (bit 30: arg points to a 64-byte block, bit 31: wait for a reply word) and returns the reply word or 1. */
s32 SND_ExecRPC(SndRpcClient *client, u32 cmd, s32 arg)
{
    s32 replySize;

    if (sceSifCheckStatRpc(client) < 0) {
        return -1;
    }
    replySize = (cmd & 0x80000000) ? 0x40 : 0;
    if (cmd & 0x40000000) {
        if (sceSifCallRpc(client, cmd, 0, (void *)arg, 0x40, &client->unk40, replySize, 0, 0) < 0) {
            for (;;) {
            }
        }
    } else {
        client->unk40 = arg;
        if (sceSifCallRpc(client, cmd, 0, &client->unk40, 0x10, &client->unk40, replySize, 0, 0) < 0) {
            for (;;) {
            }
        }
    }
    if (replySize == 0) {
        return 1;
    }
    return client->unk40;
}

/* from work/b035/nonmatching/SND_GetNotenoStartPos.c */
/* Returns the start note number of the first program in an SCEI sound header (hangs on a bad header). */
u8 SND_GetNotenoStartPos(u8 *header)
{
    s32 *vers = (s32 *)(header + 0x10);
    u8 *prog = header + vers[5];
    u8 *entry;

    if (vers[0] != 0x53434549 || *(s32 *)(prog + 4) != 0x50726F67) {
        for (;;) {
        }
    }
    entry = header + vers[5] + *(s32 *)(prog + 0x10);
    return (entry + *(s32 *)entry)[2];
}

/* from work/b035/nonmatching/SND_BdTransToSPU2.c */
/* Sends a sound bank's BD (wave) data to SPU2 in 256 KB chunks through an IOP bounce buffer. */
/* Sends a sound bank's BD (wave) data to SPU2 in 256 KB chunks through an IOP bounce buffer. */
void SND_BdTransToSPU2(u8 *hd, SndBankInfo *bank, u8 *data)
{
    SndSifDmaData dma;
    SndBdTransParam param;
    s32 remain;
    s32 chunk;
    s32 size;
    s32 padded;
    u32 id;
    s32 spuAddr;

    if (*(s32 *)hd != 0x53434549 || *(s32 *)(hd + 4) != 0x48656164) {
        for (;;) {
        }
    }
    remain = *(s32 *)(hd + 0x10);
    spuAddr = D_00443080;
    D_00443080 = spuAddr + 0x10;
    bank->unk8 = spuAddr + 0x5020;
    while (remain != 0) {
        chunk = remain;
        if (remain > 0x3FFFF) {
            chunk = 0x40000;
        }
        padded = chunk + 0x40;
        size = padded - chunk % 0x40 % 0x40;
        param.iopAddr = sceSifAllocIopHeap(size);
        dma.data = (u32)data;
        dma.addr = (u32)param.iopAddr;
        dma.size = size;
        dma.mode = 0;
        do {
            FlushCache(0);
            id = sceSifSetDma(&dma, 1);
            while (sceSifDmaStat(id) >= 0) {
            }
        } while (id == 0);
        param.size = size;
        param.spuAddr = D_00443080 + 0x5010;
        FlushCache(0);
        if (D_0044308C == 0) {
            while (SND_ExecRPC(&D_00442FC0, 0xC0000010, (s32)&param) < 0) {
            }
        } else if (D_0044308C == 1) {
            while (SND_ExecRPC(&D_00442FC0, 0xC0000011, (s32)&param) < 0) {
            }
        }
        data += chunk;
        remain -= chunk;
        sceSifFreeIopHeap(param.iopAddr);
        param.iopAddr = 0;
        D_00443080 += chunk;
    }
}

/* from work/b035/nonmatching/SND_HdTransToIOP.c */
/* Allocates IOP memory for a sound HD header (its size padded up to 64 bytes), DMAs it there and records the IOP address. */
void SND_HdTransToIOP(u8 *hd, SndBankInfo *bank, u8 *data)
{
    SndSifDmaData dma;
    s32 hdSize = *(s32 *)(hd + 0xC);
    s32 size;
    void *iopMem;
    u32 id;

    size = hdSize + 0x40;
    size -= hdSize % 0x40 % 0x40;
    iopMem = sceSifAllocIopHeap(size);
    dma.data = (u32)data;
    dma.size = size;
    dma.addr = (u32)iopMem;
    dma.mode = 0;
    do {
        FlushCache(0);
        id = sceSifSetDma(&dma, 1);
        while (sceSifDmaStat(id) >= 0) {
        }
    } while (id == 0);
    bank->unk0 = (s32)iopMem;
}

/* from work/b035/nonmatching/SND_naizoReset.c */
/* Resets the IOP sound driver: issues RPC commands 1, 9, 5 and 2, retrying each until it is accepted. */
void SND_naizoReset(void)
{
    while (SND_ExecRPC(&D_00442FC0, 1, 0) < 0) {
    }
    while (SND_ExecRPC(&D_00442FC0, 9, 0) < 0) {
    }
    while (SND_ExecRPC(&D_00442FC0, 5, 0) < 0) {
    }
    while (SND_ExecRPC(&D_00442FC0, 2, 0) < 0) {
    }
}

/* from work/b035/SND_Init.c */
/* Initializes the sound system: binds the IOP sound RPC server, sets up the SPU2 volumes, the CSL context of
 * the MIDI stream input (sceMSIn) and the SE slots, and resets the driver state. `mode` (0 or 1) selects the
 * output mode.
 * Matching notes: sceSifInitRpc must be declared void (as in the SDK; with an s32 result $v0 counts as set by
 * the call and the two address registers after it swap). sceMSIn_Init takes the context only. The reply word
 * is stored inside the reply loops. The "slot = wait" in the delay loop is a real (dead) assignment of the
 * original: without a use of the counter the compiler turns the loop into a count-down. */
s32 SND_Init(u32 mode)
{
    s32 i;
    s32 wait;
    s32 slot;

    if (mode >= 2) {
        return -1;
    }
    D_0044308C = mode;
    sceSifInitRpc(0);
    D_00442FC0.serverId = 0x7073;
    for (;;) {
        if (sceSifBindRpc(&D_00442FC0, D_00442FC0.serverId, 0) < 0) {
            return -1;
        }
        if (D_00442FC0.serve != 0) {
            break;
        }
        for (wait = 0; wait < 1000; wait++) {
            slot = wait;
        }
    }
    sceSdRemoteInit();
    sceSdRemote(1, 0x8000, 0);
    for (i = 0; i < 2; i++) {
        if (i != mode) {
            sceSdRemote(1, 0x8010, i | 0x980, 0x3FFF);
            sceSdRemote(1, 0x8010, i | 0xA80, 0x3FFF);
        } else {
            sceSdRemote(1, 0x8010, i | 0x980, 0x3FFF);
            sceSdRemote(1, 0x8010, i | 0xA80, 0x3FFF);
        }
    }
    sceSdRemote(1, 0x8010, 0xD81, 0x7FFF);
    sceSdRemote(1, 0x8010, 0xE81, 0x7FFF);
    for (;;) {
        SND_ExecRPC(&D_00442FC0, 0x80000000, 0);
        if (D_00442FC0.unk40 != 0) {
            D_00443088 = D_00442FC0.unk40;
            break;
        }
    }
    ((SndCslCtx *)D_00442DD0)->extmod = 0;
    ((SndCslCtx *)D_00442DD0)->callBack = 0;
    ((SndCslCtx *)D_00442DD0)->conf = 0;
    ((SndCslCtx *)D_00442DD0)->buffGrpNum = 2;
    ((SndCslCtx *)D_00442DD0)->buffGrp = D_00442DE8;
    D_00442DE8[0].buffNum = 0;
    D_00442DE8[0].buffCtx = 0;
    D_00442DE8[1].buffNum = 1;
    D_00442DE8[1].buffCtx = D_00442DF8;
    D_00442DF8[0].sema = 0;
    D_00442DF8[0].buff = &D_00442E00;
    D_00442E00.unk0 = 0xF4;
    D_00442E00.unk4 = 0;
    D_00442E00.unkFC = 1;
    if (sceMSIn_Init(D_00442DD0) != 0) {
        return -1;
    }
    if (sceMSIn_PutMsg(D_00442DD0, 0, (u8)(mode | 0xC0)) != 0) {
        return -1;
    }
    for (i = 0; i < 1; i++) {
        D_00442DC8[i] = 0;
    }
    for (slot = 0; slot < 12; slot++) {
        D_00442F00[slot].seNo = -1;
        D_00442F00[slot].key = 0xFF;
        D_00442F00[slot].volume = 0;
        D_00442F00[slot].state = 0;
    }
    D_00443094 = 0;
    for (;;) {
        SND_ExecRPC(&D_00442FC0, 0x8000000E, 0);
        if (D_00442FC0.unk40 != 0) {
            D_00443088 = D_00442FC0.unk40;
            break;
        }
    }
    D_00443080 = 0;
    D_00443084 = 0;
    D_00443090 = 0;
    while (SND_ExecRPC(&D_00442FC0, 0xA, 0x2018) < 0) {
    }
    while (SND_ExecRPC(&D_00442FC0, 6, 0x300) < 0) {
    }
    SND_SetEffect(0);
    return 0;
}

/* from work/b035/SND_RegistHDBD_USR.c */
/* Registers user HD/BD data in the first free user bank slot (state 2 = load requested); returns the slot or -1. */
s32 SND_RegistHDBD_USR(s32 hd, s32 bd)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        if (D_00442DC8[i] == 0) {
            D_00442D80[i].unk0 = hd;
            D_00442D80[i].unk4 = bd;
            D_00442DC8[i] = 2;
            return i;
        }
    }
    return -1;
}

/* from work/b036/nonmatching/SND_RegistHDBD_SYS.c */
/* Queues the HD/BD sound bank files of a system bank for reading and claims a free bank slot. */
s32 SND_RegistHDBD_SYS(s8 bank)
{
    u16 hdFile = D_00285E18[bank].hdFile;
    u16 bdFile = D_00285E18[bank].bdFile;
    s32 hdId;
    s32 bdId;
    s32 i;

    hdId = _DISC_RegistReadFile(hdFile, 4, 0xFFFFFFFF);
    if (hdId < 0) {
        return -1;
    }
    bdId = _DISC_RegistReadFile(bdFile, 4, 0xFFFFFFFF);
    if (bdId < 0) {
        return -1;
    }
    for (i = 0; i < 1; i++) {
        if (D_00442DC8[i] == 0) {
            D_00442DC8[i] = 1;
            D_00442DC0[i].hdReadId = hdId;
            D_00442DC0[i].bdReadId = bdId;
            D_00442DC0[i].hdFile = hdFile;
            D_00442DC0[i].bdFile = bdFile;
            return i;
        }
    }
    return -2;
}

/* from work/b036/SND_RegistEndChk.c */
/* Returns whether bank slot `slot` has finished loading (state 4), or -1 for a bad slot. */
s32 SND_RegistEndChk(u32 slot)
{
    if (slot >= 2) {
        return -1;
    }
    return D_00442DC8[slot] == 4;
}

/* from work/b036/SND_DeleteHDBD.c */
/* Requests deletion of a loaded sound bank slot (state 5). */
s32 SND_DeleteHDBD(u32 slot)
{
    if (slot >= 2) {
        return -2;
    }
    if (D_00442D80[slot].unk0 == 0) {
        return -1;
    }
    D_00442DC8[slot] = 5;
    return 0;
}

/* from work/b036/SND_DeleteEndChk.c */
/* Once a bank slot's deletion is done (state 6), clears the slot and frees it; returns 1 when freed. */
s32 SND_DeleteEndChk(u32 slot)
{
    if (slot >= 2) {
        return -1;
    }
    if (D_00442DC8[slot] == 6) {
        D_00442D80[slot].unk0 = 0;
        D_00442DC0[slot].hdReadId = -1;
        D_00442D80[slot].unk4 = 0;
        D_00442DC0[slot].bdReadId = -1;
        D_00442DC0[slot].hdFile = 0xFFFF;
        D_00442D80[slot].unkC = 0;
        D_00442DC0[slot].bdFile = 0xFFFF;
        D_00442DC8[slot] = 0;
        D_00442D80[slot].unk8 = 0;
        return 1;
    }
    return 0;
}

/* from work/b036/SND_StartSE.c */
/* Starts sound effect `seNo` on key `key`: reuses the slot already holding it, else takes a free slot. */
s32 SND_StartSE(s16 seNo, u8 key)
{
    s32 i;

    seNo += D_00443090;
    for (i = 0; i < 12; i++) {
        if (D_00442F00[i].seNo == seNo && D_00442F00[i].key == key) {
            D_00442F00[i].volume = D_00285E20[seNo - D_00443090];
            D_00442F00[i].unk6 = 0x40;
            D_00442F00[i].panpot = 0x40;
            D_00442F00[i].unk7 = 1;
            D_00442F00[i].state = 1;
            return i;
        }
    }
    for (i = 0; i < 12; i++) {
        if (D_00442F00[i].state == 0) {
            D_00442F00[i].volume = D_00285E20[seNo - D_00443090];
            D_00442F00[i].seNo = seNo;
            D_00442F00[i].key = key;
            D_00442F00[i].unk6 = 0x40;
            D_00442F00[i].panpot = 0x40;
            D_00442F00[i].unk7 = 1;
            D_00442F00[i].state = 1;
            return i;
        }
    }
    return -1;
}

/* from work/b036/nonmatching/SND_StopSE.c */
/* Stops a playing sound effect slot: queues a key-off message and DMAs the message buffer to the IOP. */
void SND_StopSE(u32 slot)
{
    u8 msg[8];
    SndSifDmaData dma;
    u32 id;

    if (slot < 12 && D_00442F00[slot].state == 2) {
        msg[0] = 0xFD;
        msg[2] = D_0044308C;
        msg[1] = 0x10;
        msg[3] = D_00442F00[slot].seNo;
        msg[4] = D_00442F00[slot].key;
        msg[5] = 0;
        msg[6] = 0;
        if (sceMSIn_PutHsMsg(D_00442DD0, 0, msg) != 0) {
            while (1) {
            }
        }
        dma.data = (u32)&D_00442E00;
        dma.addr = D_00443088;
        dma.size = 0x100;
        dma.mode = 0;
        do {
            FlushCache(0);
            id = sceSifSetDma(&dma, 1);
            while (sceSifDmaStat(id) >= 0) {
            }
        } while (id == 0);
        D_00442E00.unk4 = 0;
    }
}

/* from work/b036/nonmatching/SND_StopAllSE.c */
/* Marks every sound effect slot for stopping (state 3) and sends the stop-all commands to the driver. */
void SND_StopAllSE(void)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        D_00442F00[i].state = 3;
    }
    while (SND_ExecRPC(&D_00442FC0, 1, 0) < 0) {
    }
    while (SND_ExecRPC(&D_00442FC0, 9, 0) < 0) {
    }
    while (SND_ExecRPC(&D_00442FC0, 2, 0) < 0) {
    }
}

/* from work/b036/SND_SetVolume.c */
/* Sets the volume of sound effect slot `slot`. */
s32 SND_SetVolume(u32 slot, s32 volume)
{
    if (slot < 12) {
        D_00442F00[slot].volume = volume;
        return 0;
    }
    return -1;
}

/* from work/b036/SND_SetPitch.c */
/* Sets the two pitch bytes of sound effect slot `slot`. */
s32 SND_SetPitch(u32 slot, u8 pitch6, u8 pitch7)
{
    if (slot < 12) {
        D_00442F00[slot].unk6 = pitch6;
        D_00442F00[slot].unk7 = pitch7;
        return 0;
    }
    return -1;
}

/* from work/b036/SND_SetPanpot.c */
/* Sets the pan position of sound effect slot `slot`. */
s32 SND_SetPanpot(u32 slot, u8 panpot)
{
    if (slot < 12) {
        D_00442F00[slot].panpot = panpot;
        return 0;
    }
    return -1;
}

/* from work/b036/SND_FadeOut.c */
/* Starts a fade-out over `frames` frames: polls the driver for the current volume, then stores the frame count, volume and per-frame step (at least 1). */
s32 SND_FadeOut(s32 frames)
{
    s32 volume;
    s32 step;

    do {
        SND_ExecRPC(&D_00442FC0, 0x80000013, 0);
    } while ((volume = D_00442FC0.unk40) == 0);
    D_00443094 = frames;
    D_00443098 = volume;
    step = volume / frames;
    /* Never true after the loop, but it keeps gcse from hoisting %hi(D_0044309C) out of the loop. */
    if (volume == 0) {
        return 0;
    }
    if (step <= 0) {
        D_0044309C = 1;
    } else {
        D_0044309C = step;
    }
    return 0;
}

/* from work/b036/SND_AllStopChk.c */
/* Returns 1 when every sound effect slot is idle, else 0. */
s32 SND_AllStopChk(void)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        if (D_00442F00[i].state != 0) {
            return 0;
        }
    }
    return 1;
}

/* from work/b037/SND_GetStat.c */
/* Returns the playback state of a sound slot, asking the IOP driver while the slot is playing. */
s32 SND_GetStat(s32 slot)
{
    SndSeSlot *s;

    if ((u32)slot >= 12) {
        return -1;
    }
    s = &D_00442F00[slot];
    if (s->state == 2) {
        u8 id = s->key;

        for (;;) {
            D_00442FC0.unk40 = -2;
            SND_ExecRPC(&D_00442FC0, 0x80000012, id);
            if (D_00442FC0.unk40 < -1) {
                continue;
            }
            switch (D_00442FC0.unk40) {
            case -1:
                return 5;
            case 0:
                return 0;
            case 16:
                return 1;
            case 32:
                return 2;
            case 48:
                return 4;
            }
        }
    }
    switch ((D_00442F00 + slot)->state) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 3:
        return 4;
    case 4:
        return 5;
    }
    return -1;
}

/* from work/b037/SND_GetVolumeTbl.c */
/* Returns the volume table entry for the given index. */
s8 SND_GetVolumeTbl(s16 index)
{
    return D_00285E20[index];
}

/* from work/b037/SND_SetVolumeTbl.c */
/* Sets the volume table entry for the given index. */
void SND_SetVolumeTbl(s16 index, s8 volume)
{
    D_00285E20[index] = volume;
}

/* from work/b037/SND_Reset.c */
/* Stops all sound effects, frees the IOP sound data and turns the reverb effect off. */
void SND_Reset(void)
{
    s32 i;

    SND_StopAllSE();
    for (i = 0; i < 1; i++) {
        sceSifFreeIopHeap((void *)D_00442D80[i].unk0);
        D_00442F00[i].state = 0;
        D_00442DC8[i] = 0;
    }
    D_00443084 = 0;
    D_00443080 = 0;
    D_00443090 = 0;
    SND_SetEffect(0);
}

/* from work/b037/nonmatching/SND_SetEffect.c */
/* Sets the SPU2 reverb effect depth (0 turns it off) through the IOP sound driver. */
void SND_SetEffect(s32 depth)
{
    SndEffectAttr attr;

    do {
    } while (SND_ExecRPC(&D_00442FC0, 9, 0) < 0);
    if (depth != 0) {
        sceSdRemote(1, 0x8050, D_0044308C | 0x1D00, 0x1FFFFF - (D_0044308C << 17));
        attr.depth_R = attr.depth_L = depth << 10;
        attr.mode = 0x105;
        sceSdRemote(1, 0x8130, D_0044308C, &attr);
        sceSdRemote(1, 0x8070, D_0044308C | 2, 1);
    } else {
        sceSdRemote(1, 0x8050, D_0044308C | 0x1D00, 0x1FFFFF - (D_0044308C << 17));
        attr.mode = 0x100;
        attr.depth_L = 0;
        attr.depth_R = 0;
        sceSdRemote(1, 0x8130, D_0044308C, &attr);
        sceSdRemote(1, 0x8070, D_0044308C | 2, 1);
    }
    do {
    } while (SND_ExecRPC(&D_00442FC0, 6, 0x300) < 0);
}

/* from work/b037/SND_Main.c */
/* Per-frame sound update: loads finished HD/BD banks to the IOP/SPU2, runs the effect fade and sends SE key-ons. */
void SND_Main(void)
{
    SndSifDmaData dma;
    u8 msg[8];
    s32 i;
    s32 j;
    s32 sent;
    u8 arg;
    u8 *hd;
    u8 *bd;
    s32 hdHandle;
    s32 bdHandle;

    for (i = 0; i < 1; i++) {
        if (D_00442DC8[i] == 5) {
            D_00443080 = 0;
            SND_naizoReset();
            sceSifFreeIopHeap((void *)D_00442D80[i].unk0);
            D_00443084--;
            for (j = 0; j < 1; j++) {
                if (D_00442F00[j].state == 1) {
                    D_00442F00[i].state = 0;
                }
            }
            D_00442DC8[i] = 0;
        }
    }

    for (i = 0; i < 1; i++) {
        if (D_00442DC8[i] == 1) {
            if (D_00442DC0[i].hdReadId >= 0 && DISC_ReadEndChk(D_00442DC0[i].hdReadId) == 1) {
                D_00442DC0[i].hdReadId = -1;
            }
            if (D_00442DC0[i].bdReadId >= 0 && DISC_ReadEndChk(D_00442DC0[i].bdReadId) == 1) {
                D_00442DC0[i].bdReadId = -1;
            }
            if (D_00442DC0[i].hdReadId < 0 && D_00442DC0[i].bdReadId < 0) {
                hdHandle = FIFO_GetHandle(DISC_GetFifoId(D_00442DC0[i].hdFile));
                hd = FIFO_GetAddress(hdHandle);
                bdHandle = FIFO_GetHandle(DISC_GetFifoId(D_00442DC0[i].bdFile));
                bd = FIFO_GetAddress(bdHandle);
                D_00443090 = SND_GetNotenoStartPos(hd);
                do {
                } while (SND_ExecRPC(&D_00442FC0, 1, 0) < 0);
                do {
                } while (SND_ExecRPC(&D_00442FC0, 9, 0) < 0);
                SND_BdTransToSPU2(hd + 0x10, &D_00442D80[i], bd);
                SND_HdTransToIOP(hd + 0x10, &D_00442D80[i], hd);
                do {
                } while (SND_ExecRPC(&D_00442FC0, 0x4000000B, (s32)&D_00442D80[i]) < 0);
                FIFO_OpenMemory(hdHandle);
                FIFO_OpenMemory(bdHandle);
                D_00442DC8[i] = 4;
                D_00443084++;
                do {
                } while (SND_ExecRPC(&D_00442FC0, 2, 0) < 0);
            }
        } else if (D_00442DC8[i] == 2) {
            hd = (u8 *)D_00442D80[i].unk0;
            bd = (u8 *)D_00442D80[i].unk4;
            D_00443090 = SND_GetNotenoStartPos(hd);
            do {
            } while (SND_ExecRPC(&D_00442FC0, 1, 0) < 0);
            do {
            } while (SND_ExecRPC(&D_00442FC0, 9, 0) < 0);
            SND_BdTransToSPU2(hd + 0x10, &D_00442D80[i], bd);
            SND_HdTransToIOP(hd + 0x10, &D_00442D80[i], hd);
            do {
            } while (SND_ExecRPC(&D_00442FC0, 0x4000000B, (s32)&D_00442D80[i]) < 0);
            D_00442DC8[i] = 4;
            D_00443084++;
            do {
            } while (SND_ExecRPC(&D_00442FC0, 2, 0) < 0);
        }
    }

    if (D_00443094 > 0) {
        D_00443094--;
        D_00443098 -= D_0044309C;
        do {
        } while (SND_ExecRPC(&D_00442FC0, 6, D_00443098) < 0);
        if (D_00443094 <= 0 || D_00443098 <= 0) {
            do {
            } while (SND_ExecRPC(&D_00442FC0, 9, 0) < 0);
            D_00443094 = -1;
        }
    } else if (D_00443094 == -1) {
        do {
        } while (SND_ExecRPC(&D_00442FC0, 6, 0x300) < 0);
        D_00443094 = 0;
    }

    sent = 0;
    for (i = 0; i < 12; i++) {
        if (D_00442F00[i].state == 3) {
            D_00442F00[i].seNo = -1;
            D_00442F00[i].key = 0xFF;
            D_00442F00[i].state = 0;
        } else if (D_00442F00[i].state == 1) {
            if (sceMSIn_PutMsg(D_00442DD0, 0, (D_0044308C | 0xC0) & 0xFF) != 0) {
                for (;;) {
                }
            }
            /* The 1 and the final 0 go through one local: stored as plain constants, the 1 is hoisted out of
             * the loop into a saved register together with the state == 1 compare (the original reloads it). */
            msg[0] = 0xF9;
            arg = 1;
            msg[1] = arg;
            msg[2] = D_0044308C;
            msg[3] = D_00442F00[i].panpot;
            arg = 0;
            msg[4] = arg;
            if (sceMSIn_PutHsMsg(D_00442DD0, 0, msg) != 0) {
                for (;;) {
                }
            }
            msg[0] = 0xFD;
            msg[1] = 0x10;
            msg[2] = D_0044308C;
            msg[3] = D_00442F00[i].seNo;
            msg[4] = D_00442F00[i].key;
            msg[5] = D_00442F00[i].volume;
            msg[6] = 0;
            if (sceMSIn_PutHsMsg(D_00442DD0, 0, msg) != 0) {
                for (;;) {
                }
            }
            sent = 1;
            D_00442F00[i].state = 2;
        } else if (D_00442F00[i].state == 2) {
            if (SND_GetStat(i) == 0) {
                D_00442F00[i].state = 3;
            }
        }
    }

    if (sent) {
        u32 id;

        dma.data = (u32)&D_00442E00;
        dma.addr = D_00443088;
        dma.size = 0x100;
        dma.mode = 0;
        do {
            FlushCache(0);
            id = sceSifSetDma(&dma, 1);
            while (sceSifDmaStat(id) >= 0) {
            }
        } while (id == 0);
        D_00442E00.unk4 = 0;
    }
}

/* from work/b038/B3D_GetWorkSize.c */
/* Computes the work memory size the 3D system needs for the given object counts. */
s32 B3D_GetWorkSize(B3dSystemConfig *config)
{
    return config->unk0 * 4 + config->unk4 * 0x7C + config->unk8 * 4 + config->unkC * 4
         + config->unk10 * 0x14 + config->unk14 * 4 + config->unk18 * 0x40 + config->unk1C * 0x80
         + config->unk20 * 0x9C + config->unk24 * 0x30 + config->unk28 * 0x3C + config->unk2C * 4;
}

/* from work/b038/nonmatching/B3D_InitSystem.c */
/* Carves the work buffer into the 3D object tables, resets every slot and hooks the vsync interrupt. */
s32 B3D_InitSystem(void *work, B3dSystemConfig *config, s32 arg2, s32 arg3)
{
    s32 i;
    s32 j;

    D_004430F0 = config->unk0;
    D_004430F4 = config->unk4;
    D_004430F8 = config->unk8;
    D_004430FC = config->unkC;
    D_00443100 = config->unk10;
    D_00443104 = config->unk14;
    D_00443108 = config->unk18;
    D_0044310C = config->unk1C;
    D_00443110 = config->unk20;
    D_00443114 = config->unk24;
    D_00443118 = config->unk28;
    D_0044311C = config->unk2C;
    D_004430C0 = work;
    D_004430C4 = (B3dModelSlot *)(D_004430C0 + D_004430F0);
    D_004430C8 = (B3dSlotC8 *)(D_004430C4 + D_004430F4);
    D_004430CC = (B3dSlotCC *)(D_004430C8 + D_004430F8);
    D_004430D0 = (B3dTextureSlot *)(D_004430CC + D_004430FC);
    D_004430D4 = (B3dSlotD4 *)(D_004430D0 + D_00443100);
    D_004430D8 = (B3dLightSlot *)(D_004430D4 + D_00443104);
    D_004430DC = (B3dCameraSlot *)(D_004430D8 + D_00443108);
    D_004430E0 = (B3dDrawPrimSlot *)(D_004430DC + D_0044310C);
    D_004430E4 = (B3dParticleSlot *)(D_004430E0 + D_00443110);
    D_004430E8 = (B3dDmaSlot *)(D_004430E4 + D_00443114);
    D_004430EC = (B3dSlotEC *)(D_004430E8 + D_00443118);
    D_00285E74 = 0;
    D_00285E78 = 0;
    D_00285E7C = 0;
    D_00285E80 = 0;
    D_00285E84 = 0;
    D_00285E88 = 0;

    for (i = 0; i < D_004430F0; i++) {
        D_004430C0[i].unk0 = NULL;
    }
    for (i = 0; i < D_004430F4; i++) {
        D_004430C4[i].unk0 = 0;
        D_004430C4[i].unk4 = 0;
        D_004430C4[i].unk8 = -1;
        D_004430C4[i].unkA = -1;
        D_004430C4[i].unkC = -1;
        D_004430C4[i].unk10 = 0;
        D_004430C4[i].unkE = 0;
        D_004430C4[i].unk1C = 0;
        D_004430C4[i].unk20 = 0;
        D_004430C4[i].unk24 = 0;
        D_004430C4[i].unk28 = -1;
        D_004430C4[i].unk2A = -1;
        D_004430C4[i].unk14 = 0;
        D_004430C4[i].unk50 = -1;
        D_004430C4[i].unk52 = i;
    }
    for (i = 0; i < D_004430F8; i++) {
        D_004430C8[i].unk0 = NULL;
    }
    for (i = 0; i < D_004430FC; i++) {
        D_004430CC[i].unk0 = NULL;
    }
    for (i = 0; i < D_00443100; i++) {
        D_004430D0[i].unk8 = 0;
        D_004430D0[i].unkC = 0;
        D_004430D0[i].unk1 = -1;
        D_004430D0[i].unk3 = 0;
        D_004430D0[i].unk10 = 0;
    }
    for (i = 0; i < D_00443104; i++) {
        D_004430D4[i].unk0 = NULL;
    }
    for (i = 0; i < D_00443108; i++) {
        D_004430D8[i].unk0 = 0;
        D_004430D8[i].unk4 = 0;
        D_004430D8[i].unk9 = i;
        D_004430D8[i].unk8 = -1;
        D_004430D8[i].unkA = 0;
        D_004430D8[i].unk18 = 0xFF;
        D_004430D8[i].unk19 = 0xFF;
        D_004430D8[i].unk1A = 0xFF;
        D_004430D8[i].unk1B = 0xFF;
        D_004430D8[i].unkC = 1.0f;
        D_004430D8[i].unk14 = 0;
        D_004430D8[i].unk1C = 0;
    }
    for (i = 0; i < D_0044310C; i++) {
        D_004430DC[i].unk0 = 0;
        D_004430DC[i].unkC = 0;
        D_004430DC[i].unk10 = i;
        D_004430DC[i].unk11 = -1;
        D_004430DC[i].unk12 = -1;
        D_004430DC[i].unk14 = 0;
        D_004430DC[i].unk18 = 0;
        D_004430DC[i].unk1C = 0;
        D_004430DC[i].unk20 = 0;
        D_004430DC[i].unk34 = 0.01f;
        D_004430DC[i].unk38 = 150.0f;
        D_004430DC[i].unk3C = 1.0f;
        D_004430DC[i].unk40 = 1.0f;
        D_004430DC[i].unk44 = 0;
        D_004430DC[i].unk48 = 0;
        D_004430DC[i].unk4C = 0;
        D_004430DC[i].unk4D = 0;
        D_004430DC[i].unk4E = 0;
        D_004430DC[i].unk4F = 0xFF;
    }
    for (i = 0; i < D_00443110; i++) {
        D_004430E0[i].unk0 = 0;
        D_004430E0[i].unk4 = 0;
        D_004430E0[i].unk8 = 0;
        D_004430E0[i].unk14 = 0;
        D_004430E0[i].unkA = i;
        D_004430E0[i].unkC = -1;
    }
    for (i = 0; i < D_00443114; i++) {
        D_004430E4[i].unk0 = 0;
        D_004430E4[i].unk4 = 0;
        D_004430E4[i].unk8 = i;
        D_004430E4[i].unkA = 0;
        D_004430E4[i].unkC = -1;
    }
    for (i = 0; i < D_00443118; i++) {
        D_004430E8[i].unk0 = i;
        D_004430E8[i].unk2 = 0;
        D_004430E8[i].unk4 = -1;
        D_004430E8[i].unkC = 0;
        D_004430E8[i].unk10 = 0;
        for (j = 0; j < 0x20; j++) {
            D_004430E8[i].unk1C[j] = 0;
        }
    }

    D_00443124 = arg3;
    func_001216B8(arg2);
    D_00443120 = 0;
    D_00443128 = 1;
    D_00285E68 = 0;
    D_00443138 = 0;
    D_00443134 = 0;
    D_00443130 = 0;
    D_00443154 = AddIntcHandler(2, func_00120F10, 0);
    EnableIntc(2);
    return 1;
}

/* from work/b038/B3D_VsyncCntSet.c */
/* Sets the minimum vsync count per frame for the RenderWare DMA. */
void B3D_VsyncCntSet(u8 count)
{
    _rwDMAMinVsyncCntSet(count);
}

/* from work/b038/B3D_GetVideoModeInfo.c */
/* Queries a RenderWare video mode and returns its size, depth and flags. */
s32 B3D_GetVideoModeInfo(s32 modeIndex, s32 *width, s32 *height, s32 *depth, u16 *flags)
{
    RwVideoMode mode;

    if (RwEngineGetVideoModeInfo(&mode, modeIndex) == NULL) {
        return 0;
    }
    if (width != NULL) {
        *width = mode.width;
    }
    if (height != NULL) {
        *height = mode.height;
    }
    if (depth != NULL) {
        *depth = mode.depth;
    }
    if (flags != NULL) {
        *flags = 0;
        if (mode.flags & 2) {
            *flags = 1;
        }
        if (mode.flags & 4) {
            *flags |= 2;
        }
        if (mode.flags & 0x100) {
            *flags |= 0x40;
        }
        if (mode.flags & 0x200) {
            *flags |= 0x80;
        }
    }
    return 1;
}

/* from work/b039/B3D_TermSystem.c */
/* Deletes every live 3D object (scenes, cameras, lights, particles, models, animations, textures), then shuts down RenderWare. */
s32 B3D_TermSystem(void)
{
    s32 i;

    for (i = 0; i < D_004430F0; i++) {
        if (D_004430C0[i].unk0 != NULL) {
            B3D_DelScene(i);
        }
    }
    for (i = 0; i < D_0044310C; i++) {
        if (D_004430DC[i].unk0 != 0) {
            B3D_DelCamera(i);
        }
    }
    for (i = 0; i < D_00443108; i++) {
        if (D_004430D8[i].unk0 != 0) {
            B3D_DelLight(i);
        }
    }
    for (i = 0; i < D_00443114; i++) {
        if (D_004430E4[i].unk0 != 0) {
            B3D_DelParticle(i);
        }
    }
    for (i = 0; i < D_004430F4; i++) {
        if (D_004430C4[i].unk4 != 0 && D_004430C4[i].unkA != -1) {
            B3D_RemoveChildModel(i);
        }
    }
    for (i = 0; i < D_004430F4; i++) {
        if (D_004430C4[i].unk4 != 0) {
            B3D_DelModel(i);
        }
    }
    for (i = 0; i < D_004430F8; i++) {
        if (D_004430C8[i].unk0 != NULL) {
            B3D_DelAnimation(i);
        }
    }
    for (i = 0; i < D_004430FC; i++) {
        if (D_004430CC[i].unk0 != NULL) {
            B3D_DelDMorphAnim(i);
        }
    }
    for (i = 0; i < D_00443100; i++) {
        if (B3D_GetTexture(i)->raster != NULL) {
            B3D_DelTexture(i);
        }
    }
    for (i = 0; i < D_00443104; i++) {
        if (D_004430D4[i].unk0 != NULL) {
            B3D_DelTextureDictionary(i);
        }
    }
    if (D_00285E6C != NULL) {
        RwRasterDestroy((SwefRaster *)D_00285E6C);
        D_00285E6C = NULL;
    }
    if (D_00285E70 != NULL) {
        RwRasterDestroy(D_00285E70);
        D_00285E70 = NULL;
    }
    RwEngineStop();
    RwEngineClose();
    RwEngineTerm();
    RemoveIntcHandler(2, D_00443154);
    D_00285E68 = 1;
    return 1;
}

/* from work/b040/B3D_Main.c */
/* Draws one primitive with the renderer of its type (flags >> 13). */
#define B3D_DRAW_PRIM(prim, type) \
    if ((type) == 0) { \
        func_0011CA00(prim); \
    } else if ((type) == 1) { \
        func_0011D3E0(prim); \
    } else if ((type) == 2) { \
        func_0011DE80(prim); \
    } else if ((type) == 3) { \
        func_0011E570(prim); \
    } else if ((type) == 4) { \
        func_0011EDC8(prim); \
    } else if ((type) == 5) { \
        func_0011F1F0(prim); \
    }

/* Per-frame 3D update and render: advances model/part/camera animation, updates lights, then renders every
 * active camera (world, sorted 2D/3D primitives and DMA hooks) and unlocks the texture-cache rasters it used. */
s32 B3D_Main(void)
{
    B3dV3d in[4];
    B3dV3d view[4];
    B3dRwRGBAReal color;
    B3dRwV2d window;
    B3dRwV2d *rwWindow;
    f32 frameTime;
    u32 now;
    s32 orthoNormalize;
    u32 morphType;
    B3dRtAnimAnimation **anim0;
    B3dRtAnimAnimation **anim1;
    B3dModelParam *model;
    B3dPartsParam *parts;
    B3dCameraParam *cam;
    B3dLightParam *light;
    B3dDrawPrim *prim;
    B3dDmaNode *dma;
    B3dTexture *tex;
    void *entry;
    s32 i;
    B3dFrame *frame;
    u32 type;

    if (D_00285E68 != 0) {
        return 1;
    }

    now = D_00443130;
    if (D_00443128 == 1) {
        D_00443128 = 0;
        D_0044312C = 0;
    } else if (now >= (u32)D_00443134) {
        D_0044312C = now - D_00443134;
    } else {
        D_0044312C = now + (0xFFFFFFFF - (u32)D_00443134);
    }
    frameTime = (f32)D_0044312C / 60.0f;
    orthoNormalize = ((u32)++D_00443138 % 128) == 127;

    /* models: skeletal animation and morph animation */
    for (model = (B3dModelParam *)D_00285E74; model != NULL; model = model->next) {
        if (!(model->flags & 1)) {
            continue;
        }
        RwFrameUpdateObjects((B3dRwFrame *)model->clump->parent);
        if ((model->flags & 2) && model->hanim[0] != NULL) {
            RpClumpForAllAtomics(model->clump, func_0011BFA0, model->hanim[0]);
            if (model->animHn[0] != -1) {
                if (model->animHn[1] == -1) {
                    anim0 = (B3dRtAnimAnimation **)&D_004430C8[model->animHn[0]];
                    if (*anim0 != NULL) {
                        if (model->animParam[0] >= model->animParam[1]) {
                            func_00121FE8("B3D_Main::animParam[0] >= animParam[1]  error %d", model->id);
                        }
                        if (model->animParam[1] > (*anim0)->duration) {
                            func_00121FE8("B3D_Main::animParam[1] duration error %d", model->id);
                            model->animParam[1] = (*anim0)->duration;
                        }
                        if (model->flags & 4) {
                            model->animParam[2] = func_00120F58(model->animParam[0], model->animParam[1],
                                                                model->animParam[2], model->animParam[3]);
                        } else {
                            if (model->animParam[3] > 0.0f && model->animParam[2] > model->animParam[1]) {
                                model->animParam[2] = model->animParam[1];
                            }
                            if (model->animParam[3] < 0.0f && model->animParam[2] < model->animParam[0]) {
                                model->animParam[2] = model->animParam[0];
                            }
                        }
                        RtAnimInterpolatorSetCurrentAnim(model->hanim[0]->interp, *anim0);
                        RtAnimInterpolatorSetCurrentTime(model->hanim[0]->interp, model->animParam[2]);
                        if (model->flags & 8) {
                            model->animParam[2] += (f32)D_0044312C / 60.0f * model->animParam[3];
                        }
                    } else {
                        func_00121FE8("B3D_Main::mp->animHn[0] is Invalid %d \n", model->animHn[0]);
                    }
                } else {
                    anim0 = (B3dRtAnimAnimation **)&D_004430C8[model->animHn[0]];
                    anim1 = (B3dRtAnimAnimation **)&D_004430C8[model->animHn[1]];
                    if (*anim0 != NULL && *anim1 != NULL) {
                        RtAnimInterpolatorSetCurrentAnim(model->hanim[1]->interp, *anim0);
                        RtAnimInterpolatorSetCurrentAnim(model->hanim[2]->interp, *anim1);
                        RtAnimInterpolatorSetCurrentTime(model->hanim[1]->interp, model->animParam[0]);
                        RtAnimInterpolatorSetCurrentTime(model->hanim[2]->interp, model->animParam[1]);
                        RtAnimInterpolatorBlend(model->hanim[0]->interp, model->hanim[1]->interp,
                                                model->hanim[2]->interp, model->animParam[2]);
                    } else {
                        func_00121FE8("B3D_Main::animHn error modelHn %d animHn[0] %d animHn[1] %d \n", model->id,
                                      model->animHn[0], model->animHn[1]);
                    }
                }
            } else if (model->animHn[1] != -1) {
                anim1 = (B3dRtAnimAnimation **)&D_004430C8[model->animHn[1]];
                if (*anim1 != NULL) {
                    RtAnimInterpolatorSetCurrentAnim(model->hanim[2]->interp, *anim1);
                    RtAnimInterpolatorSetCurrentTime(model->hanim[2]->interp, model->animParam[1]);
                    RtAnimInterpolatorBlend(model->hanim[0]->interp, model->hanim[0]->interp,
                                            model->hanim[2]->interp, model->animParam[2]);
                } else {
                    func_00121FE8("B3D_Main::mp->animHn[1] is Invalid %d \n", model->animHn[1]);
                }
            }
            RpHAnimHierarchyUpdateMatrices(model->hanim[0]);
        }
        morphType = (model->flags & 0x30) >> 4;
        if (morphType == 1) {
            if (model->morphParam[1] > model->morphDuration) {
                func_00121FE8("B3D_Main::morphParam[1] big error %d \n", model->id);
                model->morphParam[1] = model->morphDuration;
            }
            if (model->flags & 0x80) {
                model->morphParam[2] = func_00120F58(model->morphParam[0], model->morphParam[1],
                                                     model->morphParam[2], model->morphParam[3]);
            } else {
                if (model->morphParam[3] > 0.0f && model->morphParam[2] > model->morphParam[1]) {
                    model->morphParam[2] = model->morphParam[1];
                }
                if (model->morphParam[3] < 0.0f && model->morphParam[2] < model->morphParam[0]) {
                    model->morphParam[2] = model->morphParam[0];
                }
            }
            RpClumpForAllAtomics(model->clump, (void *(*)(void *, void *))func_00120C30, &model->morphParam[2]);
            if (model->flags & 0x40) {
                model->morphParam[2] += (f32)D_0044312C * model->morphParam[3] / 60.0f;
            }
        } else if (morphType == 2) {
            if (model->flags & 0x80) {
                model->morphParam[2] = func_00120F58(model->morphParam[0], model->morphParam[1],
                                                     model->morphParam[2], model->morphParam[3]);
            } else {
                if (model->morphParam[3] > 0.0f && model->morphParam[2] > model->morphParam[1]) {
                    model->morphParam[2] = model->morphParam[1];
                }
                if (model->morphParam[3] < 0.0f && model->morphParam[2] < model->morphParam[0]) {
                    model->morphParam[2] = model->morphParam[0];
                }
            }
            RpClumpForAllAtomics(model->clump, func_00120D98, &model->id);
            if (model->flags & 0x40) {
                model->morphParam[2] += (f32)D_0044312C / 60.0f * model->morphParam[3];
            }
        }
    }

    /* parts: skeletal animation */
    for (parts = (B3dPartsParam *)D_00285E84; parts != NULL; parts = parts->next) {
        if (!(parts->flags & 1)) {
            continue;
        }
        if (parts->flags & 2) {
            if (parts->animHn[0] != -1) {
                if (parts->animHn[1] == -1) {
                    anim0 = (B3dRtAnimAnimation **)&D_004430C8[parts->animHn[0]];
                    if (*anim0 != NULL) {
                        if (parts->animParam[0] >= parts->animParam[1]) {
                            func_00121FE8("B3D_Main::animParam[0] >= animParam[1]  error %d", parts->id);
                        }
                        if (parts->animParam[1] > (*anim0)->duration) {
                            func_00121FE8("B3D_Main::animParam[1] duration error %d", parts->id);
                            parts->animParam[1] = (*anim0)->duration;
                        }
                        if (parts->flags & 4) {
                            parts->animParam[2] = func_00120F58(parts->animParam[0], parts->animParam[1],
                                                                parts->animParam[2], parts->animParam[3]);
                        } else {
                            if (parts->animParam[3] > 0.0f && parts->animParam[2] > parts->animParam[1]) {
                                parts->animParam[2] = parts->animParam[1];
                            }
                            if (parts->animParam[3] < 0.0f && parts->animParam[2] < parts->animParam[0]) {
                                parts->animParam[2] = parts->animParam[0];
                            }
                        }
                        RtAnimInterpolatorSetCurrentAnim(parts->hanim[0]->interp, *anim0);
                        RtAnimInterpolatorSetCurrentTime(parts->hanim[0]->interp, parts->animParam[2]);
                        if (parts->flags & 8) {
                            parts->animParam[2] += (f32)D_0044312C / 60.0f * parts->animParam[3];
                        }
                    } else {
                        func_00121FE8("B3D_Main::pp->animHn[0] is Invalid %d \n", parts->animHn[0]);
                    }
                } else {
                    anim0 = (B3dRtAnimAnimation **)&D_004430C8[parts->animHn[0]];
                    anim1 = (B3dRtAnimAnimation **)&D_004430C8[parts->animHn[1]];
                    if (*anim0 != NULL && *anim1 != NULL) {
                        RtAnimInterpolatorSetCurrentAnim(parts->hanim[1]->interp, *anim0);
                        RtAnimInterpolatorSetCurrentAnim(parts->hanim[2]->interp, *anim1);
                        RtAnimInterpolatorSetCurrentTime(parts->hanim[1]->interp, parts->animParam[0]);
                        RtAnimInterpolatorSetCurrentTime(parts->hanim[2]->interp, parts->animParam[1]);
                        RtAnimInterpolatorBlend(parts->hanim[0]->interp, parts->hanim[1]->interp,
                                                parts->hanim[2]->interp, parts->animParam[2]);
                    } else {
                        func_00121FE8("B3D_Main::animHn error modelHn %d animHn[0] %d animHn[1] %d \n", parts->id,
                                      parts->animHn[0], parts->animHn[1]);
                    }
                }
            } else if (parts->animHn[1] != -1) {
                anim1 = (B3dRtAnimAnimation **)&D_004430C8[parts->animHn[1]];
                if (*anim1 != NULL) {
                    RtAnimInterpolatorSetCurrentAnim(parts->hanim[2]->interp, *anim1);
                    RtAnimInterpolatorSetCurrentTime(parts->hanim[2]->interp, parts->animParam[1]);
                    RtAnimInterpolatorBlend(parts->hanim[0]->interp, parts->hanim[0]->interp,
                                            parts->hanim[2]->interp, parts->animParam[2]);
                } else {
                    func_00121FE8("B3D_Main::pp->animHn[1] is Invalid %d \n", parts->animHn[1]);
                }
            }
            RpHAnimHierarchyUpdateMatrices(parts->hanim[0]);
        }
        RwFrameUpdateObjects((B3dRwFrame *)parts->clump->parent);
    }

    /* cameras: frame, animation and clip/view settings */
    for (cam = (B3dCameraParam *)D_00285E78; cam != NULL; cam = cam->next) {
        if (!(cam->flags & 1)) {
            continue;
        }
        if (orthoNormalize) {
            RwMatrixOrthoNormalize(cam->matrix, cam->matrix);
        }
        RwFrameUpdateObjects((B3dRwFrame *)cam->object->parent);
        if ((cam->flags & 8) && cam->hanim != NULL && cam->animHn != -1) {
            anim0 = (B3dRtAnimAnimation **)&D_004430C8[cam->animHn];
            if (*anim0 != NULL) {
                if (cam->hanim->interp->currentAnim != *anim0) {
                    RtAnimInterpolatorSetCurrentAnim(cam->hanim->interp, *anim0);
                }
                if (cam->flags & 0x10) {
                    cam->animParam[2] = func_00120F58(cam->animParam[0], cam->animParam[1], cam->animParam[2],
                                                      cam->animParam[3]);
                } else {
                    if (cam->animParam[3] > 0.0f && cam->animParam[2] > cam->animParam[1]) {
                        cam->animParam[2] = cam->animParam[1];
                    }
                    if (cam->animParam[3] < 0.0f && cam->animParam[2] < cam->animParam[0]) {
                        cam->animParam[2] = cam->animParam[0];
                    }
                }
                RtAnimInterpolatorSetCurrentTime(cam->hanim->interp, cam->animParam[2]);
                RpHAnimHierarchyUpdateMatrices(cam->hanim);
                if (cam->flags & 0x20) {
                    cam->animParam[2] += (f32)D_0044312C / 60.0f * cam->animParam[3];
                }
            } else {
                func_00121FE8("B3D_Main::cp->animHn is Invalid %d \n", cam->animHn);
            }
        }
        if (cam->camera->farPlane != cam->farPlane) {
            RwCameraSetFarClipPlane(cam->camera, cam->farPlane);
        }
        if (cam->camera->nearPlane != cam->nearPlane) {
            RwCameraSetNearClipPlane(cam->camera, cam->nearPlane);
        }
        rwWindow = &cam->camera->viewWindow;
        if (rwWindow->x != cam->viewWindow.x || rwWindow->y != cam->viewWindow.y) {
            window.x = cam->viewWindow.x;
            window.y = cam->viewWindow.y;
            RwCameraSetViewWindow(cam->camera, &window);
        }
        rwWindow = &cam->camera->viewOffset;
        if (rwWindow->x != cam->viewOffset.x || rwWindow->y != cam->viewOffset.y) {
            window.x = cam->viewOffset.x;
            window.y = cam->viewOffset.y;
            RwCameraSetViewOffset(cam->camera, &window);
        }
        if (cam->flags & 0x80) {
            RwCameraSetProjection(cam->camera, 2);
        } else {
            RwCameraSetProjection(cam->camera, 1);
        }
    }

    /* lights */
    for (light = (B3dLightParam *)D_00285E7C; light != NULL; light = light->next) {
        u32 mode;
        u32 lightFlags;

        if (!(light->flags & 1)) {
            continue;
        }
        if (light->update != NULL) {
            light->update(light->id);
        }
        if (light->light->parent != NULL) {
            RwFrameUpdateObjects((B3dRwFrame *)light->light->parent);
        }
        mode = (light->flags & 6) >> 1;
        lightFlags = mode & 1;
        if (mode & 2) {
            lightFlags |= 2;
        }
        light->light->flags = lightFlags;
        color.red = (f32)light->color[0] / 255.0f;
        color.green = (f32)light->color[1] / 255.0f;
        color.blue = (f32)light->color[2] / 255.0f;
        color.alpha = (f32)light->color[3] / 255.0f;
        RpLightSetColor(light->light, &color);
        switch ((u32)light->light->subType) {
        case 0x81:
        case 0x82:
            RpLightSetRadius(light->light, light->radius);
            RpLightSetConeAngle(light->light, light->coneAngle);
            break;
        case 0x80:
            RpLightSetRadius(light->light, light->radius);
            break;
        }
    }

    _rwDMAWaitQueue();

    for (parts = (B3dPartsParam *)D_00285E84; parts != NULL; parts = parts->next) {
        if ((parts->flags & 1) && (parts->flags & 0x10)) {
            RpClumpForAllAtomics(parts->clump, (void *(*)(void *, void *))func_00120E20, &frameTime);
        }
    }

    /* render every active camera */
    for (cam = (B3dCameraParam *)D_00285E78; cam != NULL; cam = cam->next) {
        s32 clearMode;

        if (!(cam->flags & 1)) {
            continue;
        }
        if (cam->preRender != NULL) {
            cam->preRender(cam->id);
        }
        D_00443140 = ((B3dRwGlobals *)&ourGlobals)->dOpenDevice.zBufferNear;
        D_00443144 = ((B3dRwGlobals *)&ourGlobals)->dOpenDevice.zBufferFar;
        D_00443148 = cam->camera->nearPlane;
        D_0044314C = cam->camera->farPlane;
        D_00443150 = (D_00443144 - D_00443140) / (D_0044314C - D_00443148);
        D_0044313C = 1.0f / ((D_0044314C - D_00443148) * (D_0044314C - D_00443148));
        if (cam->texture == -1) {
            cam->camera->frameBuffer = D_00285E6C;
            cam->camera->zBuffer = D_00285E70;
        } else {
            tex = &((B3dTexture *)D_004430D0)[cam->texture];
            cam->camera->frameBuffer = tex->raster;
            cam->camera->zBuffer = tex->subRaster;
            if (tex->type == 1 && tex->locked == 0) {
                RpSkyTexCacheRasterLock(tex->raster, 1);
                tex->locked = 1;
            }
        }
        if (cam->texture == -1) {
            D_00443120 = 1;
        } else {
            tex = &((B3dTexture *)D_004430D0)[cam->texture];
            if (tex->type == 2) {
                D_00443120 = 1;
            }
        }
        clearMode = 0;
        if (cam->flags & 4) {
            clearMode = 1;
        }
        if (cam->flags & 2) {
            clearMode |= 2;
        }
        if (clearMode != 0) {
            RwCameraClear(cam->camera, cam->clearColor, clearMode);
        }
        if (cam->world != -1) {
            RpWorldAddCamera(D_004430C0[cam->world].unk0, cam->camera);
            for (light = (B3dLightParam *)D_00285E7C; light != NULL; light = light->next) {
                if (light->world == cam->world && (light->flags & 1)) {
                    RpWorldAddLight(D_004430C0[light->world].unk0, light->light);
                }
            }
        }
        for (model = (B3dModelParam *)D_00285E74; model != NULL; model = model->next) {
            if ((model->flags & 1) && model->world == cam->world && model->preRender != NULL) {
                model->preRender(model->id);
            }
        }

        /* project the primitives of this camera and compute their depth */
        for (prim = (B3dDrawPrim *)D_00285E80; prim != NULL; prim = prim->next) {
            if (prim->camera != cam->id || !(prim->flags & 1)) {
                continue;
            }
            type = prim->flags >> 13;
            if (type == 0) {
                if (prim->flags & 2) {
                    in[0].x = prim->v.point.pos.x;
                    in[0].y = prim->v.point.pos.y;
                    in[0].z = prim->v.point.pos.z;
                    func_0011C288(&prim->v.point.screen, view, in, 1, prim->camera);
                    prim->depth = view[0].z;
                } else {
                    prim->v.point.screen.x = prim->v.point.pos.x;
                    prim->v.point.screen.y = prim->v.point.pos.y;
                    if (prim->sortMode == 2) {
                        prim->depth = prim->v.point.pos.z;
                        prim->v.point.screen.z = D_00443140 + D_00443150 * (prim->v.point.pos.z - D_00443148)
                                                 * D_0044314C / prim->v.point.pos.z;
                    } else {
                        prim->v.point.screen.z = prim->v.point.pos.z;
                        prim->depth = D_0044314C - (D_0044314C - D_00443148) / (D_00443140 - D_00443144)
                                      * prim->v.point.pos.z;
                    }
                }
            } else if (type == 2) {
                if (prim->flags & 2) {
                    for (i = 0; i < 4; i++) {
                        in[i].x = prim->v.quad.x[i];
                        in[i].y = prim->v.quad.y[i];
                        in[i].z = prim->v.quad.z[i];
                    }
                    func_0011C288(prim->v.quad.screen, view, in, 4, prim->camera);
                } else {
                    for (i = 0; i < 4; i++) {
                        prim->v.quad.screen[i].x = prim->v.quad.x[i];
                        prim->v.quad.screen[i].y = prim->v.quad.y[i];
                        if (prim->sortMode == 2) {
                            prim->v.quad.screen[i].z = D_00443140 + D_00443150 * (prim->v.quad.z[i] - D_00443148)
                                                       * D_0044314C / prim->v.quad.z[i];
                            view[i].z = prim->v.quad.z[i];
                        } else {
                            prim->v.quad.screen[i].z = prim->v.quad.z[i];
                            view[i].z = D_0044314C - (D_0044314C - D_00443148) / (D_00443140 - D_00443144)
                                        * prim->v.quad.screen[i].z;
                        }
                    }
                }
                prim->depth = (view[0].z + view[1].z + view[2].z + view[3].z) * 0.25f;
            } else if (type == 4) {
                if (prim->flags & 2) {
                    for (i = 0; i < 2; i++) {
                        in[i].x = prim->v.line.x[i];
                        in[i].y = prim->v.line.y[i];
                        in[i].z = prim->v.line.z[i];
                    }
                    func_0011C288(prim->v.line.screen, view, in, 2, prim->camera);
                } else {
                    for (i = 0; i < 2; i++) {
                        prim->v.line.screen[i].x = prim->v.line.x[i];
                        prim->v.line.screen[i].y = prim->v.line.y[i];
                        if (prim->sortMode == 2) {
                            prim->v.line.screen[i].z = D_00443140 + D_00443150 * (prim->v.line.z[i] - D_00443148)
                                                       * D_0044314C / prim->v.line.z[i];
                            view[i].z = prim->v.line.z[i];
                        } else {
                            prim->v.line.screen[i].z = prim->v.line.z[i];
                            view[i].z = D_0044314C - (D_0044314C - D_00443148) / (D_00443140 - D_00443144)
                                        * prim->v.line.screen[i].z;
                        }
                    }
                }
                prim->depth = (view[0].z + view[1].z) * 0.5f;
            }
        }

        cam->camera->fogPlane = cam->fogPlane;
        RwCameraBeginUpdate(cam->camera);
        func_00121F30();

        /* DMA hooks drawn before the world */
        for (dma = (B3dDmaNode *)D_00285E88; dma != NULL; dma = dma->next) {
            if ((dma->flags & 1) && !(dma->flags & 4) && dma->camera == cam->id) {
                if (dma->preDraw != NULL) {
                    dma->preDraw(dma->id);
                }
                if (dma->flags & 2) {
                    _rwDMAAddPkt(dma->packet, dma->size);
                }
                if (dma->postDraw != NULL) {
                    dma->postDraw(dma->id);
                }
            }
        }

        /* primitives drawn by layer before the world */
        for (i = D_0044311C - 1; i >= 0; i--) {
            ((void **)D_004430EC)[i] = NULL;
        }
        for (prim = (B3dDrawPrim *)D_00285E80; prim != NULL; prim = prim->next) {
            if (prim->camera == cam->id && (prim->flags & 1) && prim->sortMode == 0) {
                prim->link = ((void **)D_004430EC)[prim->layer];
                ((void **)D_004430EC)[prim->layer] = prim;
            }
        }
        for (i = 0; i < D_0044311C; i++) {
            for (prim = ((void **)D_004430EC)[i]; prim != NULL; prim = prim->link) {
                type = prim->flags >> 13;
                B3D_DRAW_PRIM(prim, type)
            }
        }

        /* the world */
        if (cam->world != -1) {
            ourGlobals.fpRenderStateSet(1, (void *)0);
            ourGlobals.fpRenderStateSet(0x14, (void *)2);
            func_0011C630(1);
            func_0011C840(6);
            func_0011C688(2);
            func_0011C898(1);
            func_0011C8F0(2);
            func_0011C738(5);
            func_0011C790(6);
            func_0011C948(cam->id);
            if (RpPVSQuery(D_004430C0[cam->world].unk0) == 1) {
                RpPVSHook(D_004430C0[cam->world].unk0);
                frame = cam->camera->object.parent;
                RpPVSSetViewPosition(D_004430C0[cam->world].unk0, &frame->modelling.pos);
                RpWorldRender(D_004430C0[cam->world].unk0);
                RpPVSUnhook(D_004430C0[cam->world].unk0);
            } else {
                RpWorldRender(D_004430C0[cam->world].unk0);
            }
            RwCameraEndUpdate(cam->camera);
            for (model = (B3dModelParam *)D_00285E74; model != NULL; model = model->next) {
                if (model->world == cam->world && (model->flags & 1)) {
                    RpWorldAddClump(D_004430C0[model->world].unk0, model->clump);
                }
            }
            for (parts = (B3dPartsParam *)D_00285E84; parts != NULL; parts = parts->next) {
                if ((parts->flags & 1) && parts->world == cam->world && parts->clump != NULL) {
                    RpWorldAddClump(D_004430C0[parts->world].unk0, parts->clump);
                }
            }
            RwCameraBeginUpdate(cam->camera);
            func_00121F30();
            RpWorldForAllClumps(D_004430C0[cam->world].unk0, (void *(*)(void *, void *))func_0011F760, &cam->id);
        }

        /* primitives drawn immediately */
        for (prim = (B3dDrawPrim *)D_00285E80; prim != NULL; prim = prim->next) {
            if (prim->camera == cam->id && (prim->flags & 1) && prim->sortMode == 1) {
                type = prim->flags >> 13;
                B3D_DRAW_PRIM(prim, type)
            }
        }

        /* depth-sorted primitives and clumps, drawn back to front */
        for (i = D_0044311C - 1; i >= 0; i--) {
            ((void **)D_004430EC)[i] = NULL;
        }
        if (cam->world != -1) {
            RpWorldForAllClumps(D_004430C0[cam->world].unk0, func_0011F7C8, &cam->id);
        }
        for (prim = (B3dDrawPrim *)D_00285E80; prim != NULL; prim = prim->next) {
            if (prim->camera == cam->id && (prim->flags & 1) && prim->sortMode == 2) {
                s32 bucket = D_0044313C * (prim->depth - D_0044314C) * (prim->depth - D_0044314C)
                             * (f32)D_0044311C;

                if (bucket >= D_0044311C) {
                    bucket = D_0044311C - 1;
                }
                if (bucket < 0) {
                    bucket = 0;
                }
                prim->link = ((void **)D_004430EC)[bucket];
                ((void **)D_004430EC)[bucket] = (void *)((u32)prim | 1);
            }
        }
        for (i = D_0044311C - 1; i >= 0; i--) {
            entry = ((void **)D_004430EC)[i];
            while (entry != NULL) {
                if ((u32)entry & 1) {
                    prim = (B3dDrawPrim *)((u32)entry & 0xFFFFFFFE);
                    type = prim->flags >> 13;
                    if (type == 0) {
                        func_0011CA00(prim);
                    } else if (type == 2) {
                        func_0011DE80(prim);
                    } else if (type == 4) {
                        func_0011EDC8(prim);
                    }
                    entry = prim->link;
                } else {
                    func_0011F920(entry, cam->id, 1);
                    entry = (void *)func_0011FF80(entry);
                }
            }
        }

        /* primitives drawn by layer after the world */
        for (i = D_0044311C - 1; i >= 0; i--) {
            ((void **)D_004430EC)[i] = NULL;
        }
        for (prim = (B3dDrawPrim *)D_00285E80; prim != NULL; prim = prim->next) {
            if (prim->camera == cam->id && (prim->flags & 1) && prim->sortMode == 3) {
                prim->link = ((void **)D_004430EC)[prim->layer];
                ((void **)D_004430EC)[prim->layer] = prim;
            }
        }
        for (i = 0; i < D_0044311C; i++) {
            for (prim = ((void **)D_004430EC)[i]; prim != NULL; prim = prim->link) {
                type = prim->flags >> 13;
                B3D_DRAW_PRIM(prim, type)
            }
        }

        /* DMA hooks drawn after the world */
        for (dma = (B3dDmaNode *)D_00285E88; dma != NULL; dma = dma->next) {
            if ((dma->flags & 1) && (dma->flags & 4) && dma->camera == cam->id) {
                if (dma->preDraw != NULL) {
                    dma->preDraw(dma->id);
                }
                if (dma->flags & 2) {
                    _rwDMAAddPkt(dma->packet, dma->size);
                }
                if (dma->postDraw != NULL) {
                    dma->postDraw(dma->id);
                }
            }
        }

        RwCameraEndUpdate(cam->camera);
        if (cam->postRender != NULL) {
            cam->postRender(cam->id);
        }
        for (model = (B3dModelParam *)D_00285E74; model != NULL; model = model->next) {
            if ((model->flags & 1) && model->world == cam->world && model->postRender != NULL) {
                model->postRender(model->id);
            }
        }
        if (cam->world != -1) {
            RpWorldRemoveCamera(D_004430C0[cam->world].unk0, cam->camera);
            RpWorldForAllClumps(D_004430C0[cam->world].unk0, func_0011FB30, D_004430C0[cam->world].unk0);
            RpWorldForAllLights(D_004430C0[cam->world].unk0, func_0011FB60, D_004430C0[cam->world].unk0);
        }

        /* unlock the texture-cache rasters this camera used */
        for (i = D_00443100 - 1; i >= 0; i--) {
            tex = &((B3dTexture *)D_004430D0)[i];
            if (tex->raster != NULL && tex->locked != 0 && tex->unk1 == cam->id) {
                if (tex->type == 1 || tex->type == 3) {
                    RpSkyTexCacheRasterLock(tex->raster, 0);
                    tex->locked = 0;
                } else {
                    func_00121FE8("B3D_Main::unlock texture type error %d \n", i);
                }
            }
        }
    }

    D_00443134 = now;
    return 1;
}

/* from work/b041/B3D_ShowRaster.c */
/* Shows the frame raster if a pending-show flag is set, then clears the flag. */
s32 B3D_ShowRaster(void)
{
    if (D_00285E6C != 0) {
        if (D_00443120 != 0) {
            RwRasterShowRaster(D_00285E6C, 0, 0);
        }
        D_00443120 = 0;
    }
    return 1;
}

/* from work/b041/B3D_SetImageTexture.c */
/* Builds a raster + texture in texture slot `handle` (or the first free one) from an RwImage chunk in memory. */
s32 B3D_SetImageTexture(s32 *chunk, s32 addressMode, s32 filterMode, s32 depth, s32 handle)
{
    B3dRwMemory mem;
    B3dTexture *entry;
    B3dRwImage *image;
    void *stream;
    s32 rasterFlags;
    s32 i;

    if (handle >= D_00443100) {
        func_00121FE8("B3D_ImageToTexture::handle = %d \n", handle);
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_00443100; i++) {
            if (((B3dTexture *)D_004430D0)[i].raster == NULL) {
                handle = i;
                break;
            }
        }
        if (handle < 0) {
            func_00121FE8("B3D_ImageToTexture::No Space Texture\n");
            return -1;
        }
    }
    entry = &((B3dTexture *)D_004430D0)[handle];
    if (entry->raster != NULL || entry->texture != NULL) {
        func_00121FE8("B3D_ImageToTexture::textureData Used\n");
        return -1;
    }
    RwTexDictionarySetCurrent(NULL);
    mem.start = chunk;
    mem.length = chunk[1] + 0xC;
    stream = RwStreamOpen(3, 1, &mem);
    if (stream == NULL) {
        func_00121FE8("B3D_ImageToTexture::RwStreamOpen ERROR\n");
        return -1;
    }
    if (RwStreamFindChunk(stream, 0x18, NULL, NULL) == 0) {
        func_00121FE8("B3D_ImageToTexture::RwStreamFindChunkerror\n");
        return -1;
    }
    image = RwImageStreamRead(stream);
    RwStreamClose(stream, &mem);
    if (image == NULL) {
        func_00121FE8("B3D_ImageToTexture::RwImageStreamRead error\n");
        return -1;
    }
    if (func_00121F00(image->width) != image->width) {
        func_00121FE8("B3D_ImageToTexture::width error handle = %d\n", handle);
    }
    if (func_00121F00(image->height) != image->height) {
        func_00121FE8("B3D_ImageToTexture::height error = %d \n", handle);
    }
    if (depth == -1) {
        depth = image->depth;
    }
    rasterFlags = 4; /* rwRASTERTYPETEXTURE */
    if (depth == 4) {
        rasterFlags |= 0x4500;
        if (image->width & 7) {
            func_00121FE8("B3D_ImageToTexture::width error handle = %d\n", handle);
        }
    } else if (depth == 8) {
        rasterFlags |= 0x2500;
        if (image->width & 7) {
            func_00121FE8("B3D_ImageToTexture::width error handle = %d\n", handle);
        }
    } else if (depth == 16) {
        rasterFlags |= 0x100;
        if (image->width & 3) {
            func_00121FE8("B3D_ImageToTexture::width error handle = %d\n", handle);
        }
    } else if (depth == 24) {
        rasterFlags |= 0x600;
        if (image->width & 7) {
            func_00121FE8("B3D_ImageToTexture::width error handle = %d\n", handle);
        }
    } else {
        rasterFlags |= 0x500;
        if (image->width & 1) {
            func_00121FE8("B3D_ImageToTexture::width error handle = %d\n", handle);
        }
    }
    entry->raster = RwRasterCreate(image->width, image->height, depth, rasterFlags);
    if (entry->raster == NULL) {
        func_00121FE8("B3D_SetImageTexture::RwRasterCreate error\n");
        RwImageDestroy(image);
        return -1;
    }
    entry->width = func_00121F00(image->width);
    entry->height = func_00121F00(image->height);
    if (RwRasterSetFromImage(entry->raster, image) == NULL) {
        func_00121FE8("B3D_SetImageTexture::RwRasterSetFromImage error\n");
        RwImageDestroy(image);
        RwRasterDestroy(entry->raster);
        entry->raster = NULL;
        return -1;
    }
    RwImageDestroy(image);
    entry->texture = RwTextureCreate(entry->raster);
    if (entry->texture == NULL) {
        func_00121FE8("B3D_SetImageTexture::RwTextureCreate error\n");
        RwRasterDestroy(entry->raster);
        return -1;
    }
    if (addressMode == 0) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFF00FF) | 0x1100;
    } else if (addressMode == 1) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFF00FF) | 0x3300;
    } else {
        func_00121FE8("texture Addresshing mode Error\n");
    }
    if (filterMode == 0) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFFFF00) | 1;
    } else {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFFFF00) | 2;
    }
    entry->unk2 = 0;
    entry->subRaster = NULL;
    entry->type = 0;
    entry->locked = 0;
    entry->unk1 = -1;
    return handle;
}

/* from work/b041/B3D_MakeCameraTexture.c */
/* Creates a render-target raster + texture (with a Z raster) in texture slot `handle` or the first free one. */
s32 B3D_MakeCameraTexture(s32 depth, s32 width, s32 height, s32 addressMode, s32 filterMode, s32 handle)
{
    B3dTexture *entry;
    s32 i;

    if (handle >= D_00443100) {
        func_00121FE8("B3D_MakeCameraTexture::handle = %d \n", handle);
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_00443100; i++) {
            if (((B3dTexture *)D_004430D0)[i].raster == NULL) {
                handle = i;
                break;
            }
        }
        if (handle < 0) {
            func_00121FE8("B3D_MakeCameraTexture::No Space Texture\n");
            return -1;
        }
    }
    entry = &((B3dTexture *)D_004430D0)[handle];
    if (entry->raster != NULL || entry->texture != NULL) {
        func_00121FE8("B3D_MakeCameraTexture::textureData Used\n");
        return -1;
    }
    RwTexDictionarySetCurrent(NULL);
    entry->raster = RwRasterCreate(width, height, depth, 5);
    if (entry->raster == NULL) {
        func_00121FE8("B3D_MakeCameraTexture::RwRasterCreate error\n");
        return -1;
    }
    entry->width = func_00121F00(width);
    entry->height = func_00121F00(height);
    entry->texture = RwTextureCreate(entry->raster);
    if (entry->texture == NULL) {
        func_00121FE8("B3D_MakeCameraTexture::RwTextureCreate error\n");
        RwRasterDestroy(entry->raster);
        return -1;
    }
    if (addressMode == 0) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFF00FF) | 0x1100;
    } else if (addressMode == 1) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFF00FF) | 0x3300;
    } else {
        func_00121FE8(D_003B4428);
    }
    if (filterMode == 0) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFFFF00) | 1;
    } else {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFFFF00) | 2;
    }
    entry->subRaster = RwRasterCreate(width, height, depth, 1);
    if (entry->subRaster == NULL) {
        func_00121FE8("B3D_MakeCameraTexture::RwRasterCreate error\n");
        RwTextureDestroy(entry->texture);
        entry->raster = NULL;
        entry->texture = NULL;
        return -1;
    }
    entry->type = 1;
    entry->unk1 = -1;
    entry->locked = 0;
    entry->unk2 = 0;
    return handle;
}

/* from work/b041/B3D_MakeNullTexture.c */
/* Creates an empty texture (raster + texture, contents undefined) in texture slot `handle` or the first free one. */
s32 B3D_MakeNullTexture(s32 depth, s16 width, s16 height, s32 addressMode, s32 filterMode, s32 handle)
{
    B3dTexture *entry;
    s32 rasterFlags;
    s32 i;

    if (handle >= D_00443100) {
        func_00121FE8("B3D_MakeMovieTexture::handle = %d \n", handle);
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_00443100; i++) {
            if (((B3dTexture *)D_004430D0)[i].raster == NULL) {
                handle = i;
                break;
            }
        }
        if (handle < 0) {
            func_00121FE8("B3D_MakeMovieTexture::No Space Texture\n");
            return -1;
        }
    }
    entry = &((B3dTexture *)D_004430D0)[handle];
    if (entry->raster != NULL || entry->texture != NULL) {
        func_00121FE8("B3D_MakeMovieTexture::textureData Used\n");
        return -1;
    }
    RwTexDictionarySetCurrent(NULL);
    rasterFlags = 4; /* rwRASTERTYPETEXTURE */
    if (depth == 4) {
        rasterFlags |= 0x4500;
    } else if (depth == 8) {
        rasterFlags |= 0x2500;
    } else if (depth == 16) {
        rasterFlags |= 0x100;
    } else if (depth == 24) {
        rasterFlags |= 0x600;
    } else {
        rasterFlags |= 0x500;
    }
    entry->raster = RwRasterCreate(width, height, depth, rasterFlags);
    entry->width = func_00121F00(width);
    entry->height = func_00121F00(height);
    if (entry->raster == NULL) {
        func_00121FE8("B3D_MakeMovieTexture::RwRasterCreate error\n");
        return -1;
    }
    entry->texture = RwTextureCreate(entry->raster);
    if (entry->texture == NULL) {
        func_00121FE8("B3D_MakeMovieTexture::RwTextureCreate error\n");
        RwRasterDestroy(entry->raster);
        return -1;
    }
    if (addressMode == 0) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFF00FF) | 0x1100;
    } else if (addressMode == 1) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFF00FF) | 0x3300;
    } else {
        func_00121FE8(D_003B4428);
    }
    if (filterMode == 0) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFFFF00) | 1;
    } else {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFFFF00) | 2;
    }
    entry->type = 3;
    entry->unk1 = -1;
    entry->locked = 0;
    entry->unk2 = 0;
    return handle;
}

/* from work/b042/B3D_MakeSubRaster.c */
/* Creates a texture slot (a free one if handle < 0) holding sub-rasters of the two frame buffers; returns the handle or -1. */
s32 B3D_MakeSubRaster(s32 x, s32 y, s32 w, s32 h, s32 handle)
{
    B3dRwRect rect;
    B3dTexture *tex;
    s32 i;

    if (handle >= D_00443100) {
        func_00121FE8("B3D_MakeSubRaster::handle = %d \n", handle);
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_00443100; i++) {
            if (((B3dTexture *)D_004430D0)[i].raster == NULL) {
                handle = i;
                break;
            }
        }
        if (handle < 0) {
            func_00121FE8("B3D_MakeSubRaster::No Space Texture\n");
            return -1;
        }
    }
    RwTexDictionarySetCurrent(NULL);
    tex = &((B3dTexture *)D_004430D0)[handle];
    if (tex->raster != NULL || tex->texture != NULL) {
        func_00121FE8("B3D_MakeSubRaster::textureData Used\n");
        return -1;
    }
    tex->raster = RwRasterCreate(0, 0, 0, 2);
    if (tex->raster == NULL) {
        func_00121FE8("B3D_MakeSubRaster::RwRasterCreate error \n");
        return -1;
    }
    tex->subRaster = RwRasterCreate(0, 0, 0, 1);
    if (tex->subRaster == NULL) {
        func_00121FE8("B3D_MakeSubRaster::RwRasterCreate error \n");
        RwRasterDestroy(tex->raster);
        return -1;
    }
    rect.x = x;
    rect.y = y;
    rect.w = w;
    rect.h = h;
    RwRasterSubRaster(tex->raster, D_00285E6C, &rect);
    RwRasterSubRaster(tex->subRaster, D_00285E70, &rect);
    tex->type = 2;
    tex->unk2 = 0;
    return handle;
}

/* from work/b042/B3D_UnlockTexture.c */
/* Unlocks the cached raster of a type 1/3 texture slot; returns 1, or -1 if nothing could be unlocked. */
s32 B3D_UnlockTexture(s32 handle)
{
    B3dTexture *tex;

    if (handle < D_00443100 && handle >= 0) {
        tex = &D_004430D0[handle];
        if (tex->type == 1 || tex->type == 3) {
            if (tex->raster != NULL && tex->locked != 0) {
                RpSkyTexCacheRasterLock(tex->raster, 0);
                tex->locked = 0;
                return 1;
            }
        }
    }
    func_00121FE8("B3D_UnlockTexture::handle = %d \n", handle);
    return -1;
}

/* from work/b042/B3D_DelTexture.c */
/* Frees a texture slot: destroys its sub-raster, unlocks and destroys its texture/raster; 1 on success, -1 on error. */
s32 B3D_DelTexture(s32 handle)
{
    B3dTexture *tex;

    if (handle < 0 || handle >= D_00443100) {
        func_00121FE8("B3D_DelRaster:: handle error \n");
        return -1;
    }
    tex = &D_004430D0[handle];
    if (tex->raster == NULL) {
        func_00121FE8("B3D_DelRaster::textureData[handle] == NULL \n");
        return -1;
    }
    if (tex->subRaster != NULL) {
        if (RwRasterDestroy(tex->subRaster) == 1) {
            tex->subRaster = NULL;
        } else {
            func_00121FE8("B3D_DelTexture::RwRasterDestroy error %d\n", handle);
        }
    }
    if (tex->locked != 0) {
        RpSkyTexCacheRasterLock(tex->raster, 0);
        tex->locked = 0;
    }
    if (tex->texture != NULL) {
        if (RwTextureDestroy(tex->texture) != 1) {
            func_00121FE8("B3D_DelTexture::RwRasterDestroy error %d\n", handle);
            return -1;
        }
        tex->raster = NULL;
        tex->texture = NULL;
    }
    if (tex->raster != NULL) {
        if (RwRasterDestroy(tex->raster) != 1) {
            func_00121FE8("B3D_DelTexture::RwRasterDestroy error %d\n", handle);
            return -1;
        }
        tex->raster = NULL;
    }
    tex->unk1 = -1;
    return 1;
}

/* from work/b042/B3D_GetTexture.c */
/* Returns the texture slot for a handle, or NULL (with a debug message) if the handle is out of range. */
B3dTexture *B3D_GetTexture(s32 handle)
{
    if (handle < 0 || handle >= D_00443100) {
        func_00121FE8("B3D_GetRaster:: handle error \n", handle);
        return NULL;
    }
    return &D_004430D0[handle];
}

/* from work/b042/B3D_TextureSetModelMaterial.c */
/* Applies a texture slot's texture to a material of every atomic in a model's clump; 1 on success, -1 on error. */
s32 B3D_TextureSetModelMaterial(s32 modelHn, s32 material, s32 textureHn)
{
    B3dTexture *tex;
    B3dModel *model;
    B3dTexMaterialArg arg;

    if (textureHn < 0 || textureHn >= D_00443100) {
        func_00121FE8("B3D_TextureSetModelMaterial::textureHn Error %d \n", textureHn);
        return -1;
    }
    tex = &D_004430D0[textureHn];
    if (tex->raster == NULL || tex->type == 2) {
        func_00121FE8("B3D_TextureSetModelMaterial::dataType or raster Error \n");
        return -1;
    }
    if (modelHn >= 0 && modelHn < D_004430F4) {
        model = &D_004430C4[modelHn];
        if (model->clump != NULL) {
            arg.texture = tex->texture;
            arg.material = material;
            RpClumpForAllAtomics(model->clump, func_00120628, &arg);
            return 1;
        }
    }
    func_00121FE8("B3D_TextureSetModelMaterial::modelHn Error %d \n", modelHn);
    return -1;
}

/* from work/b042/B3D_TextureSetSceneMaterial.c */
/* Applies a texture slot's texture to a material of every material in a scene's world; 1 on success, -1 on error. */
s32 B3D_TextureSetSceneMaterial(s32 sceneHn, s32 material, s32 textureHn)
{
    B3dTexture *tex;
    void **world;
    B3dTexMaterialArg arg;

    if (textureHn < 0 || textureHn >= D_00443100) {
        func_00121FE8("B3D_TextureSetSceneMaterial::textureHn Error %d \n", textureHn);
        return -1;
    }
    tex = &D_004430D0[textureHn];
    if (tex->raster == NULL || tex->type == 2) {
        func_00121FE8("B3D_TextureSetSceneMaterial::dataType or raster Error \n");
        return -1;
    }
    if (sceneHn >= 0 && sceneHn < D_004430F0) {
        world = &D_004430C0[sceneHn];
        if (*world != NULL) {
            arg.texture = tex->texture;
            arg.material = material;
            RpWorldForAllMaterials(*world, func_00120748, &arg);
            return 1;
        }
    }
    func_00121FE8("B3D_TextureSetSceneMaterial:: sceneHn error %d \n", sceneHn);
    return -1;
}

/* from work/b042/B3D_SetTextureDictionary.c */
/* Reads a texture dictionary from an in-memory RW chunk into a slot (a free one if handle < 0); returns the handle or -1. */
s32 B3D_SetTextureDictionary(B3dChunkHeader *data, s32 handle)
{
    B3dRwMemory memory;
    void *stream;
    void *texDic;
    s32 i;

    if (handle >= D_00443104) {
        func_00121FE8("B3D_SetTextureDictionary::handle = %d \n", handle);
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_00443104; i++) {
            if (D_004430D4[i].unk0 == NULL) {
                handle = i;
                break;
            }
        }
        if (handle < 0) {
            func_00121FE8("B3D_SetTextureDictionary::No Space TextureDictionary %d\n", handle);
            return -1;
        }
    }
    if (D_004430D4[handle].unk0 != NULL) {
        func_00121FE8("B3D_SetTextureDictionary::texDic Used %d\n", handle);
        return -1;
    }
    memory.start = data;
    memory.length = data->length + 0xC;
    stream = RwStreamOpen(3, 1, &memory);
    if (stream == NULL) {
        func_00121FE8("B3D_SetTextureDictionary::RwStreamOpen ERROR %d\n", handle);
        return -1;
    }
    if (RwStreamFindChunk(stream, 0x16, NULL, NULL) == 0) {
        func_00121FE8("B3D_SetTextureDictionary::RwStreamFindChunk error %d\n", handle);
        return -1;
    }
    texDic = RwTexDictionaryStreamRead(stream);
    RwStreamClose(stream, &memory);
    if (texDic == NULL) {
        func_00121FE8("B3D_SetTextureDictionary::RwTexDictionaryStreamRead error %d\n", handle);
        return -1;
    }
    D_004430D4[handle].unk0 = texDic;
    return handle;
}

/* from work/b042/B3D_GetTextureDictionary.c */
/* Returns the texture dictionary slot for a handle, or NULL (with a debug message) if out of range. */
B3dTexDic *B3D_GetTextureDictionary(s32 handle)
{
    if (handle >= D_00443104 || handle < 0) {
        func_00121FE8("B3D_GetTextureDictionary::handle error\n");
        return NULL;
    }
    return &D_004430D4[handle];
}

/* from work/b042/B3D_DelTextureDictionary.c */
/* Destroys the texture dictionary in a slot and clears it; returns 1, 0 on destroy failure, -1 on bad handle. */
s32 B3D_DelTextureDictionary(s32 handle)
{
    if (handle >= D_00443104 || handle < 0) {
        func_00121FE8("B3D_DelTextureDictionary::handle error\n");
        return -1;
    }
    RwTexDictionarySetCurrent(NULL);
    if (D_004430D4[handle].unk0 != NULL) {
        if (RwTexDictionaryDestroy(D_004430D4[handle].unk0) == 1) {
            D_004430D4[handle].unk0 = NULL;
        } else {
            func_00121FE8("B3D_DelTextureDictionary::RwTexDictionaryDestroy error %d \n", handle);
            return 0;
        }
    } else {
        func_00121FE8("B3D_DelTextureDictionary::texDicData[handle].texDic == NULL\n");
    }
    return 1;
}

/* from work/b043/B3D_SetScene.c */
/* Reads a scene (RpWorld) from an in-memory RenderWare stream into the given slot (or the first free one), using the given texture dictionary (a temporary one for a negative handle); returns the handle or -1. */
s32 B3D_SetScene(B3dSceneFile *file, s32 texDic, s32 handle)
{
    B3dStreamMemory mem;
    void *stream;
    void *world;
    s32 i;

    if (handle >= D_004430F0) {
        func_00121FE8("B3D_SetScene::handle = %d \n", handle);
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_004430F0; i++) {
            if (D_004430C0[i].unk0 == NULL) {
                handle = i;
                break;
            }
        }
        if (handle < 0) {
            func_00121FE8("B3D_SetScene::No Space sceneData\n");
            return -1;
        }
    }
    if (D_004430C0[handle].unk0 != NULL) {
        func_00121FE8("B3D_SetScene::sceneData[%d] Used\n", handle);
        return -1;
    }
    if (texDic < 0) {
        RwTexDictionarySetCurrent(RwTexDictionaryCreate());
    } else if (texDic >= D_00443104) {
        func_00121FE8("B3D_SetScene::texdicHn invalid. [%d]\n", handle);
    } else if (D_004430D4[texDic].unk0 != NULL) {
        RwTexDictionarySetCurrent(D_004430D4[texDic].unk0);
    } else {
        func_00121FE8("B3D_SetScene::texdicHn invalid. [%d]\n", handle);
    }
    mem.start = file;
    mem.length = file->size + 12;
    stream = RwStreamOpen(3, 1, &mem);
    if (stream == NULL) {
        func_00121FE8("B3D_SetScene::RwStreamOpen ERROR\n");
        return -1;
    }
    if (RwStreamFindChunk(stream, 0xB, NULL, NULL) == 0) {
        func_00121FE8("B3D_SetScene::RwStreamFindChunk error\n");
        return -1;
    }
    world = RpWorldStreamRead(stream);
    RwStreamClose(stream, &mem);
    if (world == NULL) {
        func_00121FE8("B3D_SetScene:: RpWorldStreamRead error\n");
        return -1;
    }
    D_004430C0[handle].unk0 = world;
    if (texDic < 0) {
        RwTexDictionaryDestroy(RwTexDictionaryGetCurrent());
    }
    return handle;
}

/* from work/b043/B3D_MakeSceneSpace.c */
/* Creates an empty scene (RpWorld) with the given bounding box in the given slot (or the first free one for a negative handle); returns the handle or -1. */
s32 B3D_MakeSceneSpace(B3dV3d *sup, B3dV3d *inf, s32 handle)
{
    B3dBBox bbox;
    s32 i;

    if (handle >= D_004430F0) {
        func_00121FE8("B3D_MakeSceneSpace::handle = %d \n", handle);
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_004430F0; i++) {
            if (D_004430C0[i].unk0 == NULL) {
                handle = i;
                break;
            }
        }
        if (handle < 0) {
            func_00121FE8("B3D_MakeSceneSpace::No Space sceneData\n");
            return -1;
        }
    }
    if (D_004430C0[handle].unk0 != NULL) {
        func_00121FE8("B3D_MakeSceneSpace::sceneData[%d] Used\n", handle);
        return -1;
    }
    bbox.inf.x = inf->x;
    bbox.inf.y = inf->y;
    bbox.inf.z = inf->z;
    bbox.sup.x = sup->x;
    bbox.sup.y = sup->y;
    bbox.sup.z = sup->z;
    if ((D_004430C0[handle].unk0 = RpWorldCreate(&bbox)) == NULL) {
        func_00121FE8("B3D_MakeSceneSpace::RpWorldCreate error\n");
        return -1;
    }
    return handle;
}

/* from work/b043/B3D_DelScene.c */
/* Destroys the scene (RpWorld) of the given handle and frees its slot; returns 1 on success, -1 on error. */
s32 B3D_DelScene(s32 id)
{
    if (id < 0 || id >= D_004430F0) {
        func_00121FE8("B3D_DelScene::handle = %d \n", id);
        return -1;
    }
    if (D_004430C0[id].unk0 != NULL) {
        if (RpWorldDestroy(D_004430C0[id].unk0) == 1) {
            D_004430C0[id].unk0 = NULL;
        } else {
            func_00121FE8("B3D_DelScene::RpWorldDestroy error %d \n", id);
            return -1;
        }
    } else {
        func_00121FE8("B3D_DelScene:: sceneData[%d] == NULL\n", id);
        return -1;
    }
    return 1;
}

/* from work/b043/B3D_GetScene.c */
/* Returns a pointer to the scene (RpWorld) slot of the given handle, or NULL for an invalid handle. */
void **B3D_GetScene(s32 handle)
{
    if (handle < 0 || handle >= D_004430F0) {
        func_00121FE8("B3D_GetScene::handle = %d \n", handle);
        return NULL;
    }
    return &D_004430C0[handle];
}

/* from work/b043/B3D_SceneReplaceTexture.c */
/* Makes the given texture dictionary current (none for a negative handle) and re-binds the textures of every material of the scene. */
s32 B3D_SceneReplaceTexture(s32 param, s32 texDic, s32 handle)
{
    s32 data;
    B3dSceneSlot *slot;

    data = param;
    if (handle < 0 || handle > D_004430F4) {
        func_00121FE8("B3D_SceneReplaceTexture::modelHandle Error %d\n", handle);
        return -1;
    }
    slot = &D_004430C0[handle];
    if (slot->unk0 == NULL) {
        func_00121FE8("B3D_SceneReplaceTexture::clump == NULL Error %d\n", handle);
        return -1;
    }
    if (texDic >= D_00443104) {
        func_00121FE8("B3D_SceneReplaceTexture::texDic Error %d\n", texDic);
        return -1;
    }
    if (texDic < 0) {
        RwTexDictionarySetCurrent(NULL);
    } else {
        RwTexDictionarySetCurrent(D_004430D4[texDic].unk0);
    }
    RpWorldForAllMaterials(slot->unk0, func_00120850, &data);
    return 1;
}

/* from work/b043/B3D_SceneSetMaterialAlpha.c */
/* Sets the alpha of every material of the given scene (RpWorld) through a material callback. */
s32 B3D_SceneSetMaterialAlpha(u8 alpha, s32 handle, s32 mode)
{
    B3dMaterialAlphaArg arg;
    B3dSceneSlot *slot;

    if (handle < 0 || handle > D_004430F4) {
        func_00121FE8("B3D_SceneSetMaterialAlpha::modelHandle Error %d\n", handle);
        return -1;
    }
    slot = &D_004430C0[handle];
    if (slot->unk0 == NULL) {
        func_00121FE8("B3D_SceneSetMaterialAlpha::clump == NULL Error %d\n", handle);
        return -1;
    }
    arg.material = mode;
    arg.alpha = alpha;
    RpWorldForAllMaterials(slot->unk0, func_00120400, &arg);
    return 1;
}

/* from work/b044/B3D_SetModel.c */
/* Loads a clump from an in-memory RenderWare stream into a model slot (a free one when handle < 0) and sets up its hierarchies. */
s32 B3D_SetModel(B3dChunkHeader *data, s32 texDicHandle, s32 handle)
{
    B3dModel *model;
    B3dHAnimHierarchy *hierarchy;
    B3dStreamMemory memory;
    void *stream;
    s32 flags;
    s32 maxKeyFrameSize;
    s32 i;

    if (handle >= D_004430F4) {
        func_00121FE8("B3D_SetModel::handle = %d \n", handle);
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_004430F4; i++) {
            if (((B3dModel *)D_004430C4)[i].clump == NULL) {
                handle = i;
                break;
            }
        }
        if (handle < 0) {
            func_00121FE8("B3D_SetModel::No Space modelData\n");
            return -1;
        }
    }
    model = &((B3dModel *)D_004430C4)[handle];
    if (model->clump != NULL) {
        func_00121FE8("B3D_SetModel::modelData[%d] Used\n", handle);
        return -1;
    }
    model->unk8 = -1;
    model->next = NULL;
    model->parent = -1;
    model->jointNode = -1;
    model->parentFrame = NULL;
    model->unkE = 0;
    model->hierarchy[0] = NULL;
    model->hierarchy[1] = NULL;
    model->hierarchy[2] = NULL;
    model->unk28 = -1;
    model->unk54 = 0;
    model->unk58 = 0;
    model->unk2A = -1;
    if (texDicHandle < 0) {
        RwTexDictionarySetCurrent(RwTexDictionaryCreate());
    } else if (texDicHandle >= D_00443104) {
        func_00121FE8("B3D_SetModel::texdicHn invalid. [%d]\n", handle);
    } else if (D_004430D4[texDicHandle].unk0 != NULL) {
        RwTexDictionarySetCurrent(D_004430D4[texDicHandle].unk0);
    } else {
        func_00121FE8("B3D_SetModel::texdicHn invalid. [%d]\n", handle);
    }
    memory.start = data;
    memory.length = data->length + sizeof(B3dChunkHeader);
    stream = RwStreamOpen(3, 1, &memory);
    if (stream == NULL) {
        func_00121FE8("B3D_SetModel::RwStreamOpen ERROR\n");
        return -1;
    }
    if (RwStreamFindChunk(stream, 0x10, NULL, NULL) == 0) {
        func_00121FE8("B3D_SetModel::RwStreamFindChunk error\n");
        return -1;
    }
    model->clump = RpClumpStreamRead(stream);
    RwStreamClose(stream, &memory);
    if (((B3dModel *)D_004430C4)[handle].clump == NULL) {
        func_00121FE8("B3D_SetModel:: RpClumpStreamRead error\n");
        return -1;
    }
    hierarchy = func_0011BF18(model->clump);
    model->hierarchy[0] = hierarchy;
    if (hierarchy != NULL) {
        flags = hierarchy->flags | 0x3000;
        hierarchy->flags = flags;
        RtAnimInterpolatorSetKeyFrameCallBacks(model->hierarchy[0]->interpolator, 1);
        RpHAnimHierarchyAttach(model->hierarchy[0]);
        maxKeyFrameSize = model->hierarchy[0]->interpolator->unk20;
        model->hierarchy[1] = RpHAnimHierarchyCreateFromHierarchy(model->hierarchy[0], flags, maxKeyFrameSize);
        if (model->hierarchy[1] != NULL) {
            RtAnimInterpolatorSetKeyFrameCallBacks(model->hierarchy[1]->interpolator, 1);
        } else {
            func_00121FE8("B3D_SetModel::RpHAnimHierarchyCreateFromHierarchy error\n");
        }
        model->hierarchy[2] = RpHAnimHierarchyCreateFromHierarchy(model->hierarchy[0], flags, maxKeyFrameSize);
        if (model->hierarchy[2] != NULL) {
            RtAnimInterpolatorSetKeyFrameCallBacks(model->hierarchy[2]->interpolator, 1);
        } else {
            func_00121FE8("B3D_SetModel::RpHAnimHierarchyCreateFromHierarchy error\n");
        }
    }
    RwFrameUpdateObjects(model->clump->frame);
    RpClumpForAllAtomics(model->clump, func_0011C020, NULL);
    RpClumpForAllAtomics(model->clump, func_00120D08, &model->unk4C);
    RpClumpForAllAtomics(model->clump, func_0011FB90, NULL);
    model->matrix = &model->clump->frame->modelling;
    B3D_MATRIX_SET_IDENTITY(&model->clump->frame->modelling);
    RwFrameOrthoNormalize(model->clump->frame);
    if (handle == 0) {
        model->next = D_00285E74;
        D_00285E74 = model;
    } else {
        for (i = handle - 1; i >= 0; i--) {
            if (((B3dModel *)D_004430C4)[i].clump != NULL) {
                model->next = ((B3dModel *)D_004430C4)[i].next;
                ((B3dModel *)D_004430C4)[i].next = model;
                break;
            }
        }
        if (i < 0) {
            model->next = D_00285E74;
            D_00285E74 = model;
        }
    }
    if (texDicHandle < 0) {
        RwTexDictionaryDestroy(RwTexDictionaryGetCurrent());
    }
    return handle;
}

/* from work/b044/B3D_ModelResetMorphLink.c */
/* Resets the morph targets of every atomic in a model to the given range and re-collects its morph data. */
s32 B3D_ModelResetMorphLink(s32 start, s32 end, s32 handle)
{
    B3dModel *model;
    B3dMorphLinkArg arg;

    if (handle >= D_004430F4 || handle < 0) {
        func_00121FE8("B3D_ModelResetMorphLink::handle = %d \n", handle);
        return -1;
    }
    model = &((B3dModel *)D_004430C4)[handle];
    if (model->clump == NULL) {
        func_00121FE8("B3D_ModelResetMorphLink::modelData[%d] No Used\n", handle);
        return -1;
    }
    arg.start = start;
    arg.end = end;
    RpClumpForAllAtomics(model->clump, func_00120B48, &arg);
    RpClumpForAllAtomics(model->clump, func_00120D08, &model->unk4C);
    return 1;
}

/* from work/b044/nonmatching/B3D_DelModel.c */
/* Deletes a model: refuses if it is jointed to a parent or has children, then frees its hierarchies, unlinks it and destroys its clump. */
s32 B3D_DelModel(s32 handle)
{
    B3dModel *model;
    B3dModel *other;
    s32 i;

    if (handle >= D_004430F4 || handle < 0) {
        func_00121FE8("B3D_DelModel::handle error %d\n", handle);
        return 0;
    }
    model = &D_004430C4[handle];
    if (model->clump == NULL) {
        func_00121FE8("B3D_DelModel::modelData[%d] No Use..\n", handle);
        return 0;
    }
    if (model->parent != -1) {
        func_00121FE8("B3D_DelModel::parentsModel\n");
        return 0;
    }
    for (other = D_00285E74; other != NULL; other = other->next) {
        if (other->parent == handle) {
            func_00121FE8("B3D_DelModel::parentsModel \n");
            return 0;
        }
    }
    if (model->hierarchy[0] != NULL) {
        RpHAnimHierarchyDetach(model->hierarchy[0]);
        for (i = 0; i < 3; i++) {
            if (model->hierarchy[i] != NULL) {
                RpHAnimHierarchyDestroy(model->hierarchy[i]);
                model->hierarchy[i] = NULL;
            }
        }
    }
    if (model == D_00285E74) {
        D_00285E74 = model->next;
    } else {
        for (other = D_00285E74; other != NULL; other = other->next) {
            if (other->next == model) {
                other->next = model->next;
                break;
            }
        }
    }
    model->matrix = NULL;
    if (RpClumpDestroy(model->clump) == 1) {
        model->clump = NULL;
        model->unk54 = 0;
        model->unk58 = 0;
        return 1;
    }
    func_00121FE8("B3D_DelModel::RpClumpDestroy error %d \n", handle);
    return -1;
}

/* from work/b044/B3D_GetModel.c */
/* Returns the model slot for a handle, or NULL (with a debug message) if the handle is invalid. */
B3dModel *B3D_GetModel(s32 handle)
{
    if (handle >= D_004430F4 || D_004430F4 < 0) {
        func_00121FE8("B3D_GetModel::handle error\n", handle);
        return NULL;
    }
    return &D_004430C4[handle];
}

/* from work/b044/B3D_JointModel.c */
/* Attaches a child model's frame to a node of a parent model's hierarchy, resetting the child's transforms. */
s32 B3D_JointModel(s32 parentHandle, s32 childHandle, s32 parentNodeId, s32 childNodeId)
{
    B3dModel *parent;
    B3dModel *child;
    B3dRwFrame *parentFrame;
    B3dRwFrame *childFrame;
    s32 i;

    if (parentHandle >= D_004430F4 || parentHandle < 0 || childHandle >= D_004430F4 || childHandle < 0) {
        func_00121FE8("B3D_JointModel::handle error...\n");
        return 0;
    }
    parent = &((B3dModel *)D_004430C4)[parentHandle];
    child = &((B3dModel *)D_004430C4)[childHandle];
    if (parent->clump == NULL || child->clump == NULL) {
        func_00121FE8("B3D_JointModel::modelData no use error...\n");
        return 0;
    }
    if (child->parent != -1) {
        func_00121FE8("B3D_JointModel:: error...\n");
        return 0;
    }
    B3D_MATRIX_SET_IDENTITY(child->matrix);
    B3D_MATRIX_SET_IDENTITY(&child->clump->frame->modelling);
    RwFrameUpdateObjects(child->clump->frame);
    if (parentNodeId == -1 || parent->hierarchy[0] == NULL) {
        func_00121FE8("B3D_JointModel::parentsNodeID error\n");
        return 0;
    }
    parentFrame = func_0011C238(parent->hierarchy[0], parentNodeId);
    if (parentFrame == NULL) {
        func_00121FE8("B3D_JointModel::parentsNodeID error\n");
        return 0;
    }
    if (childNodeId == -1 || child->hierarchy[0] == NULL
        || (childFrame = func_0011C238(child->hierarchy[0], childNodeId)) == NULL) {
        func_00121FE8("B3D_JointModel::childNodeID error\n");
        return 0;
    }
    if (child->hierarchy[0] != NULL) {
        child->hierarchyFlags = child->hierarchy[0]->flags;
        for (i = 0; i < 3; i++) {
            child->hierarchy[i]->flags = 0x1000;
        }
    }
    child->parentFrame = childFrame->parent;
    child->parent = parentHandle;
    if (child->hierarchy[0] != NULL) {
        child->jointNode = childNodeId;
    } else {
        child->jointNode = -1;
    }
    RwFrameAddChild(parentFrame, childFrame);
    return 1;
}

/* from work/b045/B3D_RemoveChildModel.c */
/* Detaches a model from the joint node of its parent model and re-links it to its previous parent frame. */
s32 B3D_RemoveChildModel(s32 id)
{
    B3dModel *model;
    B3dRwFrame *frame;
    u32 i;

    if (id >= D_004430F4 || id < 0 || (model = &D_004430C4[id])->clump == NULL || model->parent == -1) {
        func_00121FE8("B3D_RemoveChildModel::handle error...\n");
        return 0;
    }
    if (model->hierarchy[0] != NULL && model->jointNode != -1) {
        frame = func_0011C238(model->hierarchy[0], model->jointNode);
    } else {
        func_00121FE8("B3D_RemoveChildModel::jointNodeID error...%d\n", model->jointNode);
        return 0;
    }
    if (frame == NULL) {
        func_00121FE8("B3D_RemoveChildModel::jointNodeID error...%d\n", model->jointNode);
        return 0;
    }
    RwFrameRemoveChild(frame);
    if (model->parentFrame != NULL) {
        RwFrameAddChild(model->parentFrame, frame);
    }
    model->jointNode = model->parent = -1;
    model->parentFrame = NULL;
    if (model->hierarchy[0] != NULL) {
        for (i = 0; i < 3; i++) {
            model->hierarchy[i]->flags = model->hierarchyFlags;
        }
    }
    return 1;
}

/* from work/b045/B3D_AddGeometry.c */
/* Clones the atomic on node srcNode of model srcId and attaches the copy to node node of model id. */
s32 B3D_AddGeometry(s32 id, s32 node, s32 srcId, s32 srcNode)
{
    B3dModel *model;
    B3dModel *src;
    B3dRwFrame *frame;
    B3dRwFrame *srcFrame;
    void *atomic;
    void *clone;

    if (id >= D_004430F4 || id < 0 || srcId >= D_004430F4 || srcId < 0) {
        func_00121FE8("B3D_AddGeometry::modelHandle assrat\n");
        return 0;
    }
    model = &D_004430C4[id];
    src = &D_004430C4[srcId];
    if (node == -1 || model->hierarchy[0] == NULL) {
        func_00121FE8("B3D_AddGeometry::nodeID1 error %d\n", node);
        return 0;
    }
    frame = func_0011C238(model->hierarchy[0], node);
    if (frame == NULL) {
        func_00121FE8("B3D_AddGeometry::nodeID1 error %d\n", node);
        return 0;
    }
    if (func_00120050(frame) != NULL) {
        func_00121FE8("B3D_AddGeometry::atomic already attach %d %d\n", id, node);
    }
    if (srcNode == -1 || src->hierarchy[0] == NULL) {
        func_00121FE8("B3D_AddGeometry::nodeID2 error %d\n", srcNode);
        return 0;
    }
    srcFrame = func_0011C238(src->hierarchy[0], srcNode);
    if (srcFrame == NULL) {
        func_00121FE8("B3D_AddGeometry::nodeID2 error %d\n", srcNode);
        return 0;
    }
    atomic = func_00120050(srcFrame);
    if (atomic != NULL) {
        clone = RpAtomicClone(atomic);
        if (clone != NULL) {
            RpClumpAddAtomic(model->clump, clone);
            if (RpAtomicSetFrame(clone, frame) == NULL) {
                func_00121FE8("B3D_AddGeometry::RpAtomicSetFrame error %d %d \n", id, node);
                return 0;
            }
        } else {
            func_00121FE8("B3D_AddGeometry::cloneAtomic == NULL\n");
            return 0;
        }
    } else {
        func_00121FE8("B3D_AddGeometry::atomic null error %d\n", srcNode);
        return 0;
    }
    return 1;
}

/* from work/b045/B3D_RemoveGeometry.c */
/* Removes and destroys the atomic on node node of model id (node -1: all atomics of the model). */
s32 B3D_RemoveGeometry(s32 id, s32 node)
{
    B3dModel *model;
    B3dRwFrame *frame;
    void *atomic;

    if (id >= D_004430F4 || id < 0 || (model = &D_004430C4[id])->clump == NULL) {
        func_00121FE8("B3D_RemoveGeometry::handle error\n");
        return 0;
    }
    if (node != -1) {
        if (model->hierarchy[0] != NULL) {
            frame = func_0011C238(model->hierarchy[0], node);
        } else {
            frame = model->clump->frame;
        }
        if (frame != NULL) {
            atomic = func_00120050(frame);
            if (atomic != NULL) {
                RpAtomicSetFrame(atomic, NULL);
                RpClumpRemoveAtomic(model->clump, atomic);
                if (RpAtomicDestroy(atomic) == 0) {
                    func_00121FE8("B3D_RemoveGeometry::RpAtomicDestroy error %d %d \n", id, node);
                    return -1;
                }
            } else {
                func_00121FE8("B3D_RemoveGeometry::FrameGetAtomic error %d %d \n", id, node);
            }
        } else {
            func_00121FE8("B3D_RemoveGeometry::nodeID error %d %d \n", id, node);
        }
    } else {
        RpClumpForAllAtomics(model->clump, func_001200A0, model->clump);
    }
    return 1;
}

/* from work/b045/B3D_CloneModel.c */
/* Clones model id into slot newId (newId < 0: first free slot) and links it into the model list; returns the new slot. */
s32 B3D_CloneModel(s32 id, s32 newId)
{
    B3dModel *model;
    B3dModel *clone;
    B3dModel *child;
    s32 i;

    if (id >= D_004430F4 || id < 0) {
        func_00121FE8("B3D_CloneModel::handle error...\n");
        return 0;
    }
    model = &B3D_MODELS[id];
    if (model->clump == NULL) {
        func_00121FE8("B3D_CloneModel::handle error...\n");
        return 0;
    }
    if (model->parent != -1) {
        func_00121FE8("B3D_CloneModel::parentsModel\n");
        return 0;
    }
    for (child = (B3dModel *)D_00285E74; child != NULL; child = child->next) {
        if (child->parent == id) {
            func_00121FE8("B3D_CloneModel::parentsModel \n");
            return 0;
        }
    }
    if (newId >= D_004430F4) {
        func_00121FE8("B3D_CloneModel::origibalModel error...\n");
        return 0;
    }
    if (newId < 0) {
        for (i = 0; i < D_004430F4; i++) {
            if (B3D_MODELS[i].clump == NULL) {
                newId = i;
                break;
            }
        }
        if (newId < 0) {
            func_00121FE8("B3D_CloneModel::handle error...\n");
        }
    }
    clone = &B3D_MODELS[newId];
    if (clone->clump != NULL) {
            func_00121FE8("B3D_CloneModel::cloneModel error...\n");
        }
        clone->clump = RpClumpClone(model->clump);
        if (clone->clump != NULL) {
        clone->hierarchy[0] = func_0011BF18(clone->clump);
        if (clone->hierarchy[0] != NULL) {
            clone->hierarchy[0]->flags |= 0x3000;
            RpHAnimHierarchyAttach(clone->hierarchy[0]);
            RtAnimInterpolatorSetKeyFrameCallBacks(clone->hierarchy[0]->interpolator, 1);
            clone->hierarchy[1] = RpHAnimHierarchyCreateFromHierarchy(clone->hierarchy[0], clone->hierarchy[0]->flags,
                                                                      clone->hierarchy[0]->interpolator->unk20);
            if (clone->hierarchy[1] != NULL) {
                RtAnimInterpolatorSetKeyFrameCallBacks(clone->hierarchy[1]->interpolator, 1);
            } else {
                func_00121FE8("B3D_CloneModel::RpHAnimHierarchyCreateFromHierarchy error!!\n");
            }
            clone->hierarchy[2] = RpHAnimHierarchyCreateFromHierarchy(clone->hierarchy[0], clone->hierarchy[0]->flags,
                                                                      clone->hierarchy[0]->interpolator->unk20);
            if (clone->hierarchy[2] != NULL) {
                RtAnimInterpolatorSetKeyFrameCallBacks(clone->hierarchy[2]->interpolator, 1);
            } else {
                func_00121FE8("B3D_CloneModel::RpHAnimHierarchyCreateFromHierarchy error!!\n");
            }
        }
        clone->unk8 = -1;
        clone->unkE = 0;
        clone->parent = -1;
        clone->jointNode = -1;
        clone->parentFrame = NULL;
        clone->unk4C = model->unk4C;
        clone->unk54 = 0;
        clone->unk58 = 0;
        clone->matrix = &clone->clump->frame->modelling;
        /* RwMatrixSetIdentity macro (its do/while (0) wrapper matters for the instruction order) */
        do {
        (&clone->clump->frame->modelling)->right.x = (&clone->clump->frame->modelling)->up.y = (&clone->clump->frame->modelling)->at.z = 1.0f;
        (&clone->clump->frame->modelling)->right.y = (&clone->clump->frame->modelling)->right.z = (&clone->clump->frame->modelling)->up.x = 0.0f;
        (&clone->clump->frame->modelling)->up.z = (&clone->clump->frame->modelling)->at.x = (&clone->clump->frame->modelling)->at.y = 0.0f;
        (&clone->clump->frame->modelling)->pos.x = (&clone->clump->frame->modelling)->pos.y = (&clone->clump->frame->modelling)->pos.z = 0.0f;
        (&clone->clump->frame->modelling)->flags |= 0x20003;
        } while (0);
        RwFrameOrthoNormalize(clone->clump->frame);
        if (newId == 0) {
            B3D_MODELS[0].next = (B3dModel *)D_00285E74;
            D_00285E74 = (s32)&B3D_MODELS[0];
        } else {
            for (i = newId - 1; i >= 0; i--) {
                if (B3D_MODELS[i].clump != NULL) {
                    B3D_MODELS[newId].next = B3D_MODELS[i].next;
                    B3D_MODELS[i].next = &B3D_MODELS[newId];
                    break;
                }
            }
            if (i < 0) {
                B3D_MODELS[newId].next = (B3dModel *)D_00285E74;
                D_00285E74 = (s32)&B3D_MODELS[newId];
            }
        }
    } else {
        func_00121FE8("B3D_CloneModel:: error ");
        return -1;
    }
    return newId;
}

/* from work/b045/B3D_TransformModelTextureUV.c */
/* Offsets the texture UVs of every atomic of model id by (u, v). */
s32 B3D_TransformModelTextureUV(s32 id, f32 u, f32 v)
{
    B3dModel *model;
    B3dTexUV uv;

    if (id >= 0 && id < D_004430F4 && (model = &D_004430C4[id])->clump != NULL) {
        uv.u = u;
        uv.v = v;
        RpClumpForAllAtomics(model->clump, func_00120100, &uv);
        return 1;
    }
    func_00121FE8("B3D_TransformModelTextureUV::handle error\n");
    return -1;
}

/* from work/b045/B3D_TransformGeometryTextureUV.c */
/* Offsets the texture UVs of the atomic on node node of model id by (u, v). */
s32 B3D_TransformGeometryTextureUV(s32 id, s32 node, f32 u, f32 v)
{
    B3dModel *model;
    B3dRwFrame *frame;
    B3dTexUV uv;
    void *atomic = NULL;

    if (id < 0 || id >= D_004430F4) {
        func_00121FE8("B3D_TransformModelTextureUV::handle[%d] error1\n", id);
        return -1;
    }
    model = &D_004430C4[id];
    if (model->clump == NULL) {
        func_00121FE8("B3D_TransformModelTextureUV::handle[%d] error2\n", id);
        return -1;
    }
    if (model->hierarchy[0] != NULL) {
        frame = func_0011C238(model->hierarchy[0], node);
    } else {
        frame = model->clump->frame;
    }
    if (frame != NULL) {
        RwFrameForAllObjects(frame, func_001202B8, &atomic);
        if (atomic != NULL) {
            uv.u = u;
            uv.v = v;
            func_00120100(atomic, &uv);
        } else {
            func_00121FE8("B3D_TransformModelTextureUV::error3 handle[%d] nodeID[%d]\n", id, node);
        }
    } else {
        func_00121FE8("B3D_TransformModelTextureUV::nodeID4 error handle[%d] nodeID[%d]\n", id, node);
    }
    return -1;
}

/* from work/b046/B3D_ModelSetMaterialAlpha.c */
/* Sets the alpha of one material (or of all materials when material is -1) on every atomic of a model. */
s32 B3D_ModelSetMaterialAlpha(u8 alpha, s32 handle, s32 material)
{
    B3dModel *model;
    B3dMaterialAlphaArg arg;

    if (handle < 0 || handle >= D_004430F4) {
        func_00121FE8(D_003B54C0);
        return -1;
    }
    model = &D_004430C4[handle];
    if (model->clump != NULL) {
        if (material != -1) {
            arg.alpha = alpha;
            arg.material = material;
            RpClumpForAllAtomics(model->clump, func_001202D8, &arg);
        } else {
            RpClumpForAllAtomics(model->clump, func_001204E8, &alpha);
        }
        return 1;
    }
    return -1;
}

/* from work/b046/B3D_ModelSetMaterialColorInFrame.c */
/* Sets the material color of all atomics of a model, or only of the atomic attached to one hierarchy node. */
s32 B3D_ModelSetMaterialColorInFrame(s32 color, u8 flag, s32 handle, s32 nodeID)
{
    B3dModel *model;
    B3dRwFrame *frame;
    void *atomic;
    B3dMaterialColorArg arg;

    arg.color = color;
    arg.flag = flag;
    if (handle >= 0 && handle < D_004430F4) {
        model = &D_004430C4[handle];
        if (model->clump != NULL) {
            if (nodeID == -1) {
                RpClumpForAllAtomics(model->clump, func_00120560, &arg);
                return 0;
            }
            frame = func_0011C238(model->hierarchy[0], nodeID);
            if (frame != NULL) {
                atomic = func_00120050(frame);
                if (atomic != NULL) {
                    func_00120560(atomic, &arg);
                    return 0;
                }
            }
        }
    }
    func_00121FE8("B3D_ModelSetMaterialColorInFrame::error\n");
    return 1;
}

/* from work/b046/B3D_ModelReplaceTexture.c */
/* Re-resolves the textures of every atomic of a model from the given texture dictionary slot. */
s32 B3D_ModelReplaceTexture(s32 name, s32 texDic, s32 handle)
{
    B3dModel *model;

    if (handle < 0 || handle >= D_004430F4) {
        func_00121FE8("B3D_ModelReplaceTexture::modelHandle Error %d\n", handle);
        return -1;
    }
    model = &((B3dModel *)D_004430C4)[handle];
    if (model->clump == NULL) {
        func_00121FE8("B3D_ModelReplaceTexture::clump == NULL Error %d\n", handle);
        return -1;
    }
    if (texDic >= D_00443104 || texDic < 0) {
        func_00121FE8("B3D_ModelReplaceTexture::texDic Error %d\n", texDic);
        return -1;
    }
    if (D_004430D4[texDic].unk0 == NULL) {
        func_00121FE8("B3D_ModelReplaceTexture::texDic Error %d\n", texDic);
    }
    RwTexDictionarySetCurrent(D_004430D4[texDic].unk0);
    RpClumpForAllAtomics(model->clump, func_00120810, &name);
    return 1;
}

/* from work/b046/B3D_ModelSetTexture.c */
/* Looks up a named texture in a texture dictionary slot and applies it to a material of every atomic of a model. */
s32 B3D_ModelSetTexture(s32 texDic, const char *name, s32 handle, s32 material)
{
    B3dModel *model;
    void *texture;
    B3dTexMaterialArg arg;

    if (handle < 0 || handle >= D_004430F4) {
        func_00121FE8("B3D_ModelSetTextureDic::handle error\n");
        return -1;
    }
    model = &((B3dModel *)D_004430C4)[handle];
    if (model->clump == NULL) {
        func_00121FE8("B3D_ModelSetTextureDic::handle error\n");
        return -1;
    }
    if (D_004430D4[texDic].unk0 == NULL) {
        func_00121FE8("B3D_ModelSetTextureDic::handle error\n");
        return -1;
    }
    texture = RwTexDictionaryFindNamedTexture(D_004430D4[texDic].unk0, name);
    if (texture == NULL) {
        func_00121FE8("B3D_ModelSetTextureDic::texture name error\n");
        return -1;
    }
    arg.texture = texture;
    arg.material = material;
    RpClumpForAllAtomics(model->clump, func_00120628, &arg);
    return 1;
}

/* from work/b046/B3D_ModelGetFrame.c */
/* Returns the frame of a hierarchy node of a model (NULL on error), after updating the clump's frame tree. */
B3dRwFrame *B3D_ModelGetFrame(s32 handle, s32 nodeID)
{
    B3dModel *model;
    B3dRwFrame *frame;

    frame = NULL;
    if (handle >= D_004430F4 || handle < 0) {
        func_00121FE8("B3D_ModelGetLTM::modelHandle assrat\n");
        return NULL;
    }
    model = &D_004430C4[handle];
    if (model->clump != NULL) {
        RwFrameUpdateObjects(model->clump->frame);
        if (model->hierarchy[0] != NULL) {
            frame = func_0011C238(model->hierarchy[0], nodeID);
        }
    }
    return frame;
}

/* from work/b046/B3D_ModelGetLTM.c */
/* Copies the world (LTM) matrix of a hierarchy node of a model into out; 1 on success, 0 on error. */
s32 B3D_ModelGetLTM(s32 handle, s32 nodeID, B3dAlignedMatrix *out)
{
    B3dModel *model;
    B3dRwFrame *frame;

    if (handle >= D_004430F4 || handle < 0) {
        func_00121FE8("B3D_ModelGetLTM::modelHandle assrat\n");
        return 0;
    }
    model = &D_004430C4[handle];
    if (model->clump == NULL) {
        return 0;
    }
    RwFrameUpdateObjects(model->clump->frame);
    if (model->hierarchy[0] != NULL) {
        frame = func_0011C238(model->hierarchy[0], nodeID);
        if (frame != NULL) {
            *out = *RwFrameGetLTM(frame);
            return 1;
        }
        func_00121FE8("B3D_ModelGetLTM::nodeID err\n");
        return 0;
    }
    func_00121FE8("B3D_ModelGetLTM::mp->hierarchy[0] == NULL %d\n", handle);
    return 0;
}

/* from work/b046/B3D_ModelGetMatrix.c */
/* Copies the local (modelling) matrix of a hierarchy node of a model into out; 1 on success, 0 on error. */
s32 B3D_ModelGetMatrix(s32 handle, s32 nodeID, B3dAlignedMatrix *out)
{
    B3dModel *model;
    B3dRwFrame *frame;

    if (handle >= D_004430F4 || handle < 0) {
        func_00121FE8("B3D_ModelGetMatrix::modelHandle assrat\n");
        return 0;
    }
    model = &D_004430C4[handle];
    if (model->clump != NULL) {
        if (model->hierarchy[0] != NULL) {
            frame = func_0011C238(model->hierarchy[0], nodeID);
            if (frame != NULL) {
                *out = *(B3dAlignedMatrix *)&frame->modelling;
                return 1;
            } else {
                func_00121FE8("B3D_ModelGetMatrix::nodeID error\n");
            }
        } else {
            func_00121FE8("B3D_ModelGetMatrix::mp->hierarchy[0] == NULL\n");
        }
    } else {
        func_00121FE8("B3D_ModelGetMatrix::mp->clump == NULL\n");
    }
    return 0;
}

/* from work/b046/B3D_ModelSetMatrix.c */
/* Overwrites the local (modelling) matrix of a hierarchy node of a model; 1 on success, 0 on error. */
s32 B3D_ModelSetMatrix(s32 handle, s32 nodeID, B3dAlignedMatrix *matrix)
{
    B3dModel *model;
    B3dRwFrame *frame;

    if (handle >= D_004430F4 || handle < 0) {
        func_00121FE8("B3D_ModelSetMatrix::modelHandle assrat\n");
        return 0;
    }
    model = &D_004430C4[handle];
    if (model->clump != NULL) {
        if (model->hierarchy[0] != NULL) {
            frame = func_0011C238(model->hierarchy[0], nodeID);
            if (frame != NULL) {
                *(B3dAlignedMatrix *)&frame->modelling = *matrix;
                return 1;
            } else {
                func_00121FE8("B3D_ModelSetMatrix::nodeID error\n");
            }
        } else {
            func_00121FE8("B3D_ModelSetMatrix::mp->hierarchy[0] == NULL\n");
        }
    }
    func_00121FE8("B3D_ModelSetMatrix::error\n");
    return 0;
}

/* from work/b046/B3D_ModelSetNodeDisp.c */
/* Sets the display flag of all atomics of a model, or only of the atomic attached to one hierarchy node. */
s32 B3D_ModelSetNodeDisp(s32 handle, s32 nodeID, s32 disp)
{
    B3dModel *model;
    B3dRwFrame *frame;
    void *atomic;

    if (handle >= D_004430F4 || handle < 0) {
        func_00121FE8("B3D_ModelNodeDispChg::modelHandle assrat\n");
        return 0;
    }
    model = &D_004430C4[handle];
    if (model->clump != NULL) {
        if (nodeID == -1) {
            RpClumpForAllAtomics(model->clump, func_00120A08, &disp);
            return 1;
        }
        if (model->hierarchy[0] != NULL) {
            frame = func_0011C238(model->hierarchy[0], nodeID);
            if (frame != NULL) {
                atomic = func_00120050(frame);
                if (atomic != NULL) {
                    func_00120A08(atomic, &disp);
                    return 1;
                }
            }
        }
    }
    func_00121FE8("B3D_ModelSetNodeDisp(%d,%d,%d) error\n", handle, nodeID, disp);
    return -1;
}

/* from work/b046/B3D_ModelSetNodeZMask.c */
/* Sets the z-mask flag of all atomics of a model, or only of the atomic attached to one hierarchy node. */
s32 B3D_ModelSetNodeZMask(s32 handle, s32 nodeID, s32 zmask)
{
    B3dModel *model;
    B3dRwFrame *frame;
    void *atomic;

    if (handle >= D_004430F4 || handle < 0) {
        func_00121FE8("B3D_ModelNodeZMaskChg::modelHandle assrat\n");
        return 0;
    }
    model = &D_004430C4[handle];
    if (model->clump != NULL) {
        if (nodeID == -1) {
            RpClumpForAllAtomics(model->clump, func_00120A58, &zmask);
            return 1;
        }
        if (model->hierarchy[0] != NULL) {
            frame = func_0011C238(model->hierarchy[0], nodeID);
            if (frame != NULL) {
                atomic = func_00120050(frame);
                if (atomic != NULL) {
                    func_00120A58(atomic, &zmask);
                    return 1;
                }
            }
        }
    }
    func_00121FE8("B3D_ModelSetNodeZMask(%d,%d,%d) error\n", handle, nodeID, zmask);
    return -1;
}

/* from work/b046/B3D_ModelGetNodeBlend.c */
/* Returns the blend setting of the atomic attached to a hierarchy node of a model (0xFF on error). */
s32 B3D_ModelGetNodeBlend(s32 handle, s32 nodeID)
{
    B3dModel *model;
    B3dRwFrame *frame;
    void *atomic;

    if (handle >= D_004430F4 || handle < 0) {
        func_00121FE8(D_003B5910);
        return 0;
    }
    model = &D_004430C4[handle];
    if (model->clump != NULL && model->hierarchy[0] != NULL) {
        frame = func_0011C238(model->hierarchy[0], nodeID);
        if (frame != NULL) {
            atomic = func_00120050(frame);
            if (atomic != NULL) {
                return func_0011FF38(atomic);
            }
        }
    }
    func_00121FE8("B3D_ModelGetNodeBlend::error\n");
    return 0xFF;
}

/* from work/b046/B3D_ModelSetNodeBlend.c */
/* Sets the blend setting of all atomics of a model, or only of the atomic attached to one hierarchy node. */
s32 B3D_ModelSetNodeBlend(s32 handle, s32 nodeID, u8 blend)
{
    B3dModel *model;
    B3dRwFrame *frame;
    void *atomic;

    if (handle >= D_004430F4 || handle < 0) {
        func_00121FE8(D_003B5910);
        return 0;
    }
    model = &D_004430C4[handle];
    if (model->clump != NULL) {
        if (nodeID == -1) {
            RpClumpForAllAtomics(model->clump, func_00120AC8, &blend);
            return 1;
        }
        if (model->hierarchy[0] != NULL) {
            frame = func_0011C238(model->hierarchy[0], nodeID);
            if (frame != NULL) {
                atomic = func_00120050(frame);
                if (atomic != NULL) {
                    func_00120AC8(atomic, &blend);
                    return 1;
                }
            }
        }
    }
    func_00121FE8("B3D_ModelNodeZMaskChg::error\n");
    return -1;
}

/* from work/b047/B3D_ModelGetNodeAlpha.c */
/* Returns whether the atomic attached to a model's hierarchy node is drawn with alpha. */
s32 B3D_ModelGetNodeAlpha(s32 handle, s32 nodeID)
{
    B3dModel *model;
    void *frame;
    void *atomic;
    s32 flags;

    if (handle >= D_004430F4 || handle < 0) {
        func_00121FE8("B3D_ModelGetAlpha::modelHandle assrat\n");
        return 0;
    }
    model = &D_004430C4[handle];
    if (model->hierarchy[0] != NULL) {
        frame = func_0011C238(model->hierarchy[0], nodeID);
        if (frame != NULL) {
            atomic = func_00120050(frame);
            if (atomic != NULL) {
                flags = func_0011FEF0(atomic) & 4;
                return flags != 0;
            } else {
                func_00121FE8("B3D_ModelGetNodeAlpha::atomic == NULL %d %d\n", handle, nodeID);
            }
        } else {
            func_00121FE8("B3D_ModelGetNodeAlpha::nodeID error %d %d\n", handle, nodeID);
        }
    } else {
        func_00121FE8("B3D_ModelGetAlpha::mp->hierarchy[0] == NULL %d %d\n", handle, nodeID);
    }
    return 0;
}

/* from work/b047/B3D_ModelSetNodeAlpha.c */
/* Turns alpha drawing on/off for one hierarchy node's atomic of a model (nodeID -1: every atomic). */
s32 B3D_ModelSetNodeAlpha(s32 handle, s32 nodeID, s32 alpha)
{
    B3dModel *model;
    void *frame;
    void *atomic;
    u16 flags;

    if (handle >= D_004430F4) {
        func_00121FE8("B3D_ModelSetAlpha::modelHandle assrat\n");
        return -1;
    }
    model = &D_004430C4[handle];
    if (nodeID == -1) {
        RpClumpForAllAtomics(model->clump, (void *(*)(void *, void *))func_00120AF8, &alpha);
    } else if (nodeID >= 0) {
        if (model->hierarchy[0] != NULL) {
            frame = func_0011C238(model->hierarchy[0], nodeID);
            if (frame != NULL) {
                atomic = func_00120050(frame);
                if (atomic != NULL) {
                    flags = func_0011FEF0(atomic);
                    if (alpha) {
                        flags |= 4;
                    } else {
                        flags &= ~4;
                    }
                    func_0011FEC8(atomic, flags);
                    return 0;
                } else {
                    func_00121FE8("B3D_ModelSetNodeAlpha::atomic == NULL %d %d\n", handle, nodeID);
                }
            } else {
                func_00121FE8("B3D_ModelSetNodeAlpha::nodeID error %d %d \n", handle, nodeID);
            }
        } else {
            func_00121FE8("B3D_ModelSetNodeAlpha::mp->hierarchy[0] == NULL\n");
        }
    } else {
        func_00121FE8("B3D_ModelSetNodeAlpha::handle error \n");
    }
    return -1;
}

/* from work/b047/B3D_SetAnimation.c */
/* Reads an animation from an in-memory RW chunk into a slot (handle < 0: first free slot); returns the handle. */
s32 B3D_SetAnimation(B3dChunkHeader *chunk, s32 handle)
{
    B3dAnimation **slot;
    B3dRwMemory memory;
    void *stream;
    s32 i;

    slot = NULL;
    if (handle >= D_004430F8) {
        func_00121FE8("B3D_SetAnimation::handle error\n");
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_004430F8; i++) {
            slot = &D_004430C8[i];
            if (*slot == NULL) {
                handle = i;
                break;
            }
        }
    } else {
        slot = &D_004430C8[handle];
    }
    if (slot == NULL || *slot != NULL) {
        func_00121FE8("B3D_SetAnimation::handle used error\n");
        return -1;
    }
    memory.start = (u8 *)chunk;
    memory.length = chunk->length + 12;
    stream = RwStreamOpen(3, 1, &memory);
    if (stream == NULL) {
        func_00121FE8("B3D_SetAnimation::RwStreamOpen ERROR\n");
        return -1;
    }
    if (!RwStreamFindChunk(stream, 0x1B, NULL, NULL)) {
        func_00121FE8("B3D_SetAnimation::RwStreamFindChunk error\n");
        return -1;
    }
    *slot = RtAnimAnimationStreamRead(stream);
    RwStreamClose(stream, &memory);
    if (*slot == NULL) {
        func_00121FE8("B3D_SetAnimation::RpHAnimAnimationStreamRead error\n");
        return -1;
    }
    return handle;
}

/* from work/b047/B3D_DelAnimation.c */
/* Destroys the animation in a slot after detaching it from every hierarchy still playing it. */
s32 B3D_DelAnimation(s32 handle)
{
    B3dAnimation **slot;
    B3dModel *model;
    B3dParticle *particle;
    B3dCamera *camera;
    B3dAnimInterpolator *interp;
    u32 i;

    if (handle >= D_004430F8 || handle < 0) {
        func_00121FE8("B3D_DelAnimation::handle error %d\n", handle);
        return -1;
    }
    slot = (B3dAnimation **)&D_004430C8[handle];
    if (*slot != NULL) {
        for (model = D_00285E74; model != NULL; model = model->next) {
            for (i = 0; i < 3; i++) {
                interp = model->hierarchy[i]->interpolator;
                if (interp->currentAnim == *slot) {
                    interp->currentAnim = NULL;
                }
            }
        }
        for (particle = D_00285E84; particle != NULL; particle = particle->next) {
            for (i = 0; i < 3; i++) {
                interp = particle->hierarchy[i]->interpolator;
                if (interp->currentAnim == *slot) {
                    interp->currentAnim = NULL;
                }
            }
        }
        for (camera = D_00285E78; camera != NULL; camera = camera->next) {
            interp = camera->hierarchy->interpolator;
            if (interp->currentAnim == *slot) {
                interp->currentAnim = NULL;
            }
        }
        if (!RtAnimAnimationDestroy(*slot)) {
            func_00121FE8("B3D_DelAnimation::RtAnimAnimationDestroy error %d\n", handle);
            return -1;
        }
        *slot = NULL;
    }
    return 1;
}

/* from work/b047/B3D_GetAnimationDuration.c */
/* Returns the duration of the animation in a slot (0 on a bad handle). */
f32 B3D_GetAnimationDuration(s32 handle)
{
    B3dAnimation **slot;
    if (handle >= D_004430F8 || handle < 0) {
        func_00121FE8("B3D_GetAnimationDuration::handle error\n");
        return 0.0f;
    }
    slot = &D_004430C8[handle];
    return (*slot)->duration;
}

/* from work/b047/B3D_GetAnimation.c */
/* Returns the animation slot for a handle (NULL on a bad handle). */
B3dAnimation **B3D_GetAnimation(s32 handle)
{
    if (handle >= D_004430F8 || handle < 0) {
        func_00121FE8("B3D_GetAnimation::handle error\n");
        return NULL;
    }
    return &D_004430C8[handle];
}

/* from work/b047/B3D_SetDMorphAnim.c */
/* Reads a delta-morph animation from an in-memory RW chunk into a slot (handle < 0: first free slot); returns the handle. */
s32 B3D_SetDMorphAnim(B3dChunkHeader *chunk, s32 handle)
{
    void **slot;
    B3dRwMemory memory;
    void *stream;
    s32 i;

    slot = NULL;
    if (handle >= D_004430FC) {
        func_00121FE8("B3D_SetDMorphAnim::handle error\n");
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_004430FC; i++) {
            slot = &D_004430CC[i];
            if (*slot == NULL) {
                handle = i;
                break;
            }
        }
    } else {
        slot = &D_004430CC[handle];
    }
    if (slot == NULL || *slot != NULL) {
        func_00121FE8("B3D_SetDMorphAnim::handle error %d\n", handle);
        return -1;
    }
    memory.start = (u8 *)chunk;
    memory.length = chunk->length + 12;
    stream = RwStreamOpen(3, 1, &memory);
    if (stream == NULL) {
        func_00121FE8("B3D_SetDMorphAnim::RwStreamOpen ERROR\n");
        return -1;
    }
    if (RwStreamFindChunk(stream, 0x1E, NULL, NULL)) {
        *slot = RpDMorphAnimationStreamRead(stream);
    }
    RwStreamClose(stream, &memory);
    if (*slot == NULL) {
        func_00121FE8("B3D_SetDMorphAnim::RpDMorphAnimationStreamRead error\n");
    }
    return handle;
}

/* from work/b047/B3D_DelDMorphAnim.c */
/* Destroys the delta-morph animation in a slot and frees the slot. */
s32 B3D_DelDMorphAnim(s32 handle)
{
    void **slot;

    if (handle >= D_004430FC || handle < 0 || *(slot = &D_004430CC[handle]) == NULL) {
        func_00121FE8("B3D_DelDMorphAnim::handle error %d \n", handle);
        return -1;
    }
    RpDMorphAnimationDestroy(*slot);
    *slot = NULL;
    return 1;
}

/* from work/b048/B3D_CreateCamera.c */
/* Creates a camera in the given (or first free, if negative) slot from the built-in camera clump and links it into the camera list. */
s32 B3D_CreateCamera(s32 handle)
{
    B3dRwMemory memory;
    B3dRwObject *camera;
    void *stream;
    s32 i;
    B3dCamera *cam = NULL;

    if (handle >= D_0044310C) {
        func_00121FE8("B3D_CreateCamera::handle error...\n");
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_0044310C; i++) {
            cam = &((B3dCamera *)D_004430DC)[i];
            if (cam->camera == NULL) {
                handle = i;
                break;
            }
        }
    } else {
        cam = &((B3dCamera *)D_004430DC)[handle];
    }
    if (cam == NULL || cam->camera != NULL) {
        func_00121FE8("B3D_CreateCamera::handle used error %d \n", handle);
        return -1;
    }
    memory.start = D_003B3F00;
    memory.length = D_003B3F00[1] + 0xC;
    stream = RwStreamOpen(3, 1, &memory);
    if (stream == NULL) {
        func_00121FE8("B3D_CreateCamera::RwStreamOpen ERROR\n");
        return -1;
    }
    if (RwStreamFindChunk(stream, 0x10, NULL, NULL)) {
        cam->clump = RpClumpStreamRead(stream);
    }
    RwStreamClose(stream, &memory);
    if (cam->clump == NULL) {
        func_00121FE8("B3D_CreateCamera::RpClumpStreamRead error %d \n", handle);
        return -1;
    }
    RpClumpForAllCameras(cam->clump, func_00120900, &camera);
    cam->camera = camera;
    cam->hierarchy = func_0011BF18(cam->clump);
    if (cam->hierarchy != NULL) {
        cam->hierarchy->flags |= 0x3000;
        RpHAnimHierarchyAttach(cam->hierarchy);
    }
    cam->matrix = &cam->clump->frame->modelling;
    B3D_MATRIX_SET_IDENTITY(&cam->camera->parent->modelling);
    B3D_MATRIX_SET_IDENTITY(&cam->clump->frame->modelling);
    RwFrameOrthoNormalize(cam->clump->frame);
    RwFrameOrthoNormalize(cam->camera->parent);
    cam->unk11 = -1;
    cam->unk12 = -1;
    cam->unk22 = -1;
    cam->unk18 = 0;
    cam->unk1C = 0;
    cam->unk20 = 0;
    cam->unk4C = 0;
    cam->unk4F = 0xFF;
    cam->unk38 = 255.0f;
    cam->unk4D = 0;
    cam->unk4E = 0;
    cam->unk34 = 1.0f;
    cam->unk3C = 1.0f;
    cam->unk44 = 0.0f;
    cam->unk40 = 1.0f;
    cam->unk54 = 5.0f;
    cam->unk48 = 0.0f;
    cam->unk58 = 0.0f;
    if (handle == 0) {
        ((B3dCamera *)D_004430DC)[0].next = D_00285E78;
        D_00285E78 = &((B3dCamera *)D_004430DC)[0];
    } else {
        for (i = handle - 1; i >= 0; i--) {
            if (((B3dCamera *)D_004430DC)[i].camera != NULL) {
                ((B3dCamera *)D_004430DC)[handle].next = ((B3dCamera *)D_004430DC)[i].next;
                ((B3dCamera *)D_004430DC)[i].next = &((B3dCamera *)D_004430DC)[handle];
                break;
            }
        }
        if (i < 0) {
            ((B3dCamera *)D_004430DC)[handle].next = D_00285E78;
            D_00285E78 = &((B3dCamera *)D_004430DC)[handle];
        }
    }
    return handle;
}

/* from work/b048/B3D_CameraResetAnimPos.c */
/* Resets the camera's frame matrix to identity and updates the clump's frame. */
s32 B3D_CameraResetAnimPos(s32 handle)
{
    B3dCamera *cam;
    B3dMatrix *m;

    if (handle >= D_0044310C || handle < 0 || (cam = &((B3dCamera *)D_004430DC)[handle])->camera == NULL) {
        func_00121FE8("B3D_DelCamera::handle error...\n");
        return 0;
    }
    m = &cam->camera->parent->modelling;
    if (m != NULL) {
        m->right.x = m->up.y = m->at.z = 1.0f;
        m->right.y = m->right.z = m->up.x = 0.0f;
        m->up.z = m->at.x = m->at.y = 0.0f;
        m->pos.x = m->pos.y = m->pos.z = 0.0f;
        m->flags |= 0x20003;
        RwFrameUpdateObjects((B3dRwFrame *)cam->clump->frame);
    }
    return 1;
}

/* from work/b048/B3D_DelCamera.c */
/* Destroys a camera's clump and animation hierarchy and unlinks the slot from the active camera list. */
s32 B3D_DelCamera(s32 handle)
{
    B3dCamera *cam;
    B3dCamera *prev;

    if (handle >= D_0044310C || handle < 0 || (cam = &((B3dCamera *)D_004430DC)[handle])->camera == NULL) {
        func_00121FE8("B3D_DelCamera::handle error...\n");
        return 0;
    }
    if (cam->hierarchy != NULL) {
        RpHAnimHierarchyDetach(cam->hierarchy);
        RpHAnimHierarchyDestroy(cam->hierarchy);
        cam->hierarchy = NULL;
    }
    if (RpClumpDestroy(cam->clump) != 1) {
        func_00121FE8("B3D_DelCamera::RpClumpDestroy error %d \n", handle);
        return -1;
    }
    cam->clump = NULL;
    cam->camera = NULL;
    cam->matrix = NULL;
    if (cam == D_00285E78) {
        D_00285E78 = cam->next;
    } else {
        prev = D_00285E78;
        while (prev != NULL) {
            if (prev->next == cam) {
                prev->next = cam->next;
                break;
            }
            prev = prev->next;
        }
    }
    return 1;
}

/* from work/b048/B3D_GetCamera.c */
/* Returns the camera slot for a handle, or NULL (with a debug message) if the handle is out of range. */
void *B3D_GetCamera(s32 camera)
{
    if (camera >= D_0044310C || camera < 0) {
        func_00121FE8("B3D_GetCamera::handle error\n");
        return NULL;
    }
    return &D_004430DC[camera];
}

/* from work/b048/B3D_GrabScreen.c */
/* Copies the camera's frame buffer into its grab texture's raster through a temporary image. */
void B3D_GrabScreen(s32 handle)
{
    B3dCamera *cam;
    B3dGrabRaster *raster;
    B3dTexture *tex;
    B3dRwImage *image;
    u8 *pixels;
    u8 *savedPixels;
    s32 width;
    s32 height;

    cam = &((B3dCamera *)D_004430DC)[handle];
    raster = ((B3dGrabRwCamera *)cam->camera)->frameBuffer;
    tex = &((B3dTexture *)D_004430D0)[cam->grabTexture];
    if (raster != NULL) {
        width = raster->width;
        height = raster->height;
        savedPixels = raster->cpPixels;
        pixels = ((B3dRwMemGlobals *)&ourGlobals)->rwmalloc(width * height * (raster->depth >> 3), 0xFFFFFFFF, 0x14);
        if (pixels != NULL) {
            raster->cpPixels = pixels;
            if (RwRasterLock(raster, 0, 2) == NULL) {
                func_00121FE8("B3D_GrabScreen::RwRasterLock error\n");
                raster->cpPixels = savedPixels;
                ((B3dRwMemGlobals *)&ourGlobals)->rwfree(pixels);
            } else {
                image = RwImageCreate(width, height, raster->depth);
                if (image != NULL) {
                    RwImageAllocatePixels(image);
                    RwImageSetFromRaster(image, raster);
                    RwRasterUnlock(raster);
                    raster->cpPixels = savedPixels;
                    ((B3dRwMemGlobals *)&ourGlobals)->rwfree(pixels);
                    RwRasterSetFromImage(tex->raster, image);
                    RwImageDestroy(image);
                    RpSkyTexCacheFlush();
                    cam->unk1C = 0;
                } else {
                    func_00121FE8("B3D_GrabScreen::image == NULL\n");
                    RwRasterUnlock(raster);
                    raster->cpPixels = savedPixels;
                    ((B3dRwMemGlobals *)&ourGlobals)->rwfree(pixels);
                }
            }
        } else {
            func_00121FE8("B3D_GrabScreen::pixels == NULL\n");
        }
    } else {
        func_00121FE8("B3D_GrabScreen::camRas == NULL\n");
    }
}

/* from work/b048/B3D_MakeLight.c */
/* Creates a light of the given kind (0 ambient, 1 directional, 2 point, 3 spot) in a slot and links it into the light list. */
s32 B3D_MakeLight(s32 kind, s32 handle)
{
    B3dLightEntry *light = NULL;
    B3dFrame *frame;
    s32 i;

    if (handle >= D_00443108) {
        func_00121FE8("B3D_MakeLight::handle error...\n");
        return 0;
    }
    if (handle < 0) {
        for (i = 0; i < D_00443108; i++) {
            light = &((B3dLightEntry *)D_004430D8)[i];
            if (light->light == NULL) {
                handle = i;
                break;
            }
        }
    } else {
        light = &((B3dLightEntry *)D_004430D8)[handle];
    }
    if (light == NULL || light->light != NULL) {
        func_00121FE8("B3D_MakeLight::handle error...\n");
        return 0;
    }
    if (kind == 1) {
        light->light = RpLightCreate(1);
    } else if (kind == 2) {
        light->light = RpLightCreate(0x80);
    } else if (kind == 3) {
        light->light = RpLightCreate(0x81);
    } else if (kind == 0) {
        light->light = RpLightCreate(2);
    }
    if (light->light == NULL) {
        func_00121FE8("B3D_MakeLight::object create error...\n");
        return 0;
    }
    if (kind >= 1 && kind <= 3) {
        frame = RwFrameCreate();
        _rwObjectHasFrameSetFrame(light->light, frame);
        light->matrix = &frame->modelling;
    } else {
        light->matrix = NULL;
    }
    light->unk8 = -1;
    light->unkA = 0;
    light->r = 0xFF;
    light->g = 0xFF;
    light->b = 0xFF;
    light->a = 0xFF;
    light->unk1C = 0;
    if (handle == 0) {
        light->next = D_00285E7C;
        D_00285E7C = light;
    } else {
        for (i = handle - 1; i >= 0; i--) {
            if (((B3dLightEntry *)D_004430D8)[i].light != NULL) {
                light->next = ((B3dLightEntry *)D_004430D8)[i].next;
                ((B3dLightEntry *)D_004430D8)[i].next = light;
                break;
            }
        }
        if (i < 0) {
            light->next = D_00285E7C;
            D_00285E7C = light;
        }
    }
    return handle;
}

/* from work/b049/B3D_DelLight.c */
/* Destroys a light (and its frame) and unlinks its slot from the active light list. */
s32 B3D_DelLight(s32 handle)
{
    B3dLightEntry *slot;
    B3dLightEntry *prev;
    B3dFrame *frame;

    if (handle >= D_00443108 || handle < 0 || (slot = &((B3dLightEntry *)D_004430D8)[handle])->light == NULL) {
        func_00121FE8("B3D_DelLight::handle error...\n");
        return 0;
    }
    frame = slot->light->frame;
    if (frame != NULL) {
        _rwObjectHasFrameSetFrame(slot->light, NULL);
        if (!RwFrameDestroy(frame)) {
            func_00121FE8("B3D_DelLight::RwFrameDestroy error %d \n", handle);
            return -1;
        }
    }
    if (RpLightDestroy(slot->light) != 1) {
        func_00121FE8("B3D_DelLight::RpLightDestroy error %d \n", handle);
        return -1;
    }
    slot->light = NULL;
    if (slot == D_00285E7C) {
        D_00285E7C = slot->next;
    } else {
        prev = D_00285E7C;
        while (prev != NULL) {
            if (prev->next == slot) {
                prev->next = slot->next;
                break;
            }
            prev = prev->next;
        }
    }
    return 1;
}

/* from work/b049/B3D_GetLight.c */
/* Returns the light slot for a handle, or NULL (with a log message) if the handle is out of range. */
B3dLightSlot *B3D_GetLight(s32 handle)
{
    if (handle >= D_00443108 || handle < 0) {
        func_00121FE8("B3D_GetLight::handle error\n");
        return NULL;
    }
    return &D_004430D8[handle];
}

/* from work/b049/B3D_Get2DDrawPrim.c */
/* Returns the 2D draw primitive for an id, or NULL (with a log message) if the id is out of range. */
B3d2DDrawPrim *B3D_Get2DDrawPrim(s32 id)
{
    if (id >= D_00443110 || id < 0) {
        func_00121FE8("B3D_Get2DDrawPrim::drawID error... \n", id);
        return NULL;
    }
    return &D_004430E0[id];
}

/* from work/b049/B3D_Link2DDrawPrim.c */
/* Inserts a 2D draw primitive into the active draw list after the nearest lower-id active one. */
s32 B3D_Link2DDrawPrim(s32 id)
{
    B3d2DDrawPrim *prim;
    B3d2DDrawPrim *prev;
    s32 i;

    prim = B3D_Get2DDrawPrim(id);
    if (id < 0 || id >= D_00443110) {
        func_00121FE8("B3D_Link2DDrawPrim::hanlde invalid %d\n", id);
        return -1;
    }
    if (prim->unk14 & 1) {
        func_00121FE8("B3D_Link2DDrawPrim::drawID:%d used... \n", id);
        return -1;
    }
    if (id != 0) {
        for (i = id - 1; ; i--) {
            if (i < 0) {
                goto first;
            }
            prev = B3D_Get2DDrawPrim(i);
            if (prev->unk14 & 1) {
                break;
            }
        }
        prim->next = prev->next;
        prev->next = prim;
        goto linked;
    }
first:
    prim->next = D_00285E80;
    D_00285E80 = prim;
linked:
    prim->unk14 = 1;
    return 1;
}

/* from work/b049/nonmatching/B3D_UnLink2DDrawPrim.c */
/* Removes a 2D draw primitive from the active draw list and marks it unused. */
s32 B3D_UnLink2DDrawPrim(s32 id)
{
    B3d2DDrawPrim *prim;
    B3d2DDrawPrim *prev;

    prim = B3D_Get2DDrawPrim(id);
    if (id < 0 || id >= D_00443110) {
        func_00121FE8("B3D_UnLink2DDrawPrim::hanlde invalid %d\n", id);
        return -1;
    }
    if (!(prim->unk14 & 1)) {
        func_00121FE8("B3D_UnLink2DDrawPrim::drawID:%d no used... \n", id);
        return -1;
    }
    if (prim == D_00285E80) {
        D_00285E80 = prim->next;
    } else {
        prev = D_00285E80;
        while (prev != NULL) {
            if (prev->next == prim) {
                prev->next = prim->next;
                break;
            }
            prev = prev->next;
        }
    }
    prim->unk14 = 0;
    return 1;
}

/* from work/b049/B3D_SetParticle.c */
/* Loads a particle clump from an in-memory RenderWare stream into a particle slot, sets up its hierarchies and links it. */
s32 B3D_SetParticle(B3dChunkHeader *data, s32 texDicHandle, s32 handle)
{
    B3dParticle *particle;
    B3dParticle *prev;
    B3dHAnimHierarchy *hierarchy;
    B3dStreamMemory memory;
    void *stream;
    s32 flags;
    s32 maxKeyFrameSize;
    s32 i;

    if (handle >= D_00443114 || handle < 0) {
        func_00121FE8("B3D_SetParticle::handle = %d \n", handle);
        return -1;
    }
    particle = &((B3dParticle *)D_004430E4)[handle];
    if (particle->clump != NULL) {
        func_00121FE8("B3D_SetParticle:: particleData[%d] Used \n", handle);
        return -1;
    }
    if (texDicHandle < 0) {
        RwTexDictionarySetCurrent(RwTexDictionaryCreate());
    } else if (texDicHandle >= D_00443104) {
        func_00121FE8("B3D_SetParticle::texdicHn invalid. [%d]\n", handle);
    } else if (D_004430D4[texDicHandle].unk0 != NULL) {
        RwTexDictionarySetCurrent(D_004430D4[texDicHandle].unk0);
    } else {
        func_00121FE8("B3D_SetParticle::texdicHn invalid. [%d]\n", handle);
    }
    memory.start = data;
    memory.length = data->length + sizeof(B3dChunkHeader);
    stream = RwStreamOpen(3, 1, &memory);
    if (stream == NULL) {
        func_00121FE8("B3D_ParticleStreamIn::RwStreamOpen error \n");
        return -1;
    }
    if (RwStreamFindChunk(stream, 0x10, NULL, NULL) == 0) {
        func_00121FE8("B3D_ParticleStreamIn::RwStreamFindChunk error\n");
        return -1;
    }
    particle->clump = RpClumpStreamRead(stream);
    RwStreamClose(stream, &memory);
    if (particle->clump == NULL) {
        func_00121FE8("B3D_ParticleStreamIn::RpClumpStreamRead error\n");
        return -1;
    }
    hierarchy = func_0011BF18(particle->clump);
    particle->hierarchy[0] = hierarchy;
    if (hierarchy != NULL) {
        flags = hierarchy->flags | 0x3000;
        hierarchy->flags = flags;
        RtAnimInterpolatorSetKeyFrameCallBacks(particle->hierarchy[0]->interpolator, 1);
        RpHAnimHierarchyAttach(particle->hierarchy[0]);
        maxKeyFrameSize = particle->hierarchy[0]->interpolator->unk20;
        particle->hierarchy[1] = RpHAnimHierarchyCreateFromHierarchy(particle->hierarchy[0], flags, maxKeyFrameSize);
        if (particle->hierarchy[1] != NULL) {
            RtAnimInterpolatorSetKeyFrameCallBacks(particle->hierarchy[1]->interpolator, 1);
        } else {
            func_00121FE8("B3D_ParticleStreamIn::pp->hierarchy[1] == NULL\n");
        }
        particle->hierarchy[2] = RpHAnimHierarchyCreateFromHierarchy(particle->hierarchy[0], flags, maxKeyFrameSize);
        if (particle->hierarchy[2] != NULL) {
            RtAnimInterpolatorSetKeyFrameCallBacks(particle->hierarchy[2]->interpolator, 1);
        } else {
            func_00121FE8("B3D_ParticleStreamIn::pp->hierarchy[2] == NULL\n");
        }
    }
    RpClumpForAllAtomics(particle->clump, func_0011C020, NULL);
    RpClumpForAllAtomics(particle->clump, func_0011BFE8, NULL);
    if (handle != 0) {
        for (i = handle - 1; ; i--) {
            if (i < 0) {
                goto first;
            }
            prev = B3D_GetParticle(i);
            if (prev->clump != NULL) {
                break;
            }
        }
        particle->next = prev->next;
        prev->next = particle;
        goto linked;
    }
first:
    particle->next = D_00285E84;
    D_00285E84 = particle;
linked:
    particle->unkA = 0;
    particle->unk1C = particle->unk1E = -1;
    if (texDicHandle < 0) {
        RwTexDictionaryDestroy(RwTexDictionaryGetCurrent());
    }
    return handle;
}

/* from work/b049/B3D_DelParticle.c */
/* Destroys a particle's hierarchies and clump and unlinks it from the active particle list. */
s32 B3D_DelParticle(s32 handle)
{
    B3dParticle *particle;
    B3dParticle *prev;
    B3dHAnimHierarchy *hierarchy;
    s32 i;

    if (handle >= D_00443114 && handle < 0) {
        func_00121FE8("B3D_DelParticle::handle error %d\n", handle);
        return 0;
    }
    particle = &((B3dParticle *)D_004430E4)[handle];
    if (particle->clump == NULL) {
        func_00121FE8("B3D_DelParticle::particleData[%d].clump == NULL \n", handle);
        return 0;
    }
    hierarchy = func_0011BF18(particle->clump);
    if (hierarchy != NULL) {
        RpHAnimHierarchyDetach(hierarchy);
    }
    for (i = 0; i < 3; i++) {
        if (particle->hierarchy[i] != NULL) {
            RpHAnimHierarchyDestroy(particle->hierarchy[i]);
            particle->hierarchy[i] = NULL;
        }
    }
    if (particle == D_00285E84) {
        D_00285E84 = particle->next;
    } else {
        prev = D_00285E84;
        while (prev != NULL) {
            if (prev->next == particle) {
                prev->next = particle->next;
                break;
            }
            prev = prev->next;
        }
    }
    if (RpClumpDestroy(particle->clump) == 1) {
        particle->clump = NULL;
    } else {
        func_00121FE8("B3D_DelParticle::RpClumpDestroy error %d \n", handle);
        return -1;
    }
    return 1;
}

/* from work/b049/B3D_GetParticle.c */
/* Returns the particle slot for a handle, or NULL (with a log message) if the handle is out of range. */
B3dParticle *B3D_GetParticle(s32 handle)
{
    if (handle >= D_00443114 || handle < 0) {
        func_00121FE8("B3D_GetParticle::handle error...\n", handle);
        return NULL;
    }
    return &D_004430E4[handle];
}

/* from work/b049/B3D_ParticleSetEmitterFlags.c */
/* Sets the emitter flags of one particle node (or of every emitter atomic when nodeID is -1). */
s32 B3D_ParticleSetEmitterFlags(s32 handle, s32 nodeID, s32 flags)
{
    B3dParticle *particle;
    B3dHAnimHierarchy *hierarchy;
    B3dFrame *frame;
    void *atomic;
    B3dPrtEmitter *emitter;

    particle = B3D_GetParticle(handle);
    if (nodeID == -1) {
        RpClumpForAllAtomics(particle->clump, func_00120ED0, &flags);
        return 1;
    }
    hierarchy = func_0011BF18(particle->clump);
    if (hierarchy != NULL) {
        frame = func_0011C238(hierarchy, nodeID);
        if (frame != NULL) {
            atomic = func_00120050(frame);
            if (atomic != NULL) {
                emitter = RpPrtStdAtomicGetEmitter(atomic);
                if (emitter != NULL) {
                    emitter->flags = flags;
                    return 1;
                } else {
                    func_00121FE8("B3D_ParticleSetEmitterFlags::emitter == NULL \n");
                }
            } else {
                func_00121FE8("B3D_ParticleSetEmitterFlags::atomic == NULL \n");
            }
        } else {
            func_00121FE8("B3D_ParticleSetEmitterFlags:: nodeID error \n");
        }
    } else {
        func_00121FE8("B3D_ParticleSetEmitterFlags::  hierarchy == NULL\n");
    }
    return -1;
}

/* from work/b049/B3D_ParticleGetEmitterStandard.c */
/* Returns a particle node emitter's standard property block (property id 1), or NULL on error. */
void *B3D_ParticleGetEmitterStandard(s32 handle, s32 nodeID)
{
    B3dHAnimHierarchy *hierarchy;
    B3dFrame *frame;
    void *atomic;
    B3dPrtEmitter *emitter;
    s32 offset;

    hierarchy = func_0011BF18(B3D_GetParticle(handle)->clump);
    if (hierarchy != NULL && (frame = func_0011C238(hierarchy, nodeID)) != NULL
        && (atomic = func_00120050(frame)) != NULL && (emitter = RpPrtStdAtomicGetEmitter(atomic)) != NULL) {
        offset = RpPrtStdPropTabGetPropOffset(emitter->emtClass->propTab, 1);
        if (offset != -1) {
            return (u8 *)emitter + offset;
        }
    }
    func_00121FE8("B3D_PratcleGetEmitterStandard::error\n");
    return NULL;
}

/* from work/b049/B3D_ParticleGetEmitterProperty.c */
/* Returns the given property block of a particle node's emitter, or NULL on error. */
void *B3D_ParticleGetEmitterProperty(s32 handle, s32 nodeID, s32 propID)
{
    B3dHAnimHierarchy *hierarchy;
    B3dFrame *frame;
    void *atomic;
    B3dPrtEmitter *emitter;
    s32 offset;

    hierarchy = func_0011BF18(B3D_GetParticle(handle)->clump);
    if (hierarchy != NULL && (frame = func_0011C238(hierarchy, nodeID)) != NULL
        && (atomic = func_00120050(frame)) != NULL && (emitter = RpPrtStdAtomicGetEmitter(atomic)) != NULL) {
        offset = RpPrtStdPropTabGetPropOffset(emitter->emtClass->propTab, propID);
        if (offset != -1) {
            return (u8 *)emitter + offset;
        }
    }
    func_00121FE8("B3D_PratcleGetEmitterStandard::error\n");
    return NULL;
}

/* from work/b050/B3D_ParticleSetScale.c */
/* Scales a particle's emitter size (all atomics when nodeID is -1, else one node's size property). */
void B3D_ParticleSetScale(s32 handle, s32 nodeID, f32 scaleX, f32 scaleY)
{
    B3dParticleScale scale;
    B3dPrtSizeProp *size;
    B3dPrtStdProp *std;

    if (nodeID == -1) {
        scale.x = scaleX;
        scale.y = scaleY;
        RpClumpForAllAtomics(B3D_GetParticle(handle)->clump, func_00120910, &scale);
    } else {
        size = B3D_ParticleGetEmitterProperty(handle, nodeID, 5);
        if (size != NULL) {
            size->startX *= scaleX;
            size->startY *= scaleY;
            size->endX *= scaleX;
            size->endY *= scaleY;
        } else {
            std = B3D_ParticleGetEmitterProperty(handle, nodeID, 1);
            if (std != NULL) {
                std->sizeX *= scaleX;
                std->sizeY *= scaleY;
            }
        }
    }
}

/* from work/b050/B3D_ParticleGetEmitterFlags.c */
/* Returns the emitter flags of a particle node's atomic (0 on error). */
s32 B3D_ParticleGetEmitterFlags(s32 handle, s32 nodeID)
{
    void *hierarchy;
    void *frame;
    void *atomic;
    B3dPrtEmitter *emitter;

    hierarchy = func_0011BF18(B3D_GetParticle(handle)->clump);
    if (hierarchy != NULL) {
        frame = func_0011C238(hierarchy, nodeID);
        if (frame != NULL) {
            atomic = func_00120050(frame);
            if (atomic != NULL) {
                emitter = RpPrtStdAtomicGetEmitter(atomic);
                if (emitter != NULL) {
                    return emitter->flags;
                } else {
                    func_00121FE8("B3D_ParticleGetEmitterFlags::handle[%d] nodeID[%d] error1 \n", handle, nodeID);
                }
            } else {
                func_00121FE8("B3D_ParticleGetEmitterFlags::handle[%d] nodeID[%d] error2 \n", handle, nodeID);
            }
        } else {
            func_00121FE8("B3D_ParticleGetEmitterFlags::frame == NULL \n");
        }
    } else {
        func_00121FE8("B3D_ParticleGetEmitterFlags::hierarchy == NULL \n");
    }
    return 0;
}

/* from work/b050/B3D_ParticleSetNodeDisp.c */
/* Sets the display flag of a particle's atomics (all when nodeID is -1, else one node). */
s32 B3D_ParticleSetNodeDisp(s32 handle, s32 nodeID, s32 disp)
{
    B3dParticle *particle;
    void *hierarchy;
    void *frame;
    void *atomic;

    particle = B3D_GetParticle(handle);
    if (nodeID == -1) {
        RpClumpForAllAtomics(particle->clump, func_00120A08, &disp);
        return 1;
    }
    hierarchy = func_0011BF18(particle->clump);
    if (hierarchy != NULL) {
        frame = func_0011C238(hierarchy, nodeID);
        if (frame != NULL) {
            atomic = func_00120050(frame);
            if (atomic != NULL) {
                func_00120A08(atomic, &disp);
                return 1;
            } else {
                func_00121FE8("B3D_ParticleSetNodeDisp::handle[%d] nodeID[%d] error1 \n", handle, nodeID);
            }
        } else {
            func_00121FE8("B3D_ParticleSetNodeDisp::handle[%d] nodeID[%d] error2 \n", handle, nodeID);
        }
    } else {
        func_00121FE8("B3D_ParticleSetNodeDisp::handle[%d] nodeID[%d] error3 \n", handle, nodeID);
    }
    return -1;
}

/* from work/b050/B3D_ParticleSetNodeZMask.c */
/* Sets the Z mask of a particle's atomics (all when nodeID is -1, else one node). */
s32 B3D_ParticleSetNodeZMask(s32 handle, s32 nodeID, s32 zmask)
{
    B3dParticle *particle;
    void *hierarchy;
    void *frame;
    void *atomic;

    particle = B3D_GetParticle(handle);
    if (nodeID == -1) {
        RpClumpForAllAtomics(particle->clump, func_00120A58, &zmask);
        return 1;
    }
    hierarchy = func_0011BF18(particle->clump);
    if (hierarchy != NULL) {
        frame = func_0011C238(hierarchy, nodeID);
        if (frame != NULL) {
            atomic = func_00120050(frame);
            if (atomic != NULL) {
                func_00120A58(atomic, &zmask);
                return 1;
            }
        }
    }
    func_00121FE8("B3D_ParticleSetNodeZMask::handle[%d] nodeID[%d] error\n", handle, nodeID);
    return -1;
}

/* from work/b050/B3D_ParticleSetNodeBlend.c */
/* Sets the blend mode of a particle's atomics (all when nodeID is -1, else one node). */
s32 B3D_ParticleSetNodeBlend(s32 handle, s32 nodeID, u8 blend)
{
    B3dParticle *particle;
    void *hierarchy;
    void *frame;
    void *atomic;
    u8 blendArg;

    blendArg = blend;
    particle = B3D_GetParticle(handle);
    if (nodeID == -1) {
        RpClumpForAllAtomics(particle->clump, func_00120AC8, &blendArg);
        return 1;
    }
    hierarchy = func_0011BF18(particle->clump);
    if (hierarchy != NULL) {
        frame = func_0011C238(hierarchy, nodeID);
        if (frame != NULL) {
            atomic = func_00120050(frame);
            if (atomic != NULL) {
                func_00120AC8(atomic, &blendArg);
                return 1;
            }
        }
    }
    func_00121FE8("B3D_ParticleSetNodeBlend::error handle = %d nodeID = %d\n", handle, nodeID);
    return -1;
}

/* from work/b050/B3D_ParticleSetMark.c */
/* Marks a particle frame (sets flag bit 2 through func_0011BFE8). */
void B3D_ParticleSetMark(void *frame)
{
    func_0011BFE8(frame, 0);
}

/* from work/b050/B3D_ParticleGetFrame.c */
/* Returns a particle's frame: the clump's root frame when nodeID is -1, else the hierarchy node's frame. */
B3dRwFrame *B3D_ParticleGetFrame(s32 handle, s32 nodeID)
{
    B3dParticle *particle;
    void *hierarchy;
    B3dRwClump *clump;
    B3dRwFrame *frame;

    frame = NULL;
    particle = B3D_GetParticle(handle);
    hierarchy = func_0011BF18(particle->clump);
    clump = particle->clump;
    if (clump != NULL) {
        if (nodeID == -1) {
            frame = clump->frame;
        } else if (hierarchy != NULL) {
            frame = func_0011C238(hierarchy, nodeID);
        } else {
            func_00121FE8("B3D_ParticleGetFrame:handle[%d] nodeID[%d] error\n", handle, nodeID);
        }
    } else {
        func_00121FE8("B3D_ParticleGetFrame:handle[%d] nodeID[%d] error2\n", handle, nodeID);
    }
    return frame;
}

/* from work/b050/B3D_ParticleGetLTM.c */
/* Copies the world (LTM) matrix of a particle node's frame into out; 1 on success, 0 on error. */
s32 B3D_ParticleGetLTM(s32 handle, s32 nodeID, B3dAlignedMatrix *out)
{
    B3dRwFrame *frame;

    frame = B3D_ParticleGetFrame(handle, nodeID);
    if (frame != NULL) {
        *out = *RwFrameGetLTM(frame);
        return 1;
    }
    func_00121FE8("B3D_ParticleGetLTM::handle[%d] nodeID[%d] err\n", handle, nodeID);
    return 0;
}

/* from work/b050/B3D_ParticleGetMatrix.c */
/* Copies the modelling matrix of a particle node's frame into out; 1 on success, 0 on error. */
s32 B3D_ParticleGetMatrix(s32 handle, s32 nodeID, B3dAlignedMatrix *out)
{
    B3dRwFrame *frame;

    frame = B3D_ParticleGetFrame(handle, nodeID);
    if (frame != NULL) {
        *out = *(B3dAlignedMatrix *)&frame->modelling;
        return 1;
    }
    func_00121FE8("B3D_ParticleGetMatrix::handle[%d] nodeID[%d] err\n", handle, nodeID);
    return 0;
}

/* from work/b050/B3D_ParticleSetMatrix.c */
/* Sets the modelling matrix of a particle node's frame from matrix; 1 on success, 0 on error. */
s32 B3D_ParticleSetMatrix(s32 handle, s32 nodeID, B3dAlignedMatrix *matrix)
{
    B3dRwFrame *frame;

    frame = B3D_ParticleGetFrame(handle, nodeID);
    if (frame != NULL) {
        *(B3dAlignedMatrix *)&frame->modelling = *matrix;
        return 1;
    }
    func_00121FE8("B3D_ParticleGetMatrix::handle[%d] nodeID[%d] err\n", handle, nodeID);
    return 0;
}

/* from work/b050/B3D_TranslateObject.c */
/* Translates a matrix (pre-concatenated when post is 0, else post-concatenated); always returns 1. */
s32 B3D_TranslateObject(B3dRwMatrix *matrix, B3dV3d *translation, s32 post)
{
    if (post == 0) {
        RwMatrixTranslate(matrix, translation, 1);
    } else {
        RwMatrixTranslate(matrix, translation, 2);
    }
    return 1;
}

/* from work/b050/B3D_RotateObject.c */
/* Rotates a matrix about an axis through a pivot point (angle in turns); always returns 1. */
s32 B3D_RotateObject(B3dRwMatrix *matrix, B3dV3d *pivot, B3dV3d *axis, f32 turns, s32 post)
{
    f32 degrees;
    B3dV3d back;
    s32 combineOp;

    degrees = turns * 360.0f;
    B3D_V3D_NEGATE(&back, pivot);
    combineOp = (post == 0) ? 1 : 2;
    RwMatrixTranslate(matrix, &back, combineOp);
    RwMatrixRotate(matrix, axis, degrees, combineOp);
    RwMatrixTranslate(matrix, pivot, combineOp);
    return 1;
}

/* from work/b051/B3D_ScaleObject.c */
/* Scales a matrix, replacing (preConcat == 0) or pre-concatenating the scale. */
s32 B3D_ScaleObject(B3dMatrix *matrix, const B3dV3d *scale, s32 preConcat)
{
    if (preConcat == 0) {
        RwMatrixScale(matrix, scale, 1);
    } else {
        RwMatrixScale(matrix, scale, 2);
    }
    return 1;
}

/* from work/b051/B3D_MatrixUpdate.c */
/* Marks a matrix as changed (RwMatrixUpdate wrapper). */
s32 B3D_MatrixUpdate(B3dMatrix *matrix)
{
    RwMatrixUpdate(matrix);
    return 1;
}

/* from work/b051/B3D_WorldToScreenPos.c */
/* Projects world points through a camera's view matrix into screen x/y and device z. */
void B3D_WorldToScreenPos(B3dV3d *screen, B3dV3d *view, const B3dV3d *world, s32 count, s32 camera)
{
    B3dCameraSlot *cam;
    B3dRwRaster *raster;
    f32 farClip;
    f32 nearClip;
    f32 zNear;
    f32 zScale;
    s32 width;
    s32 height;
    s32 texture;
    s32 i;

    cam = &D_004430DC[camera];
    RwV3dTransformPoints(view, world, count, (B3dMatrix *)((u8 *)cam->unk0 + 0x20));
    texture = cam->unk12;
    if (texture == -1) {
        raster = D_00285E6C;
    } else {
        s32 offset = texture * sizeof(B3dTexture);
        B3dTexture *textures = (B3dTexture *)D_004430D0;
        raster = ((B3dRwRaster *)((B3dTexture *)((u8 *)textures + offset))->raster)->parent;
    }
    nearClip = cam->unk34;
    farClip = cam->unk38;
    zNear = ourGlobals.zBufferNear;
    zScale = (ourGlobals.zBufferFar - zNear) / (farClip - nearClip);
    width = raster->width;
    height = raster->height;
    for (i = 0; i < count; i++) {
        screen[i].x = view[i].x / view[i].z * (f32)width;
        screen[i].y = view[i].y / view[i].z * (f32)height;
        screen[i].z = zNear + zScale * (view[i].z - nearClip) * farClip / view[i].z;
    }
}

/* from work/b051/B3D_SetMatrixLookAt.c */
/* The do { } while (0) blocks are RenderWare MACRO_START/MACRO_STOP macro bodies (they act as scheduling barriers). */
/* Points a matrix from its position at a target, using the given up vector (or the flipped current up). */
void B3D_SetMatrixLookAt(B3dMatrix *matrix, const B3dV3d *target, const B3dV3d *up)
{
    B3dV3d flippedUp;

    do {
        matrix->at.x = target->x - matrix->pos.x;
        matrix->at.y = target->y - matrix->pos.y;
        matrix->at.z = target->z - matrix->pos.z;
    } while (0);
    RwV3dNormalize(&matrix->at, &matrix->at);
    if (up == NULL) {
        do {
            flippedUp.x = matrix->up.x * -1.0;
            flippedUp.y = matrix->up.y * -1.0;
            flippedUp.z = matrix->up.z * -1.0;
        } while (0);
        up = &flippedUp;
    }
    do {
        matrix->right.x = matrix->at.y * up->z - matrix->at.z * up->y;
        matrix->right.y = matrix->at.z * up->x - matrix->at.x * up->z;
        matrix->right.z = matrix->at.x * up->y - matrix->at.y * up->x;
    } while (0);
    RwV3dNormalize(&matrix->right, &matrix->right);
    do {
        matrix->up.x = matrix->at.y * matrix->right.z - matrix->at.z * matrix->right.y;
        matrix->up.y = matrix->at.z * matrix->right.x - matrix->at.x * matrix->right.z;
        matrix->up.z = matrix->at.x * matrix->right.y - matrix->at.y * matrix->right.x;
    } while (0);
    RwV3dNormalize(&matrix->up, &matrix->up);
    RwMatrixOrthoNormalize(matrix, matrix);
}

/* from work/b051/B3D_QuatConvertToMatrix.c */
/* The do { } while (0) blocks are RenderWare MACRO_START/MACRO_STOP macro bodies (they act as scheduling barriers). */
/* Converts a quaternion into a rotation matrix (RtQuatConvertToMatrix), then optimizes its flags. */
void B3D_QuatConvertToMatrix(B3dMatrix *matrix, f32 x, f32 y, f32 z, f32 w)
{
    B3dQuat quat;

    quat.real = w;
    do {
        quat.imag.x = x;
        quat.imag.y = y;
        quat.imag.z = z;
    } while (0);
    do {
        f32 scale;
        B3dV3d scaled;
        B3dV3d scaledW;
        B3dV3d square;
        B3dV3d cross;

        scale = 2.0f / (quat.real * quat.real
                        + (quat.imag.x * quat.imag.x + quat.imag.y * quat.imag.y + quat.imag.z * quat.imag.z));
        do {
            scaled.x = quat.imag.x * scale;
            scaled.y = quat.imag.y * scale;
            scaled.z = quat.imag.z * scale;
        } while (0);
        do {
            scaledW.x = scaled.x * quat.real;
            scaledW.y = scaled.y * quat.real;
            scaledW.z = scaled.z * quat.real;
        } while (0);
        square.x = quat.imag.x * scaled.x;
        square.y = quat.imag.y * scaled.y;
        square.z = quat.imag.z * scaled.z;
        cross.x = quat.imag.y * scaled.z;
        cross.y = quat.imag.z * scaled.x;
        cross.z = quat.imag.x * scaled.y;
        matrix->right.x = 1.0f - (square.y + square.z);
        matrix->right.y = cross.z + scaledW.z;
        matrix->right.z = cross.y - scaledW.y;
        matrix->up.x = cross.z - scaledW.z;
        matrix->up.y = 1.0f - (square.z + square.x);
        matrix->up.z = cross.x + scaledW.x;
        matrix->at.x = cross.y + scaledW.y;
        matrix->at.y = cross.x - scaledW.x;
        matrix->at.z = 1.0f - (square.x + square.y);
        matrix->pos.x = 0.0f;
        matrix->pos.y = 0.0f;
        matrix->pos.z = 0.0f;
        matrix->flags = 3;
    } while (0);
    RwMatrixOptimize(matrix, NULL);
}

/* from work/b051/B3D_RotationArc.c */
/* The do { } while (0) blocks are RenderWare MACRO_START/MACRO_STOP macro bodies (they act as scheduling barriers). */
/* Builds the quaternion that rotates direction 'from' onto direction 'to' (both normalized in place). */
void B3D_RotationArc(B3dV3d *from, B3dV3d *to, B3dQuat *quat)
{
    B3dV3d cross;
    f32 s;
    f32 dotPlusOne;

    RwV3dNormalize(from, from);
    RwV3dNormalize(to, to);
    do {
        cross.x = from->y * to->z - from->z * to->y;
        cross.y = from->z * to->x - from->x * to->z;
        cross.z = from->x * to->y - from->y * to->x;
    } while (0);
    dotPlusOne = from->x * to->x + from->y * to->y + from->z * to->z + 1.0f;
    do {
        s = sqrt(dotPlusOne * 2.0f);
    } while (0);
    quat->real = s * 0.5f;
    quat->imag.x = cross.x / s;
    quat->imag.y = cross.y / s;
    quat->imag.z = cross.z / s;
}

/* from work/b051/B3D_MatrixToRadian.c */
/* Extracts X/Y/Z rotation angles (radians) from an orthonormalized copy of a matrix. */
void B3D_MatrixToRadian(const B3dMatrix16 *matrix, f32 *rotX, f32 *rotY, f32 *rotZ)
{
    B3dMatrix16 *tmp;
    B3dV3d *up;

    tmp = RwMatrixCreate();
    if (tmp != NULL) {
        up = &tmp->m.up;
        *tmp = *matrix;
        RwMatrixOrthoNormalize(&tmp->m, &tmp->m);
        *rotX = atan2(up->z, up->y);
        *rotZ = -asin(tmp->m.up.x);
        *rotY = asin(tmp->m.at.x / cos(*rotZ));
        if (tmp->m.right.x <= 0.0f) {
            *rotX = 3.1415927f - *rotX;
        }
        RwMatrixDestroy(tmp);
    } else {
        func_00121FE8("B3D_MatrixToRadian::tmp == NULL\n");
    }
}

/* from work/b051/B3D_GetDmaData.c */
/* Returns the DMA data entry for a handle, or NULL (with an error print) for an invalid handle. */
B3dDmaData *B3D_GetDmaData(s32 id)
{
    if (id < 0 || id >= D_00443118) {
        func_00121FE8("B3D_GetDmaData::handle error %d \n", id);
        return NULL;
    }
    return (B3dDmaData *)&D_004430E8[id];
}

/* from work/b051/B3D_LinkDmaData.c */
/* Marks a DMA data entry as used and links it into the draw list, ordered by handle. */
s32 B3D_LinkDmaData(s32 id)
{
    B3dDmaLink *entry;
    B3dDmaLink *prev;
    s32 i;

    if (id < 0 || id >= D_00443118) {
        func_00121FE8("B3D_LinkDmaData::handle error %d\n", id);
        return -1;
    }
    entry = &D_004430E8[id];
    if (entry->flags & 0x8000) {
        func_00121FE8("B3D_LinkDmaData::handle used error %d\n", id);
        return -1;
    }
    if (id == 0) {
        entry->next = D_00285E88;
        D_00285E88 = entry;
    } else {
        for (i = id - 1; i >= 0; i--) {
            prev = &D_004430E8[i];
            if (prev->flags & 0x8000) {
                entry->next = prev->next;
                prev->next = entry;
                break;
            }
        }
        if (i < 0) {
            entry->next = D_00285E88;
            D_00285E88 = entry;
        }
    }
    entry->flags |= 0x8000;
    return id;
}

/* from work/b051/nonmatching/B3D_UnLinkDmaData.c */
/* Unlinks a used DMA data entry from the draw list and marks it unused. */
s32 B3D_UnLinkDmaData(s32 id)
{
    B3dDmaLink *entry;
    B3dDmaLink *prev;

    if (id < 0 || id >= D_00443118) {
        func_00121FE8("B3D_UnLinkDmaData::handle error %d\n", id);
        return -1;
    }
    entry = &D_004430E8[id];
    if (!(entry->flags & 0x8000)) {
        func_00121FE8("B3D_UnLinkDmaData::handle no used error %d\n", id);
        return -1;
    }
    if (entry == D_00285E88) {
        D_00285E88 = entry->next;
    } else {
        for (prev = D_00285E88; prev != NULL; prev = prev->next) {
            if (prev->next == entry) {
                prev->next = entry->next;
                break;
            }
        }
    }
    entry->flags &= 0x7FFF;
    return id;
}

/* from work/b051/B3D_MakeMoviePacketCB.c */
/* DMA callback: locks the movie texture's raster in the texture cache and builds the movie upload packet. */
void B3D_MakeMoviePacketCB(s32 id)
{
    B3dDmaLink *entry;
    B3dDmaMovie *movie;
    B3dTexture *texture;
    s32 addr;
    s32 result;

    entry = (B3dDmaLink *)&D_004430E8[id];
    movie = &entry->movie;
    entry->unk14 = 0x102;
    texture = B3D_GetTexture(movie->texture);
    if (texture->raster != NULL) {
        if (texture->locked == 0) {
            result = RpSkyTexCacheRasterLock(texture->raster, 1);
            if (result == 1) {
                texture->locked = result;
            } else {
                func_00121FE8("B3D_MakeMoviePacketCB::skyTexCacheRasterLock error\n");
            }
        }
        ourGlobals.fpRenderStateSet(1, texture->raster);
        addr = RpSkyTexCacheRasterGetAddr(texture->raster);
        if (texture->locked != 0 && movie->data != NULL) {
            func_00121CE8(addr, entry->unk18, (s32)movie->data, movie->x, movie->y, movie->w, movie->h, 0, 0, 0,
                          ((B3dRwRaster *)texture->raster)->depth);
            entry->flags |= 2;
        } else {
            entry->flags &= ~2;
        }
    } else {
        func_00121FE8("B3D_MakeMoviePacketCB::tp->raster == NULL\n");
    }
}

/* from work/b052/B3D_MakeFrameBufToTextureRasterPacketCB.c */
/* Packet callback: copies the display buffer into a texture's raster (locking it in the texture cache first). */
void B3D_MakeFrameBufToTextureRasterPacketCB(s32 id)
{
    B3dFrameBufPacket *packet;
    B3dTexture *tex;
    SwefRaster *camRas;
    B3dRwRaster *raster;
    s32 texAddr;
    s32 camAddr;
    s32 locked;

    packet = (B3dFrameBufPacket *)&D_004430E8[id];
    packet->type = 0x102;
    tex = B3D_GetTexture(packet->texture);
    if (tex->raster != NULL) {
        if (tex->locked == 0) {
            locked = RpSkyTexCacheRasterLock(tex->raster, 1);
            if (locked == 1) {
                tex->locked = locked;
            } else {
                func_00121FE8("B3D_MakeFrameBufToTextureRasterPacketCB::skyTexCacheRasterLock error\n");
            }
        }
        ourGlobals.fpRenderStateSet(1, tex->raster);
        texAddr = RpSkyTexCacheRasterGetAddr(tex->raster);
        if (tex->locked != 0) {
            camRas = RpSkyGetDisplayBufferRaster();
            if (camRas != NULL) {
                ourGlobals.fpRenderStateSet(1, camRas);
                camAddr = RpSkyTexCacheRasterGetAddr(camRas);
                ourGlobals.fpRenderStateSet(1, NULL);
                raster = tex->raster;
                func_00121D40(packet->dest, texAddr, camAddr, ((s32 *)camRas)[5], 0, 0, raster->width, raster->height);
                packet->flags = (packet->flags | 2) & ~1;
            } else {
                func_00121FE8("B3D_MakeFrameBufToTextureRasterPacketCB::camRas == NULL \n");
                packet->flags &= ~2;
            }
        } else {
            func_00121FE8("B3D_MakeFrameBufToTextureRasterPacketCB::tp->lockFlag == 0 \n");
            packet->flags &= ~2;
        }
    } else {
        func_00121FE8("B3D_MakeFrameBufToTextureRasterPacketCB::tp->raster == NULL \n");
        packet->flags &= ~2;
    }
}

/* from work/b052/B3D_AngleToViewWindow.c */
/* Converts a field-of-view angle (degrees) and aspect ratio into the camera view window half-sizes. */
s32 B3D_AngleToViewWindow(f32 *viewX, f32 *viewY, f32 angle, f32 aspect)
{
    f32 size;

    size = tan(angle * 3.1415927f / 180.0f * 0.5f);
    if (aspect > 1.0f) {
        *viewX = size;
        *viewY = size / aspect;
    } else {
        *viewY = size;
        *viewX = size * aspect;
    }
    return 0;
}

/* from work/b052/B3D_GetVSyncInterval.c */
/* Returns the configured vsync interval. */
u32 B3D_GetVSyncInterval(void)
{
    return D_0044312C;
}

/* from work/b052/B3D_StreamGetType.c */
/* Opens a memory stream over a loaded file and reads the type of its first chunk. */
s32 B3D_StreamGetType(B3dStreamData *file, u32 *type)
{
    B3dRwMemory mem;
    B3dRwChunkHeaderInfo info;
    void *stream;

    mem.start = file;
    mem.length = file->size + 0xC;
    stream = RwStreamOpen(3, 1, &mem);
    if (stream != NULL && RwStreamReadChunkHeaderInfo(stream, &info) != 0) {
        *type = info.type;
        return 1;
    }
    return 0;
}

void B3D_MetricsRender(void) {
}

/* from work/b052/func_0011BF18.c */
/* Returns the first HAnim hierarchy attached below an object's frame (NULL if none). */
void *func_0011BF18(void *object)
{
    void *hierarchy;

    hierarchy = NULL;
    RwFrameForAllChildren(((B3dRwObject *)object)->parent, func_0011BF48, &hierarchy);
    return hierarchy;
}

/* from work/b052/func_0011BF48.c */
/* Frame callback: stores the first HAnim hierarchy found in the frame tree into *data and stops. */
void *func_0011BF48(void *frame, void *data)
{
    void *hierarchy;

    hierarchy = RpHAnimFrameGetHierarchy(frame);
    if (hierarchy == NULL) {
        RwFrameForAllChildren(frame, func_0011BF48, data);
        return frame;
    }
    *(void **)data = hierarchy;
    return NULL;
}

/* from work/b052/func_0011BFA0.c */
/* Atomic callback: attaches the HAnim hierarchy (data) to the atomic if its geometry is skinned. */
void *func_0011BFA0(void *atomic, void *data)
{
    if (RpSkinGeometryGetSkin(((B3dRpAtomic *)atomic)->geometry) != NULL) {
        RpSkinAtomicSetHAnimHierarchy(atomic, data);
    }
    return atomic;
}

/* from work/b052/func_0011BFE8.c */
/* Atomic callback: sets bit 1 of the atomic's render flags. */
void *func_0011BFE8(void *atomic, void *data)
{
    func_0011FEC8(atomic, (u16)(func_0011FEF0(atomic) | 2));
    return atomic;
}

/* from work/b052/func_0011C020.c */
/* Reads the Alpha/Blend/zmask/ztest/radius user data of an atomic's frame into its render settings. */
void *func_0011C020(void *atomic, void *data)
{
    B3dFrame *frame;
    void *userData;
    s32 count;
    s32 i;
    s32 alpha;
    s32 blend;
    s32 zmask;
    s32 ztest;
    s32 hasRadius;
    f32 radius;
    u16 flags;

    blend = 1;
    alpha = 0;
    frame = ((B3dRwObject *)atomic)->parent;
    hasRadius = 0;
    radius = 0.0f;
    ztest = 0;
    zmask = 0;
    if (frame != NULL) {
        i = 0;
        count = RwFrameGetUserDataArrayCount(frame);
        for (; i < count; i++) {
            userData = RwFrameGetUserDataArray(frame, i);
            if (strcmp(RpUserDataArrayGetName(userData), "Alpha") == 0) {
                alpha = RpUserDataArrayGetInt(userData, 0);
            } else if (strcmp(RpUserDataArrayGetName(userData), "Blend") == 0) {
                blend = RpUserDataArrayGetInt(userData, 0);
            } else if (strcmp(RpUserDataArrayGetName(userData), "zmask") == 0) {
                zmask = RpUserDataArrayGetInt(userData, 0);
            } else if (strcmp(RpUserDataArrayGetName(userData), "ztest") == 0) {
                ztest = RpUserDataArrayGetInt(userData, 0);
            } else if (strcmp(RpUserDataArrayGetName(userData), "radius") == 0) {
                hasRadius = 1;
                radius = RpUserDataArrayGetReal(userData, 0);
            }
        }
    }
    flags = func_0011FEF0(atomic) | (zmask << 3);
    flags |= ztest << 4;
    flags |= alpha << 2;
    func_0011FEC8(atomic, (hasRadius << 5) | flags);
    func_0011FF10(atomic, (u8)blend);
    func_0011FFA0(atomic, radius);
    return atomic;
}

/* from work/b052/func_0011C238.c */
/* Returns the frame of the HAnim hierarchy node with the given ID (NULL if absent). */
void *func_0011C238(void *hierarchy, s32 nodeID)
{
    void *frame;
    s32 index;

    frame = NULL;
    if (hierarchy != NULL) {
        index = RpHAnimIDGetIndex(hierarchy, nodeID);
        if (index >= 0) {
            frame = ((B3dHAnimNodeTable *)hierarchy)->nodeInfo[index].frame;
        }
    }
    return frame;
}

/* from work/b052/func_0011C288.c */
/* Transforms points into a camera's view space and projects them to screen x/y and device z. */
void func_0011C288(B3dV3d *screen, B3dV3d *view, const B3dV3d *world, s32 count, s32 camera)
{
    B3dCamera *cam;
    B3dRwRaster *raster;
    s32 texture;
    s32 width;
    s32 height;
    s32 i;

    cam = &((B3dCamera *)D_004430DC)[camera];
    RwV3dTransformPoints(view, world, count, (B3dMatrix *)((u8 *)cam->camera + 0x20));
    texture = cam->unk12;
    if (texture == -1) {
        raster = D_00285E6C;
    } else {
        s32 offset = texture * sizeof(B3dTexture);
        B3dTexture *textures = (B3dTexture *)D_004430D0;
        raster = ((B3dRwRaster *)((B3dTexture *)((u8 *)textures + offset))->raster)->parent;
    }
    width = raster->width;
    height = raster->height;
    for (i = 0; i < count; i++) {
        screen[i].x = view[i].x / view[i].z * (f32)width;
        screen[i].y = view[i].y / view[i].z * (f32)height;
        screen[i].z = D_00443140 + D_00443150 * (view[i].z - D_00443148) * D_0044314C / view[i].z;
    }
}

/* from work/b052/func_0011C3C8.c */
/* Sets a matrix to a rotation of angle degrees about a unit axis (angle wrapped to [-180, 180], sin/cos by series). */
void func_0011C3C8(B3dMatrix *matrix, const B3dV3d *axis, f32 angle)
{
    s32 whole;
    f32 rad;
    f32 rad2;
    f32 cosine;
    f32 sine;

    if (angle >= 360.0f || angle < 0.0f) {
        whole = angle;
        angle += (f32)(whole % 360 - whole);
    }
    if (angle > 180.0f) {
        angle -= 360.0f;
    } else if (angle < -180.0f) {
        angle += 360.0f;
    }
    rad = angle * 3.1415927f / 180.0f;
    /* cos and sin by Taylor series (each computed in its own block, as the original source did) */
    do {
        rad2 = rad * rad;
        cosine = 1.0f - (rad2 * 0.5f - rad2 * (rad2 * (rad2 * (rad2 * (rad2 * (rad2 * (rad2 * -1.13596476e-11f + 2.08757234e-09f) + -2.75573143e-07f) + 2.48015876e-05f) + -0.00138888892f) + 0.0416666679f)));
    } while (0);
    do {
        rad2 = rad * rad;
        sine = rad + rad2 * rad * (rad2 * (rad2 * (rad2 * (rad2 * (rad2 * 1.58969102e-10f + -2.50507597e-08f) + 2.75573143e-06f) + -0.000198412701f) + 0.00833333377f) + -0.166666672f);
    } while (0);
    RwMatrixRotateOneMinusCosineSine(matrix, axis, 1.0f - cosine, sine, 0);
}

/* from work/b053/func_0011C5D8.c */
/* Sets render state 1 (texture raster) to the given value unless it already has it. */
void func_0011C5D8(s32 value)
{
    s32 current;

    ourGlobals.fpRenderStateGet(1, &current);
    if (current != value) {
        ourGlobals.fpRenderStateSet(1, (void *)value);
    }
}

/* from work/b053/func_0011C630.c */
/* Sets render state 2 (texture address mode) to the given value unless it already has it. */
void func_0011C630(s32 value)
{
    s32 current;

    ourGlobals.fpRenderStateGet(2, &current);
    if (current != value) {
        ourGlobals.fpRenderStateSet(2, (void *)value);
    }
}

/* from work/b053/func_0011C688.c */
/* Sets render state 7 (shade mode) to the given value unless it already has it. */
void func_0011C688(s32 value)
{
    s32 current;

    ourGlobals.fpRenderStateGet(7, &current);
    if (current != value) {
        ourGlobals.fpRenderStateSet(7, (void *)value);
    }
}

/* from work/b053/func_0011C6E0.c */
/* Sets render state 20 (cull mode) to the given value unless it already has it. */
void func_0011C6E0(s32 value)
{
    s32 current;

    ourGlobals.fpRenderStateGet(20, &current);
    if (current != value) {
        ourGlobals.fpRenderStateSet(20, (void *)value);
    }
}

/* from work/b053/func_0011C738.c */
/* Sets render state 10 (source blend) to the given value unless it already has it. */
void func_0011C738(s32 value)
{
    s32 current;

    ourGlobals.fpRenderStateGet(10, &current);
    if (current != value) {
        ourGlobals.fpRenderStateSet(10, (void *)value);
    }
}

/* from work/b053/func_0011C790.c */
/* Sets render state 11 (dest blend) to the given value unless it already has it. */
void func_0011C790(s32 value)
{
    s32 current;

    ourGlobals.fpRenderStateGet(11, &current);
    if (current != value) {
        ourGlobals.fpRenderStateSet(11, (void *)value);
    }
}

/* from work/b053/func_0011C7E8.c */
/* Sets render state 12 (vertex alpha enable) to the given value unless it already has it. */
void func_0011C7E8(s32 value)
{
    s32 current;

    ourGlobals.fpRenderStateGet(12, &current);
    if (current != value) {
        ourGlobals.fpRenderStateSet(12, (void *)value);
    }
}

/* from work/b053/func_0011C840.c */
/* Sets render state 6 (z-test enable) to the given value unless it already has it. */
void func_0011C840(s32 value)
{
    s32 current;

    ourGlobals.fpRenderStateGet(6, &current);
    if (current != value) {
        ourGlobals.fpRenderStateSet(6, (void *)value);
    }
}

/* from work/b053/func_0011C898.c */
/* Sets render state 8 (z-write enable) to the given value unless it already has it. */
void func_0011C898(s32 value)
{
    s32 current;

    ourGlobals.fpRenderStateGet(8, &current);
    if (current != value) {
        ourGlobals.fpRenderStateSet(8, (void *)value);
    }
}

/* from work/b053/func_0011C8F0.c */
/* Sets render state 9 (texture filter) to the given value unless it already has it. */
void func_0011C8F0(s32 value)
{
    s32 current;

    ourGlobals.fpRenderStateGet(9, &current);
    if (current != value) {
        ourGlobals.fpRenderStateSet(9, (void *)value);
    }
}

/* from work/b053/func_0011C948.c */
/* Applies a camera's fog: if its fog flag (0x40) is set, enables fog with the camera's RGBA colour, else disables it. */
void func_0011C948(s32 camera)
{
    B3dCamera *cam = &((B3dCamera *)D_004430DC)[camera];

    if (cam->unk20 & 0x40) {
        ourGlobals.fpRenderStateSet(14, (void *)1);
        ourGlobals.fpRenderStateSet(15, (void *)((cam->fogA << 24) | (cam->fogR << 16) | (cam->fogG << 8) | cam->fogB));
        ourGlobals.fpRenderStateSet(16, (void *)1);
    } else {
        ourGlobals.fpRenderStateSet(14, (void *)0);
    }
}

/* from work/b054/func_0011CA00.c */
/* DrawBillBoard: draws a textured, optionally scaled/rotated/flipped screen-space quad with near/far clipping. */
void func_0011CA00(B3dBillboard *bb)
{
    f32 u[4];
    f32 v[4];
    B3dV3d pts[4];
    B3dIm2DVertex verts[4];
    s32 visible[4];
    B3dMatrix rot;
    u16 indices[5][4] = {
        { 1, 3, 2, 0 },
        { 0, 3, 2, 1 },
        { 0, 3, 1, 2 },
        { 0, 2, 1, 3 },
        { 0, 3, 1, 2 },
    };
    s16 offX, offY;
    B3dCamera *cam;
    B3dTexture *tex;
    f32 scale;
    f32 recipZ, camZ;
    s32 handle;
    u32 i;
    s32 count;
    f32 minXY, maxXY;
    f32 zNear, zFar;

    scale = bb->scale;
    cam = &((B3dCamera *)D_004430DC)[bb->camera];
    if ((bb->flags & BB_DEPTHSCALED) && (bb->flags & BB_DEPTH_SIZE) && bb->depth != 0.0f) {
        scale /= bb->depth;
    }
    handle = bb->texture;
    if (bb->flags & BB_DEPTHSCALED) {
        camZ = bb->depth;
        recipZ = 1.0f / camZ;
    } else {
        camZ = recipZ = 1.0f;
    }
    if (handle != -1) {
        if (handle >= D_00443100 || handle < 0) {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", handle);
            return;
        }
        tex = &((B3dTexture *)D_004430D0)[handle];
        if (tex->raster != NULL) {
            func_0011C5D8((s32)tex->raster);
            if (!(bb->flags & BB_FLIPX) && !(scale > 2.0f) && bb->angle == 0.0f && (bb->flags & BB_FILTER)) {
                u[0] = u[3] = (f32)bb->texX / (f32)tex->width;
                u[1] = u[2] = (f32)(bb->texX + bb->width) / (f32)tex->width;
            } else {
                u[0] = u[3] = (f32)bb->texX / (f32)tex->width;
                u[1] = u[2] = ((f32)(bb->texX + bb->width) - 0.1f) / (f32)tex->width;
            }
            if (!(bb->flags & BB_FLIPY) && !(scale > 2.0f) && bb->angle == 0.0f && (bb->flags & BB_FILTER)) {
                v[0] = v[1] = (f32)bb->texY / (f32)tex->height;
                v[2] = v[3] = (f32)(bb->texY + bb->height) / (f32)tex->height;
            } else {
                v[0] = v[1] = (f32)bb->texY / (f32)tex->height;
                v[2] = v[3] = ((f32)(bb->texY + bb->height) + 0.01f) / (f32)tex->height;
            }
            for (i = 0; i < 4; i++) {
                (&verts[i])->u = u[i];
                (&verts[i])->v = v[i];
            }
        } else {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", bb->unkA);
        }
    } else {
        ourGlobals.fpRenderStateSet(1, NULL);
    }

    if (bb->flags & BB_ADDRESSMODE) {
        func_0011C630(3);
    } else {
        func_0011C630(1);
    }
    if (bb->flags & BB_FILTER) {
        func_0011C8F0(2);
    } else {
        func_0011C8F0(1);
    }
    func_0011C738(D_003B3ED8[bb->blendMode].src);
    func_0011C790(D_003B3ED8[bb->blendMode].dest);
    func_0011C7E8((bb->flags >> 11) & 1);
    if (bb->flags & BB_WRAPMODE) {
        func_0011C688(2);
    } else {
        func_0011C688(1);
    }
    if (bb->flags & BB_NOZTEST) {
        func_0011C898(0);
    } else {
        func_0011C898(1);
    }
    if (bb->flags & BB_NOZWRITE) {
        func_0011C840(0);
    } else {
        func_0011C840(1);
    }
    func_0011C6E0(1);
    ourGlobals.fpRenderStateSet(0xE, NULL);

    for (i = 0; i < 4; i++) {
        B3D_IM2D_SET_RGBA(&verts[i], bb->r, bb->g, bb->b, bb->a);
    }

    pts[0].x = pts[3].x = -bb->originX;
    pts[1].x = pts[2].x = bb->width - bb->originX;
    pts[0].y = pts[1].y = -bb->originY;
    pts[3].y = pts[2].y = bb->height - bb->originY;
    pts[0].z = pts[1].z = pts[2].z = pts[3].z = 0.0f;
    for (i = 0; i < 4; i++) {
        if (bb->flags & BB_FLIPX) {
            pts[i].x = -pts[i].x;
        }
        if (bb->flags & BB_FLIPY) {
            pts[i].y = -pts[i].y;
        }
    }

    if (bb->flags & BB_SCREENOFFSET) {
        RwRasterGetOffset(((B3dRwCameraFb *)cam->camera)->frameBuffer, &offX, &offY);
        bb->x -= offX;
        bb->y -= offY;
    }
    if (scale != 1.0f) {
        for (i = 0; i < 4; i++) {
            pts[i].x *= scale;
            pts[i].y *= scale;
        }
    }
    if (bb->angle != 0.0f) {
        func_0011C3C8(&rot, &D_003B3EB8, bb->angle);
        RwV3dTransformPoints(pts, pts, 4, &rot);
    }

    for (i = 0; i < 4; i++) {
        B3D_V3D_ADD(&pts[i], &pts[i], (B3dV3d *)&bb->x);
        (&verts[i])->x = pts[i].x;
        (&verts[i])->y = pts[i].y;
        (&verts[i])->z = pts[i].z;
        (&verts[i])->camZ = camZ;
        (&verts[i])->recipZ = recipZ;
    }

    count = 0;
    maxXY = 2200.0f;
    minXY = -1700.0f;
    zNear = ourGlobals.zBufferNear;
    zFar = ourGlobals.zBufferFar;
    for (i = 0; i < 4; i++) {
        if (pts[i].x <= maxXY && minXY <= pts[i].x
            && pts[i].y <= maxXY && minXY <= pts[i].y
            && pts[i].z <= zNear && zFar <= pts[i].z) {
            visible[i] = 1;
            count++;
        } else {
            visible[i] = 0;
        }
    }

    if (count == 4) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[4], 4);
    } else if (visible[0] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[0], count);
    } else if (visible[1] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[1], count);
    } else if (visible[2] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[2], count);
    } else if (visible[3] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[3], count);
    }
}

/* from work/b055/func_0011D3E0.c */
/* Draws a textured billboard quad at each of the primitive's positions. */
void func_0011D3E0(B3dBillboardPrim *prim)
{
    f32 uu[4];
    f32 vv[4];
    u8 matrix[0x40];
    B3dIm2DVertex verts[4];
    B3dV3d in;
    B3dV3d view;
    B3dV3d pos;
    B3dV3d corner[4];
    B3dV3d quad[4];
    s32 visible[4];
    u16 indices[5][4] = { { 1, 3, 2, 0 }, { 0, 3, 2, 1 }, { 0, 3, 1, 2 }, { 0, 2, 1, 3 }, { 0, 3, 1, 2 } };
    s16 offX, offY;
    B3dBbCameraParam *cam;
    B3dTexture *tex;
    s16 texId;
    s32 i, j, n;
    f32 zNear, zFar;
    f32 maxXY, minXY;
    f32 recipZ;
    f32 scale;

    cam = (B3dBbCameraParam *)&D_004430DC[prim->camera];
    texId = prim->texture;
    if (texId != -1) {
        if (texId >= D_00443100 || texId < 0) {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", texId);
            return;
        }
        tex = &((B3dTexture *)D_004430D0)[texId];
        if (tex->raster != NULL) {
            func_0011C5D8((s32)tex->raster);
        } else {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", prim->id);
            return;
        }
    } else {
        ourGlobals.fpRenderStateSet(1, NULL);
        tex = NULL;
    }
    if (prim->flags & 0x8) {
        func_0011C630(3);
    } else {
        func_0011C630(1);
    }
    if (prim->flags & 0x100) {
        func_0011C8F0(2);
    } else {
        func_0011C8F0(1);
    }
    func_0011C738(D_003B3ED8[prim->blend].src);
    func_0011C790(D_003B3ED8[prim->blend].dest);
    func_0011C7E8((prim->flags >> 11) & 1);
    if (prim->flags & 0x4) {
        func_0011C688(2);
    } else {
        func_0011C688(1);
    }
    if (prim->flags & 0x200) {
        func_0011C898(0);
    } else {
        func_0011C898(1);
    }
    if (prim->flags & 0x400) {
        func_0011C840(0);
    } else {
        func_0011C840(1);
    }
    func_0011C6E0(1);
    for (i = 0; i < sizeof(verts) / sizeof(verts[0]); i++) {
        RwIm2DVertexSetRealRGBA(&verts[i], prim->r, prim->g, prim->b, prim->a);
    }
    ourGlobals.fpRenderStateSet(14, NULL);
    corner[0].x = corner[3].x = -prim->originX;
    corner[1].x = corner[2].x = prim->w - prim->originX;
    corner[0].y = corner[1].y = -prim->originY;
    corner[3].y = corner[2].y = prim->h - prim->originY;
    corner[0].z = corner[1].z = corner[2].z = corner[3].z = 0.0f;
    if (prim->angle != 0.0f) {
        /* rotate the corners about the view axis (a MACRO_START/MACRO_STOP block in the original) */
        MACRO_START {
            func_0011C3C8((B3dMatrix *)matrix, &D_003B3E98, prim->angle);
            RwV3dTransformPoints(corner, corner, 4, (B3dMatrix *)matrix);
        } MACRO_STOP;
    }
    zNear = ourGlobals.zBufferNear;
    zFar = ourGlobals.zBufferFar;
    RwRasterGetOffset(cam->camera->frameBuffer, &offX, &offY);
    maxXY = 2200.0f;
    minXY = -1700.0f;
    for (i = 0; i < prim->count; i++) {
        if (prim->flags & 0x2) {
            in.x = prim->x[i];
            in.y = prim->y[i];
            in.z = prim->z[i];
            func_0011C288(&pos, &view, &in, 1, cam->id);
            recipZ = 1.0f / view.z;
        } else {
            pos.x = prim->x[i];
            pos.y = prim->y[i];
            pos.z = prim->z[i];
            view.z = recipZ = 1.0f;
        }
        if (prim->flags & 0x80) {
            pos.x -= offX;
            pos.y -= offY;
        }
        scale = prim->scale;
        if ((prim->flags & 0x2) && (prim->flags & 0x40) && view.z != 0.0f) {
            scale /= view.z;
        }
        if (tex != NULL) {
            if ((prim->flags & 0x10) || scale > 2.0f || prim->angle != 0.0f) {
                uu[0] = uu[3] = prim->u / (f32)tex->width;
                uu[1] = uu[2] = ((f32)(prim->u + prim->w) - 0.1f) / tex->width;
            } else if (prim->flags & 0x100) {
                uu[0] = uu[3] = prim->u / (f32)tex->width;
                uu[1] = uu[2] = (f32)(prim->u + prim->w) / tex->width;
            } else {
                uu[0] = uu[3] = prim->u / (f32)tex->width;
                uu[1] = uu[2] = ((f32)(prim->u + prim->w) + 0.1f) / tex->width;
            }
            if ((prim->flags & 0x20) || scale > 2.0f || prim->angle != 0.0f) {
                vv[0] = vv[1] = prim->v / (f32)tex->height;
                vv[2] = vv[3] = ((f32)(prim->v + prim->h) - 0.1f) / tex->height;
            } else if (prim->flags & 0x100) {
                vv[0] = vv[1] = prim->v / (f32)tex->height;
                vv[2] = vv[3] = (f32)(prim->v + prim->h) / tex->height;
            } else {
                vv[0] = vv[1] = prim->v / (f32)tex->height;
                vv[2] = vv[3] = ((f32)(prim->v + prim->h) + 0.1f) / tex->height;
            }
            for (j = 0; j < 4; j++) {
                (&verts[j])->u = uu[j];
                (&verts[j])->v = vv[j];
            }
        }
        if (scale != 1.0f) {
            for (j = 0; j < sizeof(quad) / sizeof(quad[0]); j++) {
                quad[j].x = corner[j].x * scale;
                quad[j].y = corner[j].y * scale;
            }
        }
        for (j = 0; j < sizeof(quad) / sizeof(quad[0]); j++) {
            RwV3dAdd(&quad[j], &quad[j], &pos);
        }
        for (j = 0; j < sizeof(quad) / sizeof(quad[0]); j++) {
            (&verts[j])->x = quad[j].x;
            (&verts[j])->y = quad[j].y;
            (&verts[j])->z = quad[j].z;
            (&verts[j])->camZ = view.z;
            (&verts[j])->recipZ = recipZ;
        }
        n = 0;
        for (j = 0; j < sizeof(quad) / sizeof(quad[0]); j++) {
            if (quad[j].x <= maxXY && quad[j].x >= minXY && quad[j].y <= maxXY && quad[j].y >= minXY
                && quad[j].z <= zNear && quad[j].z >= zFar) {
                visible[j] = 1;
                n++;
            } else {
                visible[j] = 0;
            }
        }
        if (n == 4) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[4], 4);
        } else if (visible[0] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[0], n);
        } else if (visible[1] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[1], n);
        } else if (visible[2] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[2], n);
        } else if (visible[3] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[3], n);
        }
    }
}

/* from work/b056/func_0011DE80.c */
/* Draws a flat-textured 2D quad, culling it to a triangle when one corner is off screen. */
void func_0011DE80(PolyFt4Work *work)
{
    PolyFt4Prim prim; /* uv scratch and the four Im2D vertices */
    s32 visible[4];
    u16 indices[5][4] = {
        { 1, 3, 2, 0 },
        { 0, 3, 2, 1 },
        { 0, 3, 1, 2 },
        { 0, 2, 1, 3 },
        { 0, 3, 1, 2 },
    };
    s16 offsetX;
    s16 offsetY;
    PolyFt4Camera *camera;
    PolyFt4Raster *raster;
    f32 camZ;
    f32 recipZ;
    f32 maxXY;
    f32 minXY;
    f32 nearZ;
    f32 farZ;
    s16 rasterId;
    s32 numVisible;
    s32 i;
    PolyFt4Vertex *vtx;

    if (work->flags & 2) {
        camZ = work->depth;
        recipZ = 1.0f / camZ;
    } else {
        recipZ = camZ = 1.0f;
    }
    camera = (PolyFt4Camera *)&D_004430DC[work->cameraIndex];
    rasterId = work->rasterId;
    if (rasterId != -1) {
        if (rasterId >= D_00443100 || rasterId < 0) {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", rasterId);
            return;
        }
        raster = (PolyFt4Raster *)&D_004430D0[rasterId];
        if (raster->texture != NULL) {
            func_0011C5D8((s32)raster->texture);
            for (i = 0; i < 4U; i++) {
                prim.u[i] = (f32)work->u[i] / (f32)raster->width;
                prim.v[i] = (f32)work->v[i] / (f32)raster->height;
                vtx = &prim.verts[i];
                vtx->u = prim.u[i];
                vtx->v = prim.v[i];
            }
        } else {
            func_00121FE8("POLYFT4::raster handle error %d\n", rasterId);
        }
    } else {
        ourGlobals.fpRenderStateSet(1, NULL);
    }

    if (work->flags & 8) {
        func_0011C630(3);
    } else {
        func_0011C630(1);
    }
    if (work->flags & 0x100) {
        func_0011C8F0(2);
    } else {
        func_0011C8F0(1);
    }
    func_0011C738(D_003B3ED8[work->blendMode].src);
    func_0011C790(D_003B3ED8[work->blendMode].dest);
    func_0011C7E8((work->flags >> 11) & 1);
    if (work->flags & 4) {
        func_0011C688(2);
    } else {
        func_0011C688(1);
    }
    if (work->flags & 0x200) {
        func_0011C898(0);
    } else {
        func_0011C898(1);
    }
    if (work->flags & 0x400) {
        func_0011C840(0);
    } else {
        func_0011C840(1);
    }
    func_0011C6E0(1);
    ourGlobals.fpRenderStateSet(14, NULL);

    for (i = 0; i < 4U; i++) {
        vtx = &prim.verts[i];
        do { /* RenderWare-style vertex colour macro (MACRO_START/MACRO_STOP) */
            vtx->r = work->color[i][0];
            vtx->g = work->color[i][1];
            vtx->b = work->color[i][2];
            vtx->a = work->color[i][3];
        } while (0);
    }
    if (work->flags & 0x80) {
        RwRasterGetOffset(camera->camera->frameBuffer, &offsetX, &offsetY);
        for (i = 0; i < 4U; i++) {
            work->pos[i].x -= offsetX;
            work->pos[i].y -= offsetY;
        }
    }
    for (i = 0; i < 4; i++) {
        vtx = &prim.verts[i];
        vtx->x = work->pos[i].x;
        vtx->y = work->pos[i].y;
        vtx->z = work->pos[i].z;
        vtx->camZ = camZ;
        vtx->recipZ = recipZ;
    }

    maxXY = 2200.0f;
    minXY = -1700.0f;
    nearZ = ourGlobals.zBufferNear;
    farZ = ourGlobals.zBufferFar;
    numVisible = 0;
    for (i = 0; i < 4U; i++) {
        if (work->pos[i].x <= maxXY && minXY <= work->pos[i].x
            && work->pos[i].y <= maxXY && minXY <= work->pos[i].y
            && work->pos[i].z <= nearZ && farZ <= work->pos[i].z) {
            visible[i] = 1;
            numVisible++;
        } else {
            visible[i] = 0;
        }
    }

    if (numVisible == 4) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, prim.verts, 4, indices[4], 4);
    } else if (visible[0] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, prim.verts, 4, indices[0], numVisible);
    } else if (visible[1] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, prim.verts, 4, indices[1], numVisible);
    } else if (visible[2] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, prim.verts, 4, indices[2], numVisible);
    } else if (visible[3] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, prim.verts, 4, indices[3], numVisible);
    }
}

/* from work/b057/func_0011E570.c */
/* Draws a run of screen-space textured quads (billboards), culling vertices outside the screen/depth range. */
void func_0011E570(B3dQuadPrim *bb)
{
    B3dQuadVerts quad;
    B3dV3d world[4];
    B3dV3d view[4];
    B3dV3d screen[4];
    f32 recipZ[4];
    s32 visible[4];
    u16 indices[5][4] = { { 1, 3, 2, 0 }, { 0, 3, 2, 1 }, { 0, 3, 1, 2 }, { 0, 2, 1, 3 }, { 0, 3, 1, 2 } };
    s16 offX;
    s16 offY;
    B3dBbCameraParam *cam;
    B3dIm2DVertex *vert;
    B3dV3d *point;
    B3dTexture *tex;
    f32 screenMax;
    f32 screenMin;
    f32 zNear;
    f32 zFar;
    f32 *xs;
    f32 *ys;
    f32 *zs;
    s16 texture;
    u32 i;
    u32 j;
    s32 n;
    s32 numVisible;

    texture = bb->texture;
    cam = (B3dBbCameraParam *)&D_004430DC[bb->camera];
    if (texture != -1) {
        if (texture >= D_00443100 || texture < 0) {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", texture);
            return;
        }
        tex = &((B3dTexture *)D_004430D0)[texture];
        if (tex->raster != NULL) {
            func_0011C5D8((s32)tex->raster);
            for (i = 0; i < 4; i++) {
                quad.u[i] = (f32)bb->u[i] / (f32)tex->width;
                quad.v[i] = (f32)bb->v[i] / (f32)tex->height;
            }
        } else {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", bb->id);
        }
    } else {
        ourGlobals.fpRenderStateSet(1, NULL);
    }

    if (bb->flags & 8) {
        func_0011C630(3);
    } else {
        func_0011C630(1);
    }
    if (bb->flags & 0x100) {
        func_0011C8F0(2);
    } else {
        func_0011C8F0(1);
    }
    func_0011C738(D_003B3ED8[bb->blendMode].src);
    func_0011C790(D_003B3ED8[bb->blendMode].dest);
    func_0011C7E8((bb->flags >> 11) & 1);
    if (bb->flags & 4) {
        func_0011C688(2);
    } else {
        func_0011C688(1);
    }
    if (bb->flags & 0x200) {
        func_0011C898(0);
    } else {
        func_0011C898(1);
    }
    if (bb->flags & 0x400) {
        func_0011C840(0);
    } else {
        func_0011C840(1);
    }
    func_0011C6E0(1);
    ourGlobals.fpRenderStateSet(14, NULL);

    /* The colour loop shares its counter with the billboard loop below. */
    for (n = 0; n < sizeof(quad.verts) / sizeof(quad.verts[0]); n++) {
        vert = &quad.verts[n];
        RwIm2DVertexSetRealRGBA(vert, bb->color[n][0], bb->color[n][1], bb->color[n][2], bb->color[n][3]);
    }

    zNear = ourGlobals.zBufferNear;
    zFar = ourGlobals.zBufferFar;
    xs = bb->x;
    ys = bb->y;
    zs = bb->z;
    RwRasterGetOffset(cam->camera->frameBuffer, &offX, &offY);
    screenMax = 2200.0f;
    screenMin = -1700.0f;

    for (n = 0; n < bb->count; n++) {
        if (bb->flags & 2) {
            /* world[] is indexed by its own counter; i only counts the four corners. */
            for (i = 0, j = 0; i < 4; i++, j++) {
                point = &world[j];
                point->x = *xs++;
                point->y = *ys++;
                point->z = *zs++;
            }
            func_0011C288(screen, view, world, 4, bb->camera);
            for (i = 0; i < 4; i++) {
                recipZ[i] = 1.0f / view[i].z;
            }
        } else {
            for (i = 0; i < 4; i++) {
                point = &screen[i];
                point->x = *xs++;
                point->y = *ys++;
                point->z = *zs++;
                recipZ[i] = 1.0f;
                view[i].z = 1.0f;
            }
        }
        if (bb->flags & 0x80) {
            for (i = 0; i < 4; i++) {
                screen[i].x -= offX;
                screen[i].y -= offY;
            }
        }
        if (bb->texture != -1) {
            for (i = 0; i < 4; i++) {
                vert = &quad.verts[i];
                vert->u = quad.u[i];
                vert->v = quad.v[i];
            }
        }
        for (i = 0; i < 4; i++) {
            vert = &quad.verts[i];
            vert->x = screen[i].x;
            vert->y = screen[i].y;
            vert->z = screen[i].z;
            vert->camZ = view[i].z;
            vert->recipZ = recipZ[i];
        }
        numVisible = 0;
        for (i = 0; i < 4; i++) {
            if (screen[i].x <= screenMax && screen[i].x >= screenMin && screen[i].y <= screenMax &&
                screen[i].y >= screenMin && screen[i].z <= zNear && screen[i].z >= zFar) {
                visible[i] = 1;
                numVisible++;
            } else {
                visible[i] = 0;
            }
        }
        if (numVisible == 4) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, quad.verts, 4, indices[4], 4);
        } else if (visible[0] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, quad.verts, 4, indices[0], numVisible);
        } else if (visible[1] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, quad.verts, 4, indices[1], numVisible);
        } else if (visible[2] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, quad.verts, 4, indices[2], numVisible);
        } else if (visible[3] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, quad.verts, 4, indices[3], numVisible);
        }
    }
}

/* from work/b058/func_0011EDC8.c */
/* Draws a two-point screen-space line with per-vertex colour, clipped against the screen and depth range. */
void func_0011EDC8(B3dLine *line)
{
    B3dIm2DVertex verts[2];
    s16 offX, offY;
    B3dCamera *cam;
    B3dIm2DVertex *vtx;
    f32 camZ, recipZ;
    f32 nearZ, farZ;
    f32 maxXY, minXY;
    s32 i;
    u32 j;

    if (line->flags & 2) {
        camZ = line->depth;
        recipZ = 1.0f / camZ;
    } else {
        camZ = recipZ = 1.0f;
    }
    cam = &((B3dCamera *)D_004430DC)[line->camera];
    ourGlobals.fpRenderStateSet(1, NULL);

    for (i = 0; i < 2; i++) {
        vtx = &verts[i];
        B3dIm2DVertexSetIntRGBA(vtx, line->color[i][0], line->color[i][1], line->color[i][2], line->color[i][3]);
    }

    if (line->flags & 0x100) {
        func_0011C8F0(2);
    } else {
        func_0011C8F0(1);
    }
    func_0011C738(D_003B3ED8[line->blendMode].src);
    func_0011C790(D_003B3ED8[line->blendMode].dest);
    func_0011C7E8((line->flags >> 11) & 1);
    if (line->flags & 4) {
        func_0011C688(2);
    } else {
        func_0011C688(1);
    }
    if (line->flags & 0x200) {
        func_0011C898(0);
    } else {
        func_0011C898(1);
    }
    if (line->flags & 0x400) {
        func_0011C840(0);
    } else {
        func_0011C840(1);
    }
    func_0011C6E0(1);
    ourGlobals.fpRenderStateSet(0xE, NULL);

    if (line->flags & 0x80) {
        RwRasterGetOffset(((B3dRwCameraFb *)cam->camera)->frameBuffer, &offX, &offY);
        for (j = 0; j < 2; j++) {
            line->pos[j].x -= offX;
            line->pos[j].y -= offY;
        }
    }

    for (i = 0; i < sizeof(verts) / sizeof(verts[0]); i++) {
        vtx = &verts[i];
        vtx->x = line->pos[i].x;
        vtx->y = line->pos[i].y;
        vtx->z = line->pos[i].z;
        vtx->camZ = camZ;
        vtx->recipZ = recipZ;
    }

    maxXY = 2200.0f;
    minXY = -1700.0f;
    nearZ = ourGlobals.zBufferNear;
    farZ = ourGlobals.zBufferFar;
    if (line->pos[0].x <= maxXY && line->pos[0].x >= minXY
        && line->pos[0].y <= maxXY && line->pos[0].y >= minXY
        && line->pos[0].z <= nearZ && farZ <= line->pos[0].z
        && line->pos[1].x <= maxXY && line->pos[1].x >= minXY
        && line->pos[1].y <= maxXY && line->pos[1].y >= minXY
        && line->pos[1].z <= nearZ && farZ <= line->pos[1].z) {
        ourGlobals.fpIm2DRenderPrimitive(1, verts, 2);
    }
}

/* from work/b058/func_0011F1F0.c */
/* Draws a 3D polyline: each segment is projected through the camera, clipped and rendered as a coloured Im2D line. */
void func_0011F1F0(B3dLine3d *line)
{
    B3dIm2DVertex verts[2];
    B3dV3d world[2];
    B3dV3d view[2];
    B3dV3d screen[2];
    f32 recipZ[2];
    s16 offX, offY;
    B3dCamera *cam;
    B3dIm2DVertex *vtx;
    B3dV3d *pt;
    f32 *px, *py, *pz;
    f32 nearZ, farZ;
    f32 maxXY, minXY;
    u32 i;
    u32 j;
    u32 worldAddr;

    cam = &((B3dCamera *)D_004430DC)[line->camera];
    ourGlobals.fpRenderStateSet(1, NULL);

    for (i = 0; i < 2; i++) {
        vtx = &verts[i];
        B3dIm2DVertexSetIntRGBA(vtx, line->color[i][0], line->color[i][1], line->color[i][2], line->color[i][3]);
    }

    if (line->flags & 0x100) {
        func_0011C8F0(2);
    } else {
        func_0011C8F0(1);
    }
    func_0011C738(D_003B3ED8[line->blendMode].src);
    func_0011C790(D_003B3ED8[line->blendMode].dest);
    func_0011C7E8((line->flags >> 11) & 1);
    if (line->flags & 4) {
        func_0011C688(2);
    } else {
        func_0011C688(1);
    }
    if (line->flags & 0x200) {
        func_0011C898(0);
    } else {
        func_0011C898(1);
    }
    if (line->flags & 0x400) {
        func_0011C840(0);
    } else {
        func_0011C840(1);
    }
    maxXY = 2200.0f;
    minXY = -1700.0f;
    func_0011C6E0(1);
    ourGlobals.fpRenderStateSet(0xE, NULL);

    nearZ = ourGlobals.zBufferNear;
    farZ = ourGlobals.zBufferFar;
    px = line->x;
    py = line->y;
    pz = line->z;
    RwRasterGetOffset(((B3dRwCameraFb *)cam->camera)->frameBuffer, &offX, &offY);

    for (i = 0; (s32)i < line->count; i++) {
        if (line->flags & 2) {
            worldAddr = (u32)world;
            for (j = 0; j < 2; j++) {
                pt = (B3dV3d *)worldAddr + j;
                pt->x = *px++;
                pt->y = *py++;
                pt->z = *pz++;
            }
            func_0011C288(screen, view, (B3dV3d *)worldAddr, 2, line->camera);
            for (j = 0; j < 2; j++) {
                recipZ[j] = 1.0f / view[j].z;
            }
        } else {
            for (j = 0; j < 2; j++) {
                pt = &screen[j];
                pt->x = *px++;
                pt->y = *py++;
                pt->z = *pz++;
                recipZ[j] = 1.0f;
                view[j].z = 1.0f;
            }
        }

        if (line->flags & 0x80) {
            for (j = 0; j < 2; j++) {
                screen[j].x -= offX;
                screen[j].y -= offY;
            }
        }

        for (j = 0; j < 2; j++) {
            vtx = &verts[j];
            vtx->x = screen[j].x;
            vtx->y = screen[j].y;
            vtx->z = screen[j].z;
            vtx->camZ = view[j].z;
            vtx->recipZ = recipZ[j];
        }

        if (screen[0].x <= maxXY && screen[0].x >= minXY
            && screen[0].y <= maxXY && screen[0].y >= minXY
            && screen[0].z <= nearZ && farZ <= screen[0].z
            && screen[1].x <= maxXY && screen[1].x >= minXY
            && screen[1].y <= maxXY && screen[1].y >= minXY
            && screen[1].z <= nearZ && farZ <= screen[1].z) {
            ourGlobals.fpIm2DRenderPrimitive(1, verts, 2);
        }
    }
}

/* from work/b058/func_0011F760.c */
/* Applies func_0011F798 (with the s8 value at data) to every atomic of a clump. */
void *func_0011F760(void *clump, s8 *data)
{
    RpClumpForAllAtomics(clump, func_0011F798, data);
    return clump;
}

/* from work/b058/func_0011F798.c */
/* RpClumpForAllAtomics callback: applies the s8 camera value pointed to by data to one atomic. */
void *func_0011F798(void *atomic, void *data)
{
    func_0011F920(atomic, *(s8 *)data, 0);
    return atomic;
}

/* from work/b059/func_0011F7C8.c */
/* Clump callback: runs the depth-sort atomic callback over every atomic of the clump. */
void *func_0011F7C8(void *clump, void *data)
{
    RpClumpForAllAtomics(clump, func_0011F800, data);
    return clump;
}

/* from work/b059/func_0011F800.c */
/* Atomic callback: links a visible depth-sorted atomic into the depth bucket for its view distance. */
void *func_0011F800(void *atomic, void *data)
{
    s8 camera = *(s8 *)data;
    B3dCamera *slot = &((B3dCamera *)D_004430DC)[camera];
    B3dV3d screen;
    B3dV3d view;
    s32 bucket;

    if ((func_0011FEF0(atomic) & 5) == 4
        && RwCameraFrustumTestSphere(slot->camera, RpAtomicGetWorldBoundingSphere(atomic))) {
        B3dAlignedMatrix *ltm = RwFrameGetLTM((B3dRwFrame *)((B3dRwObject *)atomic)->parent);
        func_0011C288(&screen, &view, &ltm->m.pos, 1, camera);
        bucket = D_0044313C * (view.z - D_0044314C) * (view.z - D_0044314C) * (f32)D_0044311C;
        bucket = D_0044311C - bucket;
        if (bucket >= D_0044311C) {
            bucket = D_0044311C - 1;
        } else if (bucket < 0) {
            bucket = 0;
        }
        func_0011FF58(atomic, (s32)D_004430EC[bucket].unk0);
        D_004430EC[bucket].unk0 = atomic;
    }
    return atomic;
}

/* from work/b059/func_0011F920.c */
/* Renders one atomic for a camera pass if its flags select this pass and it is inside the frustum. */
void *func_0011F920(void *entry, s8 camera, s32 mode)
{
    B3dRenderAtomic *atomic = (B3dRenderAtomic *)entry;
    B3dCamera *slot = &((B3dCamera *)D_004430DC)[camera];
    u32 flags = func_0011FEF0(atomic);
    void *ptank;
    s32 blend;

    if (flags & 1) {
        return atomic;
    }
    if (((flags >> 2) & 1) != mode) {
        return atomic;
    }
    if (RwCameraFrustumTestSphere(slot->camera, RpAtomicGetWorldBoundingSphere(atomic))) {
        if (flags & 2) {
            ptank = NULL;
            if (RpAtomicIsPTank((B3dPrtAtomic *)atomic)) {
                ptank = atomic;
            } else if (RpAtomicIsParticleEmitter((B3dPrtAtomic *)atomic)) {
                B3dPrtEmitter *emitter = RpPrtStdAtomicGetEmitter(atomic);

                ptank = *(void **)((u8 *)emitter + RpPrtStdPropTabGetPropOffset(emitter->emtClass->propTab, 6) + 0x18);
            }
            if (ptank != NULL) {
                blend = func_0011FF38(atomic);
                RpPTankAtomicSetVertexAlpha(ptank, (flags >> 2) & 1);
                RpPTankAtomicSetBlendModes(ptank, D_003B3ED8[blend].src, D_003B3ED8[blend].dest);
            } else {
                func_00121FE8("AtomicRendr::particle error\n");
            }
        } else {
            blend = func_0011FF38(atomic);
            func_0011C738(D_003B3ED8[blend].src);
            func_0011C790(D_003B3ED8[blend].dest);
        }
        if (flags & 8) {
            func_0011C898(0);
        } else {
            func_0011C898(1);
        }
        if (flags & 0x10) {
            func_0011C840(0);
        } else {
            func_0011C840(1);
        }
        func_0011C688(2);
        func_0011C948(camera);
        atomic->renderCallBack(atomic);
    }
    return atomic;
}

/* from work/b059/func_0011FB30.c */
/* World clump callback: removes the clump from the given world. */
void *func_0011FB30(void *clump, void *world)
{
    RpWorldRemoveClump(world, clump);
    return clump;
}

/* from work/b059/func_0011FB60.c */
/* World light callback: removes the light from the given world. */
void *func_0011FB60(void *light, void *world)
{
    RpWorldRemoveLight(world, light);
    return light;
}

/* from work/b059/func_0011FB90.c */
/* Atomic callback: sets the atomic's bounding radius to the largest radius of its morph targets and delta-morph targets. */
void *func_0011FB90(void *object, void *data)
{
    RpAtomicShape *atomic = (RpAtomicShape *)object;
    RpGeometryShape *geometry = atomic->geometry;
    RwSphereShape *sphere;
    void *target;
    f32 radius;
    s32 count;
    s32 i;

    if (geometry == NULL) {
        return atomic;
    }
    count = geometry->numMorphTargets;
    radius = 0.0f;
    sphere = &atomic->boundingSphere;
    for (i = 0; i < count; i++) {
        if (radius < geometry->morphTarget[i].boundingSphere.radius) {
            radius = geometry->morphTarget[i].boundingSphere.radius;
        }
    }
    count = RpDMorphGeometryGetNumDMorphTargets(geometry);
    for (i = 0; i < count; i++) {
        target = RpDMorphGeometryGetDMorphTarget(geometry, i);
        if (radius < RpDMorphTargetGetBoundingSphere(target)->radius) {
            radius = RpDMorphTargetGetBoundingSphere(target)->radius;
        }
    }
    if (atomic->interpFlags & 2) {
        _rpAtomicResyncInterpolatedSphere(atomic);
    }
    sphere->radius = radius;
    return atomic;
}

/* from work/b059/func_0011FCB0.c */
/* Atomic plugin constructor: clears the game's extension data. */
void *func_0011FCB0(void *object, s32 offset, s32 size)
{
    if (D_00285E8C > 0) {
        AtomicExtData *ext = ATOMIC_EXT(object);
        AtomicExtData *extTail;

        ext->unk0 = 0;
        ext->unk4 = 0;
        ext->unk6 = 0;
        extTail = ATOMIC_EXT(object);
        extTail->unk8 = 0;
        extTail->unkC.a = 0;
        extTail->unkC.b = 0;
    }
    return object;
}

/* from work/b059/func_0011FCE8.c */
/* Atomic plugin destructor: nothing to free. */
void *func_0011FCE8(void *object, s32 offset, s32 size)
{
    return object;
}

/* from work/b059/func_0011FCF0.c */
/* Atomic plugin copy constructor: copies the extension data from src to dst. */
void *func_0011FCF0(void *dst, const void *src, s32 offset, s32 size)
{
    AtomicExtData *dstExt = ATOMIC_EXT(dst);
    AtomicExtData *srcExt = ATOMIC_EXT(src);

    dstExt->unk0 = srcExt->unk0;
    dstExt->unk4 = srcExt->unk4;
    dstExt->unk6 = srcExt->unk6;
    ATOMIC_EXT(dst)->unk8 = ATOMIC_EXT(src)->unk8;
    ATOMIC_EXT(dst)->unkC = ATOMIC_EXT(src)->unkC;
    return dst;
}

/* from work/b059/func_0011FD48.c */
/* Atomic plugin stream reader: reads the 0x14-byte extension data and applies each field. */
void *func_0011FD48(void *stream, s32 length, void *object, s32 offset, s32 size)
{
    AtomicExtData data;

    if (RwStreamRead(stream, &data, sizeof(AtomicExtData)) != sizeof(AtomicExtData)) {
        return NULL;
    }
    func_0011FF58(object, data.unk0);
    func_0011FEC8(object, data.unk4);
    func_0011FF10(object, data.unk6);
    func_0011FFA0(object, data.unk8);
    func_0011FFF0(object, data.unkC);
    return stream;
}

/* from work/b059/func_0011FDD0.c */
/* Atomic plugin stream writer: writes the 0x14-byte extension data. */
void *func_0011FDD0(void *stream, s32 length, const void *object, s32 offset, s32 size)
{
    AtomicExtData data;
    AtomicExtData *ext = ATOMIC_EXT(object);

    data.unk0 = ext->unk0;
    data.unk4 = ext->unk4;
    data.unk6 = ext->unk6;
    data.unk8 = ext->unk8;
    data.unkC = ext->unkC;
    if (RwStreamWrite(stream, &data, sizeof(AtomicExtData)) == NULL) {
        return NULL;
    }
    return stream;
}

/* from work/b059/func_0011FE40.c */
/* Atomic plugin stream size callback: the extension data is always 0x14 bytes. */
s32 func_0011FE40(const void *object, s32 offset, s32 size)
{
    return 0x14;
}

/* from work/b060/func_0011FE48.c */
/* Registers the game's 0x14-byte atomic plugin and its stream callbacks. */
s32 func_0011FE48(void)
{
    D_00285E8C = RpAtomicRegisterPlugin(0x14, 0xFFFF, func_0011FCB0, func_0011FCE8, func_0011FCF0);
    if (D_00285E8C < 0) {
        return 0;
    }
    return RpAtomicRegisterPluginStream(0xFFFF, func_0011FD48, func_0011FDD0, func_0011FE40) == D_00285E8C;
}

/* from work/b060/func_0011FEC8.c */
/* Sets the 16-bit field at +4 of the atomic plugin data. */
s32 func_0011FEC8(void *atomic, u16 value)
{
    if (D_00285E8C > 0) {
        ATOMIC_EXT(atomic)->unk4 = value;
        return 1;
    }
    return 0;
}

/* from work/b060/func_0011FEF0.c */
/* Returns the 16-bit field at +4 of the atomic plugin data. */
u16 func_0011FEF0(void *atomic)
{
    if (D_00285E8C > 0) {
        return ATOMIC_EXT(atomic)->unk4;
    }
    return 0;
}

/* from work/b060/func_0011FF10.c */
/* Sets the byte at +6 of the atomic plugin data. */
s32 func_0011FF10(void *atomic, u8 value)
{
    if (D_00285E8C > 0) {
        ATOMIC_EXT(atomic)->unk6 = value;
        return 1;
    }
    return 0;
}

/* from work/b060/func_0011FF38.c */
/* Returns the byte at +6 of the atomic plugin data. */
u8 func_0011FF38(void *atomic)
{
    if (D_00285E8C > 0) {
        return ATOMIC_EXT(atomic)->unk6;
    }
    return 0;
}

/* from work/b060/func_0011FF58.c */
/* Sets the word at +0 of the atomic plugin data. */
s32 func_0011FF58(void *atomic, s32 value)
{
    if (D_00285E8C > 0) {
        ATOMIC_EXT(atomic)->unk0 = value;
        return 1;
    }
    return 0;
}

/* from work/b060/func_0011FF80.c */
/* Returns the word at +0 of the atomic plugin data. */
s32 func_0011FF80(void *atomic)
{
    if (D_00285E8C > 0) {
        return ATOMIC_EXT(atomic)->unk0;
    }
    return 0;
}

/* from work/b060/func_0011FFA0.c */
/* Sets the float at +8 of the atomic plugin data. */
s32 func_0011FFA0(void *atomic, f32 value)
{
    if (D_00285E8C > 0) {
        ATOMIC_EXT(atomic)->unk8 = value;
        return 1;
    }
    return 0;
}

/* from work/b060/func_0011FFC8.c */
/* Returns the float at +8 of the atomic plugin data. */
f32 func_0011FFC8(void *atomic)
{
    if (D_00285E8C > 0) {
        return ATOMIC_EXT(atomic)->unk8;
    }
    return 0.0f;
}

/* from work/b060/func_0011FFF0.c */
/* Stores the pair at +0xC of the atomic plugin data. */
s32 func_0011FFF0(void *atomic, AtomicExtPair pair)
{
    if (D_00285E8C > 0) {
        ATOMIC_EXT(atomic)->unkC = pair;
        return 1;
    }
    return 0;
}

/* from work/b060/func_00120030.c */
/* Returns a pointer to the pair at +0xC of the atomic plugin data. */
AtomicExtPair *func_00120030(void *atomic)
{
    if (D_00285E8C > 0) {
        return &ATOMIC_EXT(atomic)->unkC;
    }
    return 0;
}

/* from work/b060/func_00120050.c */
/* Walks the objects attached to a frame and returns what the callback collected (0 if none). */
void *func_00120050(void *frame)
{
    void *found;

    found = 0;
    RwFrameForAllObjects(frame, func_00120080, &found);
    return found;
}

/* from work/b061/func_00120080.c */
/* Frame-object callback: stores the first atomic (rwID 1) in *data and stops the walk. */
void *func_00120080(void *object, void *data)
{
    if (*(u8 *)object == 1) {
        *(void **)data = object;
        return NULL;
    }
    return object;
}

/* from work/b061/func_001200A0.c */
/* Clump-atomic callback: detaches the atomic from its frame and clump (data) and destroys it. */
void *func_001200A0(void *atomic, void *data)
{
    RpAtomicSetFrame(atomic, NULL);
    RpClumpRemoveAtomic((B3dRwClump *)data, atomic);
    if (RpAtomicDestroy(atomic) == 0) {
        func_00121FE8("B3D_RemoveGeometry::RpAtomicDestroy error \n");
    }
    return atomic;
}

/* from work/b061/func_00120100.c */
/* Atomic callback: adds the UV delta (data) to the atomic's scroll offset (wrapped to [-2,2]) and to every texture coordinate. */
void *func_00120100(void *atomic, void *data)
{
    B3dTexUV *delta = data;
    B3dRpGeometry *geometry = ((B3dGeomAtomic *)atomic)->geometry;
    B3dTexUV *offset;
    B3dTexUV *uv;
    s32 numVertices;
    s32 i;

    if (geometry == NULL) {
        return atomic;
    }
    offset = (B3dTexUV *)((AtomicExtPair *(*)())func_00120030)(); /* called without the atomic argument, as in the original */
    offset->u += delta->u;
    offset->v += delta->v;
    if (offset->u > 2.0f) {
        delta->u = offset->u - 4.0f;
        offset->u += delta->u;
    } else if (offset->u < -2.0f) {
        delta->u = offset->u + 4.0f;
        offset->u += delta->u;
    }
    if (offset->v > 2.0f) {
        delta->v = offset->v - 4.0f;
        offset->v += delta->v;
    } else if (offset->v < -2.0f) {
        delta->v = offset->v + 4.0f;
        offset->v += delta->v;
    }
    uv = geometry->texCoords;
    if (uv == NULL) {
        return atomic;
    }
    numVertices = geometry->numVertices;
    if (RpGeometryLock(geometry, 0x10) != NULL) {
        for (i = 0; i < numVertices; i++) {
            uv->u += delta->u;
            uv->v += delta->v;
            uv++;
        }
        RpGeometryUnlock(geometry);
    } else {
        func_00121FE8("AtomicAddTextureUVs:\x83W\x83I\x83\x81\x83g\x83\x8a\x82\xcc\x83\x8d\x83" "b\x83N\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd\n");
        return NULL;
    }
    return atomic;
}

/* from work/b061/func_001202B8.c */
/* Frame-object callback: stores the first atomic (rwID 1) in *data and stops the walk. */
void *func_001202B8(void *object, void *data)
{
    if (*(u8 *)object == 1) {
        *(void **)data = object;
        return NULL;
    }
    return object;
}

/* from work/b061/func_001202D8.c */
/* Atomic callback: sets the alpha of the materials whose "materialID" user data equals param->materialID. */
void *func_001202D8(void *atomic, void *data)
{
    B3dRpGeometry *geometry = ((B3dGeomAtomic *)atomic)->geometry;
    s32 alpha = ((B3dMatAlphaParam *)data)->alpha;
    s32 materialID = ((B3dMatAlphaParam *)data)->materialID;
    B3dRpMaterial *material;
    B3dRwRGBA color;
    void *userData;
    s32 numMaterials;
    s32 count;
    s32 i;
    s32 j;

    if (geometry != NULL) {
        numMaterials = geometry->numMaterials;
        for (i = 0; i < numMaterials; i++) {
            material = geometry->materials[i];
            count = RpMaterialGetUserDataArrayCount(material);
            for (j = 0; j < count; j++) {
                userData = RpMaterialGetUserDataArray(material, j);
                if (strcmp(RpUserDataArrayGetName(userData), "materialID") == 0) {
                    if (RpUserDataArrayGetInt(userData, 0) == materialID) {
                        color = material->color;
                        color.alpha = alpha;
                        material->color = color;
                    }
                    break;
                }
            }
        }
    }
    return atomic;
}

/* from work/b061/func_00120400.c */
/* Material callback: sets the material's alpha when param->materialID is -1 or matches its "materialID" user data. */
void *func_00120400(void *mat, void *data)
{
    s32 materialID = ((B3dMatAlphaParam *)data)->materialID;
    s32 alpha = ((B3dMatAlphaParam *)data)->alpha;
    B3dRwRGBA color;
    void *userData;
    s32 count;
    s32 j;

    if (materialID == -1) {
        color = ((B3dRpMaterial *)mat)->color;
        color.alpha = alpha;
        ((B3dRpMaterial *)mat)->color = color;
    } else {
        count = RpMaterialGetUserDataArrayCount(mat);
        j = 0;
        while (j < count) {
            userData = RpMaterialGetUserDataArray(mat, j);
            if (strcmp(RpUserDataArrayGetName(userData), "materialID") == 0
                && RpUserDataArrayGetInt(userData, 0) == materialID) {
                color = ((B3dRpMaterial *)mat)->color;
                color.alpha = alpha;
                ((B3dRpMaterial *)mat)->color = color;
                break;
            }
            j++;
        }
    }
    return mat;
}

/* from work/b061/func_001204E8.c */
/* Atomic callback: sets the alpha of every material of the atomic's geometry to *data. */
void *func_001204E8(void *atomic, void *data)
{
    B3dRpGeometry *geometry = ((B3dGeomAtomic *)atomic)->geometry;
    s32 alpha = *(s32 *)data;
    B3dRpMaterial *material;
    B3dRwRGBA color;
    s32 numMaterials;
    s32 i;

    if (geometry != NULL) {
        numMaterials = geometry->numMaterials;
        for (i = 0; i < numMaterials; i++) {
            material = geometry->materials[i];
            color = material->color;
            color.alpha = alpha;
            material->color = color;
        }
    }
    return atomic;
}

/* from work/b061/func_00120560.c */
/* Atomic callback: copies the channels selected by param->mask (bit0 R .. bit3 A) of param->color into every material. */
void *func_00120560(void *atomic, void *data)
{
    u8 mask = ((B3dMatColorParam *)data)->mask;
    B3dRpGeometry *geometry = ((B3dGeomAtomic *)atomic)->geometry;
    B3dRpMaterial *material;
    B3dRwRGBA color;
    s32 i;

    /* data is reused to hold the source color */
    data = ((B3dMatColorParam *)data)->color;

    if (geometry != NULL) {
        for (i = geometry->numMaterials - 1; i >= 0; i--) {
            material = geometry->materials[i];
            if (material != NULL) {
                color = material->color;
                if (mask & 1) {
                    color.red = ((B3dRwRGBA *)data)->red;
                }
                if (mask & 2) {
                    color.green = ((B3dRwRGBA *)data)->green;
                }
                if (mask & 4) {
                    color.blue = ((B3dRwRGBA *)data)->blue;
                }
                if (mask & 8) {
                    color.alpha = ((B3dRwRGBA *)data)->alpha;
                }
                material->color = color;
            }
        }
    }
    return atomic;
}

/* from work/b061/func_00120628.c */
/* Atomic callback: sets param->texture on the materials whose "materialID" user data equals param->materialID. */
void *func_00120628(void *atomic, void *data)
{
    B3dMatTextureParam *param = data;
    B3dRpGeometry *geometry = ((B3dGeomAtomic *)atomic)->geometry;
    B3dRpMaterial *material;
    void *userData;
    s32 numMaterials;
    s32 count;
    s32 i;
    s32 j;

    if (geometry != NULL) {
        numMaterials = geometry->numMaterials;
        for (i = 0; i < numMaterials; i++) {
            material = geometry->materials[i];
            count = RpMaterialGetUserDataArrayCount(material);
            for (j = 0; j < count; j++) {
                userData = RpMaterialGetUserDataArray(material, j);
                if (strcmp(RpUserDataArrayGetName(userData), "materialID") == 0
                    && RpUserDataArrayGetInt(userData, 0) == param->materialID) {
                    RpMaterialSetTexture(material, param->texture);
                }
            }
        }
    }
    return atomic;
}

/* from work/b061/func_00120748.c */
/* Material callback: sets param->texture on the material if its "materialID" user data equals param->materialID. */
void *func_00120748(void *material, void *data)
{
    B3dMatTextureParam *param = data;
    void *userData;
    s32 count;
    s32 j;

    count = RpMaterialGetUserDataArrayCount(material);
    for (j = 0; j < count; j++) {
        userData = RpMaterialGetUserDataArray(material, j);
        if (strcmp(RpUserDataArrayGetName(userData), "materialID") == 0
            && RpUserDataArrayGetInt(userData, 0) == param->materialID) {
            RpMaterialSetTexture(material, param->texture);
        }
    }
    return material;
}

/* from work/b061/func_00120810.c */
/* Atomic callback: re-binds the textures of all materials of the atomic's geometry by name. */
void *func_00120810(void *atomic, void *data)
{
    B3dRpGeometry *geometry = ((B3dGeomAtomic *)atomic)->geometry;

    if (geometry != NULL) {
        RpGeometryForAllMaterials(geometry, func_00120850, data);
    }
    return atomic;
}

/* from work/b061/func_00120850.c */
/* Material callback: replaces the material's texture with the same-named texture of the current dictionary. */
void *func_00120850(void *material, void *data)
{
    B3dNamedTexture *texture = *(B3dNamedTexture **)material;
    char *name;
    void *dict;
    void *found;

    if (texture != NULL) {
        name = texture->name;
        if (name == NULL || name[0] == '\0') {
            func_00121FE8("MaterialReadTextureSubCB:: name error \n");
        }
        dict = RwTexDictionaryGetCurrent();
        if (dict == NULL) {
            func_00121FE8("MaterialReadTextureSubCB:: dic == NULL\n");
        }
        found = RwTexDictionaryFindNamedTexture(dict, name);
        if (found != NULL) {
            RpMaterialSetTexture(material, found);
        } else {
            func_00121FE8("MaterialReadTextureSubCB:: name:%s\n", name);
        }
    }
    return material;
}

/* from work/b062/func_00120900.c */
/* Atomic iterator callback: stores the visited atomic into *out. */
void *func_00120900(void *atomic, void **out)
{
    *out = atomic;
    return atomic;
}

/* from work/b062/func_00120910.c */
/* Atomic iterator callback: scales a particle emitter's size properties by scale[0] (x) and scale[1] (y). */
void *func_00120910(void *atomic, f32 *scale)
{
    B3dPrtEmitter *emitter = RpPrtStdAtomicGetEmitter(atomic);
    u32 offset;
    f32 *prop;

    if (emitter != NULL) {
        offset = RpPrtStdPropTabGetPropOffset(emitter->emtClass->propTab, 5);
        if (offset != 0xFFFFFFFF) {
            prop = (f32 *)((u8 *)emitter + offset);
            prop[0] *= scale[0];
            prop[1] *= scale[1];
            prop[4] *= scale[0];
            prop[5] *= scale[1];
            return atomic;
        }
        offset = RpPrtStdPropTabGetPropOffset(emitter->emtClass->propTab, 1);
        if (offset != 0xFFFFFFFF) {
            prop = (f32 *)((u8 *)emitter + offset);
            prop[29] *= scale[0];
            prop[30] *= scale[1];
            return atomic;
        }
    }
    return atomic;
}

/* from work/b062/func_00120A08.c */
/* Atomic iterator callback: sets or clears flag bit 0 of the atomic's B3D flags. */
void *func_00120A08(void *atomic, s32 *enable)
{
    s32 on = *enable;
    u16 flags = func_0011FEF0(atomic);

    if (on) {
        flags |= 1;
    } else {
        flags &= ~1;
    }
    func_0011FEC8(atomic, flags);
    return atomic;
}

/* from work/b062/func_00120A58.c */
/* Atomic iterator callback: copies mask bits 0/1 into the atomic's B3D flag bits 3/4. */
void *func_00120A58(void *atomic, s32 *mask)
{
    s32 bits = *mask;
    u16 flags = func_0011FEF0(atomic);

    if (bits & 1) {
        flags |= 8;
    } else {
        flags &= ~8;
    }
    if (bits & 2) {
        flags |= 0x10;
    } else {
        flags &= ~0x10;
    }
    func_0011FEC8(atomic, flags);
    return atomic;
}

/* from work/b062/func_00120AC8.c */
/* Atomic iterator callback: applies the byte value in *value via func_0011FF10. */
void *func_00120AC8(void *atomic, u8 *value)
{
    func_0011FF10(atomic, *value);
    return atomic;
}

/* from work/b062/func_00120AF8.c */
/* Atomic iterator callback: sets or clears flag bit 2 of the atomic's B3D flags. */
void *func_00120AF8(void *atomic, s32 *enable)
{
    s32 on = *enable;
    u16 flags = func_0011FEF0(atomic);

    if (on) {
        flags |= 4;
    } else {
        flags &= ~4;
    }
    func_0011FEC8(atomic, flags);
    return atomic;
}

/* from work/b062/func_00120B48.c */
/* Atomic iterator callback: builds a looping chain of morph interpolators from a key list and restarts it. */
B3dMorphAtomic *func_00120B48(B3dMorphAtomic *atomic, B3dMorphKeys *keys)
{
    B3dMorphGeometry *geometry = atomic->geometry;
    s32 count;
    s32 i;

    if (geometry != NULL && (count = geometry->numMorphTargets) >= 2) {
        for (i = 0; i < count - 1; i++) {
            RpMorphGeometrySetInterpolator(geometry, i, keys->targets[i], keys->targets[i + 1], keys->times[i]);
        }
        RpMorphGeometrySetInterpolator(geometry, i, keys->targets[i], keys->targets[0], keys->times[i]);
        RpMorphAtomicSetCurrentInterpolator(atomic, 0);
    }
    return atomic;
}

/* from work/b062/func_00120C30.c */
/* Atomic iterator callback: finds the interpolator containing *time and sets the morph position there. */
B3dMorphAtomic *func_00120C30(B3dMorphAtomic *atomic, f32 *timeIn)
{
    B3dMorphGeometry *geometry = atomic->geometry;
    f32 time = *timeIn;
    B3dMorphInterpolator *interp;
    s32 last;
    s32 i;

    if (geometry != NULL) {
        last = geometry->numMorphTargets - 1;
        for (i = 0; i < last; i++) {
            interp = RpMorphGeometryGetInterpolator(geometry, i);
            if (interp != NULL) {
                if (interp->time <= time) {
                    time -= interp->time;
                } else {
                    RpMorphAtomicSetCurrentInterpolator(atomic, i);
                    RpMorphAtomicSetTime(atomic, time);
                    break;
                }
            } else {
                func_00121FE8("AtomicSetTimeInterpolator::inter == NULL\n");
                return atomic;
            }
        }
    }
    return atomic;
}

/* from work/b062/func_00120D08.c */
/* Atomic iterator callback: sums the durations of a morph atomic's interpolators; stops at the first morph atomic. */
B3dMorphAtomic *func_00120D08(B3dMorphAtomic *atomic, f32 *total)
{
    B3dMorphGeometry *geometry = atomic->geometry;
    s32 count;
    s32 i;

    *total = 0.0f;
    if (geometry != NULL && (count = geometry->numMorphTargets) != 0) {
        for (i = 0; i < count - 1; i++) {
            *total += RpMorphGeometryGetInterpolator(geometry, i)->time;
        }
        return NULL;
    }
    return atomic;
}

/* from work/b062/func_00120D98.c */
/* Atomic iterator callback: applies model *modelId's delta-morph animation and time step to a delta-morph atomic. */
B3dDMorphAtomic *func_00120D98(B3dDMorphAtomic *atomic, s16 *modelId)
{
    B3dModel *model;
    void **animSlot;
    if (atomic->geometry != NULL && RpDMorphGeometryGetNumDMorphTargets(atomic->geometry) != 0) {
        model = &((B3dModel *)D_004430C4)[*modelId];
        animSlot = &D_004430CC[model->dmorphAnim].unk0;
        RpDMorphAtomicSetAnimation(atomic, *animSlot);
        RpDMorphAtomicAddTime(atomic, model->dmorphTime);
    }
    return atomic;
}

/* from work/b062/func_00120E20.c */
/* Atomic iterator callback: updates a particle atomic and, if B3D flag 0x20 is set, refreshes its bounding radius. */
B3dPrtAtomic *func_00120E20(B3dPrtAtomic *atomic, void *data)
{
    B3dPrtEmitter *emitter;
    B3dSphere *sphere;
    f32 radius;

    if (RpAtomicIsPTank(atomic) || RpAtomicIsParticleEmitter(atomic)) {
        RpPrtStdAtomicUpdate(atomic, data);
    }
    emitter = RpPrtStdAtomicGetEmitter(atomic);
    if (emitter != NULL && (func_0011FEF0(atomic) & 0x20)) {
        if (atomic->interpFlags & 2) {
            _rpAtomicResyncInterpolatedSphere(atomic);
        }
        sphere = &atomic->boundingSphere;
        radius = func_0011FFC8(atomic);
        sphere->radius = radius;
        *(f32 *)((u8 *)emitter + 0x24) = radius;
    }
    return atomic;
}

/* from work/b062/func_00120ED0.c */
/* Atomic iterator callback: sets the particle emitter's flags word to *flags. */
void *func_00120ED0(void *atomic, s32 *flags)
{
    B3dPrtEmitter *emitter = RpPrtStdAtomicGetEmitter(atomic);
    s32 value = *flags;

    if (emitter != NULL) {
        emitter->flags = value;
    }
    return atomic;
}

INCLUDE_ASM("asm/nonmatchings/game", func_00120F10);

/* from work/b063/func_00120F58.c */
/* AnimationLoopCalc: wraps current into [start, end] in the direction of speed (debug-printf if it is outside on the wrong side). */
f32 func_00120F58(f32 start, f32 end, f32 current, f32 speed)
{
    f32 length = end - start;
    f32 result = current;
    f32 over;
    s32 loops;

    if (speed > 0.0f) {
        if (end < current) {
            over = current - end;
            if (length < over) {
                loops = over / length;
                over -= length * loops;
            } else if (over == length) {
                over = 0.0f;
            }
            result = start + over;
        } else if (current < start) {
            func_00121FE8("AnimationLoopCalc::current < start error \n");
            result = start;
        }
    } else if (speed < 0.0f) {
        if (current < start) {
            over = start - current;
            if (length < over) {
                loops = over / length;
                over -= length * loops;
            } else if (over == length) {
                over = 0.0f;
            }
            result = end - over;
        } else if (end < current) {
            func_00121FE8("AnimationLoopCalc::current > end error \n");
            result = end;
        }
    }
    return result;
}

/* from work/b063/func_001210C0.c */
/* Attaches the RenderWare plugins and registers the PS2 PDS pipelines the game uses; 0 (engine terminated) on failure. */
s32 func_001210C0(void)
{
    RpPDSPipeEntry entry;

    RpPDSPluginAttach(7);
    PDS_REGISTER_PIPE(rwPDS_G3_Generic_MatPipe, 0, 0x1001, 1);
    PDS_REGISTER_PIPE(rwPDS_G3_Generic_AtmPipe, 0x1001, 0x1002, 2);
    PDS_REGISTER_PIPE(rwPDS_G3_Generic_SctPipe, 0x1001, 0x1003, 2);
    PDS_REGISTER_PIPE(rwPDS_G3_Im3D_TriPipe, 0, 4, 1);
    PDS_REGISTER_PIPE(rwPDS_G3_Im3D_SegPipe, 0, 5, 1);
    PDS_REGISTER_PIPE(rwPDS_G3_Im3D_TriObjPipe, 4, 6, 2);
    PDS_REGISTER_PIPE(rwPDS_G3_Im3D_SegObjPipe, 5, 7, 2);
    PLUGIN_ATTACH(RpWorldPluginAttach);
    PLUGIN_ATTACH(RpMorphPluginAttach);
    if (RpMatFXPluginAttach()) {
        PDS_REGISTER_PIPE(rwPDS_G3_MatfxUV1_MatPipe, 0, 0x1100B, 1);
        PDS_REGISTER_PIPE(rwPDS_G3_MatfxUV2_MatPipe, 0, 0x1100C, 1);
        PDS_REGISTER_PIPE(rwPDS_G3_MatfxUV1_AtmPipe, 0x1100B, 0x1100D, 2);
        PDS_REGISTER_PIPE(rwPDS_G3_MatfxUV2_AtmPipe, 0x1100C, 0x1100E, 2);
        PDS_REGISTER_PIPE(rwPDS_G3_MatfxUV1_SctPipe, 0x1100B, 0x1100F, 2);
        PDS_REGISTER_PIPE(rwPDS_G3_MatfxUV2_SctPipe, 0x1100C, 0x11010, 2);
        do { /* skin pipe pair registered in its own block */
            PDS_REGISTER_PIPE_PAIR(rwPDS_G3_Skin_MatPipe, 0x11001, rwPDS_G3_Skin_AtmPipe, 0x11002);
        } while (0);
        PDS_REGISTER_PIPE(rwPDS_G3_SkinfxUV1_MatPipe, 0, 0x11011, 1);
        PDS_REGISTER_PIPE(rwPDS_G3_SkinfxUV2_MatPipe, 0, 0x11012, 1);
        PDS_REGISTER_PIPE(rwPDS_G3_SkinfxUV1_AtmPipe, 0x11011, 0x11013, 2);
        PDS_REGISTER_PIPE(rwPDS_G3_SkinfxUV2_AtmPipe, 0x11012, 0x11014, 2);
        PLUGIN_ATTACH(RpSkinPluginAttach);
        PLUGIN_ATTACH(RpDMorphPluginAttach);
        PLUGIN_ATTACH(RpCollisionPluginAttach);
        PLUGIN_ATTACH(RtAnimInitialize);
        PLUGIN_ATTACH(RpHAnimPluginAttach);
        PLUGIN_ATTACH(RpPTankPluginAttach);
        PLUGIN_ATTACH(RpPrtStdPluginAttach);
        PLUGIN_ATTACH(RpPrtAdvPluginAttach);
        if (RpUserDataPluginAttach() && func_0011FE48()) {
            PDS_SET_PIPE(rwPDS_G3_Bem_MatPipe, 0, 0x10005, 1);
            PDS_SET_PIPE(rwPDS_G3_Gem_MatPipe, 0, 0x10004, 1);
            PDS_SET_PIPE(rwPDS_G3_DMorph_MatPipe, 0, 0x1002E, 1);
            PDS_SET_PIPE(rwPDS_G3_SkinGem_MatPipe, 0, 0x10009, 1);
            PDS_SET_PIPE(rwPDS_G3_Skin_AtmPipe, 0, 0x10002, 2);
            PDS_SET_PIPE(rwPDS_G3_Skin_MatPipe, 0, 0x10001, 1);
            PDS_SET_PIPE(rwPDS_G3_Generic_AtmPipe, 0, 2, 2);
            PDS_SET_PIPE(rwPDS_G3_Generic_MatPipe, 0, 1, 1);
            PDS_SET_PIPE(rwPDS_G3_Generic_SctPipe, 0, 3, 2);
            return 1;
        }
    }
    do {
        RwEngineTerm(); /* do/while(0) reproduces the unfilled delay slot and aligned epilogue */
    } while (0);
    return 0;
}

/* from work/b063/func_001216B8.c */
/* Starts RenderWare in the given video mode and creates the camera frame and Z rasters; 1 on success. */
s32 func_001216B8(s32 videoMode)
{
    RwVideoModeInfo info;
    RwEngineOpenParams openParams;
    s32 subSystem;

    if (!RwEngineInit(NULL, 0, D_00443124)) {
        return 0;
    }
    openParams.displayID = NULL;
    if (RwEngineOpen(&openParams)) {
        subSystem = RwEngineGetCurrentSubSystem();
        RwEngineClose();
        func_001210C0();
        _rwDMAPreAlloc(0x200000, 0x7D0, NULL);
        if (RwEngineOpen(&openParams)) {
            RwEngineSetSubSystem(subSystem);
            if (RwEngineSetVideoMode(videoMode)) {
                if (RwEngineStart()) {
                    RwEngineGetVideoModeInfo(&info, RwEngineGetCurrentVideoMode());
                    D_00285E6C = RwRasterCreate(info.width, info.height, 0, 2);
                    if (D_00285E6C) {
                        D_00285E70 = RwRasterCreate(info.width, info.height, 0, 1);
                        if (D_00285E70) {
                            RpSkySelectTrueTSClipper(1);
                            return 1;
                        }
                        RwRasterDestroy(D_00285E6C);
                        D_00285E6C = NULL;
                    }
                    RwEngineStop();
                }
                RwEngineClose();
            }
        }
    }
    RwEngineTerm();
    return 0;
}

/* from work/b063/func_00121800.c */
/* Packs six bit fields into one 64-bit DMA tag word (long is 64 bits with this compiler). */
void func_00121800(unsigned long *dst, unsigned long irq, u32 addr, u32 id, u32 pce, u32 mode, u32 qwc)
{
    *dst = (irq << 63) | ((unsigned long)(addr & 0xFFFFFFF0) << 32) | ((unsigned long)id << 31) | ((unsigned long)pce << 28) |
           ((unsigned long)mode << 26) | (unsigned long)qwc;
}

/* from work/b063/func_00121850.c */
/* Builds a 128-bit tag (four words) from a 64-bit value and six bit fields. */
void func_00121850(u32 *dst, unsigned long data, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    dst[0] = (e << 15) | f;
    dst[1] = (d << 14) | (c << 15) | (b << 26) | (a << 28);
    dst[2] = data & 0xFFFFFFFF;
    dst[3] = data >> 32;
}

/* from work/b063/func_001218A0.c */
/* Writes a 128-bit GS register packet entry: 64-bit data plus register address. */
void func_001218A0(u32 *dst, u32 reg, unsigned long data)
{
    dst[0] = data & 0xFFFFFFFF;
    dst[1] = data >> 32;
    dst[2] = reg;
    dst[3] = 0;
}

/* from work/b063/func_001218D0.c */
/* Writes a GS register 0x50 (BITBLTBUF) packet entry from its six fields. */
void func_001218D0(u32 *dst, u32 sbp, u32 sbw, u32 spsm, u32 dbp, unsigned long dbw, unsigned long dpsm)
{
    func_001218A0(dst, 0x50, (unsigned long)sbp | ((unsigned long)sbw << 16) | ((unsigned long)spsm << 24) |
                                 ((unsigned long)dbp << 32) | (dbw << 48) | (dpsm << 56));
}

/* from work/b064/func_00121928.c */
/* Writes a GS register 0x51 (TRXPOS) packet entry from its five fields. */
void func_00121928(u32 *dst, u32 ssax, u32 ssay, u32 dsax, u32 dsay, u32 dir)
{
    func_001218A0(dst, 0x51, (unsigned long)ssax | ((unsigned long)ssay << 16) | ((unsigned long)dsax << 32) |
                                 ((unsigned long)dsay << 48) | ((unsigned long)dir << 59));
}

/* from work/b064/func_00121970.c */
/* Writes a GS register 0x52 (TRXREG) packet entry from the transfer width and height. */
void func_00121970(u32 *dst, u32 width, u32 height)
{
    func_001218A0(dst, 0x52, ((unsigned long)height << 32) | (unsigned long)width);
}

/* from work/b064/func_001219A0.c */
/* Writes a GS register 0x53 (TRXDIR) packet entry with the transfer direction. */
void func_001219A0(u32 *dst, u32 dir)
{
    func_001218A0(dst, 0x53, (unsigned long)dir);
}

/* from work/b064/func_001219C8.c */
/* Builds a DMA chain that uploads an image to GS memory in 16-pixel-wide column strips. */
void func_001219C8(s32 dbp, u32 packet, s32 src, s32 stride, s32 dsax, s32 dsay, s32 width, s32 height,
                   s32 srcY, s32 srcX, s32 gap, s32 bpp)
{
    s32 psmTable[9] = { -1, 20, 19, -1, 2, -1, 1, -1, 0 };
    s32 columns;
    s32 rows;
    s32 psm;
    s32 i;
    s32 bw;
    s32 last;
    s32 trxHeight;
    u128 *pkt;

    columns = width >> 4;
    rows = height >> 4;
    trxHeight = rows << 4;
    bw = (width + 63) / 64;
    pkt = (u128 *)((packet & 0x0FFFFFFF) | 0x20000000);
    psm = psmTable[bpp / 4];
    func_00121800((unsigned long *)pkt, 0, 0, 0, 1, 0, 3);
    pkt++;
    func_00121850((u32 *)pkt, 0xE, 1, 0, 0, 0, 0, 2);
    pkt++;
    func_001218D0((u32 *)pkt, 0, 0, 0, dbp, bw, psm);
    pkt++;
    func_00121970((u32 *)pkt, 16, trxHeight);
    pkt++;
    src += stride * (rows + (gap >> 4)) * (srcY >> 4);
    src += stride * (srcX >> 4);
    for (i = 0; i < columns; i++) {
        last = (i == columns - 1);
        func_00121800((unsigned long *)pkt, 0, 0, 0, 1, 0, 4);
        pkt++;
        func_00121850((u32 *)pkt, 0xE, 1, 0, 0, 0, 0, 2);
        pkt++;
        func_00121928((u32 *)pkt, 0, 0, dsax + i * 16, dsay, 0);
        pkt++;
        func_001219A0((u32 *)pkt, 0);
        pkt++;
        func_00121850((u32 *)pkt, 0, 0, 2, 0, 0, last, rows << 6);
        pkt++;
        func_00121800((unsigned long *)pkt, 0, src & 0x0FFFFFFF, 0, 3, 0, rows << 6);
        pkt++;
        src += stride * rows;
        src += stride * (gap >> 4);
    }
    func_00121800((unsigned long *)pkt, 0, 0, 1, 7, 0, 0);
}

/* from work/b064/func_00121CE8.c */
/* Builds the image upload DMA chain for a source with a fixed 0x400-byte stride. */
void func_00121CE8(s32 dbp, u32 packet, s32 src, s32 dsax, s32 dsay, s32 width, s32 height, s32 srcY, s32 srcX,
                   s32 gap, s32 bpp)
{
    func_001219C8(dbp, packet, src, 0x400, dsax, dsay, width, height, srcY, srcX, gap, bpp);
}

/* from work/b064/func_00121D40.c */
/* Builds a DMA chain that copies a rectangle between two GS memory buffers (local-to-local transfer). */
void func_00121D40(u32 packet, s32 dbp, s32 sbp, s32 bpp, s32 x, s32 y, s32 width, s32 height)
{
    s32 psmTable[9] = { -1, 20, 19, -1, 2, -1, 1, -1, 0 };
    s32 psm;
    u128 *pkt;

    pkt = (u128 *)((packet & 0x0FFFFFFF) | 0x20000000);
    psm = psmTable[bpp / 4];
    func_00121800((unsigned long *)pkt, 0, 0, 0, 1, 0, 5);
    pkt++;
    func_00121850((u32 *)pkt, 0xE, 1, 0, 0, 0, 1, 4);
    pkt++;
    func_001218D0((u32 *)pkt, sbp, width >> 6, psm, dbp, width >> 6, psm);
    pkt++;
    func_00121970((u32 *)pkt, width, height);
    pkt++;
    func_00121928((u32 *)pkt, x, y, x, y, 0);
    pkt++;
    func_001219A0((u32 *)pkt, 2);
    pkt++;
    func_00121800((unsigned long *)pkt, 0, 0, 0, 7, 0, 0);
}

/* from work/b064/nonmatching/func_00121F00.c */
/* Returns the smallest power of two (at least 2) that is >= n, or 0 for n == 0. */
s32 func_00121F00(s32 n)
{
    s32 size;

    size = 2;
    if (n == 0) {
        return 0;
    }
loop:
    if (size < n) {
        size <<= 1;
        goto loop;
    }
    return size;
}

/* from work/b064/func_00121F30.c */
/* Sets the default RenderWare render states used for 2D drawing. */
void func_00121F30(void)
{
    ourGlobals.fpRenderStateSet(1, (void *)0);
    ourGlobals.fpRenderStateSet(0x14, (void *)2);
    func_0011C630(1);
    func_0011C840(6);
    func_0011C688(2);
    func_0011C898(1);
    func_0011C8F0(2);
    func_0011C738(5);
    func_0011C790(6);
    func_0011C7E8(0);
    ourGlobals.fpRenderStateSet(0xE, (void *)0);
    ourGlobals.fpRenderStateSet(0x10, (void *)1);
    ourGlobals.fpRenderStateSet(0x11, (void *)1);
}

/* from work/b064/func_00121FE8.c */
/* Debug print stub: takes printf-style arguments and does nothing (output compiled out). */
void func_00121FE8(const char *fmt, ...)
{
}

INCLUDE_ASM("asm/nonmatchings/game", FSF_BSearchSJ_asm);

/* from work/b064/nonmatching/FSF_Init.c */
/* Initializes the font system: clears the work area, resets both font slots and sets the default drawing state. */
void FSF_Init(void)
{
    FsfWork *work;
    FsfFontSlot *slot;
    FsfState *cur;
    s32 i;

    memset(&D_004431C8, 0, sizeof(FsfWork));
    slot = D_004431C8.fonts;
    for (i = 0; i < 2; i++) {
        func_001240B8(slot);
        slot++;
    }
    work = &D_004431C8;
    cur = &work->current;
    cur->unk48 = cur->unk8 = 0xFFFFFFFF;
    work->unkD8 = D_00443808;
    cur->unk30 = 0xFF;
    cur->width = 0x200;
    cur->height = 0x1C0;
    cur->unk36 = 4;
    cur->unk38 = 1;
    cur->unk3A = 3;
    cur->unk3C = 0x800;
    cur->scale = 1.0f;
    cur->unkE = 0;
    cur->unk2C = 0;
    cur->unk37 = 0;
    cur->unkC = 0;
    FSF_SaveCurrent(0);
    work->unkC4 = -1;
    work->unkDC = 3;
    work->unkE8 = 0x239;
    work->unkE4 = 0;
    work->unkEC = 0;
}

/* from work/b064/nonmatching/FSF_Exit.c */
/* Shuts the font system down by removing the font loaded in each slot. */
void FSF_Exit(void)
{
    FsfFontSlot *slot;
    s32 i;

    slot = D_004431C8.fonts;
    for (i = 0; i < 2; i++) {
        FSF_RemoveFont(slot->font);
        slot++;
    }
}

/* from work/b065/FSF_Man.c */
/* Per-frame font manager: finishes fonts whose file read completed and selects them if requested. */
void FSF_Man(void)
{
    FsfFontSlot *slot;
    s32 i;
    s32 reset;
    void *data;

    reset = func_001240D8();
    slot = D_004431C8.fonts;
    for (i = 1; i >= 0; i--, slot++) {
        if ((slot->state & 0xF) == 2 && (s16)DISC_ReadEndChk((s8)slot->readId) == 1) {
            if (slot->state & 0x40) {
                data = func_00125FE8(slot->fileId);
            } else {
                data = slot->info;
            }
            func_00124150(data, slot);
            if (slot->state & 0x40) {
                func_00126038(slot->fileId);
            }
            slot->state = (slot->state & 0xF0) | 1;
            if (slot->state & 0x80) {
                slot->state &= 0x7F;
                FSF_SetFont(slot->font);
            }
        }
    }
    if (reset) {
        FSF_ResetFocus();
    }
}

/* from work/b065/FSF_Change2DPrimID.c */
/* Sets the 2D primitive id range used for text, unless primitives are in use. */
s32 FSF_Change2DPrimID(s32 id, s32 num)
{
    if (D_004431C8.primBusy != 0) {
        return 0;
    }
    D_004431C8.primId = id;
    D_004431C8.primNum = num;
    return 1;
}

/* from work/b065/FSF_Get2DPrimNum.c */
/* Reports the 2D primitive id range and returns how many are in use. */
s32 FSF_Get2DPrimNum(s32 *id, s32 *num)
{
    if (id != NULL) {
        *id = D_004431C8.primId;
    }
    if (num != NULL) {
        *num = D_004431C8.primNum;
    }
    return D_004431C8.primBusy;
}

/* from work/b065/FSF_ChangeCamera.c */
/* Sets the camera text is drawn with; returns the previous one. */
s32 FSF_ChangeCamera(s32 camera)
{
    s32 old = D_004431C8.camera;

    D_004431C8.camera = camera;
    return old;
}

/* from work/b065/FSF_AddFont.c */
/* Starts loading a font file into a free slot (or into the given buffer); returns the font id or an error code. */
s32 FSF_AddFont(s32 font, s32 arg1, s32 arg2, u32 mask)
{
    u16 fileId = font;
    u8 id = arg1;
    FsfFontSlot *slot;
    u8 index;

    index = func_00124298(id);
    if (index == 0xFF) {
        return id;
    }
    if (index == 0xFD) {
        return 0xFD;
    }
    slot = &D_004431C8.fonts[index];
    if (mask == 0xFFFFFFFF) {
        slot->state |= 0x40;
    } else {
        slot->info = (FsfFontInfo *)mask;
    }
    slot->fileId = fileId;
    slot->readId = _DISC_RegistReadFile(slot->fileId, 4, mask);
    if (slot->readId < 0) {
        func_001240B8(slot);
        return 0xFE;
    }
    slot->state = (slot->state & 0xF0) | 2;
    if (arg2 == 1) {
        slot->state |= 0x80;
    }
    return slot->font;
}

/* from work/b065/FSF_AddMemFont.c */
/* Registers a font already in memory in a free slot; returns the font id or an error code. */
s32 FSF_AddMemFont(void *data, s32 arg1, s32 setNow)
{
    u8 id = arg1;
    FsfFontSlot *slot;
    u8 index;

    index = func_00124298(id);
    if (index == 0xFF) {
        return id;
    }
    if (index == 0xFD) {
        return 0xFD;
    }
    slot = &D_004431C8.fonts[index];
    func_00124150(data, slot);
    slot->state = (slot->state & 0xF0) | 1;
    if (setNow == 1) {
        FSF_SetFont(slot->font);
    }
    return slot->font;
}

/* from work/b065/FSF_RemoveFont.c */
/* Unloads a font: frees its textures, cancels a pending read and deselects it; returns the id or 0xFF. */
s32 FSF_RemoveFont(u8 font)
{
    FsfCurrent *cur;
    FsfFontSlot *slot;
    s32 count;
    s32 i;

    func_001240D8();
    slot = FSF_GetCurrentImage(font);
    if (slot == NULL) {
        return 0xFF;
    }
    if (slot->info != NULL) {
        count = slot->info->numAS + slot->info->numSJ;
        for (i = 0; i < count; i++) {
            B3D_DelTexture(slot->info->textures[i]);
        }
    }
    if ((slot->state & 0xF) == 2) {
        DISC_ReadCancel((s8)slot->readId);
    }
    func_001240B8(slot);
    cur = &D_004431C8.cur;
    if (cur->font == font) {
        D_004431C8.curSlot = NULL;
        cur->font = 0xFF;
    }
    return font;
}

/* from work/b065/FSF_GetCurrentImage.c */
/* Returns the font slot holding the given font id, or NULL. */
FsfFontSlot *FSF_GetCurrentImage(u8 font)
{
    FsfFontSlot *slot = D_004431C8.fonts;
    s32 i;

    if (font == 0xFF) {
        return NULL;
    }
    for (i = 1; i >= 0; i--, slot++) {
        if (slot->font == font) {
            break;
        }
    }
    return i < 0 ? NULL : slot;
}

/* from work/b065/FSF_QueryFont.c */
/* Returns nonzero when the font is loaded and ready to use. */
s32 FSF_QueryFont(s32 font)
{
    FsfFontSlot *slot = FSF_GetCurrentImage(font);

    if (slot == NULL) {
        return 0;
    }
    return (slot->state & 0xF) == 1;
}

/* from work/b065/FSF_Print.c */
/* printf-style text output at the current focus position; returns the drawn width. */
f32 FSF_Print(const char *fmt, ...)
{
    char *args;

    if (D_004431C8.cur.font == 0xFF) {
        return 0.0f;
    }
    FSF_VA_START(args, fmt, 1);
    vsprintf(D_00443308, fmt, args);
    return func_00124360(D_00443308, 0);
}

/* from work/b065/FSF_PrintPos.c */
/* printf-style text output at a position relative to the display area; returns the drawn width. */
f32 FSF_PrintPos(s16 x, s16 y, const char *fmt, ...)
{
    FsfCurrent *cur = &D_004431C8.cur;
    FsfDispArea *area = &cur->area;
    char *args;
    s16 originX;
    s16 originY;

    if (cur->font == 0xFF) {
        return 0.0f;
    }
    FSF_VA_START(args, fmt, 3);
    vsprintf(D_00443308, fmt, args);
    originX = area->x + cur->offsetX;
    originY = area->y + cur->offsetY;
    area->focusX = (f32)(area->x + x - originX) * cur->zoom + (f32)originX;
    area->focusY = (f32)(area->y + y - originY) * cur->zoom + (f32)originY;
    return func_00124360(D_00443308, 0);
}

/* from work/b065/FSF_PrintRegion.c */
/* printf-style text output split into lines at CR/LF; returns the widest line's width.
 * The do/while (0) around the formatting step and the goto into the loop are both needed for the match:
 * the first keeps the original order of the two instructions before the loop, the second its shape. */
f32 FSF_PrintRegion(const char *fmt, ...)
{
    FsfCurrent *cur = (FsfCurrent *)&D_004431E4;
    char *args;
    u8 *src;
    u8 *dst;
    u8 c;
    f32 width;
    f32 lineWidth;

    width = 0.0f;
    if (cur->font != 0xFF && cur->unk2A != 0) {
        do {
            FSF_VA_START(args, fmt, 1);
            vsprintf(D_00443308, fmt, args);
            src = (u8 *)D_00443308;
            dst = (u8 *)D_00443708;
        } while (0);
        goto next;
        for (;;) {
            if (c == '\n' || c == '\r') {
                if ((c == '\n' && *src == '\r') || (c == '\r' && *src == '\n')) {
                    src++;
                }
                *dst = '\0';
                lineWidth = func_00125AF8(D_00443708, 1);
                if (width < lineWidth) {
                    width = lineWidth;
                }
                dst = (u8 *)D_00443708;
            }
        next:
            c = *dst++ = *src++;
            if (c == '\0') {
                break;
            }
        }
        lineWidth = func_00125AF8(D_00443708, 0);
        if (width < lineWidth) {
            width = lineWidth;
        }
    }
    return width;
}

/* from work/b066/FSF_PrintNum.c */
/* Prints a number; flags 0x8000 = add a newline, 0x2000 = group digits with commas, 0x4000 = alternate output. */
f32 FSF_PrintNum(s32 value, u16 flags)
{
    FsfCurrent *cur = &D_004431E0.cur;
    char *buf = D_00443308;
    s32 newline;
    s32 pos;
    s32 commas;
    s32 digits;
    u8 c;

    if (cur->font == 0xFF || ((flags & 0x4000) && cur->unk2A == 0)) {
        return 0.0f;
    }
    {
        char fmt[4] = "%d";

        newline = 0;
        if (flags & 0x8000) {
            fmt[3] = '\0';
            fmt[2] = '\n';
            newline = 1;
        }
        sprintf(buf, fmt, value);
    }
    if (flags & 0x2000) {
        pos = strlen(buf);
        commas = (pos - newline - 1) / 3;
        digits = 3;
        while (commas > 0) {
            c = buf[pos];
            buf[pos + commas] = c;
            if (c != '\0' && c != '\n') {
                if (--digits == 0) {
                    commas--;
                    digits = 3;
                    buf[pos + commas] = ',';
                }
            }
            pos--;
        }
    }
    if (!(flags & 0x4000)) {
        return func_00124360(buf, 0);
    }
    return func_00125AF8(buf, flags >> 15);
}

/* from work/b066/FSF_CPrint.c */
/* printf-style text output with a draw mode; returns the text width (0 when no font is selected). */
f32 FSF_CPrint(s32 mode, const char *fmt, ...)
{
    char *args;

    if (D_004431E0.cur.font == 0xFF) {
        return 0.0f;
    }
    FSF_VA_START(args, fmt, 2);
    vsprintf(D_00443308, fmt, args);
    return func_00124360(D_00443308, mode);
}

/* from work/b066/FSF_GetCurrent.c */
/* Returns the current font drawing state. */
FsfCurrent *FSF_GetCurrent(void)
{
    return &D_004431E0.cur;
}

/* from work/b066/FSF_SetFont.c */
/* Selects the current font; returns the previously selected font (0xFF if the font is unusable). */
u8 FSF_SetFont(u8 font)
{
    FsfCurrent *cur = &D_004431E0.cur;
    FsfImage *image;
    u8 old;

    image = (FsfImage *)FSF_GetCurrentImage(font);
    if (image == NULL || (image->type & 0xF) != 1) {
        return 0xFF;
    }
    old = cur->font;
    D_004431E0.image = image;
    cur->font = font;
    func_00125D60(0);
    if (old == 0xFF) {
        return font;
    }
    return old;
}

/* from work/b066/FSF_SetDispArea.c */
/* Sets the text display area and resets the drawing state; returns 1 if a font is selected. */
s32 FSF_SetDispArea(s16 x, s16 y, s16 w, s16 h, s16 lineHeight)
{
    FsfCurrent *cur = &D_004431E0.cur;
    FsfDispArea *area = &cur->area;
    FsfClip *clip;

    area->x = x;
    area->y = y;
    area->w = w;
    area->h = h;
    area->unk8 = lineHeight;
    cur->unk36 = 4;
    cur->zoom = 1.0f;
    cur->color = 0xFFFFFFFF;
    cur->unk38 = 1;
    cur->unk3A = 3;
    cur->unk3C = 0x800;
    cur->unk24 = 0;
    cur->unk2A = 0;
    cur->unk2C = 0;
    cur->unk37 = 0;
    cur->offsetY = 0;
    cur->offsetX = 0;
    FSF_ResetFocus();
    clip = &cur->clip;
    clip->unk4 = area->focusX;
    clip->unk0 = area->focusX;
    clip->unkC = area->focusY;
    clip->unk8 = area->focusY;
    clip->unk10 = -1;
    if (cur->font == 0xFF) {
        return 0;
    }
    func_00125D60(1);
    return 1;
}

/* from work/b066/FSF_MoveFocus.c */
/* Sets the focus position; mode 1 takes unzoomed area-relative coordinates and applies the zoom. */
void FSF_MoveFocus(s32 mode, f32 x, f32 y)
{
    FsfCurrent *cur = &D_004431E0.cur;
    FsfDispArea *area = &cur->area;
    s16 originX = area->x + cur->offsetX;
    s16 originY = area->y + cur->offsetY;

    if (mode == 1) {
        area->focusX = ((f32)area->x + x - originX) * cur->zoom + originX;
        area->focusY = ((f32)area->y + y - originY) * cur->zoom + originY;
    } else {
        area->focusX = x;
        area->focusY = y;
    }
    D_004431E0.cur.clip.unk10 = -1;
}

/* from work/b066/FSF_ResetFocus.c */
/* Moves the focus (text cursor) back to the start of the display area, applying the zoom. */
void FSF_ResetFocus(void)
{
    FsfCurrent *cur = &D_004431E0.cur;
    FsfDispArea *area = &cur->area;
    s16 originX = area->x + cur->offsetX;
    s16 originY = area->y + cur->offsetY;

    cur->clip.unk10 = -1;
    area->focusX = (f32)(area->x + area->unk8 - originX) * cur->zoom + originX;
    area->focusY = (f32)(area->y - originY) * cur->zoom + originY;
}

/* from work/b066/FSF_GetFocusXPos.c */
/* Returns the focus X position; mode 1 converts it back to unzoomed area-relative coordinates. */
f32 FSF_GetFocusXPos(s32 mode)
{
    FsfCurrent *cur = &D_004431E0.cur;
    FsfDispArea *area = &cur->area;
    s16 originX = area->x + cur->offsetX;

    if (mode == 1) {
        return (area->focusX - originX) / cur->zoom + originX - area->x;
    }
    return area->focusX;
}

/* from work/b066/FSF_GetFocusYPos.c */
/* Returns the focus Y position; mode 1 converts it back to unzoomed area-relative coordinates. */
f32 FSF_GetFocusYPos(s32 mode)
{
    FsfCurrent *cur = &D_004431E0.cur;
    FsfDispArea *area = &cur->area;
    s16 originY = area->y + cur->offsetY;

    if (mode == 1) {
        return (area->focusY - originY) / cur->zoom + originY - area->y;
    }
    return area->focusY;
}

/* from work/b066/FSF_SetFontSize.c */
/* Sets the font size (scale follows from the image base size); returns the previous size. */
f32 FSF_SetFontSize(f32 size)
{
    FsfCurrent *cur = &D_004431E0.cur;
    f32 old;

    if (cur->font == 0xFF) {
        return 0.0f;
    }
    old = cur->size;
    cur->size = size;
    cur->scale = size / D_004431E0.image->info->fontSize;
    if (old == 0.0f) {
        return size;
    }
    return old;
}

/* from work/b066/FSF_SetFontScale.c */
/* Sets the font scale (size follows from the image's base size); returns the previous scale. */
f32 FSF_SetFontScale(f32 scale)
{
    FsfCurrent *cur = &D_004431E0.cur;
    f32 old;

    if (cur->font == 0xFF) {
        return 0.0f;
    }
    old = cur->scale;
    cur->scale = scale;
    cur->size = D_004431E0.image->info->fontSize * scale;
    if (old == 0.0f) {
        return scale;
    }
    return old;
}

/* from work/b066/FSF_GetImageFontSize.c */
/* Returns the base glyph size of a font's image (0 if the font has no image). */
u16 FSF_GetImageFontSize(u8 font)
{
    FsfImage *image = FSF_GetCurrentImage(font);

    if (image == NULL) {
        return 0;
    }
    return image->info->fontSize;
}

/* from work/b067/FSF_GetImageFontSizeAS.c */
/* Gets the AS glyph size of the font image with the given id; returns 0 if the image is missing. */
s32 FSF_GetImageFontSizeAS(u8 id, u16 *width, u16 *height)
{
    FsfFontSlot *slot;

    slot = FSF_GetCurrentImage(id);
    if (slot == NULL) {
        return 0;
    }
    if (width != NULL) {
        *width = slot->info->numAS != 0 ? slot->info->widthAS : 0;
    }
    if (height != NULL) {
        *height = slot->info->numAS != 0 ? slot->info->heightAS : 0;
    }
    return 1;
}

/* from work/b067/FSF_GetImageFontSizeSJ.c */
/* Gets the SJ glyph size of the font image with the given id; returns 0 if the image is missing. */
s32 FSF_GetImageFontSizeSJ(u8 id, u16 *width, u16 *height)
{
    FsfFontSlot *slot;

    slot = FSF_GetCurrentImage(id);
    if (slot == NULL) {
        return 0;
    }
    if (width != NULL) {
        *width = slot->info->numSJ != 0 ? slot->info->widthSJ : 0;
    }
    if (height != NULL) {
        *height = slot->info->numSJ != 0 ? slot->info->heightSJ : 0;
    }
    return 1;
}

/* from work/b067/FSF_SetFontColor.c */
/* Sets the text color and returns the previous one. */
B3dRGBA FSF_SetFontColor(u8 r, u8 g, u8 b, u8 a)
{
    FsfColor old;

    old.word = D_004431E4.color.word;
    D_004431E4.color.word = (a << 24) | (b << 16) | (g << 8) | r;
    return old.rgba;
}

/* from work/b067/FSF_BeginClip.c */
/* Enables clipping: text is drawn with the given clip camera until FSF_EndClip. */
void FSF_BeginClip(s32 camera)
{
    D_004431C8.clipCamera = camera;
    D_004431C8.cur.unk24 = 1;
}

/* from work/b067/FSF_EndClip.c */
/* Disables clipping. */
void FSF_EndClip(void)
{
    D_00443208 = 0;
}

/* from work/b067/FSF_SetRegion.c */
/* Sets the text region origin and mode; returns the previous mode. */
u8 FSF_SetRegion(s16 x, s16 y, u8 mode)
{
    FsfRegion *region;
    u8 old;

    D_004431E4.region.x = x;
    region = &D_004431E4.region;
    old = region->mode;
    region->y = y;
    region->mode = mode;
    return old;
}

/* from work/b067/FSF_SetLineSpace.c */
/* Sets the text lineSpace and returns the previous value. */
s16 FSF_SetLineSpace(s16 value)
{
    s16 old;

    old = D_004431E4.lineSpace;
    D_004431E4.lineSpace = value;
    return old;
}

/* from work/b067/FSF_SetCanning.c */
/* Sets the text canning and returns the previous value. */
s8 FSF_SetCanning(s8 value)
{
    s8 old;

    old = D_004431E4.canning;
    D_004431E4.canning = value;
    return old;
}

/* from work/b067/FSF_SetSpaceSizeAS.c */
/* Sets the text spaceSizeAS and returns the previous value. */
u8 FSF_SetSpaceSizeAS(u8 value)
{
    u8 old;

    old = D_004431E4.spaceSizeAS;
    D_004431E4.spaceSizeAS = value;
    return old;
}

/* from work/b067/FSF_SetSpaceSizeSJ.c */
/* Sets the text spaceSizeSJ and returns the previous value. */
u8 FSF_SetSpaceSizeSJ(u8 value)
{
    u8 old;

    old = D_004431E4.spaceSizeSJ;
    D_004431E4.spaceSizeSJ = value;
    return old;
}

/* from work/b067/FSF_SetTabSize.c */
/* Sets the text tabSize and returns the previous value. */
u8 FSF_SetTabSize(u8 value)
{
    u8 old;

    old = D_004431E4.tabSize;
    D_004431E4.tabSize = value;
    return old;
}

/* from work/b067/FSF_SetBaseLine.c */
/* Sets the text baseLine and returns the previous value. */
u8 FSF_SetBaseLine(u8 value)
{
    u8 old;

    old = D_004431E4.baseLine;
    D_004431E4.baseLine = value;
    return old;
}

/* from work/b068/FSF_SetPriority.c */
/* Sets the draw priority and returns the previous one. */
u16 FSF_SetPriority(u16 priority)
{
    u16 old;

    old = D_004431E4.priority;
    D_004431E4.priority = priority;
    return old;
}

/* from work/b068/FSF_SetTiming.c */
/* Sets the draw timing and returns the previous one. */
u16 FSF_SetTiming(u16 timing)
{
    u16 old;

    old = D_004431E4.timing;
    D_004431E4.timing = timing;
    return old;
}

/* from work/b068/FSF_SetScale.c */
/* Sets the text scale around an origin, refocusing the display range; returns the previous scale. */
f32 FSF_SetScale(s16 x, s16 y, f32 scale)
{
    FsfDrawWork *work;
    FsfFocus *focus;
    FsfDispRange *disp;
    s16 originX;
    s16 originY;
    f32 old;

    work = (FsfDrawWork *)&D_004431E4;
    focus = &work->cur.focus;
    disp = &work->disp;
    originX = x + work->cur.focus.x;
    originY = y + focus->y;
    focus->posX = (FSF_GetFocusXPos(0) - originX) * scale + originX;
    focus->posY = (FSF_GetFocusYPos(0) - originY) * scale + originY;
    if (disp->unk10 < 0) {
        work->disp.left = disp->right = focus->posX;
        disp->top = disp->bottom = focus->posY;
    }
    old = work->cur.zoom;
    work->cur.zoom = scale;
    work->cur.scaleX = x;
    work->cur.scaleY = y;
    return old;
}

/* from work/b068/FSF_SetColor.c */
/* Sets the secondary draw color and returns the previous one. */
B3dRGBA FSF_SetColor(u8 r, u8 g, u8 b, u8 a)
{
    FsfColor old;

    old.word = D_004431E4.tint.word;
    D_004431E4.tint.word = (a << 24) | (b << 16) | (g << 8) | r;
    return old.rgba;
}

/* from work/b068/FSF_SaveCurrent.c */
/* Copies the current draw state to dst (or to the internal save slot when dst is NULL). */
void FSF_SaveCurrent(FsfDrawState *dst)
{
    if (dst == NULL) {
        dst = &((FsfDrawWork *)&D_004431E4)->saved;
    }
    *dst = D_004431E4;
}

/* from work/b068/FSF_LoadCurrent.c */
/* Restores the draw state from src (or from the internal save slot when src is NULL) and refocuses on its font. */
void FSF_LoadCurrent(FsfDrawState *src)
{
    FsfDrawState *cur;
    FsfImage *image;

    if (src == NULL) {
        src = &((FsfDrawWork *)&D_004431E4)->saved;
    }
    *(FsfDrawState *)&D_004431E0.cur = *src;
    cur = (FsfDrawState *)&D_004431E0.cur;
    image = (FsfImage *)FSF_GetCurrentImage(cur->unk30);
    if (image != NULL) {
        D_004431E0.image = image;
        FSF_ResetFocus();
    }
}

/* from work/b068/FSF_GetDispRange.c */
/* Returns the current text display range (left/top and width/height); 0 when no font is set. */
s32 FSF_GetDispRange(f32 *left, f32 *top, f32 *width, f32 *height)
{
    FsfDrawWork *work;
    FsfDispRange *disp;

    work = (FsfDrawWork *)&D_004431E4;
    disp = &work->disp;
    if (work->cur.unk30 == 0xFF) {
        return 0;
    }
    if (left != NULL) {
        *left = work->primBusy ? work->disp.left : 0.0f;
    }
    if (top != NULL) {
        *top = D_004432B4 ? disp->top : 0.0f;
    }
    if (width != NULL) {
        *width = D_004432B4 ? disp->right - disp->left : 0.0f;
    }
    if (height != NULL) {
        *height = D_004432B4 ? disp->bottom - disp->top : 0.0f;
    }
    return 1;
}

/* from work/b069/FSF_CalDispSize.c */
/* Measures printf-style text without drawing it: width, height and character count; returns 1 if it fits the focus width. */
s32 FSF_CalDispSize(f32 *width, f32 *height, s32 *chars, const char *fmt, ...)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431E4;
    FsfFocus *focus = &work->cur.focus;
    FsfDispRange *disp = &work->disp;
    FsfGlyph glyph;
    char *args;
    u8 *text;
    u8 *tagStart;
    s32 scale;
    s32 count;
    s32 newLine;
    s32 afterBreak;
    s32 i;
    s32 originX;
    s32 column;
    u8 spaceWidth;
    u8 c;
    f32 zoom;
    f32 lineStartX;
    f32 wrapX;
    f32 minX;
    f32 maxX;
    f32 minY;
    f32 maxY;
    f32 step;
    f32 advance;

    count = 0;
    if (work->cur.unk30 == 0xFF) {
        if (width != NULL) {
            *width = 0.0f;
        }
        if (height != NULL) {
            *height = 0.0f;
        }
        if (chars != NULL) {
            *chars = 0;
        }
        return 0;
    }
    D_00443158 = work->cur;
    D_004431A8 = *disp;
    FSF_VA_START(args, fmt, 4);
    vsprintf(D_00443308, fmt, args);

    for (i = 2; i >= 0; i--) {
        ((TextTagDepthWords *)&D_004432B8)->word[i] = 0;
    }
    originX = (s16)(focus->x + work->cur.scaleX);
    zoom = work->cur.zoom;
    minX = maxX = focus->posX;
    minY = maxY = focus->posY;
    lineStartX = (f32)(focus->x + focus->unk8 - originX) * zoom + (f32)originX;
    if (work->cur.flags & 0x1000) {
        wrapX = (f32)(focus->x + focus->width - originX) * zoom + (f32)originX;
    }
    scale = zoom * work->cur.scale * 4096.0f;
    if (disp->unk10 < 0) {
        disp->lineTop = focus->posY;
        disp->unk10 = D_004432B4;
        disp->lineBottom = focus->posY + work->cur.size * zoom;
    }

    text = (u8 *)D_00443308;
    while ((c = *text) != 0) {
        newLine = 0;
        if (c == '<') {
            tagStart = text;
            text = func_00124CC8(text, &D_004432B8);
            c = *text;
            if (D_004432B8.changed == 1) {
                scale = work->cur.zoom * work->cur.scale * 4096.0f;
            }
            if (c == '<' && (u8)(u32)tagStart != (u8)(u32)text) {
                continue;
            }
            if (c == 0) {
                break;
            }
        }
        if (c == '\n' || c == '\r') {
            text++;
            func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
            newLine = 1;
            if ((c == '\n' && *text == '\r') || (c == '\r' && *text == '\n')) {
                text++;
            }
            if (*text == 0) {
                D_0044327C.unk10 = -1;
            }
        } else if (c == '\t') {
            text++;
            step = (f32)work->cur.spaceSizeAS * ((f32)scale * (1.0f / 4096.0f));
            column = (focus->posX - lineStartX) / step + 0.5f;
            focus->posX += step * (f32)(work->cur.tabSize - column % work->cur.tabSize);
        } else if (c == ' ') {
            spaceWidth = work->cur.spaceSizeAS;
            if (work->cur.flags & 0x8000) {
                spaceWidth = work->cur.spaceSizeSJ;
            }
            afterBreak = 0;
            advance = (f32)(spaceWidth + work->cur.canning) * ((f32)scale * (1.0f / 4096.0f));
            if (count != 0 && (text[-1] == '\n' || text[-1] == '\r')) {
                afterBreak = 1;
            }
            if ((work->cur.flags & 0x1000) && wrapX < focus->posX + advance) {
                func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
            } else if (afterBreak || !(work->cur.flags & 0x1000) || focus->posX != lineStartX) {
                /* spaces count unless they start a wrapped line */
                count++;
                focus->posX += advance;
            }
            text++;
        } else if (c == 0x81 && text[1] == 0x40) {
            afterBreak = 0;
            advance = (f32)(work->cur.spaceSizeSJ + work->cur.canning) * ((f32)scale * (1.0f / 4096.0f));
            if (count != 0 && (text[-1] == '\n' || text[-1] == '\r')) {
                afterBreak = 1;
            }
            if ((work->cur.flags & 0x1000) && wrapX < focus->posX + advance) {
                func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
            } else if (afterBreak || !(work->cur.flags & 0x1000) || focus->posX != lineStartX) {
                /* spaces count unless they start a wrapped line */
                count++;
                focus->posX += advance;
            }
            text += 2;
        } else {
            text = (u8 *)func_00125528((char *)text, &glyph);
            if (glyph.index >= 0) {
                if (work->cur.flags & 0x1000) {
                    if (wrapX < focus->posX + (f32)glyph.width * ((f32)scale * (1.0f / 4096.0f))) {
                        func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
                    }
                }
                count++;
                focus->posX += (f32)(glyph.width + work->cur.canning) * ((f32)scale * (1.0f / 4096.0f));
                func_00125DD0((f32)glyph.height * ((f32)scale * (1.0f / 4096.0f)));
            }
        }
        if (!newLine) {
            if (focus->posX < minX) {
                minX = focus->posX;
            }
            if (maxX < focus->posX) {
                maxX = focus->posX;
            }
            if (disp->lineTop < minY) {
                minY = disp->lineTop;
            }
            if (maxY < disp->lineBottom) {
                maxY = disp->lineBottom;
            }
        }
    }

    work->cur = D_00443158;
    *disp = D_004431A8;
    if (width != NULL) {
        *width = maxX - minX;
    }
    if (height != NULL) {
        *height = maxY - minY;
    }
    if (chars != NULL) {
        *chars = count;
    }
    if ((f32)(focus->x + focus->width - originX) * work->cur.zoom + (f32)originX < maxX) {
        return 0;
    }
    return 1;
}

/* from work/b069/FSF_FlagOn.c */
/* Sets bits in the text draw flags. */
void FSF_FlagOn(u16 mask)
{
    D_004431E4.flags |= mask;
}

/* from work/b069/FSF_FlagOff.c */
/* Clears bits in the text draw flags. */
void FSF_FlagOff(u16 mask)
{
    D_004431E4.flags &= ~mask;
}

/* from work/b069/func_001240B8.c */
/* Resets a font slot to the empty state. */
void func_001240B8(FsfFontSlot *slot)
{
    slot->fileId = -1;
    slot->font = 0xFF;
    slot->state = 0;
    slot->info = NULL;
}

/* from work/b069/func_001240D8.c */
/* Unlinks all 2D draw primitives in use by the font system; returns how many there were. */
s32 func_001240D8(void)
{
    s32 count = D_004431C8.primBusy;
    s32 i;
    s32 id;

    if (count != 0) {
        id = D_004431C8.primId;
        for (i = count - 1; i >= 0; i--) {
            B3D_UnLink2DDrawPrim(id);
            id++;
        }
        D_004431C8.primBusy = 0;
    }
    return count;
}

/* from work/b070/func_00124150.c */
/* Copies a font file's header into the slot's buffer and creates a texture for every glyph page. */
void func_00124150(FsfFontInfo *file, FsfFontSlot *slot)
{
    s32 i = 0;
    s32 count;
    s32 handle;

    slot->info = (FsfFontInfo *)(D_004432A0 + (slot->font << 13));
    memcpy(slot->info, file, file->textures[0]);
    count = file->numAS + file->numSJ;
    handle = slot->font * 15 + 1;
    for (; i < count; i++, handle++) {
        slot->info->textures[i] = B3D_SetImageTexture((s32 *)((u8 *)file + file->textures[i]), 0, 1, -1, handle);
    }
}

/* from work/b070/func_00124230.c */
/* Allocates the next font primitive id, or returns -1 if none are free. */
s32 func_00124230(void)
{
    FsfSystem *sys = &D_004431C8;
    s32 id;

    if (sys->primNum - sys->primId < sys->primBusy) {
        return -1;
    }
    if (func_00125F48() < 0) {
        return -1;
    }
    id = sys->primId + sys->primBusy;
    sys->primBusy++;
    return id;
}

/* from work/b070/func_00124298.c */
/* Assigns a font id (or the lowest unused one when 0xFF) to a free font slot; returns the slot index. */
u8 func_00124298(u8 font)
{
    FsfFontSlot *slot = D_004431C8.fonts;
    s32 used = 0;
    s32 freeSlot = -1;
    s32 i;

    for (i = 0; i < 2; i++, slot++) {
        if (slot->font != 0xFF) {
            used |= 1 << slot->font;
            if (slot->font == font) {
                return 0xFF;
            }
        } else if (freeSlot < 0) {
            freeSlot = i;
        }
    }
    if (freeSlot < 0) {
        return 0xFD;
    }
    if (font == 0xFF) {
        for (i = 0; i < 2; i++) {
            u32 bit = 1 << i;
            if (!(used & bit)) {
                break;
            }
        }
        font = i;
    }
    D_004431C8.fonts[freeSlot].font = font;
    return freeSlot;
}

/* from work/b071/func_00124360.c */
/* Draws a text string at the focus position (handling tags, line breaks, tabs and wrapping); returns the drawn width.
 * Needed for the match: the color/tint pointers are taken inside the channel loops, the scale is converted
 * anew at each use ((f32)scale * (1.0f / 4096.0f)), and the tag stack pointer is a local of the tag block. */
f32 func_00124360(char *text, s8 *spacing)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431E4;
    FsfFocus *focus = &work->cur.focus;
    FsfDispRange *disp = &work->disp;
    B3dRGBA color;
    FsfGlyph glyph;
    B3dRGBA shadow;
    B3dRGBA *shadowPtr;
    s32 scale;
    s32 count;
    s32 newLine;
    s32 afterBreak;
    s32 i;
    s32 originX;
    s32 column;
    s32 texture;
    s8 gap;
    u8 width;
    u8 c;
    u8 alpha;
    char *tagStart;
    B3d2DDrawPrim *prim;
    f32 zoom;
    f32 lineStartX;
    f32 wrapX;
    f32 minX;
    f32 maxX;
    f32 minY;
    f32 maxY;
    f32 step;
    f32 tabWidth;
    f32 advance;
    f32 shadowX;
    f32 shadowY;

    count = 0;
    for (i = 2; i >= 0; i--) {
        ((TextTagDepthWords *)&D_004432B8)->word[i] = 0;
    }
    originX = (s16)(focus->x + work->cur.scaleX);
    zoom = work->cur.zoom;
    minX = maxX = focus->posX;
    minY = maxY = focus->posY;
    lineStartX = (f32)(focus->x + focus->unk8 - originX) * zoom + (f32)originX;
    if (work->cur.flags & 0x1000) {
        wrapX = (f32)(focus->x + focus->width - originX) * zoom + (f32)originX;
    }
    scale = zoom * work->cur.scale * 4096.0f;
    for (i = 0; i < 4; i++) {
        u8 *src = (u8 *)&work->cur.color;
        u8 *tint = (u8 *)&work->cur.tint;
        s32 value;

        value = (f32)src[i] * ((f32)tint[i] / 255.0f);
        value = value >= 0 ? (value < 0x100 ? value : 0xFF) : 0;
        ((u8 *)&color)[i] = value;
    }
    if (disp->unk10 < 0) {
        disp->lineTop = focus->posY;
        disp->unk10 = D_004432B4;
        disp->lineBottom = focus->posY + work->cur.size * work->cur.zoom;
    }

    while ((c = *text) != 0) {
        newLine = 0;
        if (c == '<') {
            TextTagStack *tag = &D_004432B8;

            tagStart = text;
            text = (char *)func_00124CC8((u8 *)text, tag);
            c = *text;
            if (tag->changed == 1) {
                scale = work->cur.zoom * work->cur.scale * 4096.0f;
            }
            if (tag->changed == 2) {
                for (i = 0; i < 4; i++) {
                    u8 *src = (u8 *)&work->cur.color;
                    u8 *tint = (u8 *)&work->cur.tint;
                    s32 value;

                    value = (f32)src[i] * ((f32)tint[i] / 255.0f);
                    value = value >= 0 ? (value < 0x100 ? value : 0xFF) : 0;
                    ((u8 *)&color)[i] = value;
                }
            }
            if (c == '<' && (u8)(u32)tagStart != (u8)(u32)text) {
                continue;
            }
            if (c == 0) {
                break;
            }
        }
        if (c == '\n' || c == '\r') {
            text++;
            func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
            newLine = 1;
            if ((c == '\n' && *text == '\r') || (c == '\r' && *text == '\n')) {
                text++;
            }
            if (*text == 0) {
                D_0044328C = -1;
            }
        } else if (c == '\t') {
            text++;
            tabWidth = (f32)work->cur.spaceSizeAS * ((f32)scale * (1.0f / 4096.0f));
            column = (focus->posX - lineStartX) / tabWidth + 0.5f;
            column += work->cur.tabSize - column % work->cur.tabSize;
            focus->posX = lineStartX + tabWidth * (f32)column;
        } else if (c == ' ') {
            width = work->cur.spaceSizeAS;
            gap = work->cur.canning;
            if (spacing != NULL) {
                gap = *spacing++;
            }
            if (work->cur.flags & 0x8000) {
                width = work->cur.spaceSizeSJ;
            }
            afterBreak = 0;
            advance = (f32)(width + gap) * ((f32)scale * (1.0f / 4096.0f));
            if (count != 0 && (text[-1] == '\n' || text[-1] == '\r')) {
                afterBreak = 1;
            }
            if ((work->cur.flags & 0x1000) && wrapX < focus->posX + advance) {
                func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
            } else if (afterBreak || !(work->cur.flags & 0x1000) || focus->posX != lineStartX) {
                count++;
                focus->posX += advance;
            }
            text++;
        } else if (c == 0x81 && (u8)text[1] == 0x40) {
            gap = work->cur.canning;
            if (spacing != NULL) {
                gap = *spacing++;
            }
            afterBreak = 0;
            advance = (f32)(work->cur.spaceSizeSJ + gap) * ((f32)scale * (1.0f / 4096.0f));
            if (count != 0 && (text[-1] == '\n' || text[-1] == '\r')) {
                afterBreak = 1;
            }
            if ((work->cur.flags & 0x1000) && wrapX < focus->posX + advance) {
                func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
            } else if (afterBreak || !(work->cur.flags & 0x1000) || focus->posX != lineStartX) {
                count++;
                focus->posX += advance;
            }
            text += 2;
        } else {
            text = func_00125528(text, &glyph);
            if (glyph.index >= 0) {
                if (work->cur.flags & 0x1000) {
                    if (wrapX < focus->posX + (f32)glyph.width * ((f32)scale * (1.0f / 4096.0f))) {
                        func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
                    }
                }
                step = (f32)scale * (1.0f / 4096.0f);
                texture = glyph.slot->info->textures[glyph.index];
                prim = func_00125E20(work, focus->posX, focus->posY, texture, &glyph, color, step);
                if (prim != NULL && (work->cur.flags & 0x400)) {
                    shadowX = focus->posX + step + 0.25;
                    shadowY = focus->posY + step + 0.5f;
                    alpha = color.a;
                    prim->unkE++;
                    shadowPtr = &shadow;
                    memset(shadowPtr, 0, sizeof(shadow));
                    shadow.a = alpha;
                    func_00125E20(work, shadowX, shadowY, texture, &glyph, shadow, step);
                }
                gap = work->cur.canning;
                if (spacing != NULL) {
                    gap = *spacing++;
                }
                count++;
                focus->posX += (f32)(glyph.width + gap) * ((f32)scale * (1.0f / 4096.0f));
                func_001258E0((f32)glyph.height * ((f32)scale * (1.0f / 4096.0f)));
            }
        }
        if (!newLine) {
            if (focus->posX < minX) {
                minX = focus->posX;
            }
            if (maxX < focus->posX) {
                maxX = focus->posX;
            }
            if (disp->lineTop < minY) {
                minY = disp->lineTop;
            }
            if (maxY < disp->lineBottom) {
                maxY = disp->lineBottom;
            }
            if (disp->lineTop < disp->top) {
                disp->top = disp->lineTop;
            }
            if (disp->bottom < disp->lineBottom) {
                disp->bottom = disp->lineBottom;
            }
        }
        if (disp->left > focus->posX) {
            disp->left = focus->posX;
        }
        if (disp->right < focus->posX) {
            disp->right = focus->posX;
        }
    }
    disp->charCount = count;
    return maxX - minX;
}

/* from work/b071/func_00124C38.c */
/* Starts a new text line: moves the focus to the next baseline and resets the current line extent. */
void func_00124C38(f32 lineStartX, f32 scale)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431E4;
    FsfFocus *focus = &work->cur.focus;
    FsfDispRange *disp = &work->disp;
    f32 lineHeight = disp->lineBottom - disp->lineTop;
    f32 lineStep;

    focus->posX = lineStartX;
    lineStep = work->cur.lineSpace * scale;
    if (disp->unk10 >= 0 && lineStep < lineHeight) {
        focus->posY += lineHeight;
    } else {
        focus->posY += lineStep;
    }
    disp->lineTop = focus->posY;
    disp->unk10 = D_004432B4;
    disp->lineBottom = focus->posY + work->cur.size * work->cur.zoom;
}

/* from work/b072/func_00124CC8.c */
/* Applies one "<XX=arg>" / "</XX>" text tag, pushing or popping the current text attribute; returns the text after the tag. */
u8 *func_00124CC8(u8 *text, TextTagStack *stack)
{
    u8 arg[64];
    FsfDrawState *attr = &D_004431E4;
    u32 tag;
    s32 i;

    tag = text[0] | (text[1] << 8) | (text[2] << 16) | (text[3] << 24);
    if (text[3] == '=' && text[4] != '>') {
        func_00125368(tag, text + 4, arg);
    }
    text += 4;
    stack->changed = 0;
    switch (tag) {
    case 0x3D4E463C: /* <FN= */
        stack->font[stack->fontDepth++] = attr->unk30;
        attr->unk30 = atoi((char *)arg);
        break;
    case 0x4E462F3C: /* </FN */
        attr->unk30 = stack->font[--stack->fontDepth];
        break;
    case 0x3D53463C: /* <FS= */
        stack->size[stack->sizeDepth++] = attr->scale;
        attr->scale = (f32)atof((char *)arg) / (f32)D_004431E0.image->info->fontSize;
        stack->changed = 1;
        break;
    case 0x3D43533C: /* <SC= */
        stack->size[stack->sizeDepth++] = attr->scale;
        attr->scale = (f32)atof((char *)arg);
        stack->changed = 1;
        break;
    case 0x43532F3C: /* </SC */
    case 0x53462F3C: /* </FS */
        attr->scale = stack->size[--stack->sizeDepth];
        stack->changed = 1;
        break;
    case 0x3D4C433C: /* <CL= */
        for (i = 0; i < 3; i++) {
            stack->color[stack->colorDepth][i] = attr->color.channel[i];
        }
        stack->colorDepth++;
        for (i = 0; i < 3; i++) {
            attr->color.channel[i] = atoi((char *)&arg[i * 4]);
        }
        stack->changed = 2;
        break;
    case 0x4C432F3C: /* </CL */
        stack->colorDepth--;
        for (i = 0; i < 3; i++) {
            attr->color.channel[i] = stack->color[stack->colorDepth][i];
        }
        stack->changed = 2;
        break;
    case 0x3D4C413C: /* <AL= */
        stack->align[stack->alignDepth++] = attr->color.rgba.a;
        attr->color.rgba.a = atoi((char *)arg);
        stack->changed = 2;
        break;
    case 0x4C412F3C: /* </AL */
        attr->color.rgba.a = stack->align[--stack->alignDepth];
        stack->changed = 2;
        break;
    case 0x3D4E433C: /* <CN= */
        stack->colorNo[stack->colorNoDepth++] = attr->canning;
        attr->canning = atoi((char *)arg);
        break;
    case 0x4E432F3C: /* </CN */
        attr->canning = stack->colorNo[--stack->colorNoDepth];
        break;
    case 0x3D41533C: /* <SA= */
        stack->sa[stack->saDepth++] = attr->spaceSizeAS;
        attr->spaceSizeAS = atoi((char *)arg);
        break;
    case 0x41532F3C: /* </SA */
        attr->spaceSizeAS = stack->sa[--stack->saDepth];
        break;
    case 0x3D53533C: /* <SS= */
        stack->ss[stack->ssDepth++] = attr->spaceSizeSJ;
        attr->spaceSizeSJ = atoi((char *)arg);
        break;
    case 0x53532F3C: /* </SS */
        attr->spaceSizeSJ = stack->ss[--stack->ssDepth];
        break;
    case 0x3D42543C: /* <TB= */
        stack->tb[stack->tbDepth++] = attr->tabSize;
        attr->tabSize = atoi((char *)arg);
        break;
    case 0x42542F3C: /* </TB */
        attr->tabSize = stack->tb[--stack->tbDepth];
        break;
    case 0x3D4C423C: /* <BL= */
        stack->bl[stack->blDepth++] = attr->baseLine;
        attr->baseLine = atoi((char *)arg);
        break;
    case 0x4C422F3C: /* </BL */
        attr->baseLine = stack->bl[--stack->blDepth];
        break;
    case 0x3D52503C: /* <PR= */
        stack->pr[stack->prDepth++] = attr->priority;
        attr->priority = atoi((char *)arg);
        break;
    case 0x52502F3C: /* </PR */
        attr->priority = stack->pr[--stack->prDepth];
        break;
    default:
        return text - 4;
    }
    while (*text++ != '>') {
    }
    return text;
}

/* from work/b072/nonmatching/func_00125368.c */
/* Expands a text control argument: "$"-prefixed hex becomes decimal (three RGB pairs for "<CL="), else copies up to '>'. */
void func_00125368(s32 tag, u8 *src, u8 *dst)
{
    u8 c;

    *dst = 0;
    if (*src == '$') {
        src++;
        if (tag == 0x3D4C433C) {
            char pair[4] = "\?\?>";
            s32 i;

            for (i = 2; i >= 0; i--) {
                pair[0] = src[0];
                pair[1] = src[1];
                src += 2;
                func_00125468((u8 *)pair, (char *)dst);
                dst[3] = 0;
                dst += 4;
            }
        } else {
            func_00125468(src, (char *)dst);
        }
    } else {
        for (c = *src; c != 0 && c != '>'; c = *++src) {
            *dst++ = c;
        }
        *dst = 0;
    }
}

/* from work/b072/func_00125468.c */
/* Converts a '>'-terminated hex string (up to 7 digits) to decimal text in dst. */
void func_00125468(u8 *hex, char *dst)
{
    u8 digits[8];
    s32 count;
    s32 value;
    u8 c;

    count = 0;
    c = *hex;
    if (c != '>') {
        do {
            if ((u32)(c - 'a') < 6) {
                c = c - 0x20;
            }
            if (c < 'A') {
                digits[count] = c - '0';
            } else {
                digits[count] = c - 'A' + 10;
            }
            hex++;
            count++;
            if (count >= 8) break;
            c = *hex;
        } while (c != '>');
    }
    hex = digits;
    if (count != 8) {
        value = 0;
        for (count--; count >= 0; count--) {
            value += *hex++ << (count * 4);
        }
        itoa(value, dst, 10);
    }
}

/* from work/b073/func_00125528.c */
/* Decodes one ASCII/kana/Shift-JIS character and looks up its glyph cell (falling back to the other font, then glyph 25); returns the text after it. */
char *func_00125528(char *text, FsfGlyph *glyph)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431C8.cur;
    FsfFontInfo *font = D_004431C8.curSlot->info;
    FsfFontSlot *slot;
    FsfFontInfo *other;
    u8 *kern;
    u16 *table;
    u8 lead;
    u8 trail;
    s32 code;
    s32 index;
    u16 cols;
    u16 rows;
    s32 col;
    s32 row;
    s32 page;
    s32 line;
    s32 i;

    glyph->slot = D_004431C8.curSlot;
    lead = text[0];
    trail = text[1];
    if ((u8)(lead - 0x20) < 0x60 || (u8)(lead + 0x60) < 0x40) {
        index = (lead < 0x80) ? lead - 0x20 : lead - 0x40;
        text++;
        if ((work->cur.flags & 0x8000) && font->numSJ != 0) {
            trail = FSA_as2sjtbl[index];
            lead = FSA_as2sjtbl[index] >> 8;
            goto shift_jis;
        }
        if (font->numAS == 0) {
            glyph->index = -1;
            return text;
        }
        cols = (u16)(font->texWidthAS / font->widthAS);
        rows = (u16)(font->texHeightAS / font->heightAS);
        row = index / cols;
        col = index % cols;
        page = row / rows;
        line = row % rows;
        glyph->index = page;
        glyph->u = col * font->widthAS;
        glyph->v = line * font->heightAS;
        glyph->width = font->widthAS;
        glyph->height = font->heightAS;
        if (work->cur.flags & 0x4000) {
            if (font->kernTableASOfs != 0) {
                kern = (u8 *)font + font->kernTableASOfs + index;
                glyph->u += *kern & 0xF;
                glyph->width -= (*kern & 0xF) + (*kern >> 4);
            }
        }
        return text;
    }
    if ((u8)(lead + 0x7F) >= 0x1F && (u8)(lead + 0x20) >= 0x10) {
        return text;
    }
    text += 2;
    if (font->numSJ == 0) {
        glyph->index = -1;
        return text;
    }
shift_jis:
    code = (lead << 8) | trail;
    index = FSF_BSearchSJ_asm(code, (u8 *)font + font->glyphTableOfs, font->numGlyphsSJ);
    if (index < 0) {
        for (i = 0; i < 2; i++) {
            if (i == glyph->slot->font) {
                continue;
            }
            slot = FSF_GetCurrentImage(i);
            if (slot == NULL) {
                continue;
            }
            other = slot->info;
            if (other->numSJ == 0) {
                continue;
            }
            if (*(s32 *)&other->widthSJ != *(s32 *)&font->widthSJ) {
                continue;
            }
            index = FSF_BSearchSJ_asm((lead << 8) | trail, (u8 *)other + other->glyphTableOfs, other->numGlyphsSJ);
            if (index >= 0) {
                glyph->slot = slot;
                font = slot->info;
                break;
            }
        }
        if (index < 0) {
            index = 25;
        }
    }
    cols = (u16)(font->texWidthSJ / font->widthSJ);
    rows = (u16)(font->texHeightSJ / font->heightSJ);
    row = index / cols;
    col = index % cols;
    page = row / rows;
    line = row % rows;
    glyph->index = page + font->numAS;
    glyph->u = col * font->widthSJ;
    glyph->v = line * font->heightSJ;
    glyph->width = font->widthSJ;
    glyph->height = font->heightSJ;
    if (work->cur.flags & 0x2000) {
        if (font->kernTableSJOfs != 0) {
            table = (u16 *)((u8 *)font + font->kernTableSJOfs);
            index = FSF_BSearchSJ_asm((lead << 8) | trail, table + 1, table[0]);
            if (index >= 0) {
                kern = (u8 *)table + (table[0] * 2 + 2) + index;
                glyph->u += *kern & 0xF;
                glyph->width -= (*kern & 0xF) + (*kern >> 4);
            }
        }
    }
    return text;
}

/* from work/b073/func_001258E0.c */
/* Makes the current line at least the given height, shifting its glyphs according to the baseline mode. */
void func_001258E0(f32 height)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431C8.cur;
    FsfDispRange *disp = &work->disp;
    f32 bottom = disp->lineBottom;
    f32 grow = height - (bottom - disp->lineTop);
    s32 i;

    if (work->cur.baseLine == 0) {
        if (grow > 0.0f) {
            if (work->cur.flags & 0x800) {
                disp->lineBottom = bottom + grow;
                for (i = D_004431C8.primBusy - 2 - disp->unk10; i >= 0; i--) {
                    func_00125F98(D_004431C8.primId + disp->unk10 + i, 0.0f, grow);
                }
            } else {
                func_00125F98(D_004431C8.primId + D_004431C8.primBusy - 1, 0.0f, -grow);
            }
        } else if (grow < 0.0f) {
            func_00125F98(D_004431C8.primId + D_004431C8.primBusy - 1, 0.0f, -grow);
        }
    } else if (work->cur.baseLine == 1) {
        if (grow > 0.0f) {
            if (work->cur.flags & 0x800) {
                disp->lineBottom = bottom + grow;
                grow *= 0.5f;
                for (i = D_004431C8.primBusy - 2 - disp->unk10; i >= 0; i--) {
                    func_00125F98(D_004431C8.primId + disp->unk10 + i, 0.0f, grow);
                }
            } else {
                func_00125F98(D_004431C8.primId + D_004431C8.primBusy - 1, 0.0f, -grow * 0.5f);
            }
        } else if (grow < 0.0f) {
            func_00125F98(D_004431C8.primId + D_004431C8.primBusy - 1, 0.0f, -grow * 0.5f);
        }
    } else if (work->cur.baseLine == 2) {
        if (grow > 0.0f && (work->cur.flags & 0x800)) {
            disp->lineBottom = bottom + grow;
        }
    }
}

/* from work/b073/func_00125AF8.c */
/* Lays out one line of text and aligns its glyphs inside the region (right/center/justify); returns the line width. */
f32 func_00125AF8(char *text, s32 mode)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431C8.cur;
    FsfFocus *focus = &work->cur.focus;
    FsfRegion *region = &work->cur.region;
    FsfDispRange *disp = &work->disp;
    f32 regionWidth = (u16)region->y * work->cur.zoom;
    u8 align = region->mode;
    s16 left;
    s32 firstPrim;
    s32 count;
    f32 width;
    f32 spacing;
    f32 shift;
    f32 step;
    s32 i;
    s32 n;

    if (*text == 0) {
        return 0.0f;
    }
    left = focus->x + work->cur.scaleX;
    firstPrim = D_004431C8.primBusy;
    focus->posX = (focus->x + work->cur.region.x - left) * work->cur.zoom + left;
    width = func_00124360(text, 0);
    if (mode == 0) {
        focus->posX += regionWidth;
    }
    if (width == 0.0f) {
        return 0.0f;
    }
    count = disp->charCount;
    if (count == 0) {
        return 0.0f;
    }
    spacing = work->cur.canning * work->cur.zoom * work->cur.scale;
    width -= spacing;
    if (align == 1 || align == 2 || (count == 1 && align == 3)) {
        shift = regionWidth - width;
        if (align == 2) {
            shift *= 0.5f;
        }
        for (i = D_004431C8.primBusy - 1 - firstPrim; i >= 0; i--) {
            func_00125F98(D_004431C8.primId + firstPrim + i, shift, 0.0f);
        }
    } else if (align == 3) {
        step = (regionWidth - width) / (count - 1);
        for (i = D_004431C8.primBusy - 1 - firstPrim; i > 0; i--) {
            n = i;
            if (work->cur.flags & 0x400) {
                n = i / 2;
            }
            func_00125F98(D_004431C8.primId + firstPrim + i, n * step, 0.0f);
        }
    }
    return width + spacing;
}

/* from work/b073/func_00125D60.c */
/* Resets the current draw state's size, spacing (and optionally color/canning) from the current font. */
void func_00125D60(s32 reset)
{
    FsfSystem *sys = &D_004431C8;
    FsfDrawState *cur = (FsfDrawState *)&sys->cur;
    FsfFontInfo *font = sys->curSlot->info;

    cur->size = font->heightSJ;
    cur->scale = 1.0f;
    if (reset) {
        cur->color.word = 0xFFFFFFFF;
    }
    cur->lineSpace = font->heightSJ;
    if (reset) {
        cur->canning = 0;
    }
    cur->spaceSizeAS = font->widthAS;
    cur->spaceSizeSJ = font->widthSJ;
}

/* from work/b073/func_00125DD0.c */
/* Grows the current line's bottom edge so the line is at least the given height tall. */
void func_00125DD0(f32 height)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431E4;
    FsfDispRange *disp = &work->disp;
    f32 bottom;
    f32 grow;

    if (work->cur.flags & 0x800) {
        bottom = disp->lineBottom;
        grow = height - (bottom - disp->lineTop);
        if (grow > 0.0f) {
            disp->lineBottom = bottom + grow;
        }
    }
}

/* from work/b073/func_00125E20.c */
/* Allocates a 2D sprite primitive for one glyph and links it for drawing; returns it or NULL. */
B3d2DDrawPrim *func_00125E20(FsfDrawWork *work, f32 x, f32 y, s32 texture, FsfGlyph *glyph, B3dRGBA color, f32 scale)
{
    B3d2DDrawPrim *prim;
    s32 id;
    u8 camera;

    id = func_00124230();
    if (id < 0) {
        return NULL;
    }
    prim = B3D_Get2DDrawPrim(id);
    camera = func_00125F48();
    prim->unkC = camera;
    prim->unk8 = 0x909;
    prim->unkD = 1;
    prim->unkF = work->cur.timing;
    prim->unk28 = texture;
    prim->color = color;
    prim->unk2A = glyph->u;
    prim->unk2C = glyph->v;
    prim->unk2E = glyph->width;
    prim->unk30 = glyph->height;
    prim->unk38 = scale;
    prim->x = x;
    prim->y = y;
    prim->unk48 = 65535.0f;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk3C = 0;
    if (prim->unkF == 0) {
        prim->unk48 = 0.0f;
    }
    prim->unkE = work->cur.priority;
    B3D_Link2DDrawPrim(id);
    return prim;
}

/* from work/b074/func_00125F48.c */
/* Returns field 0x10 of the text camera (the clip camera while clipping), or -1 when it is not enabled. */
s32 func_00125F48(void)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431E4;
    B3dCameraState *camera;

    camera = B3D_GetCamera(work->cur.focus.clipEnable == 0 ? work->camera : work->clipCamera);
    if (camera->flags & 1) {
        return camera->unk10;
    }
    return -1;
}

/* from work/b074/func_00125F98.c */
/* Moves 2D draw primitive `id` by (dx, dy); ignores negative ids. */
void func_00125F98(s32 id, f32 dx, f32 dy)
{
    B3d2DDrawPrim *prim;

    if (id >= 0) {
        prim = B3D_Get2DDrawPrim(id);
        prim->x += dx;
        prim->y += dy;
    }
}

/* from work/b074/func_00125FE8.c */
/* Returns the FIFO memory address holding disc file `fileId`, or 0 when it is not loaded. */
void *func_00125FE8(u16 fileId)
{
    s32 fifoId;
    s32 handle;

    fifoId = DISC_GetFifoId(fileId);
    if (fifoId < 0) {
        return 0;
    }
    handle = FIFO_GetHandle(fifoId);
    if (handle == -1) {
        return 0;
    }
    return FIFO_GetAddress(handle);
}

/* from work/b074/func_00126038.c */
/* Opens and frees the FIFO memory of disc file `fileId`; returns 1 when it was freed. */
s32 func_00126038(u16 fileId)
{
    s32 fifoId;
    s32 handle;

    fifoId = DISC_GetFifoId(fileId);
    if (fifoId < 0) {
        return 0;
    }
    handle = FIFO_GetHandle(fifoId);
    if (handle == -1) {
        return 0;
    }
    if (FIFO_OpenMemory(handle) != 0) {
        return 0;
    }
    return FIFO_FreeMemory(handle) == 1;
}

/* from work/b074/nonmatching/FIFO_Init.c */
/* Sets up the FIFO allocator over `size` bytes at `addr`: all 2000 block slots unused, one free block
 * spanning the whole area. */
s32 FIFO_Init(u8 *addr, u32 size)
{
    s32 i;
    s32 j;
    FifoBlock *block;

    block = D_00447808;
    D_00457224 = addr;
    D_00457228 = size >> 9;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            D_00457208[i][j] = 0;
        }
    }
    for (i = 0; i < 2000; i++) {
        block->handle = i;
        block->state = 0;
        block->prev = 0;
        block->next = 0;
        block->unk10 = 0;
        block->unk14 = 0;
        block->block = 0xFFFF;
        block->size = 0;
        block->unk1C = 0;
        block->closeCount = 0;
        block->lockCount = 0;
        func_00126BD0(block, 0);
        block++;
    }
    block = D_00457208[0][0];
    func_00126C60(block);
    block->unk14 = 0;
    block->unk10 = 0;
    block->block = 0;
    block->state = 1;
    block->size = D_00457228;
    func_00126BD0(block, 1);
    D_00457220 = block;
    for (i = 0; i < 8; i++) {
        D_00457230[i] = 0;
    }
    return 0;
}

/* from work/b074/FIFO_GetMemory.c */
/* Allocates `size` bytes (in 512-byte blocks) of FIFO memory for `fifoId`, trying each allocation
 * strategy in turn; returns the block handle (the existing one if `fifoId` already has memory) or -1. */
s32 FIFO_GetMemory(s32 fifoId, s32 size)
{
    FifoBlock *(*allocators[])(s32 blocks, s32 arg1, s32 arg2) = {
        func_001276D8, func_00127788, func_00127800, func_001279A0,
        func_00127A50, func_00127C00, func_00127DD8, func_00127F60, 0,
    };
    FifoBlock *block;
    s32 blocks;
    s32 i;

    if (fifoId < 0) {
        PS2_SysError2("FIFO_GetMemory:id[%d] error\n", fifoId);
        return -1;
    }
    if (size == 0) {
        PS2_SysError2("FIFO_GetMemory:size error ID[%d] size[%d]\n", fifoId, 0);
        return -1;
    }
    blocks = (size + 511) / 512;
    for (block = D_00457208[2][0]; block != 0; block = block->next) {
        if (block->id == fifoId) {
            if (*(u32 *)&block->unk1C & 0xFFFF0000) {
                PS2_SysError2("FIFO_GetMemory:id[%d] is lock or close\n", fifoId);
                return -1;
            }
            return block->handle;
        }
    }
    func_00126DA0();
    while (func_00126E98(0) < 3) {
        block = func_00126ED8();
        if (block == 0) {
            PS2_SysError2("FIFO_GetMemory : work not enough");
        }
        func_00126C60(block);
        func_00126BD0(block, 1);
        func_00126DA0();
    }
    for (i = 0; allocators[i] != 0; i++) {
        block = allocators[i](blocks, 0, 0);
        func_00126BC8();
        if (block != 0) {
            D_00457250 = i;
            D_00457230[i]++;
            func_001271E0(block, blocks);
            func_00126C60(block);
            func_00126BD0(block, 2);
            block->id = fifoId;
            return block->handle;
        }
    }
    return -1;
}

/* from work/b074/FIFO_GetAddress.c */
/* Returns the memory address of allocated FIFO block `handle` (0 when it is not allocated). */
void *FIFO_GetAddress(s32 handle)
{
    FifoBlock *block;

    if ((u32)handle >= 2000) {
        PS2_SysError2("FIFO_GetAddress : handle[%d] outrange\n", handle);
    }
    block = &D_00447808[handle];
    if (block->state != 2) {
        PS2_SysError2("FIFO_GetAddress :handle[%d] invalid \n\x81\x42", handle);
        return 0;
    }
    return D_00457224 + (block->block << 9);
}

/* from work/b074/nonmatching/FIFO_GetHandle.c */
/* Finds the handle of the allocated FIFO block owned by `id`; -1 (with an error) when there is none. */
s32 FIFO_GetHandle(s32 fifoId)
{
    FifoBlock *block;

    for (block = D_00457208[2][0]; block != 0; block = block->next) {
        if (block->id == fifoId) {
            return block->handle;
        }
    }
    PS2_SysError2("FIFO_GetHandle :id[%d] error", fifoId);
    return -1;
}

/* from work/b074/FIFO_FreeMemory.c */
/* Frees allocated FIFO block `handle` (moves it back to the free list) unless it is closed or locked. */
s32 FIFO_FreeMemory(s32 handle)
{
    FifoBlock *block;

    if ((u32)handle >= 2000) {
        PS2_SysError2("FIFO_FreeMemory :handle[%d] error1\n", handle);
        return -1;
    }
    block = &D_00447808[handle];
    if (block->state != 2) {
        PS2_SysError2("FIFO_FreeMemory :handle[%d] error2\n", handle);
        return -1;
    }
    if (block->closeCount != 0) {
        PS2_SysError2("FIFO_FreeMemory :handle[%d] error3\n", handle);
        return -3;
    }
    if (block->lockCount != 0) {
        PS2_SysError2("FIFO_FreeMemory :handle[%d] error4\n", handle);
        return -2;
    }
    func_00126C60(block);
    func_00126BD0(block, 1);
    return 1;
}

/* from work/b074/FIFO_LockMemory.c */
/* Increments the lock count of allocated FIFO block `handle`. */
s32 FIFO_LockMemory(s32 handle)
{
    FifoBlock *block;

    if ((u32)handle >= 2000) {
        PS2_SysError2("FIFO_LockMemory : handle[%d] error1\n", handle);
        return -1;
    }
    block = &D_00447808[handle];
    if (block->state != 2) {
        PS2_SysError2("FIFO_LockMemory : handle[%d] error2\n", handle);
        return -1;
    }
    block->lockCount++;
    return 1;
}

/* from work/b074/FIFO_UnLockMemory.c */
/* Decrements the lock count of allocated FIFO block `handle` (not below 0) and returns it. */
s32 FIFO_UnLockMemory(s32 handle)
{
    FifoBlock *block;

    if ((u32)handle >= 2000) {
        PS2_SysError2("FIFO_UnLockMemory :handle[%d] error1\n", handle);
        return -1;
    }
    block = &D_00447808[handle];
    if (block->state != 2) {
        PS2_SysError2("FIFO_UnLockMemory :handle[%d] error2\n", handle);
        return -1;
    }
    block->lockCount--;
    if (block->lockCount < 0) {
        block->lockCount = 0;
    }
    return block->lockCount;
}

/* from work/b074/FIFO_CloseMemory.c */
/* Increments the close count of allocated FIFO block `handle`. */
s32 FIFO_CloseMemory(s32 handle)
{
    FifoBlock *block;

    if ((u32)handle >= 2000) {
        PS2_SysError2("FIFO_CloseMemory :handle[%d] error1\n", handle);
        return -1;
    }
    block = &D_00447808[handle];
    if (block->state != 2) {
        PS2_SysError2("FIFO_CloseMemory :handle[%d] error2\n", handle);
        return -2;
    }
    block->closeCount++;
    return 1;
}

/* from work/b075/FIFO_OpenMemory.c */
/* Releases one open reference of FIFO block `handle`; returns the remaining open count (-1 on error). */
s32 FIFO_OpenMemory(u32 handle)
{
    FifoBlock *block;

    if (handle >= 2000) {
        PS2_SysError2("FIFO_OpenMemory :handle[%d] error1\n", handle);
        return -1;
    }
    block = &D_00447808[handle];
    if (block->state != 2) {
        PS2_SysError2("FIFO_OpenMemory :handle[%d] error2\n", handle);
        return -1;
    }
    if (--block->closeCount < 0) {
        block->closeCount = 0;
    }
    return block->closeCount;
}

/* from work/b075/FIFO_GarbageCollect.c */
/* Compacts the FIFO memory pool. */
s32 FIFO_GarbageCollect(void)
{
    func_00127398(0, 0);
    return 0;
}

/* from work/b075/FIFO_Reset.c */
/* Clears every FIFO block and list, then makes one free block spanning the whole pool. */
void FIFO_Reset(void)
{
    FifoBlock *block;
    s32 i;
    s32 j;

    block = D_00447808;
    for (i = 0; i < 3; i++) {
        for (j = 1; j >= 0; j--) {
            D_00457208[i][j] = 0;
        }
    }
    for (i = 0; i < 2000; i++) {
        block->handle = i;
        block->state = 0;
        block->prev = 0;
        block->next = 0;
        block->unk10 = 0;
        block->unk14 = 0;
        block->block = 0xFFFF;
        block->size = 0;
        block->unk1C = 0;
        block->closeCount = 0;
        block->lockCount = 0;
        func_00126BD0(block++, 0);
    }
    block = D_00457208[0][0];
    func_00126C60(block);
    block->unk14 = 0;
    block->unk10 = 0;
    block->block = 0;
    block->state = 1;
    block->size = D_00457228;
    func_00126BD0(block, 1);
    D_00457220 = block;
}

/* from work/b075/FIFO_CheckID.c */
/* Returns 1 when an allocated FIFO block owned by `id` exists (moving it to the end of the list when `touch` is 1), else -1. */
s32 FIFO_CheckID(s32 id, s32 touch)
{
    FifoBlock *block;

    if (id == -1) {
        return -1;
    }
    for (block = D_00457208[2][0]; block != 0; block = block->next) {
        if (block->id == id) {
            break;
        }
    }
    if (block == 0) {
        return -1;
    }
    if (touch == 1) {
        func_00126C60(block);
        func_00126BD0(block, 2);
    }
    return 1;
}

/* from work/b075/FIFO_KaihoKanoSize.c */
/* Returns the bytes held by blocks that are neither open nor locked (i.e. could be freed). */
s32 FIFO_KaihoKanoSize(void)
{
    FifoBlock *block;
    s32 total = 0;

    for (block = D_00457220; block != 0; block = (FifoBlock *)block->unk14) {
        if ((*(u32 *)&block->unk1C & 0xFFFF0000) == 0) {
            total += block->size;
        }
    }
    return total << 9;
}

/* from work/b075/FIFO_CloseSize.c */
/* Returns the bytes held by blocks that are open but not locked. */
s32 FIFO_CloseSize(void)
{
    FifoBlock *block;
    s32 total = 0;

    for (block = D_00457220; block != 0; block = (FifoBlock *)block->unk14) {
        if (block->closeCount != 0 && block->lockCount == 0) {
            total += block->size;
        }
    }
    return total << 9;
}

/* from work/b075/FIFO_LockSize.c */
/* Returns the bytes held by locked blocks. */
s32 FIFO_LockSize(void)
{
    FifoBlock *block;
    s32 total = 0;

    for (block = D_00457220; block != 0; block = (FifoBlock *)block->unk14) {
        if (block->lockCount != 0) {
            total += block->size;
        }
    }
    return total << 9;
}

/* from work/b075/nonmatching/FIFO_CheckLock.c */
/* Returns the id of the first locked block, or -1 when none is locked. */
s32 FIFO_CheckLock(void)
{
    FifoBlock *block;

    for (block = D_00457220; block != 0; block = (FifoBlock *)block->unk14) {
        if (block->lockCount != 0) {
            return block->id;
        }
    }
    return -1;
}

/* from work/b075/nonmatching/FIFO_CheckClose.c */
/* Returns the id of the first open block, or -1 when none is open. */
s32 FIFO_CheckClose(void)
{
    FifoBlock *block;

    for (block = D_00457220; block != 0; block = (FifoBlock *)block->unk14) {
        if (block->closeCount != 0) {
            return block->id;
        }
    }
    return -1;
}

/* from work/b075/FIFO_CheckIDClose.c */
/* Returns the open count of the allocated block owned by `id` (-1 when there is none). */
s32 FIFO_CheckIDClose(s32 id)
{
    FifoBlock *block;

    if (id < 0) {
        PS2_SysError2("FIFO_CheckIDClose : id[%d] error", id);
        return -1;
    }
    for (block = D_00457208[2][0]; block != 0; block = block->next) {
        if (block->id == id) {
            break;
        }
    }
    if (block == 0) {
        return -1;
    }
    return block->closeCount;
}

/* from work/b075/FIFO_CheckIDLock.c */
/* Returns the lock count of the allocated block owned by `id` (-1 when there is none). */
s32 FIFO_CheckIDLock(s32 id)
{
    FifoBlock *block;

    if (id < 0) {
        PS2_SysError2("FIFO_CheckIDLock :id[%d] error\n", id);
        return -1;
    }
    for (block = D_00457208[2][0]; block != 0; block = block->next) {
        if (block->id == id) {
            break;
        }
    }
    if (block == 0) {
        return -1;
    }
    return block->lockCount;
}

/* from work/b075/FIFO_GetSize.c */
/* Returns the size in bytes of the allocated block owned by `id` (0 when there is none). */
s32 FIFO_GetSize(s32 id)
{
    FifoBlock *block;

    for (block = D_00457208[2][0]; block != 0; block = block->next) {
        if (block->id == id) {
            return block->size << 9;
        }
    }
    return 0;
}

void func_00126BC8(void) {
}

/* from work/b076/func_00126BD0.c */
/* Appends a FIFO block to the tail of block list `list` and marks it with that list's state. */
void func_00126BD0(FifoBlock *block, u8 list)
{
    if (block == 0) {
        FIFO_ERROR(1040);
    }
    if (D_00457208[list][0] == 0) {
        D_00457208[list][0] = block;
    }
    block->prev = D_00457208[list][1];
    block->next = 0;
    if (D_00457208[list][1] != 0) {
        D_00457208[list][1]->next = block;
    }
    D_00457208[list][1] = block;
    block->state = list;
}

/* from work/b076/func_00126C60.c */
/* Unlinks a FIFO block from the block list of its current state. */
void func_00126C60(FifoBlock *block)
{
    if (block == 0) {
        FIFO_ERROR(1067);
        return;
    }
    if (D_00457208[block->state][0] == block) {
        D_00457208[block->state][0] = block->next;
    }
    if (D_00457208[block->state][1] == block) {
        D_00457208[block->state][1] = block->prev;
    }
    if (block->prev != 0) {
        block->prev->next = block->next;
    }
    if (block->next != 0) {
        block->next->prev = block->prev;
    }
    block->next = 0;
    block->prev = 0;
}

/* from work/b076/func_00126D18.c */
/* Returns the in-use FIFO block whose range of memory blocks contains `pos` (0 with an error if none). */
FifoBlock *func_00126D18(s32 pos)
{
    FifoBlock *block = D_00447808;
    s32 i;

    for (i = 0; i < 2000; i++, block++) {
        if (block->state != 0 && pos >= block->block && pos <= block->block + block->size - 1) {
            return block;
        }
    }
    FIFO_ERROR(1108);
    return 0;
}

/* from work/b076/func_00126DA0.c */
/* Merges every run of adjacent free FIFO blocks into one, returning the spare nodes to the unused list. */
void func_00126DA0(void)
{
    FifoBlock *block = D_00457220;
    FifoBlock *next;

    if (block->block != 0) {
        FIFO_ERROR(1123);
    }
    while (block->unk14 != 0) {
        if (block->state == 1) {
            next = block->unk14;
            if (next->state == block->state) {
                block->size += next->size;
                block->unk14 = next->unk14;
                if (block->unk14 == block) {
                    FIFO_ERROR(1133);
                }
                if (block->unk14 != 0) {
                    block->unk14->unk10 = block;
                }
                func_00126C60(next);
                func_00126BD0(next, 0);
            } else {
                block = next;
            }
        } else {
            block = block->unk14;
        }
    }
}

/* from work/b076/func_00126E98.c */
/* Counts the FIFO blocks in block list `list`. */
s32 func_00126E98(u8 list)
{
    FifoBlock *block;
    s32 count = 0;

    for (block = D_00457208[list][0]; block != 0; block = block->next) {
        count++;
    }
    return count;
}

/* from work/b076/func_00126ED8.c */
/* Returns the first in-use FIFO block that is neither locked nor closed (0 if none). */
FifoBlock *func_00126ED8(void)
{
    FifoBlock *block;

    for (block = D_00457208[2][0]; block != 0; block = block->next) {
        if (!FIFO_IS_HELD(block)) {
            return block;
        }
    }
    return 0;
}

/* from work/b076/func_00126F18.c */
/* Joins two address-adjacent FIFO blocks `a` and `b` (one of them free); the non-free one survives and is returned. */
FifoBlock *func_00126F18(FifoBlock *a, FifoBlock *b)
{
    if ((a->state != 0 && b->state != 0) || a->state == b->state) {
        FIFO_ERROR(1200);
    }
    if (a->state == 0) {
        b->block = a->block;
        b->size += a->size;
        b->unk10 = a->unk10;
        if (a->unk10 != 0) {
            a->unk10->unk14 = b;
        } else {
            D_00457220 = b;
        }
        a->unk10 = 0;
        a->unk14 = 0;
        return b;
    }
    a->size += b->size;
    a->unk14 = b->unk14;
    if (b->unk14 != 0) {
        b->unk14->unk10 = a;
    }
    b->unk10 = 0;
    b->unk14 = 0;
    return a;
}

/* from work/b076/func_00126FF8.c */
/* Returns whether FIFO block `block` lies inside the gap between `prev` (0 = start) and `next` (0 = end). */
s32 func_00126FF8(FifoBlock *block, FifoBlock *prev, FifoBlock *next)
{
    s32 start;
    s32 end;

    if (prev == 0) {
        start = 0;
    } else {
        start = prev->block + prev->size;
    }
    if (next == 0) {
        end = D_00457228;
    } else {
        end = next->block;
    }
    if (block->block < start) {
        return 0;
    }
    return block->block + block->size <= end;
}

/* from work/b076/func_00127050.c */
/* Frees every in-use, unheld FIFO block from the one after `from` (0 = start) up to `to`. */
void func_00127050(FifoBlock *from, FifoBlock *to)
{
    FifoBlock *block;

    if (from == 0) {
        block = func_00126D18(0);
    } else {
        block = from->unk14;
    }
    while (block != to) {
        if (block == 0) {
            FIFO_ERROR(1272);
        }
        if (block->state == 2 && !FIFO_IS_HELD(block)) {
            func_00126C60(block);
            func_00126BD0(block, 1);
        }
        block = block->unk14;
    }
}

/* from work/b076/func_00127118.c */
/* Returns the number of memory blocks in the gap between `prev` (0 = start) and `next` (0 = end). */
s32 func_00127118(FifoBlock *prev, FifoBlock *next)
{
    s32 start;
    s32 end;

    if (prev == 0) {
        start = 0;
    } else {
        start = prev->block + prev->size;
    }
    if (next == 0) {
        end = D_00457228;
    } else {
        end = next->block;
    }
    return end - start;
}

/* from work/b076/func_00127148.c */
/* Returns the smallest closed, unlocked in-use FIFO block after `from` (0 = start) up to `to`. */
FifoBlock *func_00127148(FifoBlock *from, FifoBlock *to)
{
    FifoBlock *block;
    FifoBlock *best;

    if (from == 0) {
        block = func_00126D18(0);
    } else {
        block = from->unk14;
    }
    best = 0;
    for (; block != to; block = block->unk14) {
        if (block->state == 2 && block->lockCount == 0 && block->closeCount != 0) {
            if (best == 0 || best->size > block->size) {
                best = block;
            }
        }
    }
    return best;
}

/* from work/b076/func_001271E0.c */
/* Splits FIFO block `block` after `size` memory blocks; the rest goes into a free node taken from the unused list. */
void func_001271E0(FifoBlock *block, s32 size)
{
    FifoBlock *rest;
    FifoBlock *next;

    if (block->size != size) {
        if (block->size < size) {
            FIFO_ERROR(1353);
        }
        rest = D_00457208[0][0];
        if (rest == 0) {
            FIFO_ERROR(1358);
        }
        func_00126C60(rest);
        func_00126BD0(rest, 1);
        rest->block = block->block + size;
        rest->size = block->size - size;
        rest->unk10 = block;
        next = block->unk14;
        rest->unk14 = next;
        if (next != 0) {
            next->unk10 = rest;
        }
        block->size = size;
        block->unk14 = rest;
    }
}

/* from work/b077/func_001272A8.c */
/* Moves the contents of FIFO block `src` into the equally sized block `dst`, then frees `src`. */
void func_001272A8(FifoBlock *dst, FifoBlock *src)
{
    if (dst == src) {
        PS2_SysError2("%s %d\n", "d:/projects/GRPG/SYS/FIFO/lib_FIFO.c", 0x573);
    }
    if (dst->size != src->size) {
        PS2_SysError2("%s %d\n", "d:/projects/GRPG/SYS/FIFO/lib_FIFO.c", 0x576);
    }
    memmove(D_00457224 + (dst->block << 9), D_00457224 + (src->block << 9), src->size << 9);
    dst->id = src->id;
    dst->closeCount = src->closeCount;
    dst->lockCount = src->lockCount;
    func_00126C60(dst);
    func_00126BD0(dst, 2);
    func_00126C60(src);
    func_00126BD0(src, 1);
    src->closeCount = 0;
    src->id = 0xFFFF;
    src->lockCount = 0;
}

/* from work/b077/func_00127398.c */
/* Compacts FIFO memory after `cur` up to `end`: slides blocks together and merges the free ones; returns the last block visited. */
FifoBlock *func_00127398(FifoBlock *end, FifoBlock *cur)
{
    FifoBlock *next;
    FifoBlock *prev;

    func_00127050(end, cur);
    func_00126DA0();
    if (cur == NULL) {
        cur = func_00126D18(D_00457228 - 1);
    } else {
        cur = cur->unk10;
    }
    if (cur == end) {
        return NULL;
    }
    if (cur == NULL) {
        return NULL;
    }
    while (cur->unk10 != end) {
        next = cur->unk10;
        if (next == NULL || next == end || cur == NULL || cur == end) {
            return cur;
        }
        if (*(u32 *)&cur->unk1C & 0xFFFF0000) {
            cur = next;
        } else {
            if (next->lockCount != 0) {
                PS2_SysError2("%s %d\n", "d:/projects/GRPG/SYS/FIFO/lib_FIFO.c", 0x5BF);
            }
            if (next->state == 0) {
                PS2_SysError2("%s %d\n", "d:/projects/GRPG/SYS/FIFO/lib_FIFO.c", 0x5C2);
            }
            if (next->closeCount != 0) {
                memmove(D_00457224 + ((next->block + cur->size) << 9), D_00457224 + (next->block << 9), next->size << 9);
                cur->block = next->block;
                next->block = cur->block + cur->size;
                prev = cur->unk14;
                cur->unk10 = next->unk10;
                cur->unk14 = next;
                next->unk14 = prev;
                next->unk10 = cur;
                if (cur->unk10 != NULL) {
                    cur->unk10->unk14 = cur;
                } else {
                    D_00457220 = cur;
                }
                if (next->unk14 != NULL) {
                    next->unk14->unk10 = next;
                }
            } else {
                func_00126C60(cur);
                func_00126BD0(cur, 0);
                func_00126F18(next, cur);
                cur = next;
            }
        }
    }
    return cur;
}

/* from work/b077/func_00127560.c */
/* Numbers the blocks of FIFO list 2 in order, walking from its tail back to its head. */
void func_00127560(void)
{
    FifoBlock *block;
    s16 order;

    block = D_00457208[2][1];
    order = 0;
    while (block != NULL) {
        block->unk1C = order++;
        block = block->prev;
    }
}

/* from work/b077/func_00127598.c */
/* Tries every allocation strategy for `size` units in the ranges [0, hi] and [lo, 0]; returns the block found or NULL. */
FifoBlock *func_00127598(s32 size, s32 hi, s32 lo)
{
    FifoRange range[2];
    FifoBlock *(*strategy[8])(s32 size, s32 lo, s32 hi) = {
        func_001276D8, func_00127788, func_00127800, func_001279A0,
        func_00127A50, func_00127C00, func_00127DD8, NULL,
    };
    FifoBlock *block;
    s32 i;
    s32 j;

    range[0].lo = 0;
    range[0].hi = hi;
    range[1].lo = lo;
    range[1].hi = 0;
    for (i = 0; i < 2; i++) {
        if (range[i].lo != range[i].hi) {
            for (j = 0; strategy[j] != NULL; j++) {
                block = strategy[j](size, range[i].lo, range[i].hi);
                if (block != NULL) {
                    return block;
                }
            }
        }
    }
    return NULL;
}

/* from work/b077/func_001276D8.c */
/* Best fit: the smallest block of list 1 in range [prev, next] that holds at least `size` units. */
FifoBlock *func_001276D8(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *block;
    FifoBlock *best;

    best = NULL;
    for (block = D_00457208[1][0]; block != NULL; block = block->next) {
        if (func_00126FF8(block, prev, next) == 1 && block->size >= size) {
            if (best == NULL) {
                best = block;
            }
            if (block->size < best->size) {
                best = block;
            }
        }
    }
    return best;
}

/* from work/b077/func_00127788.c */
/* Returns the head block of list 2 if it is in range [prev, next], holds `size` units and is neither closed nor locked. */
FifoBlock *func_00127788(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *block;

    block = D_00457208[2][0];
    if (block == NULL || func_00126FF8(block, prev, next) != 1) {
    fail:
        return NULL;
    }
    if (block->size < size || block->closeCount > 0 || block->lockCount > 0) {
        goto fail;
    }
    return block;
}

/* from work/b077/func_00127800.c */
/* Takes the head block of list 2 if, merged with its free neighbours in memory, it holds `size` units. */
FifoBlock *func_00127800(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *block;
    FifoBlock *neighbour[2];
    s32 total;
    s32 i;
    s32 result;

    block = D_00457208[2][0];
    if (block == NULL) {
        return NULL;
    }
    if (func_00126FF8(block, prev, next) != 1) {
        return NULL;
    }
    if (block->closeCount > 0 || block->lockCount > 0) {
        return NULL;
    }
    neighbour[0] = block->unk10;
    neighbour[1] = block->unk14;
    total = block->size;
    for (i = 0; i < 2; i++) {
        if (neighbour[i] != NULL) {
            result = func_00126FF8(neighbour[i], prev, next);
            if (result != 1) {
                neighbour[i] = NULL;
            } else if (neighbour[i]->state != result) {
                neighbour[i] = NULL;
            } else {
                total += neighbour[i]->size;
            }
        }
    }
    if (neighbour[0] == NULL && neighbour[1] == NULL) {
        return NULL;
    }
    if (total < size) {
        return NULL;
    }
    func_00126C60(block);
    func_00126BD0(block, 1);
    if (neighbour[0] != NULL) {
        func_00126C60(neighbour[0]);
        func_00126BD0(neighbour[0], 0);
        func_00126F18(neighbour[0], block);
    }
    if (neighbour[1] != NULL) {
        func_00126C60(neighbour[1]);
        func_00126BD0(neighbour[1], 0);
        func_00126F18(block, neighbour[1]);
    }
    return block;
}

/* from work/b077/func_001279A0.c */
/* First fit: the first block of list 2 in range [prev, next] that holds `size` units and is neither closed nor locked. */
FifoBlock *func_001279A0(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *block;

    block = D_00457208[2][0];
    while (block != NULL) {
        if (func_00126FF8(block, prev, next) == 1 && block->size >= size && block->closeCount <= 0 && block->lockCount <= 0) {
            return block;
        }
        block = block->next;
    }
    return block; /* NULL: the list ran out */
}

/* from work/b077/func_00127A50.c */
/* Takes the first block of list 2 that, merged with its free neighbours in memory, holds `size` units. */
FifoBlock *func_00127A50(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *block;
    FifoBlock *neighbour[2];
    s32 total;
    s32 i;
    s32 result;

    for (block = D_00457208[2][0]; block != NULL; block = block->next) {
        if (func_00126FF8(block, prev, next) != 1 || block->closeCount > 0 || block->lockCount > 0) {
            continue;
        }
        neighbour[0] = block->unk10;
        neighbour[1] = block->unk14;
        total = block->size;
        for (i = 0; i < 2; i++) {
            if (neighbour[i] != NULL) {
                result = func_00126FF8(neighbour[i], prev, next);
                if (result != 1) {
                    neighbour[i] = NULL;
                } else if (neighbour[i]->state != result) {
                    neighbour[i] = NULL;
                } else {
                    total += neighbour[i]->size;
                }
            }
        }
        if (neighbour[0] == NULL && neighbour[1] == NULL) {
            continue;
        }
        if (total < size) {
            continue;
        }
        func_00126C60(block);
        func_00126BD0(block, 1);
        if (neighbour[0] != NULL) {
            func_00126C60(neighbour[0]);
            func_00126BD0(neighbour[0], 0);
            func_00126F18(neighbour[0], block);
        }
        if (neighbour[1] != NULL) {
            func_00126C60(neighbour[1]);
            func_00126BD0(neighbour[1], 0);
            func_00126F18(block, neighbour[1]);
        }
        return block;
    }
    return NULL;
}

/* from work/b078/func_00127C00.c */
/* Grows a free-able block of list 2 in the gap [prev, next] by merging it with an address neighbour so it holds `size` units. */
FifoBlock *func_00127C00(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *block;
    FifoBlock *nb[2];
    s32 i;

    func_00127560();
    for (block = D_00457208[2][0]; block != NULL; block = block->next) {
        if (func_00126FF8(block, prev, next) != 1 || block->closeCount > 0 || block->lockCount > 0) {
            continue;
        }
        nb[0] = block->unk10;
        nb[1] = block->unk14;
        for (i = 0; i < 2; i++) {
            if (nb[i] != NULL
                && (func_00126FF8(nb[i], prev, next) != 1 || nb[i]->closeCount > 0 || nb[i]->lockCount > 0
                    || nb[i]->size + block->size < size)) {
                nb[i] = NULL;
            }
        }
        if (nb[0] == NULL && nb[1] == NULL) {
            continue;
        }
        if (nb[0] != NULL && nb[1] != NULL) {
            if ((s16)nb[0]->unk1C > (s16)nb[1]->unk1C) {
                nb[1] = NULL;
            } else {
                nb[0] = NULL;
            }
        }
        func_00126C60(block);
        func_00126BD0(block, 1);
        if (nb[0] != NULL) {
            func_00126C60(nb[0]);
            func_00126BD0(nb[0], 0);
            func_00126F18(nb[0], block);
        } else {
            func_00126C60(nb[1]);
            func_00126BD0(nb[1], 0);
            func_00126F18(block, nb[1]);
        }
        return block;
    }
    return NULL;
}

/* from work/b078/func_00127DD8.c */
/* Finds a gap between held blocks in [prev, next] big enough for `size`, frees the unheld blocks of list 2 inside it and retries the best-fit allocation. */
FifoBlock *func_00127DD8(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *gap[2];
    FifoBlock *block;

    gap[0] = prev;
    if (prev == NULL) {
        gap[1] = func_00126D18(0);
    } else {
        gap[1] = prev->unk14;
    }
    for (;;) {
        while (gap[1] != next && !(gap[1]->state == 2 && (gap[1]->closeCount > 0 || gap[1]->lockCount > 0))) {
            gap[1] = gap[1]->unk14;
        }
        if (func_00127118(gap[0], gap[1]) >= size) {
            break;
        }
        if (gap[1] == next) {
            return NULL;
        }
        if (gap[1]->unk14 == next) {
            return NULL;
        }
        gap[0] = gap[1];
        gap[1] = gap[1]->unk14;
    }
    for (;;) {
        block = D_00457208[2][0];
        while (block != NULL && (func_00126FF8(block, gap[0], gap[1]) != 1 || FIFO_IS_HELD(block))) {
            block = block->next;
        }
        if (block == NULL) {
            break;
        }
        func_00126C60(block);
        func_00126BD0(block, 1);
        func_00126DA0();
        block = func_001276D8(size, prev, next);
        if (block != NULL) {
            return block;
        }
    }
    return NULL;
}

/* from work/b078/func_00127F60.c */
/* Compacts gaps between locked blocks in [prev, next] by moving their used blocks around until a best-fit allocation of `size` succeeds. */
FifoBlock *func_00127F60(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *gap[2];
    FifoBlock *src;
    FifoBlock *dst;
    FifoBlock *result;

    if (prev == NULL) {
        gap[1] = func_00126D18(0);
    } else {
        gap[1] = prev->unk14;
    }
    if (gap[1] == NULL) {
        return NULL;
    }
    gap[0] = prev;
    do {
        while (gap[1] != next && func_00126FF8(gap[1], prev, next) == 1
               && !(gap[1]->state == 2 && gap[1]->lockCount > 0)) {
            gap[1] = gap[1]->unk14;
        }
        if (func_00127118(gap[0], gap[1]) >= size) {
            while ((src = func_00127148(gap[0], gap[1])) != NULL) {
                dst = func_00127598(src->size, (s32)gap[0], (s32)gap[1]);
                if (dst != NULL) {
                    if (dst->state != 1) {
                        func_00126C60(dst);
                        func_00126BD0(dst, 1);
                    }
                    func_001271E0(dst, src->size);
                    func_001272A8(dst, src);
                    func_00127398(gap[0], gap[1]);
                    result = func_001276D8(size, gap[0], gap[1]);
                    if (result != NULL) {
                        return result;
                    }
                } else {
                    break;
                }
            }
            func_00127398(gap[0], gap[1]);
            result = func_001276D8(size, gap[0], gap[1]);
            if (result != NULL) {
                return result;
            }
        }
        gap[0] = gap[1];
        if (gap[1] == next) {
            return NULL;
        }
        if (gap[1]->unk14 == next) {
            return NULL;
        }
        gap[1] = gap[1]->unk14;
    } while (gap[1] != next);
    return NULL;
}

/* from work/b078/MOVIE_InitSystem.c */
/* Initializes the Sofdec player library and clears the four movie slots. */
void MOVIE_InitSystem(void)
{
    MovieSfdFxPrm prm;
    MovieSlot *slot;
    s32 i;

    memset(&prm, 0, sizeof(prm));
    prm.fps = 59.94f;
    prm.unk4 = 1;
    prm.unk8 = 1;
    prm.unkC = 0;
    mwPlyInitSfdFx(&prm);
    for (i = 3, slot = D_004EF680; i >= 0; i--, slot++) {
        slot->stat = 0;
        slot->active = 0;
        slot->format = 0;
        slot->flags = 0;
        slot->ply = 0;
        slot->x = 0.0f;
        slot->y = 0.0f;
        slot->z = 0.0f;
        slot->id = 0;
    }
}

/* from work/b078/MOVIE_Main.c */
/* Per-frame update of the four movie slots: copies decoded frames to their textures and tears down finished movies. */
void MOVIE_Main(void)
{
    MovieFrame frame;
    MovieSlot *slot;
    B3dDmaData *dma;
    s32 i;
    s8 stat;

    for (i = 0, slot = D_004EF680; i < 4; i++, slot++) {
        if (slot->active != 1) {
            continue;
        }
        mwPlyGetCurFrm(slot->ply, &frame);
        dma = B3D_GetDmaData(slot->id);
        if (frame.buffer != 0 && (func_001292F0(&frame) == 0 || func_00129300() != 0)) {
            if (frame.type == 1) {
                mwPlyFxCnvFrmMbARGB8888(slot->ply, &frame, slot->buffer);
            } else {
                switch (slot->format) {
                case 0x21:
                    mwPlyFxCnvFrmMbARGB8888(slot->ply, &frame, frame.buffer);
                    func_00129098(slot->buffer, frame.buffer, frame.width * frame.height * 4);
                    break;
                case 0x11:
                default:
                    func_00129098(slot->buffer, frame.buffer, frame.width * frame.height * 4);
                    break;
                }
            }
            *(s32 *)((u8 *)dma + 0x20) = slot->buffer;
            if (!(slot->flags & 1)) {
                slot->flags |= 1;
            }
            mwPlyRelCurFrm(slot->ply);
        } else {
            *(s32 *)((u8 *)dma + 0x20) = 0;
        }
        if ((slot->flags & 0x11) == 0x11) {
            B3D_Get2DDrawPrim(slot->id + 0x23A)->unk8 |= 1;
        }
        slot->stat = stat = mwPlyGetStat(slot->ply);
        if (stat == 3 || ((slot->flags & 2) && stat == 0)) {
            mwPlyDestroy(slot->ply);
            B3D_UnLinkDmaData(slot->id);
            if (slot->flags & 0x10) {
                if (B3D_GetTexture(slot->id + 0x40)->locked == 1) {
                    B3D_UnlockTexture(slot->id + 0x40);
                }
                B3D_DelTexture(slot->id + 0x40);
                B3D_UnLink2DDrawPrim(slot->id + 0x23A);
            }
            FIFO_UnLockMemory(slot->fifo);
            FIFO_OpenMemory(slot->fifo);
            FIFO_FreeMemory(slot->fifo);
            slot->active = 0;
            stat = 3;
            slot->stat = stat;
        }
    }
}

/* from work/b079/MOVIE_PlayStart.c */
/* Finds a free movie slot, creates a Sofdec player streaming from AFS and sets up its texture, DMA packet and optional 2D sprite. */
s32 MOVIE_PlayStart(s32 fileId, s32 noSprite, s32 loop, MovieParam *param)
{
    MovieCreatePrm prm;
    u8 ptId;
    MovieSlot *slot;
    MovieDmaData *dma;
    MovieDrawPrim *prim;
    MovieDmaFrame *frame;
    s32 i;
    s32 no;
    s32 size;
    u16 height;

    slot = D_004EF680;
    for (i = 0; i < 4; i++, slot++) {
        if (slot->stat == 0 || slot->stat == 3) {
            break;
        }
    }
    if (i == 4) {
        PS2_SysError3(D_003B6FB0, 0, 0, 0, 0);
    }
    no = i;
    height = param->height;
    if (param->format == 0x21) {
        height *= 2;
    }
    memset(&prm, 0, sizeof(prm));
    prm.format = param->format;
    prm.bitrate = param->bitrate;
    prm.maxBps = 6000000;
    prm.width = param->width;
    prm.height = height;
    prm.nfrmPoolWfr = 3;
    prm.maxStm = 2;
    prm.workSize = mwPlyCalcWorkCprmSfd(&prm);
    size = param->width * param->height * 4 + 0x100;
    slot->fifo = FIFO_GetMemory(no + 0xD822, prm.workSize + size);
    if (slot->fifo < 0) {
        PS2_SysError3(D_003B6FD0, 0, 0, 0, 0);
    }
    FIFO_LockMemory(slot->fifo);
    prm.work = (s32)FIFO_GetAddress(slot->fifo);
    if (param->format == 0x31 || param->format == 0x41) {
        prm.bufMode = 1;
    } else {
        prm.bufMode = 2;
    }
    slot->ply = mwPlyCreateSofdec(&prm);
    slot->stat = 1;
    slot->active = 1;
    slot->flags = 0;
    slot->format = param->format;
    slot->x = param->x;
    slot->y = param->y;
    slot->z = param->z;
    slot->id = i;
    slot->buffer = ((s32)FIFO_GetAddress(slot->fifo) + prm.workSize + 0x100) & 0xFFFFFF00;
    B3D_MakeNullTexture(0x20, param->width, param->height, 0, 0, slot->id + 0x40);
    B3D_GetTexture(slot->id + 0x40)->unk1 = -1;
    dma = (MovieDmaData *)B3D_GetDmaData(slot->id);
    dma->unk4 = 3;
    dma->unk14 = 0x102;
    dma->packet = &D_00457280[no * 0x26100];
    dma->callback = B3D_MakeMoviePacketCB;
    dma->flags |= 1;
    dma->unk10 = 0;
    frame = &dma->frame;
    dma->frame.texture = slot->id + 0x40;
    frame->u = 0;
    frame->v = 0;
    frame->width = param->width;
    frame->height = param->height;
    frame->buffer = 0;
    if (param->format == 0x21) {
        frame->swap = 1;
    } else {
        frame->swap = 0;
    }
    B3D_LinkDmaData(slot->id);
    DISC_GetPtId((u16 *)&fileId, &ptId);
    if (loop == 0) {
        mwPlyStartAfs(slot->ply, ptId, fileId);
    } else {
        mwPlyStartAfsLp(slot->ply, ptId, fileId);
        slot->flags |= 4;
    }
    if (noSprite == 0) {
        prim = (MovieDrawPrim *)B3D_Get2DDrawPrim(slot->id + 0x23A);
        if (param->blend == 0) {
            prim->unkD = 0;
        } else if (param->blend == 1) {
            prim->unkD = 1;
        } else {
            prim->unkD = 3;
        }
        prim->unkC = 3;
        prim->unk8 = 0x4108;
        prim->texture = slot->id + 0x40;
        prim->unkF = 3;
        prim->unkE = 0xFF;
        prim->u[3] = 0;
        prim->u[0] = 0;
        prim->u[1] = prim->u[2] = param->width;
        prim->v[1] = 0;
        prim->v[0] = 0;
        prim->v[2] = prim->v[3] = param->height;
        prim->x[0] = prim->x[3] = slot->x;
        prim->x[1] = prim->x[2] = prim->x[0] + param->width;
        prim->y[0] = prim->y[1] = slot->y;
        prim->y[2] = prim->y[3] = prim->y[0] + param->height;
        prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = slot->z;
        for (i = 0; i < 4; i++) {
            prim->color[i].r = 0xFF;
            prim->color[i].g = 0xFF;
            prim->color[i].b = 0xFF;
            prim->color[i].a = 0xFF;
        }
        B3D_Link2DDrawPrim(slot->id + 0x23A);
        slot->flags |= 0x10;
    }
    return no;
}

/* from work/b079/MOVIE_PlayStartSeamless.c */
/* Like MOVIE_PlayStart, but queues a list of AFS files for seamless playback (optionally looping the list). */
s32 MOVIE_PlayStartSeamless(u16 *fileIds, s32 count, s32 noSprite, s32 loop, MovieParam *param)
{
    u8 unused[0x50]; /* never referenced, but the original frame reserves it below prm */
    MovieCreatePrm prm;
    u16 fileId;
    s32 ptId;
    MovieSlot *slot;
    MovieDmaData *dma;
    MovieDrawPrim *prim;
    MovieDmaFrame *frame;
    s32 i;
    s32 no;
    s32 size;
    u16 height;

    slot = D_004EF680;
    for (i = 0; i < 4; i++, slot++) {
        if (slot->stat == 0 || slot->stat == 3) {
            break;
        }
    }
    if (i == 4) {
        PS2_SysError3(D_003B6FB0, 0, 0, 0, 0);
    }
    no = i;
    height = param->height;
    if (param->format == 0x21) {
        height *= 2;
    }
    memset(&prm, 0, sizeof(prm));
    prm.format = param->format;
    prm.bitrate = param->bitrate;
    prm.maxBps = 6000000;
    prm.width = param->width;
    prm.height = height;
    prm.nfrmPoolWfr = 3;
    prm.maxStm = 1;
    prm.workSize = mwPlyCalcWorkCprmSfd(&prm);
    size = param->width * param->height * 4 + 0x100;
    slot->fifo = FIFO_GetMemory(no + 0xD822, prm.workSize + size);
    if (slot->fifo < 0) {
        PS2_SysError3(D_003B6FD0, 0, 0, 0, 0);
    }
    FIFO_LockMemory(slot->fifo);
    prm.work = (s32)FIFO_GetAddress(slot->fifo);
    if (param->format == 0x31 || param->format == 0x41) {
        prm.bufMode = 1;
    } else {
        prm.bufMode = 2;
    }
    slot->ply = mwPlyCreateSofdec(&prm);
    slot->stat = 1;
    slot->active = 1;
    slot->flags = 0;
    slot->format = param->format;
    slot->x = param->x;
    slot->y = param->y;
    slot->z = param->z;
    slot->id = i;
    slot->buffer = ((s32)FIFO_GetAddress(slot->fifo) + prm.workSize + 0x100) & 0xFFFFFF00;
    B3D_MakeNullTexture(0x20, param->width, param->height, 0, 0, slot->id + 0x40);
    B3D_GetTexture(slot->id + 0x40)->unk1 = -1;
    dma = (MovieDmaData *)B3D_GetDmaData(slot->id);
    dma->unk4 = 3;
    dma->unk14 = 0x102;
    dma->callback = B3D_MakeMoviePacketCB;
    dma->packet = &D_00457280[no * 0x26100];
    dma->unk10 = 0;
    frame = &dma->frame;
    dma->frame.texture = slot->id + 0x40;
    frame->u = 0;
    frame->v = 0;
    frame->width = param->width;
    frame->height = param->height;
    frame->buffer = 0;
    if (param->format == 0x21) {
        frame->swap = 1;
    } else {
        frame->swap = 0;
    }
    B3D_LinkDmaData(slot->id);
    for (i = 0; i < count; i++) {
        fileId = fileIds[i * 2];
        DISC_GetPtId(&fileId, (u8 *)&ptId);
        mwPlyEntryAfs(slot->ply, ptId, fileId);
    }
    if (loop == 1) {
        mwPlySetSeamlessLp(slot->ply, 1);
        slot->flags |= 4;
    }
    mwPlyStartSeamless(slot->ply);
    slot->flags |= 8;
    if (noSprite == 0) {
        prim = (MovieDrawPrim *)B3D_Get2DDrawPrim(slot->id + 0x23A);
        if (param->blend == 0) {
            prim->unkD = 0;
        } else if (param->blend == 1) {
            prim->unkD = 1;
        } else {
            prim->unkD = 3;
        }
        prim->unkC = 3;
        prim->unk8 = 0x4108;
        prim->texture = slot->id + 0x40;
        prim->unkF = 3;
        prim->unkE = 0xFF;
        prim->x[0] = prim->x[3] = slot->x;
        prim->x[1] = prim->x[2] = prim->x[0] + param->width;
        prim->y[0] = prim->y[1] = slot->y;
        prim->y[2] = prim->y[3] = prim->y[0] + param->height;
        prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = slot->z;
        for (i = 0; i < 4; i++) {
            prim->color[i].r = 0xFF;
            prim->color[i].g = 0xFF;
            prim->color[i].b = 0xFF;
            prim->color[i].a = 0xFF;
        }
        B3D_Link2DDrawPrim(slot->id + 0x23A);
        slot->flags |= 0x10;
    }
    return no;
}

/* from work/b079/MOVIE_Pause.c */
/* Resumes a paused movie slot (pause == 0) or pauses a playing one (pause == 1). */
void MOVIE_Pause(s32 no, s32 pause)
{
    MovieSlot *slot = &D_004EF680[no];

    if (pause == 0 && slot->active == 2) {
        mwPlyPause(slot->ply, 0);
        slot->active = 1;
    } else if (pause == 1 && slot->active == 1) {
        mwPlyPause(slot->ply, 1);
        slot->active = 2;
    }
}

/* from work/b079/MOVIE_Stop.c */
/* Flags a movie slot as stopping and stops its Sofdec player. */
void MOVIE_Stop(s32 no)
{
    D_004EF680[no].flags |= 2;
    mwPlyStop(D_004EF680[no].ply);
}

/* from work/b080/MOVIE_StopAll.c */
/* Requests a stop on every active movie slot. */
void MOVIE_StopAll(void)
{
    MovieSlot *slot;
    s32 i;

    slot = D_004EF680;
    for (i = 3; i >= 0; i--, slot++) {
        if (slot->active == 1) {
            slot->flags |= 2;
            mwPlyStop(slot->ply);
        }
    }
}

/* from work/b080/MOVIE_GetStat.c */
/* Returns the playback status of a movie slot. */
u8 MOVIE_GetStat(u8 index)
{
    return D_004EF680[index].stat;
}

/* from work/b080/MOVIE_SetVolume.c */
/* Forwards to the Sofdec player: sets the output volume. */
void MOVIE_SetVolume(s32 index, s32 vol)
{
    mwPlySetOutVol(D_004EF680[index].ply, vol);
}

/* from work/b080/MOVIE_SetPanpot.c */
/* Forwards to the Sofdec player: sets the output pan. */
void MOVIE_SetPanpot(s32 index, s32 pan)
{
    mwPlySetOutPan(D_004EF680[index].ply, pan);
}

/* from work/b080/MOVIE_SetAudioSwitch.c */
/* Forwards to the Sofdec player: selects the audio channel. */
void MOVIE_SetAudioSwitch(s32 index, s32 sw)
{
    mwPlySetAudioSw(D_004EF680[index].ply, sw);
}

/* from work/b080/MOVIE_SetLimitTime.c */
/* Forwards to the Sofdec player: sets the playback time limit. */
void MOVIE_SetLimitTime(s32 index, s32 time)
{
    mwPlySetLimitTime(D_004EF680[index].ply, time);
}

/* from work/b080/MOVIE_SetSpeed.c */
/* Forwards to the Sofdec player: sets the playback speed. */
void MOVIE_SetSpeed(s32 index, s32 speed)
{
    mwPlySetSpeed(D_004EF680[index].ply, speed);
}

/* from work/b080/MOVIE_GetTextureHandle.c */
/* Returns the texture id used by the movie with the given base id. */
s32 MOVIE_GetTextureHandle(s32 id)
{
    return id + 0x40;
}

/* from work/b080/MOVIE_TermSystem.c */
/* Destroys every active movie, releases its texture/prim/FIFO memory and shuts down the Sofdec library. */
void MOVIE_TermSystem(void)
{
    MovieSlot *slot;
    s32 i;

    slot = D_004EF680;
    for (i = 3; i >= 0; i--, slot++) {
        if (slot->active == 1) {
            mwPlyDestroy(slot->ply);
            B3D_UnLinkDmaData(slot->id);
            if (slot->flags & 0x10) {
                B3D_UnlockTexture(slot->id + 0x40);
                B3D_DelTexture(slot->id + 0x40);
                B3D_UnLink2DDrawPrim(slot->id + 0x23A);
            }
            FIFO_UnLockMemory(slot->fifo);
            FIFO_OpenMemory(slot->fifo);
            FIFO_FreeMemory(slot->fifo);
        }
    }
    mwPlyFinishSfdFx();
}

/* from work/b080/MOVIE_VSyncWait.c */
/* Lets the Sofdec player run its idle processing for this vsync. */
void MOVIE_VSyncWait(void)
{
    mwPlySwitchToIdle();
}

INCLUDE_ASM("asm/nonmatchings/game", func_00129070);

/* from work/b080/func_00129098.c */
/* Copies size bytes from src to dst through scratchpad RAM, 16KB at a time, using the toSPR/fromSPR DMA channels. */
void func_00129098(s32 dst, s32 src, s32 size)
{
    u32 qwc;

    qwc = (u32)size >> 4;
    while (qwc > 0x400) {
        *(volatile u32 *)0x1000E020 = 0xFFFFFC00;
        *(volatile u32 *)0x1000E010 = 0x200;
        qwc -= 0x400;
        *(volatile s32 *)0x1000D410 = src;
        src += 0x4000;
        *(volatile u32 *)0x1000D420 = 0x400;
        *(volatile u32 *)0x1000D480 = 0x70000000;
        *(volatile u32 *)0x1000E020 |= 0x200;
        *(volatile u32 *)0x1000D400 = 0x101;
        func_00129070();
        *(volatile u32 *)0x1000E020 = 0xFFFFFC00;
        *(volatile u32 *)0x1000E010 = 0x100;
        *(volatile s32 *)0x1000D010 = dst;
        *(volatile u32 *)0x1000D020 = 0x400;
        *(volatile u32 *)0x1000D080 = 0x70000000;
        dst += 0x4000;
        *(volatile u32 *)0x1000E020 |= 0x100;
        *(volatile u32 *)0x1000D000 = 0x100;
        func_00129070();
    }
    *(volatile u32 *)0x1000E020 = 0xFFFFFC00;
    *(volatile u32 *)0x1000E010 = 0x200;
    *(volatile s32 *)0x1000D410 = src;
    *(volatile u32 *)0x1000D420 = qwc;
    *(volatile u32 *)0x1000D480 = 0x70000000;
    *(volatile u32 *)0x1000E020 |= 0x200;
    *(volatile u32 *)0x1000D400 = 0x101;
    func_00129070();
    *(volatile u32 *)0x1000E020 = 0xFFFFFC00;
    *(volatile u32 *)0x1000E010 = 0x100;
    *(volatile s32 *)0x1000D010 = dst;
    *(volatile u32 *)0x1000D020 = qwc;
    *(volatile u32 *)0x1000D080 = 0x70000000;
    *(volatile u32 *)0x1000E020 |= 0x100;
    *(volatile u32 *)0x1000D000 = 0x100;
    func_00129070();
}

/* from work/b081/func_001292F0.c */
/* Returns whether the header at data carries the 0x7512 magic. */
s32 func_001292F0(LdbChunkHeader *data)
{
    return data->magic == 0x7512;
}

/* from work/b081/func_00129300.c */
/* Returns 0 when the vsync value is 1 on an odd field, otherwise a nonzero value (1). */
s32 func_00129300(void)
{
    s32 vsync = SYS_GetVsyncVal();

    if (vsync == 1) {
        /* The original restores $ra twice: once in the delay slot of the "vsync != 1" branch and again
           after this block. gcc's delay-slot pass always merges the two (try_merge_delay_insns) unless
           something it cannot look through sits in this block; an empty asm statement is the only such
           thing that emits no code (about 125 plain C shapes were tried and all lose the second restore). */
        __asm__("");
        return g_oddeven == 0 ? vsync : 0;
    }
    return 1;
}

/* from work/b081/LDBN_TaskStart.c */
/* Registers the bone model loader task and resets its state. */
s32 LDBN_TaskStart(u16 priority)
{
    Task *task = SYS_RgstTask(func_001293F0, 4, priority);

    D_00286068 = task;
    ((LdbnState *)task->state)->step = 0;
    boneModelHandle = 0;
    return 1;
}

/* from work/b081/LDBN_TaskClose.c */
/* Deletes the bone model loader task. */
s32 LDBN_TaskClose(void)
{
    SYS_DelTask(D_00286068);
    return 1;
}

/* from work/b081/LDBN_SetBone.c */
/* Requests loading of a bone model and starts the loader. */
s32 LDBN_SetBone(s8 bone)
{
    LdbnState *state = (LdbnState *)D_00286068->state;

    state->step = 1;
    state->bone = bone;
    return 1;
}

/* from work/b081/LDBN_IsEnd.c */
/* Returns whether the bone model loader has finished. */
s32 LDBN_IsEnd(void)
{
    return ((LdbnState *)D_00286068->state)->bone == 2;
}

/* from work/b081/func_001293F0.c */
/* Bone model loader task: reads file 0x3D7, then registers it as a B3D model if requested. */
void func_001293F0(Task *task)
{
    LdbnState *state = (LdbnState *)task->state;
    u16 step = state->step;

    switch (step) {
    case 0:
        break;
    case 1:
        state->readId = _DISC_RegistReadFile(0x3D7, 4, 0xFFFFFFFF);
        if (state->readId >= 0) {
            state->step = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk(state->readId) == 1) {
            if (state->bone == 1) {
                B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(0x3D7))), -1, boneModelHandle);
            }
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x3D7)));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x3D7)));
            state->bone = step;
            state->step = 0;
        }
        break;
    }
}

/* from work/b081/LDBA_Init.c */
/* Clears the battle animation loader task pointer and flag. */
s32 LDBA_Init(void)
{
    D_0028606C = 0;
    D_00286070 = 0;
    return 1;
}

/* from work/b081/LDBA_TaskStart.c */
/* Registers the battle animation loader task and resets its state. */
s32 LDBA_TaskStart(u16 priority)
{
    Task *task = SYS_RgstTask(func_00129700, 3, priority);
    LdbaState *state;

    D_0028606C = task;
    state = (LdbaState *)task->state;
    state->readId = -1;
    state->request = 0;
    state->active = 0;
    return 1;
}

/* from work/b081/LDBA_TaskClose.c */
/* Deletes the battle animation loader task. */
s32 LDBA_TaskClose(void)
{
    SYS_DelTask(D_0028606C);
    D_0028606C = 0;
    return 1;
}

/* from work/b081/LDBA_SetBtlAnm.c */
/* Requests a battle animation load; ignored while a different request is pending. */
s32 LDBA_SetBtlAnm(u8 request)
{
    LdbaState *state = (LdbaState *)D_0028606C->state;

    if (state->active == 0) {
        state->request = request;
        state->active = 1;
    } else if (state->request != request && state->request == 0 && request == 1) {
        state->request = request;
    }
    return 1;
}

/* from work/b081/LDBA_LoadCancel.c */
/* Cancels a battle animation load, removing an already loaded animation. */
s32 LDBA_LoadCancel(void)
{
    LdbaState *state;

    if (D_0028606C == 0) {
        if (D_00286070 == 1) {
            LDBA_RemoveBtlAnm();
        }
    } else {
        state = (LdbaState *)D_0028606C->state;
        if (D_00286070 == 1) {
            LDBA_RemoveBtlAnm();
            state->request = 3;
        } else {
            state->request = 2;
        }
    }
    return 1;
}

/* from work/b082/LDBA_RemoveBtlAnm.c */
/* Deletes the battle animations (slots 3..24) loaded by the LDBA loader. */
s32 LDBA_RemoveBtlAnm(void)
{
    s32 id;

    if (D_00286070 != 1) {
        PS2_SysError3(D_003B8850, 0, 0, 0, 0);
    }
    for (id = 3; id < 25; id++) {
        B3D_DelAnimation(id);
    }
    D_00286070 = 0;
    return 1;
}

/* from work/b082/LDBA_IsEnd.c */
/* Returns whether the battle-animation load task has finished (request 3). */
s32 LDBA_IsEnd(void)
{
    return ((LdbLoadWork *)D_0028606C->state)->request == 3;
}

/* from work/b082/func_00129700.c */
/* Battle-animation load task: reads file 0x3E57 and registers its 22 animations (ids 3..24) on request 1. */
void func_00129700(Task *task)
{
    LdbLoadWork *work = (LdbLoadWork *)task->state;
    s32 i;

    switch (work->step) {
    case 0: /* idle */
        break;
    case 1:
        if (work->request == 1 && D_00286070 == 1) {
            work->step = 0;
            work->request = 3;
            break;
        }
        work->readId = _DISC_RegistReadFile(0x3E57, 4, 0xFFFFFFFF);
        if (work->readId >= 0) {
            work->step = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk(work->readId) == 1) {
            if (work->request == 1) {
                for (i = 0; i < 22; i++) {
                    B3D_SetAnimation(func_00129888(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(0x3E57))), i), i + 3);
                }
                D_00286070 = 1;
            } else {
                FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x3E57)));
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x3E57)));
            }
            work->step = 0;
            work->request = 3;
        } else if (work->request == 2) {
            if (DISC_ReadCancel(work->readId) == 1) {
                work->step = 3;
            }
        }
        break;
    case 3:
        if (DISC_CancelChk(work->readId) == 1) {
            work->request = 3;
            work->step = 0;
        }
        break;
    }
}

/* from work/b082/func_00129888.c */
/* Returns the address of entry index in a packed file (offset table at +0xC). */
void *func_00129888(u8 *pack, s32 index)
{
    return pack + ((s32 *)(pack + 0xC))[index];
}

/* from work/b082/LDBE_Init.c */
/* Clears the battle-effect loader state. */
s32 LDBE_Init(void)
{
    D_00286074 = 0;
    D_00286078 = 0;
    return 1;
}

/* from work/b082/LDBE_TaskStart.c */
/* Registers the battle-effect load task and resets its work. */
s32 LDBE_TaskStart(u16 priority)
{
    Task *task;
    LdbLoadWork *work;

    task = SYS_RgstTask(func_00129AD0, 3, priority);
    work = (LdbLoadWork *)task->state;
    D_00286074 = task;
    work->readId = -1;
    work->request = 0;
    work->step = 0;
    return 1;
}

/* from work/b082/LDBE_TaskClose.c */
/* Deletes the battle-effect load task. */
s32 LDBE_TaskClose(void)
{
    SYS_DelTask(D_00286074);
    D_00286074 = 0;
    return 1;
}

/* from work/b082/LDBE_SetBtlEff.c */
/* Requests a battle-effect load (mode) if idle, else updates the pending mode. */
s32 LDBE_SetBtlEff(u8 mode)
{
    LdbLoadWork *work = (LdbLoadWork *)D_00286074->state;

    if (work->step == 0) {
        work->request = mode;
        work->step = 1;
    } else if (work->request != mode) {
        work->request = mode;
    }
    return 1;
}

/* from work/b082/LDBE_LoadCancel.c */
/* Cancels the battle-effect load, freeing the loaded file if present. */
s32 LDBE_LoadCancel(void)
{
    LdbLoadWork *work;

    if (D_00286074 == 0) {
        if (D_00286078 == 1) {
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
            D_00286078 = 0;
        }
    } else {
        work = (LdbLoadWork *)D_00286074->state;
        if (D_00286078 == 1) {
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
            D_00286078 = 0;
            work->request = 3;
        } else {
            work->request = 2;
        }
    }
    return 1;
}

/* from work/b082/LDBE_OpenBtlEff.c */
/* Releases the loaded battle-effect file's FIFO memory. */
s32 LDBE_OpenBtlEff(void)
{
    if (D_00286078 == 1) {
        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
        D_00286078 = 0;
    }
    return 1;
}

/* from work/b082/LDBE_IsEnd.c */
/* Returns whether the battle-effect load task has finished (request 3). */
s32 LDBE_IsEnd(void)
{
    return ((LdbLoadWork *)D_00286074->state)->request == 3;
}

/* from work/b082/func_00129AD0.c */
/* Battle-effect load task: reads file 0x412C, keeps or frees it per the request, handles cancel. */
void func_00129AD0(Task *task)
{
    LdbLoadWork *work = (LdbLoadWork *)task->state;

    switch (work->step) {
    case 0: /* idle */
        break;
    case 1:
        work->readId = _DISC_RegistReadFile(0x412C, 4, 0xFFFFFFFF);
        if (work->readId >= 0) {
            work->step = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk(work->readId) == 1) {
            if (work->request == 1) {
                D_00286078 = 1;
            } else {
                FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
            }
            work->step = 0;
            work->request = 3;
        } else if (work->request == 2) {
            if (DISC_ReadCancel(work->readId) == 1) {
                work->step = 3;
            }
        }
        break;
    case 3:
        if (DISC_CancelChk(work->readId) == 1) {
            work->request = 3;
            work->step = 0;
        }
        break;
    }
}

/* from work/b083/func_00129C00.c */
/* Returns a pointer into a packed data block from the offset table stored at +0xC. */
u8 *func_00129C00(u8 *block, s32 index)
{
    return block + ((s32 *)(block + 0xC))[index];
}

/* from work/b083/nonmatching/LDMS_Init.c */
/* Clears the three LDMS loader slots and their per-slot flags. */
s32 LDMS_Init(void)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 3; i++) {
        D_004EFB00[i].unk0 = 0;
        D_004EF788[i] = 0;
        D_004EFAF8[i] = 0;
        D_004EF790[i].unk0 = 0;
        D_004EF790[i].unk1 = 0xFF;
        D_004EFB00[i].unk1 = 0;
        D_004EFB08[i] = 1;
        for (j = 0; j < 16; j++) {
            D_004EF790[i].unk62[j] = 0;
            D_004EF790[i].unk72[j] = -1;
            for (k = 0; k < 3; k++) {
                D_004EF790[i].unk2[k][j] = 0xFFFF;
            }
            D_004EF790[i].unkE2[j] = 0;
            D_004EF790[i].unk112[j] = -1;
            D_004EF790[i].unkF2[j] = -1;
            for (k = 0; k < 3; k++) {
                D_004EF790[i].unk82[k][j] = 0xFFFF;
            }
        }
    }
    return 1;
}

/* from work/b083/LDMS_TaskStart.c */
/* Registers the LDMS task and resets its three loader slots. */
s32 LDMS_TaskStart(u16 priority)
{
    Task *task;
    LdmsTaskState *state;
    s32 i;

    task = SYS_RgstTask(func_0012BED0, 0x16, priority);
    state = (LdmsTaskState *)task->state;
    D_00287BCC = task;
    for (i = 0; i < 3; i++) {
        state->mode[i] = 0;
        state->unk6[i] = 0xFFFF;
        state->unkC[i] = 0;
        state->unkF[i] = 2;
    }
    return 1;
}

/* from work/b083/LDMS_TaskClose.c */
/* Requests all three loader slots of the LDMS task to close. */
s32 LDMS_TaskClose(void)
{
    LdmsTaskState *state = (LdmsTaskState *)D_00287BCC->state;

    state->mode[2] = 2;
    state->mode[1] = 2;
    state->mode[0] = 2;
    return 1;
}

/* from work/b084/LDMS_SetModel.c */
/* Sets up loader slot `no` with the part, weapon and sub-part models of unit/MS/enemy `modelId` and queues the load. */
s32 LDMS_SetModel(u8 no, u16 modelId, u8 mode, u8 flags)
{
    u8 idx;
    u32 kind;
    s32 bestLevel;
    u16 noPart;
    LdmsUnitModel *unit;
    LdmsSlot *slot;
    s32 ret;
    LdmsSetTaskState *state;
    LdmsEnemyModel *enemy;
    LdmsMsModel *ms;
    LdmsEquipInfo *equip;
    u8 *cloned;
    u32 type;
    s32 i;
    s32 fifo;
    u32 col;
    s32 handle;
    u16 ofs;
    u32 cur;
    LdmsWeaponInfo *weapon;

    idx = (u8)(no - 1);
    bestLevel = -1;
    ret = 0;
    if (modelId < 6) {
        unit = (LdmsUnitModel *)0x01FDEDA8 + (&LDMS_GetFixedData()->chara[0])[LDMS_GetFixedData()->charaNo[modelId]].msNo;
    } else if (modelId < 0x1A) {
        unit = (LdmsUnitModel *)0x01FDEAC0 + modelId;
    } else if (modelId < 0x47) {
        ms = (LdmsMsModel *)0x01FDD488 + modelId;
    } else {
        enemy = (LdmsEnemyModel *)0x01FF6F2C + modelId;
        if (enemy->parts[5] != 0xFFFF && enemy->parts[4] != 0xFFFF && enemy->parts[3] != 0xFFFF) {
            kind = 0;
        } else if (D_002874D8[enemy->parts[0] - 0x10C] != 0xFF) {
            ret = 0;
            kind = 1;
        } else {
            kind = 2;
            ret = 1;
        }
    }

    slot = &D_004EF790[idx];
    state = (LdmsSetTaskState *)D_00287BCC->state;
    if (mode == 0 && state->loadMode[idx] == 1) {
        return -1;
    }

    if (mode == 1) {
        noPart = 0xFFFF;
        if (D_004EF788[idx] == mode) {
            LDMS_RemoveModel(no, 7);
        }
        for (i = 0; i < 16; i++) {
            if (slot->unk62[i] != 1 && slot->unk2[1][i] != noPart) {
                if (i < 6) {
                    fifo = DISC_GetFifoId(D_00286080[slot->unk2[1][i]].fileId);
                } else if (i < 12) {
                    fifo = DISC_GetFifoId(D_00286878[slot->unk2[1][i] - 0x19C].fileId);
                } else {
                    fifo = DISC_GetFifoId(D_00286780[slot->unk2[1][i] - 0x15F].fileId);
                }
                if (FIFO_CheckID(fifo, 0) == 1) {
                    handle = FIFO_GetHandle(fifo);
                    FIFO_UnLockMemory(handle);
                    FIFO_OpenMemory(handle);
                }
                slot->unk2[1][i] = 0xFFFF;
            }
            if (slot->unkE2[i] != 1 && slot->unk82[1][i] != 0xFFFF) {
                fifo = DISC_GetFifoId(slot->unk82[1][i]);
                if (FIFO_CheckID(fifo, 0) == 1) {
                    FIFO_UnLockMemory(FIFO_GetHandle(fifo));
                    FIFO_OpenMemory(FIFO_GetHandle(fifo));
                }
                slot->unk82[1][i] = 0xFFFF;
            }
        }
    }

    if (modelId < 0x1A) {
        if (flags & 1) {
            cloned = &D_004EF788[idx];
            if (*cloned == 0 && mode == 1) {
                B3D_CloneModel(boneModelHandle, no);
                *cloned = mode;
            }
            slot->unk2[2][0] = unit->parts[0];
            slot->unk82[2][0] = D_00286080[unit->parts[0]].txdFileId + unit->partCol[0];
            slot->unk2[2][1] = unit->parts[5];
            slot->unk82[2][1] = D_00286080[unit->parts[5]].txdFileId + unit->partCol[5];
            slot->unk2[2][2] = unit->parts[4];
            slot->unk82[2][2] = D_00286080[unit->parts[4]].txdFileId + unit->partCol[4];
            slot->unk2[2][3] = unit->parts[3];
            slot->unk82[2][3] = D_00286080[unit->parts[3]].txdFileId + unit->partCol[3];
            if (unit->parts[2] != 0xFFFF) {
                slot->unk2[2][4] = unit->parts[2];
                slot->unk82[2][4] = D_00286080[unit->parts[2]].txdFileId + unit->partCol[2];
            } else if (slot->unk2[0][4] != 0xFFFF && mode == 1) {
                slot->unk2[2][4] = 0xFFFE;
            }
            if (unit->parts[1] != 0xFFFF) {
                slot->unk2[2][5] = unit->parts[1];
                slot->unk82[2][5] = D_00286080[unit->parts[1]].txdFileId + unit->partCol[1];
            } else if (slot->unk2[0][5] != 0xFFFF && mode == 1) {
                slot->unk2[2][5] = 0xFFFE;
            }
        }
        for (i = 0; i < 4; i++) {
            if (unit->weapons[i] == 0xFFFF) {
                continue;
            }
            if (flags & 2) {
                if (D_00286780[unit->weapons[i] - 0x15F].fileId != -1) {
                    weapon = &LDMS_FIXED->weapon[(&LDMS_GetFixedData()->item[0])[unit->weapons[i]].infoNo];
                    type = weapon->type;
                    col = (type != 8 && type != 10) ? unit->weaponCol[0] : unit->weaponCol[1];
                    slot->unk2[2][12 + i] = unit->weapons[i];
                    slot->unk82[2][12 + i] = D_00286780[unit->weapons[i] - 0x15F].txdFileId + col;
                }
            } else if (slot->unk2[0][12 + i] != 0xFFFF && mode == 1) {
                slot->unk2[2][12 + i] = 0xFFFE;
            }
        }
        if (flags & 0x20) {
            for (i = 0; i < 6; i++) {
                if (unit->sub[i].id != 0xFFFF && unit->sub[i].kind == 1) {
                    flags |= 0x10;
                    slot->unk0 &= ~2;
                    break;
                }
            }
            if (i == 6) {
                slot->unk0 |= 2;
            }
        } else {
            slot->unk0 &= ~2;
        }
        for (i = 0; i < 6; i++) {
            if (unit->sub[i].id == 0xFFFF || unit->sub[i].kind == 5) {
                continue;
            }
            if (flags & 4) {
                ofs = 0;
                col = 0;
                switch (unit->sub[i].kind) {
                case 0:
                    if (slot->unk0 & 2) {
                        s16 subFile = D_00286878[unit->sub[i].id - 0x19C].fileId;
                        if (subFile == -1 || subFile == 0x3E53) {
                            continue;
                        }
                        slot->unk1 = i;
                        break;
                    }
                    if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                        slot->unk2[2][6 + i] = 0xFFFE;
                    }
                    continue;
                case 1:
                    if (flags & 0x10) {
                        equip = &LDMS_FIXED->equip[(&LDMS_GetFixedData()->item[0])[unit->sub[i].id].infoNo];
                        if (bestLevel < (s16)equip->level) {
                            if (slot->unk1 != 0xFF) {
                                cur = slot->unk2[0][6 + slot->unk1];
                                if (cur != 0xFFFF) {
                                    slot->unk2[2][6 + slot->unk1] = 0xFFFE;
                                } else {
                                    slot->unk2[2][6 + slot->unk1] = cur;
                                    slot->unk82[2][6 + slot->unk1] = cur;
                                }
                            }
                            bestLevel = (s16)equip->level;
                            slot->unk1 = i;
                            slot->unk0 |= 1;
                            break;
                        }
                        continue;
                    }
                    if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                        slot->unk2[2][6 + i] = 0xFFFE;
                    }
                    continue;
                case 2:
                    col = unit->subCol[0];
                    break;
                case 3:
                    if ((u8)(LDMS_GetFixedData()->equip[(&LDMS_GetFixedData()->item[0])[unit->sub[i].id].infoNo].type - 0x1F) < 4) {
                        if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                            slot->unk2[2][6 + i] = 0xFFFE;
                        }
                        continue;
                    }
                    col = unit->subCol[1];
                    break;
                case 4:
                    if ((u8)(LDMS_GetFixedData()->equip[(&LDMS_GetFixedData()->item[0])[unit->sub[i].id].infoNo].type - 0x1F) < 4) {
                        if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                            slot->unk2[2][6 + i] = 0xFFFE;
                        }
                        continue;
                    }
                    ofs = (unit->sub[i].id < 0x1B3) ? 0 : 0x1A1;
                    col = unit->subCol[2];
                    break;
                }
                slot->unk2[2][6 + i] = unit->sub[i].id + ofs;
                slot->unk82[2][6 + i] = D_00286878[unit->sub[i].id + ofs - 0x19C].txdFileId + col;
            } else if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                slot->unk2[2][6 + i] = 0xFFFE;
            }
        }
    } else if (modelId < 0x47) {
        if (flags & 1) {
            cloned = &D_004EF788[idx];
            if (*cloned == 0 && mode == 1) {
                B3D_CloneModel(boneModelHandle, no);
                *cloned = mode;
            }
            slot->unk2[2][0] = ms->parts[0];
            slot->unk82[2][0] = D_00286080[ms->parts[0]].txdFileId + ms->partCol[0];
            if (ms->parts[5] != 0xFFFF) {
                slot->unk2[2][1] = ms->parts[5];
                slot->unk82[2][1] = D_00286080[ms->parts[5]].txdFileId + ms->partCol[5];
            } else if (slot->unk2[0][1] != 0xFFFF && mode == 1) {
                slot->unk2[2][1] = 0xFFFE;
            }
            if (ms->parts[4] != 0xFFFF) {
                slot->unk2[2][2] = ms->parts[4];
                slot->unk82[2][2] = D_00286080[ms->parts[4]].txdFileId + ms->partCol[4];
            } else if (slot->unk2[0][2] != 0xFFFF && mode == 1) {
                slot->unk2[2][2] = 0xFFFE;
            }
            if (ms->parts[3] != 0xFFFF) {
                slot->unk2[2][3] = ms->parts[3];
                slot->unk82[2][3] = D_00286080[ms->parts[3]].txdFileId + ms->partCol[3];
            } else if (slot->unk2[0][3] != 0xFFFF && mode == 1) {
                slot->unk2[2][3] = 0xFFFE;
            }
            if (ms->parts[2] != 0xFFFF) {
                slot->unk2[2][4] = ms->parts[2];
                slot->unk82[2][4] = D_00286080[ms->parts[2]].txdFileId + ms->partCol[2];
            } else if (slot->unk2[0][4] != 0xFFFF && mode == 1) {
                slot->unk2[2][4] = 0xFFFE;
            }
            if (ms->parts[1] != 0xFFFF) {
                slot->unk2[2][5] = ms->parts[1];
                slot->unk82[2][5] = D_00286080[ms->parts[1]].txdFileId + ms->partCol[1];
            } else if (slot->unk2[0][5] != 0xFFFF && mode == 1) {
                slot->unk2[2][5] = 0xFFFE;
            }
        }
        for (i = 0; i < 4; i++) {
            if (ms->weapons[i] == 0xFFFF) {
                continue;
            }
            if (flags & 2) {
                if (D_00286780[ms->weapons[i] - 0x15F].fileId != -1) {
                    weapon = &LDMS_FIXED->weapon[(&LDMS_GetFixedData()->item[0])[ms->weapons[i]].infoNo];
                    type = weapon->type;
                    col = (type != 8 && type != 10) ? ms->weaponCol[0] : ms->weaponCol[1];
                    slot->unk2[2][12 + i] = ms->weapons[i];
                    slot->unk82[2][12 + i] = D_00286780[ms->weapons[i] - 0x15F].txdFileId + col;
                }
            } else if (slot->unk2[0][12 + i] != 0xFFFF && mode == 1) {
                slot->unk2[2][12 + i] = 0xFFFE;
            }
        }
    } else {
        if (flags & 1) {
            cloned = &D_004EF788[idx];
            if (*cloned == 0 && mode == 1 && kind != 2) {
                B3D_CloneModel(boneModelHandle, no);
                *cloned = mode;
            }
            slot->unk2[2][0] = enemy->parts[0];
            slot->unk82[2][0] = D_00286080[enemy->parts[0]].txdFileId + enemy->partCol[0];
            if (enemy->parts[5] != 0xFFFF) {
                slot->unk2[2][1] = enemy->parts[5];
                slot->unk82[2][1] = D_00286080[enemy->parts[5]].txdFileId + enemy->partCol[5];
            } else if (slot->unk2[0][1] != 0xFFFF && mode == 1) {
                slot->unk2[2][1] = 0xFFFE;
            }
            if (enemy->parts[4] != 0xFFFF) {
                slot->unk2[2][2] = enemy->parts[4];
                slot->unk82[2][2] = D_00286080[enemy->parts[4]].txdFileId + enemy->partCol[4];
            } else if (slot->unk2[0][2] != 0xFFFF && mode == 1) {
                slot->unk2[2][2] = 0xFFFE;
            }
            if (enemy->parts[3] != 0xFFFF) {
                slot->unk2[2][3] = enemy->parts[3];
                slot->unk82[2][3] = D_00286080[enemy->parts[3]].txdFileId + enemy->partCol[3];
            } else if (slot->unk2[0][3] != 0xFFFF && mode == 1) {
                slot->unk2[2][3] = 0xFFFE;
            }
            if (enemy->parts[2] != 0xFFFF) {
                slot->unk2[2][4] = enemy->parts[2];
                slot->unk82[2][4] = D_00286080[enemy->parts[2]].txdFileId + enemy->partCol[2];
            } else if (slot->unk2[0][4] != 0xFFFF && mode == 1) {
                slot->unk2[2][4] = 0xFFFE;
            }
            if (enemy->parts[1] != 0xFFFF) {
                slot->unk2[2][5] = enemy->parts[1];
                slot->unk82[2][5] = D_00286080[enemy->parts[1]].txdFileId + enemy->partCol[1];
            } else if (slot->unk2[0][5] != 0xFFFF && mode == 1) {
                slot->unk2[2][5] = 0xFFFE;
            }
        }
        if (kind == 0) {
            for (i = 0; i < 4; i++) {
                if (enemy->weapons[i] == 0xFFFF) {
                    continue;
                }
                if (flags & 2) {
                    if (D_00286780[enemy->weapons[i] - 0x15F].fileId != -1) {
                        weapon = &LDMS_FIXED->weapon[(&LDMS_GetFixedData()->item[0])[enemy->weapons[i]].infoNo];
                        type = weapon->type;
                        col = (type != 8 && type != 10) ? enemy->weaponCol[0] : enemy->weaponCol[1];
                        slot->unk2[2][12 + i] = enemy->weapons[i];
                        slot->unk82[2][12 + i] = D_00286780[enemy->weapons[i] - 0x15F].txdFileId + col;
                    }
                } else if (slot->unk2[0][12 + i] != 0xFFFF && mode == 1) {
                    slot->unk2[2][12 + i] = 0xFFFE;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (slot->unk2[0][12 + i] != 0xFFFF && mode == 1) {
                    slot->unk2[2][12 + i] = 0xFFFE;
                }
            }
        }
        if (kind < 2) {
            if (flags & 0x20) {
                for (i = 0; i < 6; i++) {
                    if (enemy->sub[i].id != 0xFFFF && enemy->sub[i].kind == 1) {
                        flags |= 0x10;
                        slot->unk0 &= ~2;
                        break;
                    }
                }
                if (i == 6) {
                    slot->unk0 |= 2;
                }
            } else {
                slot->unk0 &= ~2;
            }
            for (i = 0; i < 6; i++) {
                if (enemy->sub[i].id == 0xFFFF || enemy->sub[i].kind == 5) {
                    continue;
                }
                if (flags & 4) {
                    ofs = 0;
                    col = 0;
                    switch (enemy->sub[i].kind) {
                    case 0:
                        if (slot->unk0 & 2) {
                            s16 subFile = D_00286878[enemy->sub[i].id - 0x19C].fileId;
                            if (subFile == -1 || subFile == 0x3E53) {
                                continue;
                            }
                            slot->unk1 = i;
                            break;
                        }
                        if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                            slot->unk2[2][6 + i] = 0xFFFE;
                        }
                        continue;
                    case 1:
                        if (flags & 0x10) {
                            equip = &LDMS_FIXED->equip[(&LDMS_GetFixedData()->item[0])[enemy->sub[i].id].infoNo];
                            if (bestLevel < (s16)equip->level) {
                                if (slot->unk1 != 0xFF) {
                                    cur = slot->unk2[0][6 + slot->unk1];
                                    if (cur != 0xFFFF) {
                                        slot->unk2[2][6 + slot->unk1] = 0xFFFE;
                                    } else {
                                        slot->unk2[2][6 + slot->unk1] = cur;
                                        slot->unk82[2][6 + slot->unk1] = cur;
                                    }
                                }
                                bestLevel = (s16)equip->level;
                                slot->unk1 = i;
                                slot->unk0 |= 1;
                                break;
                            }
                            continue;
                        }
                        if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                            slot->unk2[2][6 + i] = 0xFFFE;
                        }
                        continue;
                    case 2:
                        if (kind == 1) {
                            continue;
                        }
                        col = enemy->subCol[0];
                        break;
                    case 3:
                        if (kind == 1) {
                            continue;
                        }
                        if ((u8)(LDMS_GetFixedData()->equip[(&LDMS_GetFixedData()->item[0])[enemy->sub[i].id].infoNo].type - 0x1F) < 4) {
                            if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                                slot->unk2[2][6 + i] = 0xFFFE;
                            }
                            continue;
                        }
                        col = enemy->subCol[1];
                        break;
                    case 4:
                        if (kind == 1) {
                            continue;
                        }
                        if ((u8)(LDMS_GetFixedData()->equip[(&LDMS_GetFixedData()->item[0])[enemy->sub[i].id].infoNo].type - 0x1F) < 4) {
                            if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                                slot->unk2[2][6 + i] = 0xFFFE;
                            }
                            continue;
                        }
                        ofs = (enemy->sub[i].id < 0x1B3) ? 0 : 0x1A1;
                        col = enemy->subCol[2];
                        break;
                    }
                    slot->unk2[2][6 + i] = enemy->sub[i].id + ofs;
                    slot->unk82[2][6 + i] = D_00286878[enemy->sub[i].id + ofs - 0x19C].txdFileId + col;
                } else if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                    slot->unk2[2][6 + i] = 0xFFFE;
                }
            }
        } else {
            for (i = 0; i < 6; i++) {
                if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                    slot->unk2[2][6 + i] = 0xFFFE;
                }
            }
        }
        modelId |= kind << 14;
    }

    for (i = 0; i < 16; i++) {
        if (slot->unkE2[i] == 0) {
            slot->unkF2[i] = -1;
        }
    }
    state->modelId[idx] = modelId;
    state->busy[idx] = 1;
    state->loadMode[idx] = mode;
    state->flags[idx] = flags;
    state->mode[idx] = 1;
    return ret;
}

/* from work/b085/LDMS_RemoveModel.c */
/* Frees the models and textures of loader slot `no` (1-based): flags bit 0 = everything, bit 1/2 = part groups. */
s32 LDMS_RemoveModel(u8 no, u8 flags)
{
    u8 slot;
    LdmsTaskState *state;
    LdmsSlot *info;
    LdmsSlotFlags *joint;
    u16 id;
    s32 i;

    slot = no - 1;
    state = (LdmsTaskState *)D_00287BCC->state;
    info = &D_004EF790[slot];
    joint = &D_004EFB00[slot];
    id = info->unk2[0][0];
    if (flags & 1) {
        if (id != 0xFFFF) {
            s32 tex = slot * 0x16 + 0x10;
            s32 handle = slot * 6 + 4;

            for (i = 0; i < 3; i++) {
                u8 used;

                if (id < 0x10C) {
                    used = D_00286608[id][i];
                } else {
                    used = D_00286680[id - 0x10C][i];
                }
                if (used) {
                    if (joint->unk0 == 2) {
                        B3D_RemoveChildModel(handle);
                    } else if (joint->unk0 == 1) {
                        B3D_RemoveChildModel(handle + joint->unk1);
                    }
                    B3D_DelModel(handle);
                    B3D_DelTextureDictionary(tex);
                    if (id < 0x10C) {
                        B3D_DelModel(handle + joint->unk1);
                        B3D_DelTextureDictionary(tex + joint->unk1);
                    }
                    tex++;
                    handle++;
                }
            }
        }
        joint->unk0 = 0;
        joint->unk1 = 0;
        if (info->unk1 != 0xFF && info->unk2[0][info->unk1 + 6] != 0xFFFF) {
            B3D_RemoveChildModel(slot + 0x16);
            B3D_DelModel(slot + 0x16);
        }
        info->unk1 = 0xFF;
        B3D_RemoveGeometry(no, -1);
        B3D_DelModel(no);
        D_004EF788[slot] = 0;
        for (i = 0; i < 16; i++) {
            if (info->unk2[0][i] != 0xFFFF) {
                B3D_DelTextureDictionary(slot * 0x16 + i);
                info->unk2[0][i] = 0xFFFF;
                info->unk62[i] = 0;
                info->unk72[i] = -1;
                info->unk82[0][i] = 0xFFFF;
                info->unkE2[i] = 0;
                info->unk112[i] = -1;
                info->unkF2[i] = -1;
            }
        }
    } else {
        if (flags & 2) {
            for (i = 12; i < 16; i++) {
                if (info->unk2[0][i] != 0xFFFF) {
                    func_0012DD58(state, slot, i);
                    info->unk2[0][i] = 0xFFFF;
                    info->unk62[i] = 0;
                    info->unk72[i] = -1;
                    info->unk82[0][i] = 0xFFFF;
                    info->unkE2[i] = 0;
                    info->unk112[i] = -1;
                    info->unkF2[i] = -1;
                }
            }
        }
        if (flags & 4) {
            for (i = 6; i < 10; i++) {
                if (info->unk2[0][i] != 0xFFFF) {
                    func_0012DD58(state, slot, i);
                    info->unk2[0][i] = 0xFFFF;
                    info->unk62[i] = 0;
                    info->unk72[i] = -1;
                    info->unk82[0][i] = 0xFFFF;
                    info->unkE2[i] = 0;
                    info->unk112[i] = -1;
                    info->unkF2[i] = -1;
                }
            }
        }
    }
    state->unkC[slot] = 0;
    state->unkF[slot] = 2;
    D_004EFB08[slot] = 1;
    return 1;
}

/* from work/b085/nonmatching/LDMS_LoadCancel.c */
/* Cancels loading in slot `no` (1-based): removes a loaded model and marks all parts as cancelled. */
void LDMS_LoadCancel(u8 no)
{
    u8 slot = no - 1;
    LdmsTaskState *state = (LdmsTaskState *)D_00287BCC->state;
    LdmsSlot *info = &D_004EF790[slot];
    s32 i;

    if (D_004EF788[slot] == 1) {
        LDMS_RemoveModel(no, 7);
    }
    for (i = 0; i < 16; i++) {
        info->unk2[2][i] = 0xFFFD;
        info->unk82[2][i] = 0xFFFD;
    }
    state->unkF[slot] = 2;
}

/* from work/b085/LDMS_GetMSStat.c */
/* Returns the MS status byte of loader slot `no` (1-based). */
u8 LDMS_GetMSStat(u8 no)
{
    LdmsTaskState *state = (LdmsTaskState *)D_00287BCC->state;

    return state->unkC[no - 1];
}

/* from work/b085/LDMS_ClearPartsInfo.c */
/* Resets the parts table of loader slot `no` (1-based) to empty. */
void LDMS_ClearPartsInfo(u8 no)
{
    u8 slot = no - 1;
    LdmsSlot *info;
    s32 i;

    D_004EF788[slot] = 0;
    info = &D_004EF790[slot];
    for (i = 0; i < 16; i++) {
        if (info->unk2[0][i] != 0xFFFF) {
            info->unk2[0][i] = 0xFFFF;
            info->unk62[i] = 0;
            info->unk72[i] = -1;
            info->unk82[0][i] = 0xFFFF;
            info->unkE2[i] = 0;
            info->unk112[i] = -1;
            info->unkF2[i] = -1;
            info->unk1 = 0xFF;
        }
    }
}

/* from work/b085/LDMS_SceneSetModel.c */
/* Sets the display flag of every model that belongs to loader slot `no` (1-based). */
void LDMS_SceneSetModel(u8 no, s8 disp)
{
    u8 slot = no - 1;
    B3dModel *model;
    LdmsSlot *info;
    LdmsSlotFlags *joint;
    u16 id;
    s32 handle;
    s32 i;

    model = B3D_GetModel(no);
    model->unk8 = disp;
    info = &D_004EF790[slot];
    if (info->unk1 != 0xFF) {
        model = B3D_GetModel(slot + 0x16);
        model->unk8 = disp;
        model->unkE = 1;
    }
    id = info->unk2[0][0];
    joint = &D_004EFB00[slot];
    handle = slot * 6 + 4;
    for (i = 0; i < 3; i++) {
        u8 used;

        if (id < 0x10C) {
            used = D_00286608[id][i];
        } else {
            used = D_00286680[id - 0x10C][i];
        }
        if (used) {
            if (joint->unk0 == 2) {
                model = B3D_GetModel(handle);
            } else if (joint->unk0 == 1) {
                model = B3D_GetModel(handle + joint->unk1);
            }
            model->unk8 = disp;
            handle++;
        }
    }
}

/* from work/b085/LDMS_LightModelDisp.c */
/* Re-joins the weapon models of loader slot `no` to the body (mode 2) or to the sub model (mode 1) and shows them. */
void LDMS_LightModelDisp(u8 no, u16 msNo, s8 disp, u8 mode)
{
    u16 id;
    u8 slot;
    LdmsSlotFlags *joint;
    B3dModel *model;
    s32 handle;
    s32 i;

    if (msNo < 6) {
        id = GAME_FIXED_DATA->unit[GAME_FIXED_DATA->chara[GAME_FIXED_DATA->unkB89[msNo]].msNo].modelId;
    } else if (msNo < 0x1A) {
        id = GAME_FIXED_DATA->unit[msNo - 6].modelId;
    } else if (msNo < 0x47) {
        id = GAME_FIXED_DATA->ms[msNo - 0x1A].modelId;
    } else {
        id = GAME_FIXED_DATA->enemy[msNo - 0x47].modelId;
    }
    slot = no - 1;
    joint = &D_004EFB00[slot];
    handle = slot * 6 + 4;
    for (i = 0; i < 3; i++) {
        u8 used;

        if (id < 0x10C) {
            used = D_00286608[id][i];
        } else {
            used = D_00286680[id - 0x10C][i];
        }
        if (used) {
            if (mode == 2) {
                if (joint->unk0 != mode) {
                    if (joint->unk0 == 1) {
                        B3D_RemoveChildModel(handle + joint->unk1);
                        model = B3D_GetModel(handle + joint->unk1);
                        model->unkE = (u16)model->unkE & 0xFFFE;
                    }
                    B3D_JointModel(slot + 1, handle, D_00286600[i], D_00286600[i]);
                    model = B3D_GetModel(handle);
                    model->unk8 = disp;
                    model->unkE |= 1;
                }
            } else if (mode == 1) {
                if (joint->unk0 != mode) {
                    if (joint->unk0 == 2) {
                        B3D_RemoveChildModel(handle);
                        model = B3D_GetModel(handle);
                        model->unkE = (u16)model->unkE & 0xFFFE;
                    }
                    B3D_JointModel(slot + 1, handle + joint->unk1, D_00286600[i], D_00286600[i]);
                    model = B3D_GetModel(handle + joint->unk1);
                    model->unk8 = disp;
                    model->unkE |= 1;
                }
            }
            handle++;
        }
    }
    joint->unk0 = mode;
}

/* from work/b085/LDMS_CheckEnemyMS.c */
/* Returns 0 if enemy `no` has all three slots set, otherwise 1 or 2 depending on its model's flag byte. */
s32 LDMS_CheckEnemyMS(u16 no)
{
    LdmsEnemyRec *enemy = &GAME_FIXED_DATA->enemy[no];

    if (enemy->unk44 != 0xFFFF && enemy->unk42 != 0xFFFF && enemy->unk40 != 0xFFFF) {
        return 0;
    }
    return D_002874D8[enemy->modelId - 0x10C] == 0xFF ? 2 : 1;
}

/* from work/b086/func_0012BED0.c */
/* LDMS loader task: steps the per-part model/texture read state machines of each of the 3 groups. */
void func_0012BED0(Task *task)
{
    LdmsTaskState *work;
    s32 i;
    s32 j;
    s32 k;
    s32 loaded;
    s32 busy;
    s32 ready;
    s32 handle;
    u16 req;
    u16 req2;
    u8 state;
    u8 state2;
    LdmsSlot *slot; /* declared last: needed for the original spill-slot layout */

    work = (LdmsTaskState *)task->state;
    for (i = 0; i < 3; i++) {
        slot = &D_004EF790[i];
        if ((u16)work->mode[i] == 1) {
            loaded = 0;
            for (j = 0; j < 16; j++) {
                switch (slot->unk62[j]) {
                case 0:
                case 3:
                    if (slot->unk2[LDMS_REQ][j] == 0xFFFE) {
                        func_0012DD58((UnitEquipInfo *)work, i, j);
                        slot->unk2[LDMS_REQ][j] = 0xFFFF;
                        slot->unk2[LDMS_CUR][j] = 0xFFFF;
                        slot->unk62[j] = 0;
                    } else if (slot->unk2[LDMS_REQ][j] == 0xFFFD) {
                        slot->unk2[LDMS_REQ][j] = 0xFFFF;
                        slot->unk62[j] = 0;
                    } else if (slot->unk2[LDMS_REQ][j] != 0xFFFF) {
                        if (slot->unk2[LDMS_CUR][j] != slot->unk2[LDMS_REQ][j] && slot->unk2[LDMS_LOADING][j] != slot->unk2[LDMS_REQ][j]) {
                            LDMS_PART_REGIST(slot, j)
                            if (slot->unk72[j] >= 0) {
                                slot->unk62[j] = 1;
                                slot->unk2[LDMS_LOADING][j] = slot->unk2[LDMS_REQ][j];
                                slot->unk2[LDMS_REQ][j] = 0xFFFF;
                            } else {
                                slot->unk62[j] = 3;
                            }
                        } else {
                            slot->unk2[LDMS_REQ][j] = 0xFFFF;
                        }
                    }
                    break;
                case 1:
                    if (DISC_ReadEndChk(slot->unk72[j]) == 1) {
                        slot->unk62[j] = 4;
                        if (slot->unk2[LDMS_LOADING][j] == slot->unk2[LDMS_REQ][j]) {
                            slot->unk2[LDMS_REQ][j] = 0xFFFF;
                        }
                    }
                    /* fallthrough */
                case 4:
                    req = slot->unk2[LDMS_REQ][j];
                    if (req != 0xFFFF && slot->unk2[LDMS_CUR][j] != req) {
                        state = slot->unk62[j];
                        if (state == 4) {
                            LDMS_PART_HANDLE(handle, j, slot->unk2[LDMS_LOADING][j])
                            FIFO_UnLockMemory(handle);
                            FIFO_OpenMemory(handle);
                            slot->unk2[LDMS_LOADING][j] = 0xFFFF;
                            if (slot->unk2[LDMS_REQ][j] == 0xFFFE) {
                                func_0012DD58((UnitEquipInfo *)work, i, j);
                                slot->unk2[LDMS_REQ][j] = 0xFFFF;
                                slot->unk2[LDMS_CUR][j] = 0xFFFF;
                                slot->unk62[j] = 0;
                            } else if (slot->unk2[LDMS_REQ][j] == 0xFFFD) {
                                slot->unk2[LDMS_REQ][j] = 0xFFFF;
                                slot->unk62[j] = 0;
                            } else {
                                LDMS_PART_REGIST(slot, j)
                                if (slot->unk72[j] >= 0) {
                                    slot->unk2[LDMS_LOADING][j] = slot->unk2[LDMS_REQ][j];
                                    slot->unk2[LDMS_REQ][j] = 0xFFFF;
                                    slot->unk62[j] = 1;
                                } else {
                                    slot->unk62[j] = 3;
                                }
                            }
                        } else if (state == 1) {
                            if (slot->unk2[LDMS_LOADING][j] != req) {
                                if (DISC_ReadCancel(slot->unk72[j]) == 1) {
                                    slot->unk62[j] = 2;
                                }
                            } else {
                                slot->unk2[LDMS_REQ][j] = 0xFFFF;
                            }
                        }
                        break;
                    }
                    ready = 0;
                    if (slot->unk62[j] == 4) {
                        ready = slot->unkE2[j] == 4;
                    }
                    if (ready == 1 && work->unkF[i] == 1) {
                        if (slot->unk2[LDMS_LOADING][j] != slot->unk2[LDMS_CUR][j]) {
                            func_0012CE20((void *)work, i, j);
                            slot->unk2[LDMS_CUR][j] = slot->unk2[LDMS_LOADING][j];
                            slot->unk2[LDMS_LOADING][j] = 0xFFFF;
                            slot->unk82[LDMS_CUR][j] = slot->unk82[LDMS_LOADING][j];
                            slot->unk82[LDMS_LOADING][j] = 0xFFFF;
                        } else {
                            LDMS_PART_HANDLE(handle, j, slot->unk2[LDMS_LOADING][j])
                            FIFO_UnLockMemory(handle);
                            FIFO_OpenMemory(handle);
                            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unkF2[j])));
                            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unkF2[j])));
                        }
                        slot->unk2[LDMS_LOADING][j] = 0xFFFF;
                        slot->unk82[LDMS_LOADING][j] = 0xFFFF;
                        slot->unk62[j] = 0;
                        slot->unkE2[j] = 0;
                        loaded = 1;
                    } else if (slot->unk62[j] == 4 && work->unkF[i] == 0) {
                        LDMS_PART_HANDLE(handle, j, slot->unk2[LDMS_LOADING][j])
                        FIFO_UnLockMemory(handle);
                        FIFO_OpenMemory(handle);
                        slot->unk2[LDMS_LOADING][j] = 0xFFFF;
                        slot->unk62[j] = 0;
                    }
                    slot->unk2[LDMS_REQ][j] = 0xFFFF;
                    break;
                case 2:
                    if (DISC_CancelChk(slot->unk72[j]) == 1) {
                        slot->unk62[j] = 0;
                        slot->unk2[LDMS_LOADING][j] = 0xFFFF;
                        if (slot->unk2[LDMS_REQ][j] == 0xFFFE) {
                            func_0012DD58((UnitEquipInfo *)work, i, j);
                            slot->unk2[LDMS_REQ][j] = 0xFFFF;
                            slot->unk2[LDMS_CUR][j] = 0xFFFF;
                        } else if (slot->unk2[LDMS_REQ][j] == 0xFFFD) {
                            slot->unk2[LDMS_REQ][j] = 0xFFFF;
                            slot->unk62[j] = 0;
                        } else if (slot->unk2[LDMS_REQ][j] != 0xFFFF) {
                            LDMS_PART_REGIST(slot, j)
                            if (slot->unk72[j] >= 0) {
                                slot->unk2[LDMS_LOADING][j] = slot->unk2[LDMS_REQ][j];
                                slot->unk2[LDMS_REQ][j] = 0xFFFF;
                                slot->unk62[j] = 1;
                            } else {
                                slot->unk62[j] = 3;
                            }
                        }
                    }
                    break;
                }
            }

            for (k = 0; k < 16; k++) {
                switch (slot->unkE2[k]) {
                case 0:
                case 3:
                    if (slot->unk82[LDMS_REQ][k] == 0xFFFD) {
                        if (slot->unk82[LDMS_LOADING][k] != 0xFFFF) {
                            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                            slot->unk82[LDMS_LOADING][k] = 0xFFFF;
                        }
                        slot->unk82[LDMS_REQ][k] = 0xFFFF;
                        slot->unkE2[k] = 0;
                    } else if (slot->unk82[LDMS_REQ][k] != 0xFFFF) {
                        if (slot->unk82[LDMS_LOADING][k] != 0xFFFF && slot->unk112[k] >= 0) {
                            slot->unk82[LDMS_REQ][k] = 0xFFFF;
                        } else if ((slot->unk112[k] = _DISC_RegistReadFile(slot->unk82[LDMS_REQ][k], 4, 0xFFFFFFFF)) >= 0) {
                            slot->unkE2[k] = 1;
                            slot->unk82[LDMS_LOADING][k] = slot->unk82[LDMS_REQ][k];
                            slot->unk82[LDMS_REQ][k] = 0xFFFF;
                        } else {
                            slot->unkE2[k] = 3;
                        }
                    }
                    break;
                case 1:
                    if (DISC_ReadEndChk(slot->unk112[k]) == 1) {
                        slot->unkE2[k] = 4;
                        if (slot->unk62[k] != 2 && slot->unk82[LDMS_LOADING][k] == slot->unk82[LDMS_REQ][k]) {
                            slot->unk82[LDMS_REQ][k] = 0xFFFF;
                        }
                    }
                    /* fallthrough */
                case 4:
                    req2 = slot->unk82[LDMS_REQ][k];
                    if (req2 != 0xFFFF) {
                        state2 = slot->unkE2[k];
                        if (state2 == 4) {
                            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                            slot->unk82[LDMS_LOADING][k] = 0xFFFF;
                            if (slot->unk82[LDMS_REQ][k] == 0xFFFD) {
                                slot->unk82[LDMS_REQ][k] = 0xFFFF;
                                slot->unkE2[k] = 0;
                            } else if ((slot->unk112[k] = _DISC_RegistReadFile(slot->unk82[LDMS_REQ][k], 4, 0xFFFFFFFF)) >= 0) {
                                slot->unk82[LDMS_LOADING][k] = slot->unk82[LDMS_REQ][k];
                                slot->unk82[LDMS_REQ][k] = 0xFFFF;
                                slot->unkE2[k] = 1;
                            } else {
                                slot->unkE2[k] = 3;
                            }
                        } else if (state2 == 1) {
                            if (slot->unk62[k] == 2) {
                                if (DISC_ReadCancel(slot->unk112[k]) == 1) {
                                    slot->unkE2[k] = 2;
                                }
                            } else if (slot->unk82[LDMS_LOADING][k] == req2) {
                                slot->unk82[LDMS_REQ][k] = 0xFFFF;
                            }
                        }
                        break;
                    }
                    if (slot->unk62[k] == 4 && slot->unkE2[k] == 4) {
                        if (work->unkF[i] == 1) {
                            loaded = 1;
                            func_0012CE20((void *)work, i, k);
                            slot->unk2[LDMS_CUR][k] = slot->unk2[LDMS_LOADING][k];
                            slot->unk82[LDMS_CUR][k] = slot->unk82[LDMS_LOADING][k];
                            slot->unkF2[k] = -1;
                        } else {
                            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                            slot->unk82[LDMS_LOADING][k] = 0xFFFF;
                            slot->unk112[k] = -1;
                        }
                        slot->unk2[LDMS_LOADING][k] = 0xFFFF;
                        slot->unk82[LDMS_LOADING][k] = 0xFFFF;
                        slot->unk62[k] = 0;
                        slot->unkE2[k] = 0;
                    } else if (slot->unkE2[k] == 4 && work->unkF[i] == 0) {
                        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                        slot->unk82[LDMS_LOADING][k] = 0xFFFF;
                        slot->unkE2[k] = 0;
                    }
                    slot->unk82[LDMS_REQ][k] = 0xFFFF;
                    break;
                case 2:
                    if (DISC_CancelChk(slot->unk112[k]) == 1) {
                        slot->unkE2[k] = 0;
                        slot->unk82[LDMS_LOADING][k] = 0xFFFF;
                        if (slot->unk82[LDMS_REQ][k] == 0xFFFD) {
                            slot->unk82[LDMS_REQ][k] = 0xFFFF;
                        } else if (slot->unk82[LDMS_REQ][k] != 0xFFFF) {
                            if ((slot->unk112[k] = _DISC_RegistReadFile(slot->unk82[LDMS_REQ][k], 4, 0xFFFFFFFF)) >= 0) {
                                slot->unk82[LDMS_LOADING][k] = slot->unk82[LDMS_REQ][k];
                                slot->unk82[LDMS_REQ][k] = 0xFFFF;
                                slot->unkE2[k] = 1;
                            } else {
                                slot->unkE2[k] = 3;
                            }
                        }
                    }
                    break;
                }
            }

            busy = 0;
            for (j = 0; j < 16; j++) {
                if (slot->unk62[j] != 0 || slot->unk2[LDMS_REQ][j] != 0xFFFF) {
                    busy = 1;
                    break;
                }
            }
            if (busy == 0) {
                for (k = 0; k < 16; k++) {
                    if (slot->unkE2[k] != 0 || slot->unk82[LDMS_REQ][k] != 0xFFFF) {
                        busy = 1;
                        break;
                    }
                }
            }
            if (busy == 0) {
                if (work->unkF[i] == 1 && loaded == 1) {
                    work->unkC[i] = 3;
                } else if (work->unkF[i] == 0) {
                    work->unkC[i] = 2;
                }
                D_004EF780 = 1;
                work->mode[i] = 0;
            } else {
                D_004EF780 = 2;
            }
        } else if ((u16)work->mode[i] == 2) {
            SYS_DelTask(D_00287BCC);
            D_004EF780 = 0;
            return;
        }
    }
}

/* from work/b087/func_0012CE20.c */
/* ldms_PartsRegist: registers the texture dictionary and model(s) of one mobile-suit part (plus its light models for part 0) from its loaded files. */
void func_0012CE20(UnitEquipInfo *info, u8 slot, u8 part)
{
    s32 alt;
    s32 txdHandle;
    LdmsSlot *ent;
    LdmsSlotFlags *cnt;
    s32 modelId;
    s32 modelHandle;
    B3dChunkHeader *txd;
    B3dChunkHeader *model;
    s32 texDict;
    u32 type;
    u32 lightType;
    u32 darkType;
    u16 flags;
    u16 kind;
    u16 id;
    u32 idx;
    u16 val;
    s32 i;
    u8 sub0;
    s32 modelNo;

    ent = &D_004EF790[slot];
    cnt = &D_004EFB00[slot];
    modelId = ent->unk2[1][part];
    if (ent->unk2[0][part] == 0xFFFF) {
        if (part < 6) {
            modelHandle = FIFO_GetHandle(DISC_GetFifoId(D_00286080[modelId].fileId));
        } else if (part < 12) {
            modelHandle = FIFO_GetHandle(DISC_GetFifoId(D_00286878[modelId - 0x19C].fileId));
        } else {
            modelHandle = FIFO_GetHandle(DISC_GetFifoId(D_00286780[modelId - 0x15F].fileId));
        }
    } else {
        func_0012DD58(info, slot, part);
        if (part < 6) {
            modelHandle = FIFO_GetHandle(DISC_GetFifoId(D_00286080[modelId].fileId));
        } else if (part < 12) {
            modelHandle = FIFO_GetHandle(DISC_GetFifoId(D_00286878[modelId - 0x19C].fileId));
        } else {
            modelHandle = FIFO_GetHandle(DISC_GetFifoId(D_00286780[modelId - 0x15F].fileId));
        }
    }
    txdHandle = FIFO_GetHandle(DISC_GetFifoId(ent->unk82[1][part]));
    txd = FIFO_GetAddress(txdHandle);
    if (B3D_StreamGetType((B3dStreamData *)txd, &type) == 1) {
        if (type != 0x16) {
            PS2_SysError2("ldms_PartsRegist: Not Txd Data ( %d, %d )\n", modelId, ent->unk82[1][part]);
        }
    } else {
        PS2_SysError2("ldms_PartsRegist: B3D_StreamGetType error\n");
    }
    if (part == 0) {
        model = func_0012E288(FIFO_GetAddress(modelHandle), 0);
    } else {
        model = FIFO_GetAddress(modelHandle);
    }
    texDict = slot * 22 + part;
    B3D_SetTextureDictionary(txd, texDict);
    flags = info->unk6[slot];
    kind = flags >> 14;
    if (kind != 2) {
        alt = 0;
        if ((u8)(part - 6) < 6) {
            id = flags & 0x3FFF;
            if (id < 0x1A) {
                if (id < 6) {
                    idx = ((LdmsWorkRow *)LDMS_WORK)[LDMS_WORK->unitIndex[id]].data[0xB90];
                } else {
                    idx = (u8)(id - 6);
                }
                val = LDMS_WORK->tblA[idx].part[part - 6].unk0;
            } else if (id >= 0x47 && kind == 0) {
                val = LDMS_WORK->tblB[id - 0x47].part[part - 6].unk0;
            } else if (id >= 0x47 && kind == 1) {
                val = LDMS_WORK->tblB[id - 0x47].part[part - 6].unk0;
                if (val < 2) {
                    alt = 1;
                } else {
                    val = 5;
                }
            } else {
                val = 5;
            }
            if (val < 2) {
                B3D_SetModel(model, texDict, slot + 0x16);
            } else {
                B3D_SetModel(model, texDict, 0x19);
            }
        } else {
            B3D_SetModel(model, texDict, 0x19);
        }
        if ((info->unk6[slot] >> 14) != 1) {
            func_0012D4D0(info, slot, part);
        } else if (alt == 1) {
            func_0012D4D0(info, slot, part);
        } else {
            func_0012DC68(slot, part);
        }
    } else {
        B3D_SetModel(model, texDict, slot + 1);
    }
    if (part == 0) {
        cnt->unk1 = 0;
        texDict = slot * 22 + 16;
        modelNo = slot * 6 + 4;
        for (i = 0; i < 3; i++) {
            if (modelId < 0x10C) {
                sub0 = D_00286608[modelId][i];
            } else {
                sub0 = D_00286680[modelId - 0x10C][i];
            }
            if (sub0 != 0) {
                cnt->unk1++;
            }
        }
        for (i = 0; i < 3; i++) {
            if (modelId < 0x10C) {
                sub0 = D_00286608[modelId][i];
            } else {
                sub0 = D_00286680[modelId - 0x10C][i];
            }
            if (sub0 != 0) {
                model = func_0012E288(FIFO_GetAddress(modelHandle), sub0);
                txd = func_0012E288(FIFO_GetAddress(modelHandle), sub0 + 1);
                if (B3D_StreamGetType((B3dStreamData *)txd, &lightType) == 1) {
                    if (lightType != 0x16) {
                        PS2_SysError2("ldms_PartsRegist: Not Txd Data [light(L)] ( %d, %d )\n", modelId, ent->unkF2[part]);
                    }
                } else {
                    PS2_SysError2("ldms_PartsRegist: B3D_StreamGetType error\n");
                }
                B3D_SetTextureDictionary(txd, texDict);
                B3D_SetModel(model, texDict, modelNo);
                if (modelId < 0x10C) {
                    model = func_0012E288(FIFO_GetAddress(modelHandle), sub0 + cnt->unk1 * 2);
                    txd = func_0012E288(FIFO_GetAddress(modelHandle), sub0 + cnt->unk1 * 2 + 1);
                    if (B3D_StreamGetType((B3dStreamData *)txd, &darkType) == 1) {
                        if (darkType != 0x16) {
                            PS2_SysError2("ldms_PartsRegist: Not Txd Data [light(D)] ( %d, %d )\n", modelId, ent->unkF2[part]);
                        }
                    } else {
                        PS2_SysError2("ldms_PartsRegist: B3D_StreamGetType error\n");
                    }
                    B3D_SetTextureDictionary(txd, texDict + cnt->unk1);
                    B3D_SetModel(model, texDict + cnt->unk1, modelNo + cnt->unk1);
                }
                texDict++;
                modelNo++;
            }
        }
    }
    FIFO_UnLockMemory(txdHandle);
    FIFO_OpenMemory(txdHandle);
    ent->unk112[part] = -1;
    FIFO_UnLockMemory(modelHandle);
    FIFO_OpenMemory(modelHandle);
}

/* from work/b088/func_0012D4D0.c */
/* Builds the geometry of one equipment slot of a unit's model (model unit+1) from the parts loaded in temp model 25. */
void func_0012D4D0(UnitEquipInfo *info, u8 unit, u8 slot)
{
    u16 part;
    u16 word;
    u16 kind;
    u16 type;
    u16 key;
    u8 variant;
    u8 color;
    u8 i;

    part = D_004EF790[unit].unk2[1][slot];
    switch (slot) {
    case 0:
        for (i = 0; i < 9; i++) {
            if (D_00286FD8[part][i] == 1) {
                B3D_AddGeometry(unit + 1, D_00286FB0[i], 25, D_00286FB0[i]);
            }
        }
        if (D_004EFB08[unit] == 0 && D_00286FD8[part][2] == 1) {
            B3D_ModelSetNodeDisp(unit + 1, 4, 1);
        }
        break;
    case 1:
        for (i = 0; i < 8; i++) {
            if (D_00287138[part - 0x27][i] == 1) {
                B3D_AddGeometry(unit + 1, D_00286FC0[i], 25, D_00286FC0[i]);
            }
        }
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            if (D_002873C8[part - 0x7F][i] == 1) {
                B3D_AddGeometry(unit + 1, D_00286FD0[i], 25, D_00286FD0[i]);
            }
        }
        break;
    case 3:
        for (i = 0; i < 5; i++) {
            if (D_002872D0[part - 0x4E][i] == 1) {
                B3D_AddGeometry(unit + 1, D_00286FC8[i], 25, D_00286FC8[i]);
            }
        }
        break;
    case 4:
        if (D_002872A0[part - 0xDD] == 1) {
            B3D_AddGeometry(unit + 1, 0x14, 25, 0x14);
        }
        break;
    case 5:
        if (D_00287270[part - 0xAE] == 1) {
            B3D_AddGeometry(unit + 1, 0x13, 25, 0x13);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        word = info->unk6[unit];
        kind = word & 0x3FFF;
        if (kind < 0x1A) {
            if (kind < 6) {
                variant = MS_WORK->unkB90[MS_WORK->unkB89[kind]].unk0;
            } else {
                variant = kind - 6;
            }
            part = MS_WORK->unk1DC8[variant].parts[slot - 6].part - 0x19C;
            type = MS_WORK->unk1DC8[variant].parts[slot - 6].type;
        } else if (kind < 0x47) {
            return;
        } else if ((word >> 14) == 0) {
            part = MS_WORK->unk1BB08[kind - 0x47].parts[slot - 6].part - 0x19C;
            type = MS_WORK->unk1BB08[kind - 0x47].parts[slot - 6].type;
        } else if ((word >> 14) == 1) {
            type = MS_WORK->unk1BB08[kind - 0x47].parts[slot - 6].type;
            part = MS_WORK->unk1BB08[kind - 0x47].parts[slot - 6].part - 0x19C;
            if (type >= 2) {
                return;
            }
        } else {
            return;
        }
        switch (type) {
        case 0:
            color = MS_WORK->unkBFBC[MS_WORK->unk231C[part + 0x19C].unk0].unk0 >> 5;
            if (color != 7) {
                B3D_ModelSetMaterialColorInFrame((s32)&D_00287BB0[color], 7, unit + 0x16, 0x98);
                B3D_ModelSetNodeAlpha(unit + 0x16, 0x98, 1);
                B3D_ModelSetMaterialAlpha(0xFF, unit + 0x16, 0x98);
            }
            B3D_JointModel(unit + 1, unit + 0x16, D_00287970[part], D_00287970[part]);
            return;
        case 1:
            B3D_JointModel(unit + 1, unit + 0x16, D_00287970[part], D_00287970[part]);
            return;
        case 4:
            if (part >= 0x17) {
                part += 0x1A1;
            }
        case 2:
        case 3:
            B3D_AddGeometry(unit + 1, D_00287970[part], 25, D_00287970[part]);
            break;
        case 5:
            break;
        }
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        word = info->unk6[unit];
        kind = word & 0x3FFF;
        if (kind < 0x1A) {
            if (kind < 6) {
                variant = MS_WORK->unkB90[MS_WORK->unkB89[kind]].unk0;
            } else {
                variant = kind - 6;
            }
            part = MS_WORK->unk1DC8[variant].unk3E[slot - 12] - 0x15F;
            key = MS_WORK->unk1DC8[variant].unk32;
        } else if (kind < 0x47) {
            part = MS_WORK->unkBF8[kind - 0x1A].unkC[slot - 12] - 0x15F;
            key = MS_WORK->unkBF8[kind - 0x1A].unk0;
        } else if ((word >> 14) == 0) {
            part = MS_WORK->unk1BB08[kind - 0x47].unk26[slot - 12] - 0x15F;
            key = MS_WORK->unk1BB08[kind - 0x47].unk1A;
        } else {
            return;
        }
        B3D_AddGeometry(unit + 1, D_00287B40[part], 25, D_00287B40[part]);
        part += 0x15F;
        if (part >= 0x16B && part <= 0x173) {
            if (D_004EF790[unit].unk2[0][0] == key && D_00286FD8[key][2] == 1) {
                B3D_ModelSetNodeDisp(unit + 1, 4, 1);
            }
            D_004EFB08[unit] = 0;
            if (part == 0x16E) {
                B3D_AddGeometry(unit + 1, 0x28, 25, 0x28);
                B3D_AddGeometry(unit + 1, 0x29, 25, 0x29);
                B3D_AddGeometry(unit + 1, 0x2A, 25, 0x2A);
                B3D_AddGeometry(unit + 1, 0x2B, 25, 0x2B);
            }
        }
        break;
    }
    B3D_DelModel(25);
}

/* from work/b088/func_0012DC68.c */
/* Copies the geometry parts enabled for a unit's part slot from temp model 25 into model unit+1, then frees model 25. */
void func_0012DC68(u8 unit, u8 slot)
{
    u8 *partSet;
    u8 i;

    partSet = &D_002874D8[(u16)(D_004EF790[unit].unk2[1][slot] - 0x10C)];
    for (i = 0; i < 31; i++) {
        if (D_00287530[*partSet][i] == 1) {
            B3D_AddGeometry(unit + 1, D_002874B8[i], 25, D_002874B8[i]);
        }
    }
    B3D_DelModel(25);
}

/* from work/b089/func_0012DD58.c */
/* Removes the geometry/sub-models that part slot `slot` added to unit `unit`'s model, then frees the slot's texture dictionary. */
void func_0012DD58(UnitEquipInfo *info, u8 unit, u8 slot)
{
    u16 body;
    u16 part;
    u16 word;
    LdmsJointInfo *joint;
    s32 isMs;
    s32 model;
    s32 txd;
    s32 used;
    s32 i;
    u8 j;

    body = D_004EF790[unit].unk2[0][0];
    part = D_004EF790[unit].unk2[0][slot];
    joint = &D_004EFB00[unit];
    switch (slot) {
    case 0:
        for (j = 0; j < 9; j++) {
            if (D_00286FD8[part][j] == 1) {
                B3D_RemoveGeometry(unit + 1, D_00286FB0[j]);
            }
        }
        isMs = part < 0x10C;
        txd = unit * 22 + 0x10;
        model = unit * 6 + 4;
        for (i = 0; i < 3; i++) {
            if (isMs) {
                used = D_00286608[part][i];
            } else {
                used = D_00286680[part - 0x10C][i];
            }
            if (used) {
                if (joint->type == 2) {
                    B3D_RemoveChildModel(model);
                } else if (joint->type == 1) {
                    B3D_RemoveChildModel(model + joint->sub);
                }
                B3D_DelModel(model);
                B3D_DelTextureDictionary(txd);
                if (isMs) {
                    B3D_DelModel(model + joint->sub);
                    B3D_DelTextureDictionary(txd + joint->sub);
                }
                txd++;
                model++;
            }
        }
        joint->type = 0;
        joint->sub = 0;
        break;
    case 1:
        for (j = 0; j < 8; j++) {
            if (D_00287138[part - 0x27][j] == 1) {
                B3D_RemoveGeometry(unit + 1, D_00286FC0[j]);
            }
        }
        break;
    case 2:
        for (j = 0; j < 5; j++) {
            if (D_002873C8[part - 0x7F][j] == 1) {
                B3D_RemoveGeometry(unit + 1, D_00286FD0[j]);
            }
        }
        break;
    case 3:
        for (j = 0; j < 5; j++) {
            if (D_002872D0[part - 0x4E][j] == 1) {
                B3D_RemoveGeometry(unit + 1, D_00286FC8[j]);
            }
        }
        break;
    case 4:
        if (D_002872A0[part - 0xDD] == 1) {
            B3D_RemoveGeometry(unit + 1, 0x14);
        }
        break;
    case 5:
        if (D_00287270[part - 0xAE] == 1) {
            B3D_RemoveGeometry(unit + 1, 0x13);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        word = info->unk6[unit];
        if ((word & 0x3FFF) >= 0x1A) {
            if ((word & 0x3FFF) < 0x47) {
                return;
            }
            if ((word >> 14) == 2) {
                return;
            }
        }
        if (LDMS_REM_FIXED->equip[LDMS_REM_FIXED->item[part].equipNo].jointType < 2) {
            B3D_RemoveChildModel(unit + 0x16);
            B3D_DelModel(unit + 0x16);
        } else if ((word & 0xC000) == 0) {
            part -= 0x19C;
            if (part >= 0x17) {
                part += 0x1A1;
            }
            B3D_RemoveGeometry(unit + 1, D_00287970[part]);
        }
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        B3D_RemoveGeometry(unit + 1, 6);
        if (part >= 0x16B && part <= 0x173) {
            if (body != 0xFFFF && D_00286FD8[body][2] == 1) {
                B3D_ModelSetNodeDisp(unit + 1, 4, 0);
            }
            D_004EFB08[unit] = 1;
            if (part == 0x16E) {
                B3D_RemoveGeometry(unit + 1, 0x28);
                B3D_RemoveGeometry(unit + 1, 0x29);
                B3D_RemoveGeometry(unit + 1, 0x2A);
                B3D_RemoveGeometry(unit + 1, 0x2B);
            }
        }
        break;
    }
    txd = unit * 22 + slot;
    B3D_DelTextureDictionary(txd);
}

/* from work/b089/func_0012E288.c */
/* Returns the address of chunk `index` of a packed file: data plus the offset stored in its header table at +0xC. */
void *func_0012E288(void *data, s32 index)
{
    return (u8 *)data + ((s32 *)data)[index + 3];
}

/* from work/b089/SLC_InitLoadBg.c */
/* Resets the background loader state (no task, nothing loaded, no background selected). */
void SLC_InitLoadBg(void)
{
    D_004EFB10 = 0;
    D_004EFB14 = 0;
    D_004EFB18 = -1;
    D_004EFB1A = -1;
    D_004EFB1C = 0;
}

/* from work/b089/SLC_StartLoadBg.c */
/* Starts loading background `bgNo` (optionally building its scene); unloads/cancels the previous one first. */
void SLC_StartLoadBg(s16 bgNo, u8 build)
{
    Task *task;
    SlcBgLoadState *state;
    s32 result;
    s32 handle;
    void *data;

    if (bgNo != D_004EFB1A) {
        if (D_004EFB1A != -1) {
            if (D_004EFB1C == 1) {
                B3D_DelScene(0);
                B3D_DelTextureDictionary(0x42);
                D_004EFB1C = 0;
            }
            if (D_004EFB10 != 0) {
                state = (SlcBgLoadState *)D_004EFB10->state;
                if (state->readId != -1) {
                    DISC_ReadCancel(state->readId);
                }
                SYS_DelTask(D_004EFB10);
                D_004EFB10 = 0;
            }
        } else {
            /* nothing loaded yet (this dead store shapes the original's code layout) */
            task = 0;
        }
    } else {
        if (D_004EFB1C == 1) {
            D_004EFB14 = 1;
            return;
        }
        if (D_004EFB10 != 0) {
            /* the original writes into the task itself here, not into its state */
            ((SlcBgLoadState *)D_004EFB10)->build = build;
            return;
        }
        result = FIFO_CheckID(DISC_GetFifoId(D_00287BD0[bgNo].fileId), 0);
        if (result == 1) {
            if (build == result) {
                handle = FIFO_GetHandle(DISC_GetFifoId(D_00287BD0[bgNo].fileId));
                FIFO_LockMemory(handle);
                data = FIFO_GetAddress(handle);
                B3D_SetTextureDictionary(func_0012E6E8(data, 1), 0x42);
                B3D_SetScene(func_0012E6E8(data, 0), 0x42, 0);
                FIFO_UnLockMemory(handle);
                D_004EFB1C = build;
            }
            D_004EFB14 = result;
            return;
        }
    }

    task = SYS_RgstTask(func_0012E568, 8, 0xFF);
    state = (SlcBgLoadState *)task->state;
    D_004EFB10 = task;
    state->readId = -1;
    state->build = build;
    state->step = 0;
    state->file = D_00287BD0[bgNo];
    D_004EFB14 = 0;
    D_004EFB18 = bgNo;
    D_004EFB1C = 0;
}

/* from work/b089/SLC_LoadIsEndBg.c */
/* Returns nonzero once the background load has finished. */
s32 SLC_LoadIsEndBg(void)
{
    return D_004EFB14;
}

/* from work/b089/SLC_CancelLoadBg.c */
/* Cancels a background load in progress: aborts the disc read and deletes the loader task. */
void SLC_CancelLoadBg(void)
{
    if (D_004EFB10 != 0) {
        SlcBgLoadState *state = (SlcBgLoadState *)D_004EFB10->state;
        if (state->readId != -1) {
            DISC_ReadCancel(state->readId);
        }
        SYS_DelTask(D_004EFB10);
        D_004EFB10 = 0;
    }
}

/* from work/b089/func_0012E568.c */
/* Background loader task: reads the background file, then optionally builds its textures and scene and frees the buffer. */
void func_0012E568(Task *task)
{
    SlcBgLoadState *state = (SlcBgLoadState *)task->state;
    s32 step = state->step;
    s32 result;
    s32 handle;
    void *data;

    switch (step) {
    case 0:
        state->readId = _DISC_RegistReadFile(state->file.fileId, 4, 0xFFFFFFFF);
        if (state->readId != -1) {
            state->step = 1;
        }
        break;
    case 1:
        result = DISC_ReadEndChk(state->readId);
        if (result == step) {
            if (state->build == 0) {
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(state->file.fileId)));
                D_004EFB1C = 0;
            } else {
                handle = FIFO_GetHandle(DISC_GetFifoId(state->file.fileId));
                FIFO_LockMemory(handle);
                data = FIFO_GetAddress(handle);
                B3D_SetTextureDictionary(func_0012E6E8(data, 1), 0x42);
                B3D_SetScene(func_0012E6E8(data, 0), 0x42, 0);
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
                D_004EFB1C = result;
            }
            state->readId = -1;
            SYS_DelTask(task);
            D_004EFB10 = 0;
            D_004EFB1A = D_004EFB18;
            D_004EFB14 = 1;
        }
        break;
    }
}

/* from work/b089/func_0012E6E8.c */
/* Returns the address of chunk `index` of a packed file, with the header offset rounded down to 4 bytes. */
void *func_0012E6E8(void *data, u8 index)
{
    return (u8 *)data + ((((u32 *)data)[index + 3] >> 2) << 2);
}

/* from work/b089/SLC_InitLoadCamera.c */
/* Resets the camera data loader state. */
void SLC_InitLoadCamera(void)
{
    D_004EFB20 = 0;
    D_004EFB24 = -1;
    D_004EFB2C = -1;
    D_004EFB30 = 0;
    D_004EFB28 = 0;
}

/* from work/b090/SLC_StartLoadCamera.c */
/* Starts (or keeps) loading the opening camera animation; picks a new random camera when needed. */
void SLC_StartLoadCamera(u8 mode)
{
    SlcCameraLoadWork *work;
    s32 handle;
    s32 count;
    s32 i;
    u8 *tbl;

    if (SLC_LOAD_TASK == NULL) {
        if (mode == 1) {
            if (D_004EFB2C == -1) {
                if (D_004EFB24 != -1 && func_0012EE10() != mode && D_004EFB30 < 10
                    && FIFO_CheckID(DISC_GetFifoId(D_004EFB24), 0) == mode) {
                    handle = FIFO_GetHandle(DISC_GetFifoId(D_004EFB24));
                    FIFO_LockMemory(handle);
                    D_004EFB2C = B3D_SetAnimation(FIFO_GetAddress(handle), 2);
                    FIFO_UnLockMemory(handle);
                    D_004EFB28 = mode;
                    return;
                }
            } else if (func_0012EE10() == mode) {
                B3D_DelAnimation(D_004EFB2C);
            } else if (D_004EFB30 < 10) {
                D_004EFB28 = mode;
                return;
            } else {
                B3D_DelAnimation(D_004EFB2C);
            }
        } else {
            if (D_004EFB2C != -1) {
                if (func_0012EE10() == 1) {
                    B3D_DelAnimation(D_004EFB2C);
                } else if (D_004EFB30 < 10) {
                    D_004EFB28 = 1;
                    return;
                } else {
                    B3D_DelAnimation(D_004EFB2C);
                }
            } else if (D_004EFB24 != -1 && func_0012EE10() != 1 && D_004EFB30 < 10
                       && FIFO_CheckID(DISC_GetFifoId(D_004EFB24), 0) == 1) {
                D_004EFB28 = 1;
                return;
            }
        }
    } else {
        if (func_0012EE10() == 1) {
            work = (SlcCameraLoadWork *)SLC_LOAD_TASK->state;
            if (work->readId != -1) {
                DISC_ReadCancel(work->readId);
            }
            SYS_DelTask(SLC_LOAD_TASK);
            D_004EFB20 = 0;
        } else if (D_004EFB30 < 10) {
            work = (SlcCameraLoadWork *)SLC_LOAD_TASK->state;
            work->mode = mode;
            return;
        } else {
            work = (SlcCameraLoadWork *)SLC_LOAD_TASK->state;
            if (work->readId != -1) {
                DISC_ReadCancel(work->readId);
            }
            SYS_DelTask(SLC_LOAD_TASK);
            D_004EFB20 = 0;
        }
    }

    D_004EFB20 = (s32)SYS_RgstTask(func_0012EB00, 3, 0xFF);
    work = (SlcCameraLoadWork *)SLC_LOAD_TASK->state;
    work->readId = -1;
    work->mode = mode;
    work->step = 0;
    D_004EFB30 = ((RND_Godo0() >> 8) * 5) >> 24;
    count = 0;
    i = 0;
    tbl = (u8 *)0x1FDDB89; /* fixed game data +0xB89: six character slots, 0xFF = empty */
    for (; i < 6; i++) {
        if (*(u8 *)(i + (s32)tbl) != 0xFF) { /* integer form and split "i = 0" needed to match */
            count++;
        }
    }
    if (count == 1 && D_004EFB30 == 2) {
        D_004EFB30 = RND_Godo0() >> 31;
    }
    D_004EFB24 = D_004EFB30 + 0x2DA;
    func_0012EC30();
    D_004EFB28 = 0;
}

/* from work/b090/SLC_LoadIsEndCamera.c */
/* Returns nonzero once the camera animation load has finished. */
s32 SLC_LoadIsEndCamera(void)
{
    return D_004EFB28;
}

/* from work/b090/SLC_GetOPCamera.c */
/* Returns the index of the currently selected opening camera. */
s32 SLC_GetOPCamera(void)
{
    return D_004EFB30;
}

/* from work/b090/SLC_CancelLoadCamera.c */
/* Cancels a pending camera load: aborts the disc read and deletes the loader task. */
void SLC_CancelLoadCamera(void)
{
    if (D_004EFB20 != NULL) {
        SlcCameraLoadWork *work = (SlcCameraLoadWork *)D_004EFB20->state;
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
        }
        SYS_DelTask(D_004EFB20);
        D_004EFB20 = NULL;
    }
}

/* from work/b090/func_0012EB00.c */
/* Camera loader task: reads the camera file, optionally registers it as animation 2, then finishes. */
void func_0012EB00(Task *task)
{
    SlcCameraLoadWork *work = (SlcCameraLoadWork *)task->state;
    s32 handle;

    switch (work->step) {
    case 0:
        work->readId = _DISC_RegistReadFile(D_004EFB24, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->step = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            if (work->mode == 0) {
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(D_004EFB24)));
            } else {
                handle = FIFO_GetHandle(DISC_GetFifoId(D_004EFB24));
                FIFO_LockMemory(handle);
                D_004EFB2C = B3D_SetAnimation(FIFO_GetAddress(handle), 2);
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
            }
            work->readId = -1;
            SYS_DelTask(task);
            D_004EFB20 = NULL;
            D_004EFB28 = 1;
        }
        break;
    }
}

/* from work/b090/func_0012EC30.c */
/* Picks the opening camera (file id and camera index) from the MS kinds of the five sortie slots. */
void func_0012EC30(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (SLC_GAME_DATA->sortie[i] != 0xFFFF) {
            /* MS record lookup written as "shift the whole block by msNo records" (needed to match) */
            switch (((SlcGameData *)((u8 *)SLC_GAME_DATA + SLC_GAME_DATA->unit[SLC_GAME_DATA->sortie[i]].msNo * sizeof(SlcMsRec)))->ms[0].kind) {
            case 0x12C: case 0x12D: case 0x12E:
                D_004EFB24 = 0x36B;
                D_004EFB30 = 10;
                break;
            case 0x14E: case 0x14F:
                D_004EFB24 = 0x383;
                D_004EFB30 = 11;
                break;
            case 0x14D:
                D_004EFB24 = 0x38A;
                D_004EFB30 = 12;
                break;
            case 0x158:
                D_004EFB24 = 0x398;
                D_004EFB30 = 14;
                break;
            case 0x15B: case 0x15C:
                D_004EFB24 = 0x38F;
                D_004EFB30 = 13;
                break;
            case 0x150: case 0x151:
                D_004EFB24 = 0x39E;
                D_004EFB30 = 15;
                break;
            case 0x154: case 0x155:
                D_004EFB24 = 0x3A6;
                D_004EFB30 = 16;
                break;
            case 0x152: case 0x153:
                D_004EFB24 = 0x3AE;
                D_004EFB30 = 17;
                break;
            case 0x15D:
                D_004EFB24 = 0x3B6;
                D_004EFB30 = 18;
                break;
            case 0x15E:
                D_004EFB24 = 0x3CA;
                D_004EFB30 = 19;
                break;
            case 0x13B: case 0x13C:
                D_004EFB24 = 0x374;
                D_004EFB30 = 20;
                break;
            case 0x141: case 0x142:
                D_004EFB24 = 0x3C1;
                D_004EFB30 = 21;
                break;
            case 0x13F: case 0x140:
                D_004EFB24 = 0x3C1;
                D_004EFB30 = 22;
                break;
            case 0x159: case 0x15A:
                D_004EFB24 = 0x398;
                D_004EFB30 = 23;
                break;
            case 0x13D: case 0x13E:
                D_004EFB24 = 0x362;
                D_004EFB30 = 24;
                break;
            case 0x129: case 0x12A: case 0x12B:
                D_004EFB24 = 0x37C;
                D_004EFB30 = 25;
                break;
            }
        }
    }
}

/* from work/b090/func_0012EE10.c */
/* Returns 1 if any of the five sortie slots holds a unit whose MS kind belongs to the special camera set. */
s32 func_0012EE10(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (SLC_GAME_DATA->sortie[i] != 0xFFFF) {
            /* MS record lookup written as "shift the whole block by msNo records" (needed to match) */
            switch (((SlcGameData *)((u8 *)SLC_GAME_DATA + SLC_GAME_DATA->unit[SLC_GAME_DATA->sortie[i]].msNo * sizeof(SlcMsRec)))->ms[0].kind) {
            case 0x129: case 0x12A: case 0x12B: case 0x12C: case 0x12D: case 0x12E:
            case 0x13B: case 0x13C: case 0x13D: case 0x13E: case 0x13F: case 0x140: case 0x141: case 0x142:
            case 0x14D: case 0x14E: case 0x14F: case 0x150: case 0x151: case 0x152: case 0x153: case 0x154: case 0x155:
            case 0x158:
            case 0x15B: case 0x15C: case 0x15D: case 0x15E:
                return 1;
            }
        }
    }
    return 0;
}
