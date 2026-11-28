
// ===== MOVIE_PlayStart @ 001283f8

int MOVIE_PlayStart(undefined4 param_1,int param_2,int param_3,undefined4 *param_4)

{
  undefined2 uVar1;
  short sVar2;
  ushort uVar3;
  undefined4 uVar4;
  int iVar5;
  long lVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  uint uVar11;
  char *pcVar12;
  int iVar13;
  int iVar14;
  float fVar15;
  undefined4 uStack_e0;
  undefined *puStack_dc;
  uint uStack_d8;
  uint uStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined4 uStack_c8;
  int iStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined1 auStack_b0 [4];
  undefined4 uStack_ac;
  int iStack_a8;
  int iStack_a4;
  
  pcVar12 = &DAT_004ef680;
  iVar13 = 0;
  if ((DAT_004ef680 != '\0') && (DAT_004ef680 != '\x03')) {
    iVar13 = 1;
    while (((pcVar12 = pcVar12 + 0x28, iVar13 < 4 && (*pcVar12 != '\0')) && (*pcVar12 != '\x03'))) {
      iVar13 = iVar13 + 1;
    }
  }
  uStack_ac = param_1;
  iStack_a8 = param_2;
  iStack_a4 = param_3;
  if (iVar13 == 4) {
    PS2_SysError3(0x3b6fb0,0,0,0,0);
    iVar5 = param_4[4];
  }
  else {
    iVar5 = param_4[4];
  }
  uVar11 = (uint)*(ushort *)((int)param_4 + 0xe);
  if (iVar5 == 0x21) {
    uVar11 = (uVar11 & 0x7fff) << 1;
  }
  memset(&uStack_e0,0,0x30);
  uStack_c0 = param_4[4];
  uStack_e0 = param_4[5];
  puStack_dc = &DAT_005b8d80;
  uStack_d8 = (uint)*(ushort *)(param_4 + 3);
  uStack_d0 = 3;
  uStack_cc = 2;
  uStack_d4 = uVar11;
  iStack_c4 = mwPlyCalcWorkCprmSfd(&uStack_e0);
  lVar6 = FIFO_GetMemory(iVar13 + 0xd822,
                         iStack_c4 +
                         (uint)*(ushort *)(param_4 + 3) * (uint)*(ushort *)((int)param_4 + 0xe) * 4
                         + 0x100);
  *(int *)(pcVar12 + 0xc) = (int)lVar6;
  if (lVar6 < 0) {
    PS2_SysError3(0x3b6fd0,0,0,0,0);
  }
  FIFO_LockMemory(*(undefined4 *)(pcVar12 + 0xc));
  uStack_c8 = FIFO_GetAddress(*(undefined4 *)(pcVar12 + 0xc));
  if ((param_4[4] == 0x31) || (param_4[4] == 0x41)) {
    uStack_bc = 1;
  }
  else {
    uStack_bc = 2;
  }
  uVar4 = mwPlyCreateSofdec(&uStack_e0);
  *(undefined4 *)(pcVar12 + 0x14) = uVar4;
  pcVar12[1] = '\x01';
  *pcVar12 = '\x01';
  pcVar12[8] = '\0';
  pcVar12[9] = '\0';
  pcVar12[10] = '\0';
  pcVar12[0xb] = '\0';
  *(undefined4 *)(pcVar12 + 4) = param_4[4];
  *(undefined4 *)(pcVar12 + 0x18) = *param_4;
  *(undefined4 *)(pcVar12 + 0x1c) = param_4[1];
  uVar4 = param_4[2];
  *(int *)(pcVar12 + 0x10) = iVar13;
  *(undefined4 *)(pcVar12 + 0x20) = uVar4;
  iVar5 = FIFO_GetAddress(*(undefined4 *)(pcVar12 + 0xc));
  *(uint *)(pcVar12 + 0x24) = iVar5 + iStack_c4 + 0x100U & 0xffffff00;
  B3D_MakeNullTexture(0x20,*(undefined2 *)(param_4 + 3),*(undefined2 *)((int)param_4 + 0xe),0,0,
                      *(int *)(pcVar12 + 0x10) + 0x40);
  iVar5 = B3D_GetTexture(*(int *)(pcVar12 + 0x10) + 0x40);
  *(undefined1 *)(iVar5 + 1) = 0xff;
  iVar5 = B3D_GetDmaData(*(undefined4 *)(pcVar12 + 0x10));
  *(undefined2 *)(iVar5 + 4) = 3;
  *(undefined4 *)(iVar5 + 0x14) = 0x102;
  *(undefined **)(iVar5 + 0x18) = &DAT_00457280 + iVar13 * 0x26100;
  *(code **)(iVar5 + 0xc) = B3D_MakeMoviePacketCB;
  *(ushort *)(iVar5 + 2) = *(ushort *)(iVar5 + 2) | 1;
  *(undefined4 *)(iVar5 + 0x10) = 0;
  *(short *)(iVar5 + 0x1c) = *(short *)(pcVar12 + 0x10) + 0x40;
  *(undefined2 *)(iVar5 + 0x24) = 0;
  *(undefined2 *)(iVar5 + 0x26) = 0;
  *(undefined2 *)(iVar5 + 0x28) = *(undefined2 *)(param_4 + 3);
  uVar1 = *(undefined2 *)((int)param_4 + 0xe);
  *(undefined4 *)(iVar5 + 0x20) = 0;
  *(undefined2 *)(iVar5 + 0x2a) = uVar1;
  if (param_4[4] == 0x21) {
    *(undefined4 *)(iVar5 + 0x2c) = 1;
  }
  else {
    *(undefined4 *)(iVar5 + 0x2c) = 0;
  }
  B3D_LinkDmaData(*(undefined4 *)(pcVar12 + 0x10));
  DISC_GetPtId(&uStack_ac,auStack_b0);
  if (iStack_a4 == 0) {
    mwPlyStartAfs(*(undefined4 *)(pcVar12 + 0x14),auStack_b0[0],uStack_ac);
  }
  else {
    mwPlyStartAfsLp(*(undefined4 *)(pcVar12 + 0x14),auStack_b0[0],uStack_ac);
    *(uint *)(pcVar12 + 8) = *(uint *)(pcVar12 + 8) | 4;
  }
  if (iStack_a8 == 0) {
    iVar5 = B3D_Get2DDrawPrim(*(int *)(pcVar12 + 0x10) + 0x23a);
    if (*(char *)(param_4 + 6) == '\0') {
      *(undefined1 *)(iVar5 + 0xd) = 0;
    }
    else if (*(char *)(param_4 + 6) == '\x01') {
      *(undefined1 *)(iVar5 + 0xd) = 1;
    }
    else {
      *(undefined1 *)(iVar5 + 0xd) = 3;
    }
    *(undefined1 *)(iVar5 + 0xc) = 3;
    *(undefined2 *)(iVar5 + 8) = 0x4108;
    puVar10 = (undefined1 *)(iVar5 + 0x18);
    puVar9 = (undefined1 *)(iVar5 + 0x1b);
    sVar2 = *(short *)(pcVar12 + 0x10);
    puVar8 = (undefined1 *)(iVar5 + 0x1a);
    *(undefined1 *)(iVar5 + 0xf) = 3;
    iVar14 = 3;
    *(undefined1 *)(iVar5 + 0xe) = 0xff;
    *(short *)(iVar5 + 0x98) = sVar2 + 0x40;
    puVar7 = (undefined1 *)(iVar5 + 0x19);
    *(undefined2 *)(iVar5 + 0x5e) = 0;
    *(undefined2 *)(iVar5 + 0x58) = 0;
    uVar1 = *(undefined2 *)(param_4 + 3);
    *(undefined2 *)(iVar5 + 0x62) = 0;
    *(undefined2 *)(iVar5 + 0x5a) = uVar1;
    *(undefined2 *)(iVar5 + 0x5c) = uVar1;
    *(undefined2 *)(iVar5 + 0x60) = 0;
    uVar1 = *(undefined2 *)((int)param_4 + 0xe);
    *(undefined2 *)(iVar5 + 100) = uVar1;
    *(undefined2 *)(iVar5 + 0x66) = uVar1;
    fVar15 = *(float *)(pcVar12 + 0x18);
    *(float *)(iVar5 + 0x74) = fVar15;
    *(float *)(iVar5 + 0x68) = fVar15;
    uVar3 = *(ushort *)(param_4 + 3);
    *(float *)(iVar5 + 0x6c) = fVar15 + (float)uVar3;
    *(float *)(iVar5 + 0x70) = fVar15 + (float)uVar3;
    fVar15 = *(float *)(pcVar12 + 0x1c);
    *(float *)(iVar5 + 0x7c) = fVar15;
    *(float *)(iVar5 + 0x78) = fVar15;
    fVar15 = fVar15 + (float)*(ushort *)((int)param_4 + 0xe);
    *(float *)(iVar5 + 0x80) = fVar15;
    *(float *)(iVar5 + 0x84) = fVar15;
    uVar4 = *(undefined4 *)(pcVar12 + 0x20);
    *(undefined4 *)(iVar5 + 0x88) = uVar4;
    *(undefined4 *)(iVar5 + 0x94) = uVar4;
    *(undefined4 *)(iVar5 + 0x90) = uVar4;
    *(undefined4 *)(iVar5 + 0x8c) = uVar4;
    do {
      *puVar10 = 0xff;
      iVar14 = iVar14 + -1;
      *puVar7 = 0xff;
      puVar10 = puVar10 + 4;
      *puVar8 = 0xff;
      puVar7 = puVar7 + 4;
      *puVar9 = 0xff;
      puVar8 = puVar8 + 4;
      puVar9 = puVar9 + 4;
    } while (-1 < iVar14);
    B3D_Link2DDrawPrim(*(int *)(pcVar12 + 0x10) + 0x23a);
    *(uint *)(pcVar12 + 8) = *(uint *)(pcVar12 + 8) | 0x10;
  }
  return iVar13;
}



// ===== MOVIE_Main @ 001281c0

void MOVIE_Main(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  long lVar6;
  char *pcVar7;
  int iVar8;
  int aiStack_f0 [2];
  int iStack_e8;
  int iStack_e4;
  int iStack_e0;
  
  pcVar7 = &DAT_004ef680;
  iVar8 = 3;
  do {
    if (pcVar7[1] == '\x01') {
      mwPlyGetCurFrm(*(undefined4 *)(pcVar7 + 0x14),aiStack_f0);
      iVar2 = B3D_GetDmaData(*(undefined4 *)(pcVar7 + 0x10));
      if (aiStack_f0[0] == 0) {
        *(undefined4 *)(iVar2 + 0x20) = 0;
LAB_001282f0:
        uVar4 = *(uint *)(pcVar7 + 8);
      }
      else {
        lVar6 = FUN_001292f0(aiStack_f0);
        if ((lVar6 != 0) && (lVar6 = FUN_00129300(), lVar6 == 0)) {
          *(undefined4 *)(iVar2 + 0x20) = 0;
          goto LAB_001282f0;
        }
        if (iStack_e8 == 1) {
          mwPlyFxCnvFrmMbARGB8888
                    (*(undefined4 *)(pcVar7 + 0x14),aiStack_f0,*(undefined4 *)(pcVar7 + 0x24));
          uVar3 = *(undefined4 *)(pcVar7 + 0x24);
        }
        else if ((*(int *)(pcVar7 + 4) == 0x11) || (*(int *)(pcVar7 + 4) != 0x21)) {
          FUN_00129098(*(undefined4 *)(pcVar7 + 0x24),aiStack_f0[0],iStack_e4 * iStack_e0 * 4);
          uVar3 = *(undefined4 *)(pcVar7 + 0x24);
        }
        else {
          mwPlyFxCnvFrmMbARGB8888(*(undefined4 *)(pcVar7 + 0x14),aiStack_f0,aiStack_f0[0]);
          FUN_00129098(*(undefined4 *)(pcVar7 + 0x24),aiStack_f0[0],iStack_e4 * iStack_e0 * 4);
          uVar3 = *(undefined4 *)(pcVar7 + 0x24);
        }
        *(undefined4 *)(iVar2 + 0x20) = uVar3;
        if ((*(uint *)(pcVar7 + 8) & 1) == 0) {
          *(uint *)(pcVar7 + 8) = *(uint *)(pcVar7 + 8) | 1;
        }
        mwPlyRelCurFrm(*(undefined4 *)(pcVar7 + 0x14));
        uVar4 = *(uint *)(pcVar7 + 8);
      }
      if ((uVar4 & 0x11) == 0x11) {
        iVar2 = B3D_Get2DDrawPrim(*(int *)(pcVar7 + 0x10) + 0x23a);
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) | 1;
      }
      cVar1 = mwPlyGetStat(*(undefined4 *)(pcVar7 + 0x14));
      *pcVar7 = cVar1;
      if ((cVar1 == '\x03') || (((*(uint *)(pcVar7 + 8) & 2) != 0 && (cVar1 == '\0')))) {
        mwPlyDestroy(*(undefined4 *)(pcVar7 + 0x14));
        B3D_UnLinkDmaData(*(undefined4 *)(pcVar7 + 0x10));
        if ((*(uint *)(pcVar7 + 8) & 0x10) != 0) {
          iVar5 = B3D_GetTexture(*(int *)(pcVar7 + 0x10) + 0x40);
          iVar2 = *(int *)(pcVar7 + 0x10);
          if (*(char *)(iVar5 + 3) == '\x01') {
            B3D_UnlockTexture(iVar2 + 0x40);
            iVar2 = *(int *)(pcVar7 + 0x10);
          }
          B3D_DelTexture(iVar2 + 0x40);
          B3D_UnLink2DDrawPrim(*(int *)(pcVar7 + 0x10) + 0x23a);
        }
        FIFO_UnLockMemory(*(undefined4 *)(pcVar7 + 0xc));
        FIFO_OpenMemory(*(undefined4 *)(pcVar7 + 0xc));
        FIFO_FreeMemory(*(undefined4 *)(pcVar7 + 0xc));
        pcVar7[1] = '\0';
        *pcVar7 = '\x03';
      }
    }
    iVar8 = iVar8 + -1;
    pcVar7 = pcVar7 + 0x28;
    if (iVar8 < 0) {
      return;
    }
  } while( true );
}



// ===== MOVIE_GetStat @ 00128e78

undefined1 MOVIE_GetStat(uint param_1)

{
  return (&DAT_004ef680)[(param_1 & 0xff) * 0x28];
}



// ===== MOVIE_VSyncWait @ 00129050

void MOVIE_VSyncWait(void)

{
  mwPlySwitchToIdle();
  return;
}



// ===== MOVIE_InitSystem @ 00128130

void MOVIE_InitSystem(void)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  
  memset(&uStack_30,0,0x20);
  uStack_28 = 1;
  uStack_2c = 1;
  uStack_30 = 0x426fc28f;
  uStack_24 = 0;
  mwPlyInitSfdFx(&uStack_30);
  iVar2 = 3;
  puVar1 = &DAT_004ef680;
  do {
    *puVar1 = 0;
    iVar2 = iVar2 + -1;
    puVar1[1] = 0;
    *(undefined4 *)(puVar1 + 4) = 0;
    *(undefined4 *)(puVar1 + 8) = 0;
    *(undefined4 *)(puVar1 + 0x14) = 0;
    *(undefined4 *)(puVar1 + 0x18) = 0;
    *(undefined4 *)(puVar1 + 0x1c) = 0;
    *(undefined4 *)(puVar1 + 0x20) = 0;
    *(undefined4 *)(puVar1 + 0x10) = 0;
    puVar1 = puVar1 + 0x28;
  } while (-1 < iVar2);
  return;
}


