
// ===== ADXM_SetupThrd @ 001f3470

void ADXM_SetupThrd(long param_1)

{
  undefined4 *puVar1;
  undefined1 auStack_50 [24];
  undefined4 uStack_38;
  
  adxm_waiting_main_th_flag = 0;
  if (adxm_init_level == 0) {
    SVM_Init(param_1,0,adxps2_build);
    SVM_SetCbLock(0x1f27a0,0);
    SVM_SetCbUnlock(0x1f2828,0);
    DAT_004f68ec = 0;
    DAT_004f68e8 = 0;
    DAT_004f68f4 = 0;
    DAT_004f68f0 = 0;
    if (param_1 == 0) {
      DAT_003584f8 = 0x19;
      DAT_003584f4 = 0x18;
      DAT_003584e0 = 1;
      DAT_003584e4 = 8;
      DAT_003584ec = 0x10;
      DAT_003584f0 = 0x12;
    }
    else {
      puVar1 = (undefined4 *)param_1;
      DAT_003584f4 = puVar1[4];
      DAT_003584e0 = *puVar1;
      DAT_003584e4 = puVar1[1];
      DAT_003584ec = puVar1[2];
      DAT_003584f0 = puVar1[3];
      DAT_003584f8 = puVar1[5];
    }
    adxm_id_main = GetThreadId();
    ReferThreadStatus(adxm_id_main,auStack_50);
    adxm_main_prio_def = uStack_38;
    FUN_001f3060();
    FUN_001f31c0();
    FUN_001f3248();
    FUN_001f32d0();
    ChangeThreadPriority(adxm_id_main,DAT_003584f4);
    SVM_SetCbBdr(6,0x1f2980,0);
  }
  adxm_init_level = adxm_init_level + 1;
  return;
}



// ===== ADXM_ExecMain @ 001f3da8

void ADXM_ExecMain(void)

{
  ADXMNG_CallMainServerFunctions();
  return;
}



// ===== ADXPS2_ExecServer @ 001f4000

void ADXPS2_ExecServer(void)

{
  ADXM_Lock();
  if (adxps2_exec_svr == 0) {
    adxps2_exec_svr = 1;
    ADXM_Unlock();
    ADXT_ExecServer();
    ADXT_ExecFsSvr();
    adxps2_exec_svr = 0;
    return;
  }
  ADXM_Unlock();
  return;
}



// ===== ADXPS2_ExecServerEx @ 001f3f40

undefined8 ADXPS2_ExecServerEx(void)

{
  if (adxps2_exec_svr == 0) {
    adxps2_exec_svr = 1;
    ADXT_ExecServer();
    ADXT_ExecFsSvr();
    adxps2_exec_svr = 0;
  }
  return 0;
}



// ===== adxm_fs_proc @ 001f2be0

void adxm_fs_proc(void)

{
  while (adxm_fs_loop == 0) {
    adxm_fs_cnt = adxm_fs_cnt + 1;
    adxm_fsproc_exec_flag = 1;
    if (adxm_debug_bgcl != 0) {
      REG_GS_BGCOLOR = (ulong)adxm_debug_bgcl;
    }
    SVM_ExecSvrFs();
    if (adxm_debug_bgcl != 0) {
      REG_GS_BGCOLOR = 0;
    }
    adxm_fsproc_exec_flag = 0;
    if (adxm_fs_loop != 0) break;
    FUN_001f2f80();
  }
  adxm_fs_exit = 1;
  ExitDeleteThread();
  return;
}



// ===== adxm_mwidle_proc @ 001f2cd0

void adxm_mwidle_proc(void)

{
  int iVar1;
  long lVar2;
  
  while (adxm_mwidle_loop == 0) {
    adxm_mwidle_cnt = adxm_mwidle_cnt + 1;
    adxm_mwidleproc_exec_flag = 1;
    lVar2 = SVM_ExecSvrMwIdle();
    adxm_mwidleproc_exec_flag = 0;
    if (adxm_goto_border_flag == 1) {
      adxm_goto_border_flag = 0;
      FUN_001f2f80();
    }
    if (lVar2 == 0) {
      lVar2 = FUN_001f3438();
      if ((lVar2 == 1) && (iVar1 = FUN_001f2f98(adxm_id_usridle), iVar1 == adxm_id_usridle)) {
        FUN_001f2f30(adxm_id_usridle);
      }
      if (adxm_goto_border_flag != 1) {
        FUN_001f43f8();
        adxm_idle_sleep_flg = 1;
      }
      FUN_001f2f80();
    }
  }
  adxm_mwidle_exit = 1;
  ExitDeleteThread();
  return;
}



// ===== adxm_safe_proc @ 001f29e8

void adxm_safe_proc(void)

{
  while (adxm_safe_loop == 0) {
    adxm_safe_trap();
  }
  adxm_safe_exit = 1;
  ExitDeleteThread();
  return;
}



// ===== adxm_vsync_proc @ 001f2ad8

void adxm_vsync_proc(void)

{
  long lVar1;
  
  while (adxm_vsync_loop == 0) {
    adxm_vsync_cnt = adxm_vsync_cnt + 1;
    FUN_001f3000(adxm_id_mwidle);
    if (adxm_idle_sleep_flg == 0) {
      FUN_001f43f8();
    }
    adxm_idle_sleep_flg = 0;
    lVar1 = FUN_001f3438();
    if (lVar1 == 1) {
      FUN_001f3000(adxm_id_usridle);
    }
    ADXPS2_WakeupMainThrd();
    adxm_vsyncproc_exec_flag = 1;
    SVM_ExecSvrVsync();
    adxm_vsyncproc_exec_flag = 0;
    FUN_001f2f80();
  }
  adxm_vsync_exit = 1;
  ExitDeleteThread();
  return;
}



// ===== ADXPS2_WakeupMainThrd @ 001f3e48

void ADXPS2_WakeupMainThrd(void)

{
  int iVar1;
  int aiStack_50 [12];
  
  if ((adxm_waiting_main_th_flag == 1) &&
     (((ReferThreadStatus(adxm_id_main,aiStack_50), aiStack_50[0] == 4 || (aiStack_50[0] == 0xc)) &&
      (iVar1 = WakeupThread(adxm_id_main), iVar1 == adxm_id_main)))) {
    adxm_waiting_main_th_flag = 0;
  }
  return;
}



// ===== ADXPS2_SleepMainThrd @ 001f3ec8

void ADXPS2_SleepMainThrd(void)

{
  adxm_waiting_main_th_flag = 1;
  FUN_001f2f80();
  return;
}



// ===== ADXPS2_ResumeIdleThrd @ 001f3dc0

void ADXPS2_ResumeIdleThrd(void)

{
  int iVar1;
  long lVar2;
  
  iVar1 = FUN_001f2f98(adxm_id_mwidle);
  if (iVar1 == adxm_id_mwidle) {
    FUN_001f2f30(adxm_id_mwidle);
  }
  lVar2 = FUN_001f3438();
  if ((lVar2 == 1) && (iVar1 = FUN_001f2f98(adxm_id_usridle), iVar1 == adxm_id_usridle)) {
    FUN_001f2f30(adxm_id_usridle);
    return;
  }
  return;
}



// ===== adxf_LoadPtBothNw @ 001efb60

long adxf_LoadPtBothNw(undefined8 param_1,undefined8 param_2,undefined8 param_3,long param_4,
                      undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined8 param_8,
                      int param_9,int param_10,undefined1 param_11)

{
  long lVar1;
  char *pcVar2;
  undefined4 *__s;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined1 auStack_68 [4];
  undefined4 uStack_64;
  undefined4 uStack_60;
  
  uStack_70 = param_5;
  uStack_64 = param_6;
  uStack_60 = param_7;
  if (adxf_ldptnw_last_stat == 2) {
    ADXERR_CallErrFunc1(0x3bd798);
    return -1;
  }
  if (adxf_ldptnw_hn != 0) {
    FUN_001f0a70();
    adxf_ldptnw_hn = 0;
  }
  adxf_ldptnw_ptid = -1;
  adxf_ldptnw_last_stat = 1;
  if (param_9 == 0) {
    pcVar2 = s_E1110701__tmpbuf__is_null__load_p_003bd7d8;
  }
  else {
    if (0 < param_10) {
      lVar1 = adxf_ChkPrmPt(param_1,param_8);
      if (lVar1 < 0) {
        adxf_ldptnw_last_stat = 4;
        return lVar1;
      }
      if (adxf_ldptnw_ptid < 0) {
        adxf_ldptnw_last_stat = 2;
        adxf_flno = 0;
        __s = (undefined4 *)param_8;
        adxf_ldptnw_ptid = (int)param_1;
        memset(__s,0,0x11c);
        *(undefined4 **)(&adxf_ptinfo + (int)param_1 * 4) = __s;
        *__s = 0;
        if (param_4 == 0) {
          lVar1 = FUN_001f0930(param_2,param_3);
          adxf_ldptnw_hn = (int)lVar1;
          if (lVar1 != 0) {
            lVar1 = FUN_001f1a08(param_2,param_3,__s + 4,&uStack_70,&uStack_6c,auStack_68);
            if (lVar1 < 0) {
              adxf_ldptnw_last_stat = 4;
              return lVar1;
            }
            __s[0x45] = uStack_6c;
LAB_001efd58:
            *(undefined1 *)((int)__s + 0xe) = 0;
            *(undefined1 *)((int)__s + 0xf) = param_11;
            if (param_10 < 0) {
              param_10 = param_10 + 0x7ff;
            }
            adxf_ldpt_rdsct = param_10 >> 0xb;
            __s[0x44] = uStack_70;
            adxf_ldpt_buf = param_9;
            lVar1 = FUN_001f1048(adxf_ldptnw_hn,adxf_ldpt_rdsct);
            if (lVar1 < 0) {
              FUN_001f0a70(adxf_ldptnw_hn);
              adxf_ldptnw_last_stat = 4;
              return lVar1;
            }
            __s[2] = 0;
            return 0;
          }
        }
        else {
          lVar1 = FUN_001f0750(param_4,uStack_70,uStack_64,uStack_60);
          adxf_ldptnw_hn = (int)lVar1;
          if (lVar1 != 0) {
            strncpy((char *)(__s + 4),(char *)param_4,0x100);
            __s[0x45] = uStack_64;
            goto LAB_001efd58;
          }
        }
        pcVar2 = s_E9040804_can_t_open_file__load_p_003bd860;
      }
      else {
        pcVar2 = s_E0042401_multi_load_partition__l_003bd830;
      }
      ADXERR_CallErrFunc1(pcVar2);
      adxf_ldptnw_last_stat = 4;
      return -1;
    }
    pcVar2 = s_E1110702__tbsize__<__0_(load_par_003bd808;
  }
  ADXERR_CallErrFunc1(pcVar2);
  adxf_ldptnw_last_stat = 4;
  return -3;
}



// ===== ADXF_GetPtStat @ 001efed8

undefined8 ADXF_GetPtStat(undefined8 param_1)

{
  undefined8 uVar1;
  
  FUN_001f1cf8();
  uVar1 = FUN_001eff10(param_1);
  FUN_001f1d10();
  return uVar1;
}



// ===== ADXF_ExecServer @ 001f1378

void ADXF_ExecServer(void)

{
  FUN_001f1cf8();
  FUN_001f13a0();
  FUN_001f1d10();
  return;
}


