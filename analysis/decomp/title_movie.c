// ref to 001283f8 from 0052b880 in FUN_0052b3f0
// ref to 001283f8 from 0052bd74 in FUN_0052b3f0

// ===== FUN_0052b3f0 @ 0052b3f0

/* WARNING: Function: dptofp replaced with injection: dptofp */

void FUN_0052b3f0(undefined8 param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  double dVar4;
  long lVar5;
  char cVar6;
  undefined4 uVar7;
  undefined8 uVar8;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined2 uStack_74;
  undefined2 uStack_72;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined1 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined1 uStack_5c;
  
  puVar1 = *(undefined4 **)((int)param_1 + 4);
  switch(*puVar1) {
  case 0:
    uStack_a0 = 0x43fa0000;
    uStack_90 = 0xc3fa0000;
    uStack_98 = 0x43fa0000;
    uStack_9c = 0x43fa0000;
    uStack_88 = 0xc3fa0000;
    uStack_8c = 0xc3fa0000;
    func_0x00116e30(&uStack_a0,&uStack_90,0);
    func_0x00119728(3);
    iVar2 = func_0x00119cd0(3);
    *(undefined1 *)(iVar2 + 0x11) = 0;
    *(undefined2 *)(iVar2 + 0x12) = 0xffff;
    *(undefined1 *)(iVar2 + 0x4c) = 0;
    *(undefined1 *)(iVar2 + 0x4d) = 0;
    *(undefined1 *)(iVar2 + 0x4e) = 0;
    *(undefined1 *)(iVar2 + 0x4f) = 0;
    *(undefined4 *)(iVar2 + 0x18) = 0;
    *(undefined4 *)(iVar2 + 0x1c) = 0;
    *(undefined4 *)(iVar2 + 0x34) = 0x3f800000;
    *(undefined4 *)(iVar2 + 0x38) = 0x447a0000;
    *(ushort *)(iVar2 + 0x20) = *(ushort *)(iVar2 + 0x20) | 7;
    dVar4 = (double)func_0x00135578(0x3fc6571860000000);
    *(undefined2 *)(iVar2 + 0x22) = 0xffff;
    *(float *)(iVar2 + 0x3c) = (float)dVar4;
    *(float *)(iVar2 + 0x40) = (float)dVar4 / 1.3333334;
    func_0x0011b580(0,0xbf800000,0,0,*(undefined4 *)(iVar2 + 0x14));
    iVar2 = *(int *)(iVar2 + 0x14);
    *(undefined4 *)(iVar2 + 0x30) = 0;
    *(undefined4 *)(iVar2 + 0x38) = 0x41400000;
    *(undefined4 *)(iVar2 + 0x34) = 0;
    *puVar1 = 1;
  case 1:
    lVar5 = func_0x001094f8(0x6498,4,0xffffffffffffffff);
    puVar1[2] = (int)lVar5;
    if (lVar5 != -1) {
      *puVar1 = 2;
    }
    break;
  case 2:
    lVar5 = func_0x001098f0(*(undefined1 *)(puVar1 + 2));
    if (lVar5 != 1) {
      return;
    }
    FUN_0052bf20();
    if (*(char *)(puVar1 + 9) == '\0') {
      MCK_StartMcCheck();
      *puVar1 = 3;
      return;
    }
    goto LAB_0052b948;
  case 3:
    lVar5 = MCK_McCheckIsEnd();
    if (lVar5 != 1) {
      return;
    }
    FUN_0052ca50(1);
    FUN_0052c950(0x5e5,1);
    uVar3 = 4;
    goto LAB_0052b6cc;
  case 4:
    iVar2 = puVar1[3];
    puVar1[3] = iVar2 + 1;
    if ((iVar2 + 1 < 0x3c) && ((uRam003c98c0 & 0x800) == 0)) {
      return;
    }
    FUN_0052ca50(0);
    *puVar1 = 5;
    break;
  case 5:
    lVar5 = FUN_0052cbf8();
    if (lVar5 != 1) {
      return;
    }
    FUN_0052c950(0x5e5,0);
    FUN_0052c950(0x5e6,1);
    FUN_0052ca50(1);
    uVar3 = 6;
    goto LAB_0052b6cc;
  case 6:
    iVar2 = puVar1[3];
    puVar1[3] = iVar2 + 1;
    if ((iVar2 + 1 < 0x1e) && ((uRam003c98c0 & 0x800) == 0)) {
      return;
    }
    FUN_0052ca50(0);
    *puVar1 = 7;
    break;
  case 7:
    lVar5 = FUN_0052cbf8();
    if (lVar5 != 1) {
      return;
    }
    FUN_0052c950(0x5e6,0);
    FUN_0052c950(0x5e7,1);
    FUN_0052ca50(1);
    uVar3 = 8;
LAB_0052b6cc:
    *puVar1 = 0x17;
    puVar1[1] = uVar3;
    puVar1[3] = 0;
    break;
  case 8:
    iVar2 = puVar1[3];
    puVar1[3] = iVar2 + 1;
    if ((iVar2 + 1 < 0x1e) && ((uRam003c98c0 & 0x800) == 0)) {
      return;
    }
    FUN_0052ca50(0);
    *puVar1 = 9;
    break;
  case 9:
    lVar5 = FUN_0052cbf8();
    if (lVar5 != 1) {
      return;
    }
    FUN_0052c950(0x5e7,0);
    goto LAB_0052b948;
  case 10:
    lVar5 = FUN_0052cbf8();
    if (lVar5 != 1) {
      return;
    }
    *puVar1 = 0xb;
  case 0xb:
    if ((uRam003c98c0 & 0x9ff) == 0) {
      iVar2 = puVar1[3];
      puVar1[3] = iVar2 + 1;
      if (0x211 < iVar2 + 1) {
        FUN_0052ca50(0);
        *puVar1 = 0xc;
      }
    }
    else {
      func_0x00110200(0xfd);
      FUN_0052c950(0x5e9,0);
      FUN_0052c950(0x5ea,0);
      FUN_0052c950(0x5eb,1);
      FUN_0052c950(0x5ec,1);
      FUN_0052c950(0x5ed,1);
      FUN_0052c950(0x5f2,1);
      *puVar1 = 0x10;
    }
    break;
  case 0xc:
    lVar5 = FUN_0052cbf8();
    if (lVar5 != 1) {
      return;
    }
    func_0x00126800();
    func_0x00110460(0x29);
    FUN_0052c950(0x5e8,0);
    FUN_0052c950(0x5e9,0);
    FUN_0052c950(0x5ea,0);
    uStack_72 = 0x1c0;
    uStack_74 = 0x200;
    uStack_6c = 1;
    uStack_80 = 0;
    uStack_7c = 0;
    uStack_78 = 0;
    uStack_70 = 0;
    uStack_68 = 0;
    uStack_64 = 0;
    uStack_60 = 0;
    uStack_5c = 0;
    uVar3 = func_0x001283f8(0x6499,0,0,&uStack_80);
    uVar7 = 0xd;
    goto LAB_0052bd80;
  case 0xd:
    lVar5 = func_0x00128e78(*(undefined1 *)(puVar1 + 5));
    if ((lVar5 == 3) || (lVar5 = func_0x00128e78(*(undefined1 *)(puVar1 + 5)), lVar5 == 4)) {
      puVar1[3] = 0;
      *puVar1 = 0xf;
    }
    if ((uRam003c98c0 & 0x800) == 0) {
      return;
    }
    func_0x00128dc8(puVar1[5]);
    *puVar1 = 0xe;
    break;
  case 0xe:
    lVar5 = func_0x00128e78(*(undefined1 *)(puVar1 + 5));
    if (((lVar5 != 3) && (lVar5 = func_0x00128e78(*(undefined1 *)(puVar1 + 5)), lVar5 != 4)) &&
       (lVar5 = func_0x00128e78(*(undefined1 *)(puVar1 + 5)), lVar5 != 0)) {
      return;
    }
    puVar1[3] = 0;
    *puVar1 = 0xf;
    break;
  case 0xf:
    iVar2 = puVar1[3];
    puVar1[3] = iVar2 + 1;
    if (iVar2 + 1 < 0x1e) {
      return;
    }
LAB_0052b948:
    func_0x00112598(8);
    func_0x00110200(0x29);
    FUN_0052c950(0x5e8,1);
    FUN_0052c950(0x5e9,1);
    FUN_0052c950(0x5ea,1);
    puVar1[3] = 0;
    FUN_0052ca50(1);
    *puVar1 = 10;
    break;
  case 0x10:
    if ((uRam003c98a0 & 0x1000) == 0) {
      if ((uRam003c98a0 & 0x4000) != 0) {
        if (puVar1[4] == 1) {
          if ((uRam003c98c0 & 0x4000) == 0) {
            iVar2 = puVar1[4];
          }
          else {
            puVar1[4] = 0;
            func_0x00110200(0xfc);
            iVar2 = puVar1[4];
          }
          goto LAB_0052ba44;
        }
        puVar1[4] = puVar1[4] + 1;
        func_0x00110200(0xfc);
      }
LAB_0052ba40:
      iVar2 = puVar1[4];
    }
    else if (puVar1[4] == 0) {
      if ((uRam003c98c0 & 0x1000) == 0) goto LAB_0052ba40;
      puVar1[4] = 1;
      func_0x00110200(0xfc);
      iVar2 = puVar1[4];
    }
    else {
      puVar1[4] = puVar1[4] + -1;
      func_0x00110200(0xfc);
      iVar2 = puVar1[4];
    }
LAB_0052ba44:
    if (iVar2 == 0) {
      FUN_0052c950(0x5ee,0);
      FUN_0052c950(0x5ef,0);
      FUN_0052c950(0x5f0,0);
      FUN_0052c950(0x5f1,0);
      FUN_0052c950(0x5eb,1);
      FUN_0052c950(0x5ec,1);
      FUN_0052c950(0x5ed,1);
      FUN_0052c950(0x5f2,1);
    }
    else {
      FUN_0052c950(0x5eb,0);
      FUN_0052c950(0x5ec,0);
      FUN_0052c950(0x5ed,0);
      FUN_0052c950(0x5f2,0);
      FUN_0052c950(0x5ee,1);
      FUN_0052c950(0x5ef,1);
      FUN_0052c950(0x5f0,1);
      FUN_0052c950(0x5f1,1);
    }
    if ((uRam003c98c0 & 0x40) == 0) {
      return;
    }
    func_0x00110200(0xfd);
    FUN_0052ca50(0);
    *puVar1 = 0x11;
    break;
  case 0x11:
    lVar5 = FUN_0052cbf8();
    if (lVar5 != 1) {
      return;
    }
    FUN_0052c950(0x5e8,0);
    FUN_0052c950(0x5e9,0);
    FUN_0052c950(0x5ea,0);
    FUN_0052c950(0x5eb,0);
    FUN_0052c950(0x5ec,0);
    FUN_0052c950(0x5ed,0);
    FUN_0052c950(0x5ee,0);
    FUN_0052c950(0x5ef,0);
    FUN_0052c950(0x5f0,0);
    FUN_0052c950(0x5f1,0);
    FUN_0052c950(0x5f2,0);
    if (puVar1[4] == 0) {
      SL_StartGameDataLoad();
      SL_GameDataLoadPadOn();
      *puVar1 = 0x12;
    }
    else {
      INPUTCHARANAME_Start(0);
      *puVar1 = 0x13;
    }
    break;
  case 0x12:
    lVar5 = SL_GetGameDataLoadStat();
    if (lVar5 == 1) {
      func_0x00110460(0x29);
      SL_EndGameDataLoad();
      func_0x0010aab0(uRam01fff578);
      goto LAB_0052beb0;
    }
    if (lVar5 != 2) {
      return;
    }
    SL_EndGameDataLoad();
    func_0x0010f148(0);
    FUN_0052c950(0x5e8,1);
    FUN_0052c950(0x5eb,1);
    FUN_0052c950(0x5ec,1);
    FUN_0052c950(0x5ed,1);
    uVar8 = 0x5f2;
    goto LAB_0052bd0c;
  case 0x13:
    lVar5 = INPUTCHARANAME_IsEnd();
    if (lVar5 == 1) {
      func_0x00110460(0x29);
      *(undefined1 *)((int)puVar1 + 0x25) = 1;
      *puVar1 = 0x14;
      return;
    }
    if (lVar5 != 2) {
      return;
    }
    FUN_0052c950(0x5e8,1);
    FUN_0052c950(0x5ee,1);
    FUN_0052c950(0x5ef,1);
    FUN_0052c950(0x5f0,1);
    uVar8 = 0x5f1;
LAB_0052bd0c:
    FUN_0052c950(uVar8,1);
    FUN_0052ca50(1);
    *puVar1 = 0x17;
    puVar1[1] = 0x10;
    break;
  case 0x14:
    uStack_6c = 1;
    uStack_72 = 0x1c0;
    uStack_74 = 0x200;
    uStack_80 = 0;
    uStack_7c = 0;
    uStack_78 = 0;
    uStack_70 = 0;
    uStack_68 = 0;
    uStack_64 = 0;
    uStack_60 = 0;
    uStack_5c = 0;
    uVar3 = func_0x001283f8(0x6499,0,0,&uStack_80);
    uVar7 = 0x15;
LAB_0052bd80:
    puVar1[5] = uVar3;
    *puVar1 = uVar7;
    break;
  case 0x15:
    lVar5 = func_0x00128e78(*(undefined1 *)(puVar1 + 5));
    if (lVar5 == 3) {
      cVar6 = *(char *)((int)puVar1 + 0x25);
LAB_0052bdb8:
      if (cVar6 == '\x01') {
        func_0x00107c30(6,0);
        func_0x00107c30(0x16,0);
        uRam01fff5ae = 4;
        uRam01fff870 = 0xfffe;
        uRam01fff57a = 0x2d2;
      }
      *puVar1 = 0x18;
    }
    else {
      lVar5 = func_0x00128e78(*(undefined1 *)(puVar1 + 5));
      if (lVar5 == 4) {
        cVar6 = *(char *)((int)puVar1 + 0x25);
        goto LAB_0052bdb8;
      }
    }
    if ((uRam003c98c0 & 0x800) == 0) {
      return;
    }
    func_0x00128dc8(puVar1[5]);
    *puVar1 = 0x16;
    break;
  case 0x16:
    lVar5 = func_0x00128e78(*(undefined1 *)(puVar1 + 5));
    if (lVar5 == 3) {
      cVar6 = *(char *)((int)puVar1 + 0x25);
    }
    else {
      lVar5 = func_0x00128e78(*(undefined1 *)(puVar1 + 5));
      if (lVar5 == 4) {
        cVar6 = *(char *)((int)puVar1 + 0x25);
      }
      else {
        lVar5 = func_0x00128e78(*(undefined1 *)(puVar1 + 5));
        if (lVar5 != 0) {
          return;
        }
        cVar6 = *(char *)((int)puVar1 + 0x25);
      }
    }
    if (cVar6 == '\x01') {
      func_0x00107c30(6,0);
      func_0x00107c30(0x16,0);
      uRam01fff5ae = 4;
      uRam01fff870 = 0xfffe;
      uRam01fff57a = 0x2d2;
    }
LAB_0052beb0:
    *puVar1 = 0x18;
    break;
  case 0x17:
    lVar5 = FUN_0052cbf8();
    if (lVar5 == 1) {
      *puVar1 = puVar1[1];
      return;
    }
    return;
  case 0x18:
    func_0x00116f90(0);
    func_0x00119bd0(3);
    FUN_0052c860();
    func_0x0010f468(param_1);
    DAT_00545eb0 = 0;
  }
  return;
}


