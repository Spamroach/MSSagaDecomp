
// ===== adxm_lock @ 001f27a0

void adxm_lock(void)

{
  undefined8 uVar1;
  
  if (adxm_lock_level == 0) {
    uVar1 = GetThreadId();
    adxm_cur_prio = ChangeThreadPriority(uVar1,DAT_003584e0);
    adxm_cur_tid = (undefined4)uVar1;
    FUN_001f2f98(adxm_id_safe);
  }
  adxm_lock_level = adxm_lock_level + 1;
  return;
}



// ===== adxm_unlock @ 001f2828

void adxm_unlock(void)

{
  undefined8 uVar1;
  
  adxm_lock_level = adxm_lock_level + -1;
  if (adxm_lock_level == 0) {
    FUN_001f3000(adxm_id_safe);
    uVar1 = GetThreadId();
    ChangeThreadPriority(uVar1,adxm_cur_prio);
  }
  if (adxm_lock_level < 0) {
    adxm_lock_level = 0;
  }
  return;
}


