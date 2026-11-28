
// ===== sceGsPutDispEnv @ 0025b6a0

void sceGsPutDispEnv(undefined8 *param_1)

{
  int iVar1;
  
  iVar1 = sceGsGetGParam();
  if (*(short *)(iVar1 + 6) == 1) {
    REG_GS_PMODE = *param_1;
    REG_GS_DISPFB1 = param_1[2];
    REG_GS_DISPLAY1 = param_1[3];
    REG_GS_EXTDATA = param_1[4];
  }
  else {
    REG_GS_PMODE = *param_1;
    REG_GS_SMODE2 = param_1[1];
    REG_GS_DISPFB2 = param_1[2];
    REG_GS_DISPLAY2 = param_1[3];
    REG_GS_BGCOLOR = param_1[4];
  }
  return;
}



// ===== sceGsSetDefDispEnv @ 0025b328

void sceGsSetDefDispEnv(undefined8 *param_1,short param_2,short param_3,short param_4,short param_5,
                       short param_6)

{
  short sVar1;
  short *psVar2;
  undefined8 uVar3;
  long lVar4;
  ulong uVar5;
  ushort uVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iStack_90;
  int iStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  
  iVar11 = (int)param_4;
  iVar10 = (int)param_3;
  iVar13 = (int)param_5;
  iVar12 = (int)param_6;
  psVar2 = (short *)sceGsGetGParam();
  uVar6 = psVar2[1];
  if (uVar6 - 2 < 2) {
LAB_0025b3c8:
    uStack_84 = 0;
    uStack_88 = 0;
    iStack_8c = 0;
    iStack_90 = 0;
  }
  else {
    lVar4 = FUN_0025b278();
    if (lVar4 == 0) {
      uVar6 = psVar2[1];
      goto LAB_0025b3c8;
    }
    FUN_0025b318(psVar2[1],&iStack_90,(uint)&iStack_90 | 4,(uint)&iStack_90 | 8,
                 (uint)&iStack_90 | 0xc);
    uVar6 = psVar2[1];
  }
  sVar1 = *psVar2;
  *param_1 = 0x66;
  uVar3 = 2;
  if ((*psVar2 != 0) && (uVar3 = 3, psVar2[2] == 0)) {
    uVar3 = 1;
  }
  param_1[1] = uVar3;
  param_1[2] = ((long)(int)param_2 & 0xfU) << 0xf | ((long)(iVar10 + 0x3f >> 6) & 0x3fU) << 9;
  if (uVar6 == 2) {
    if (sVar1 != 1) {
      if (iVar10 == 0) {
        trap(7);
      }
      lVar4 = (long)iStack_90 + 0x27c;
      iVar12 = iVar12 + iStack_8c + 0x19;
LAB_0025b5a8:
      iVar14 = (iVar10 + 0x9ff) / iVar10;
      param_1[3] = (long)(iVar14 + -1) << 0x17 | (long)(iVar14 * iVar10 + -1) << 0x20 |
                   iVar13 * iVar14 + lVar4 & 0xfffU | (long)(iVar11 + -1) << 0x2c |
                   ((long)iVar12 & 0xfffU) << 0xc;
      goto LAB_0025b670;
    }
    if (iVar10 == 0) {
      trap(7);
    }
    iVar14 = (iVar10 + 0x9ff) / iVar10;
    uVar8 = ((long)(iVar12 + iStack_8c + 0x32) & 0xfffU) << 0xc;
    uVar9 = (long)(iVar14 + -1) << 0x17;
    uVar5 = (long)(iVar14 * iVar10 + -1) << 0x20;
    uVar7 = (long)(iVar13 * iVar14) + (long)iStack_90 + 0x27c & 0xfff;
    if (psVar2[2] == 0) {
LAB_0025b560:
      lVar4 = (long)(iVar11 + -1);
      uVar9 = uVar9 | uVar5;
    }
    else {
      uVar9 = uVar9 | uVar5;
      lVar4 = (long)(iVar11 * 2 + -1);
    }
  }
  else {
    if (uVar6 != 3) {
      if (uVar6 == 0x50) {
        param_1[3] = (long)(iVar11 + -1) << 0x2c | (long)(iVar10 * 2 + -1) << 0x20 |
                     (long)((0x2d0 - iVar10) / 2 << 1) + (long)iStack_90 +
                     (long)(iVar13 << 1) + 0xe8 & 0xfffU | 0x800000 |
                     ((long)(iVar12 + iStack_8c + 0x23) & 0xfffU) << 0xc;
      }
      else {
        scePrintf(0x3c6f68);
      }
      goto LAB_0025b670;
    }
    if (sVar1 != 1) {
      if (iVar10 == 0) {
        trap(7);
      }
      lVar4 = (long)iStack_90 + 0x290;
      iVar12 = iVar12 + iStack_8c + 0x24;
      goto LAB_0025b5a8;
    }
    if (iVar10 == 0) {
      trap(7);
    }
    iVar14 = (iVar10 + 0x9ff) / iVar10;
    uVar8 = ((long)(iVar12 + iStack_8c + 0x48) & 0xfffU) << 0xc;
    uVar9 = (long)(iVar14 + -1) << 0x17;
    uVar5 = (long)(iVar14 * iVar10 + -1) << 0x20;
    uVar7 = (long)(iVar13 * iVar14) + (long)iStack_90 + 0x290 & 0xfff;
    if (psVar2[2] == 0) goto LAB_0025b560;
    uVar9 = uVar9 | uVar5;
    lVar4 = (long)(iVar11 * 2 + -1);
  }
  param_1[3] = uVar9 | uVar7 | lVar4 << 0x2c | uVar8;
LAB_0025b670:
  param_1[4] = 0;
  return;
}


