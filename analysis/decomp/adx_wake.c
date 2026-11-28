
// ===== FUN_001f2ee0 @ 001f2ee0

void FUN_001f2ee0(long param_1)

{
  int aiStack_40 [12];
  
  if ((param_1 != 0) &&
     ((iReferThreadStatus(param_1,aiStack_40), aiStack_40[0] == 4 || (aiStack_40[0] == 0xc)))) {
    iWakeupThread(param_1);
  }
  return;
}



// ===== FUN_001f2f30 @ 001f2f30

void FUN_001f2f30(long param_1)

{
  int aiStack_40 [12];
  
  if ((param_1 != 0) &&
     ((ReferThreadStatus(param_1,aiStack_40), aiStack_40[0] == 4 || (aiStack_40[0] == 0xc)))) {
    WakeupThread(param_1);
  }
  return;
}



// ===== FUN_001f2f98 @ 001f2f98

undefined8 FUN_001f2f98(long param_1)

{
  undefined8 uVar1;
  int aiStack_50 [12];
  
  uVar1 = 0;
  if (param_1 != 0) {
    ReferThreadStatus(param_1,aiStack_50);
    if ((aiStack_50[0] != 8) && (aiStack_50[0] != 0xc)) {
      return 0;
    }
    uVar1 = ResumeThread(param_1);
  }
  return uVar1;
}



// ===== FUN_001f43f8 @ 001f43f8

void FUN_001f43f8(void)

{
  if (DAT_004f68f0 != (code *)0x0) {
    (*DAT_004f68f0)(DAT_004f68f4);
  }
  return;
}


