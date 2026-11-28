
// ===== FUN_001f3060 @ 001f3060

void FUN_001f3060(void)

{
  undefined1 auStack_40 [4];
  code *pcStack_3c;
  undefined *puStack_38;
  undefined4 uStack_34;
  undefined *puStack_30;
  undefined4 uStack_2c;
  
  pcStack_3c = adxm_safe_proc;
  puStack_38 = &adxm_stack_safe;
  uStack_34 = 0x800;
  uStack_2c = adxm_main_prio_def;
  puStack_30 = &_gp;
  adxm_id_safe = CreateThread(auStack_40);
  StartThread(adxm_id_safe,0);
  if (adxm_id_safe != 0) {
    FUN_001f3000(adxm_id_safe);
  }
  ChangeThreadPriority(adxm_id_safe,DAT_003584e4);
  return;
}



// ===== FUN_001f31c0 @ 001f31c0

void FUN_001f31c0(void)

{
  undefined1 auStack_40 [4];
  code *pcStack_3c;
  undefined *puStack_38;
  undefined4 uStack_34;
  undefined *puStack_30;
  undefined4 uStack_2c;
  
  pcStack_3c = adxm_vsync_proc;
  puStack_38 = &adxm_stack_vsync;
  uStack_34 = 0x1000;
  uStack_2c = adxm_main_prio_def;
  puStack_30 = &_gp;
  adxm_id_vsync = CreateThread(auStack_40);
  StartThread(adxm_id_vsync,0);
  ChangeThreadPriority(adxm_id_vsync,DAT_003584ec);
  return;
}



// ===== FUN_001f3248 @ 001f3248

void FUN_001f3248(void)

{
  undefined1 auStack_40 [4];
  code *pcStack_3c;
  undefined *puStack_38;
  undefined4 uStack_34;
  undefined *puStack_30;
  undefined4 uStack_2c;
  
  pcStack_3c = adxm_fs_proc;
  puStack_38 = &adxm_stack_fs;
  uStack_34 = 0x1000;
  uStack_2c = adxm_main_prio_def;
  puStack_30 = &_gp;
  adxm_id_fs = CreateThread(auStack_40);
  StartThread(adxm_id_fs,0);
  ChangeThreadPriority(adxm_id_fs,DAT_003584f0);
  return;
}



// ===== FUN_001f32d0 @ 001f32d0

void FUN_001f32d0(void)

{
  undefined1 auStack_40 [4];
  code *pcStack_3c;
  undefined *puStack_38;
  undefined4 uStack_34;
  undefined *puStack_30;
  undefined4 uStack_2c;
  
  pcStack_3c = adxm_mwidle_proc;
  puStack_38 = &adxm_stack_mwidle;
  uStack_34 = 0x2000;
  uStack_2c = adxm_main_prio_def;
  puStack_30 = &_gp;
  adxm_id_mwidle = CreateThread(auStack_40);
  StartThread(adxm_id_mwidle,0);
  ChangeThreadPriority(adxm_id_mwidle,DAT_003584f8);
  FUN_001f3000(adxm_id_mwidle);
  return;
}



// ===== FUN_001f2f80 @ 001f2f80

void FUN_001f2f80(void)

{
  SleepThread();
  return;
}



// ===== FUN_001f3000 @ 001f3000

undefined8 FUN_001f3000(long param_1)

{
  undefined8 uVar1;
  int aiStack_50 [12];
  
  uVar1 = 0;
  if ((param_1 != 0) && (ReferThreadStatus(param_1,aiStack_50), aiStack_50[0] != 8)) {
    if (aiStack_50[0] == 0xc) {
      return 0;
    }
    uVar1 = SuspendThread(param_1);
  }
  return uVar1;
}



// ===== DISC_VsyncCbFunc @ 001090e8

undefined8 DISC_VsyncCbFunc(void)

{
  DAT_00437d60 = DAT_00437d60 + 1;
  ADXM_ExecVint(0);
  SYNC(0);
  EI();
  return 0;
}



// ===== ADXM_ExecVint @ 001f3d90

void ADXM_ExecVint(void)

{
  ADXPS2_ExecVint();
  return;
}



// ===== ADXPS2_ExecVint @ 001f3c68

undefined8 ADXPS2_ExecVint(undefined8 param_1)

{
  long lVar1;
  undefined8 uVar2;
  
  adxt_vsync_cnt = adxt_vsync_cnt + 1;
  if (adxps2_exec_vint == 0) {
    adxps2_exec_vint = 1;
    if (0 < adxm_init_level) {
      if (adxm_vsyncproc_exec_flag != 1) {
        FUN_001f2ee0(adxm_id_vsync);
      }
      if (adxm_fsproc_exec_flag != 1) {
        FUN_001f2ee0(adxm_id_fs);
      }
      lVar1 = FUN_001f3438();
      if ((lVar1 == 1) && (adxm_usrvsyncproc_exec_flag != 1)) {
        FUN_001f2ee0(adxm_id_usrvsync);
      }
      adxm_vint_cnt = adxm_vint_cnt + 1;
    }
    ADXMNG_CallVintServerFunctions();
    adxps2_exec_vint = 0;
  }
  if (adxm_old_cbf == (code *)0x0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (*adxm_old_cbf)(param_1);
  }
  return uVar2;
}


