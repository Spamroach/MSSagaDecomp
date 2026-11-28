
// ===== dvCiReqRd @ 00201738

int dvCiReqRd(long param_1,int param_2,long param_3)

{
  undefined1 uVar1;
  long lVar2;
  int iVar3;
  undefined8 uVar4;
  int iVar5;
  int iVar6;
  
  if (param_1 == 0) {
    uVar4 = 0x3bff28;
  }
  else if (param_2 < 0) {
    uVar4 = 0x3bff40;
  }
  else {
    if (param_3 != 0) {
      iVar6 = (int)param_1;
      if (*(char *)(iVar6 + 2) == '\x02') {
        return 0;
      }
      if (param_2 == 0) {
        *(undefined1 *)(iVar6 + 2) = 1;
        return 0;
      }
      lVar2 = SRD_Create();
      *(int *)(iVar6 + 0x1c) = (int)lVar2;
      if (lVar2 == 0) {
        return 0;
      }
      iVar3 = *(int *)(iVar6 + 8) - *(int *)(iVar6 + 0xc);
      *(undefined1 *)(iVar6 + 0x44) = dvg_ci_cdrmode;
      iVar5 = param_2;
      if (iVar3 <= param_2) {
        iVar5 = iVar3;
      }
      *(undefined1 *)(iVar6 + 0x45) = DAT_00363221;
      uVar1 = DAT_00363222;
      *(int *)(iVar6 + 0x10) = iVar5;
      *(undefined1 *)(iVar6 + 0x46) = uVar1;
      *(int *)(iVar6 + 0x18) = (int)param_3;
      InvalidDCache(param_3,(int)param_3 + iVar5 * 0x800 + -1);
      lVar2 = SRD_ReqRdDvd(*(undefined4 *)(iVar6 + 0x1c),
                           *(int *)(iVar6 + 0x20) + *(int *)(iVar6 + 0xc),
                           *(undefined4 *)(iVar6 + 0x10),*(undefined4 *)(iVar6 + 0x18),iVar6 + 0x44)
      ;
      if (lVar2 == 0) {
        SRD_Destroy(*(undefined4 *)(iVar6 + 0x1c));
        return 0;
      }
      if (dvg_ci_rdmode == 1) {
        sceCdSync(0);
        SRD_WaitForExecServer();
        SRD_ExecServer();
        SRD_WaitComplete(*(undefined4 *)(iVar6 + 0x1c));
        SRD_Destroy(*(undefined4 *)(iVar6 + 0x1c));
        *(undefined4 *)(iVar6 + 0x1c) = 0;
        iVar5 = *(int *)(iVar6 + 0x10);
        *(int *)(iVar6 + 0x14) = param_2;
        *(undefined1 *)(iVar6 + 2) = 1;
        *(int *)(iVar6 + 0xc) = *(int *)(iVar6 + 0xc) + iVar5;
      }
      else {
        *(undefined1 *)(iVar6 + 2) = 2;
        iVar5 = *(int *)(iVar6 + 0x10);
      }
      return iVar5;
    }
    uVar4 = 0x3bff60;
  }
  dvci_call_errfn(param_1,uVar4);
  return 0;
}



// ===== dvCiExecHndl @ 00201128

void dvCiExecHndl(int param_1)

{
  undefined8 uVar1;
  undefined4 uVar2;
  
  if (*(int *)(param_1 + 0x1c) == 0) {
    return;
  }
  SVM_LockVar();
  uVar1 = SRD_GetStat(*(undefined4 *)(param_1 + 0x1c));
  switch(uVar1) {
  case 0:
    *(undefined1 *)(param_1 + 2) = 0;
    uVar2 = *(undefined4 *)(param_1 + 0x1c);
    break;
  case 1:
  case 2:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
    goto switchD_00201174_caseD_1;
  case 3:
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x10);
    uVar2 = *(undefined4 *)(param_1 + 0x1c);
    *(undefined1 *)(param_1 + 2) = 1;
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + *(int *)(param_1 + 0x10);
    break;
  case 9:
    uVar2 = *(undefined4 *)(param_1 + 0x1c);
    *(undefined1 *)(param_1 + 2) = 3;
    break;
  default:
switchD_00201174_default:
    SVM_UnlockVar();
    return;
  }
  SRD_Destroy(uVar2);
  *(undefined4 *)(param_1 + 0x1c) = 0;
switchD_00201174_caseD_1:
  goto switchD_00201174_default;
}



// ===== dvCiExecServer @ 002011f0

void dvCiExecServer(void)

{
  long lVar1;
  char *pcVar2;
  int iVar3;
  
  lVar1 = SVM_TestAndSet(0x362530);
  if (lVar1 != 0) {
    pcVar2 = &dvg_ci_obj;
    iVar3 = 0x27;
    do {
      if (*pcVar2 == '\x01') {
        dvCiExecHndl(pcVar2);
      }
      iVar3 = iVar3 + -1;
      pcVar2 = pcVar2 + 0x48;
    } while (-1 < iVar3);
    dvci_execserver_enter_flg = 0;
  }
  return;
}



// ===== dvCiOpen @ 00201498

long dvCiOpen(long param_1,undefined8 param_2,long param_3)

{
  long lVar1;
  long lVar2;
  long lVar3;
  int iVar4;
  undefined8 uVar5;
  undefined1 *puVar6;
  
  if (param_1 == 0) {
    uVar5 = 0x3bfe50;
  }
  else if (param_3 == 0) {
    lVar1 = FUN_00201440();
    puVar6 = (undefined1 *)lVar1;
    if (lVar1 != 0) {
      lVar2 = dvci_get_fstate(param_1,puVar6 + 0x20);
      iVar4 = *(int *)(puVar6 + 0x24);
      if (iVar4 == 0) {
        dvci_conv_fname(param_1,0x3630e0);
        ADXPS2_PrintfErr(0x3bfed0,0x3630e0);
        SRD_SetHistory(0x8300);
        sceCdSync(0);
        SRD_SetHistory(0x8301);
        lVar3 = dvCiCdSearchFile(puVar6 + 0x20,0x3630e0);
        if (lVar3 == 0) {
          dvci_call_errfn(0,0x3bfef8);
          FUN_00201478(lVar1);
          return 0;
        }
        puVar6[1] = 0;
        iVar4 = *(int *)(puVar6 + 0x24);
      }
      else {
        puVar6[1] = 1;
      }
      *(uint *)(puVar6 + 8) = iVar4 + 0x7ffU >> 0xb;
      *puVar6 = 1;
      *(int *)(puVar6 + 4) = iVar4;
      *(undefined4 *)(puVar6 + 0xc) = 0;
      *(undefined4 *)(puVar6 + 0x18) = 0;
      *(undefined4 *)(puVar6 + 0x10) = 0;
      *(undefined4 *)(puVar6 + 0x14) = 0;
      puVar6[2] = 0;
      *(undefined4 *)(puVar6 + 0x1c) = 0;
      if (lVar2 == 1) {
        *(undefined4 *)(puVar6 + 8) = 0x7fffffff;
      }
      return lVar1;
    }
    uVar5 = 0x3bfea0;
  }
  else {
    uVar5 = 0x3bfe78;
  }
  dvci_call_errfn(0,uVar5);
  return 0;
}



// ===== dvCiGetStat @ 002019c8

undefined1 dvCiGetStat(long param_1)

{
  undefined1 uVar1;
  
  if (param_1 == 0) {
    dvci_call_errfn(0,0x3bff28);
    uVar1 = 0;
  }
  else {
    uVar1 = *(undefined1 *)((int)param_1 + 2);
  }
  return uVar1;
}


