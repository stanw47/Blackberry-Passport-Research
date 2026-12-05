/* decompiled from bluetooth.default.so */
/* ==== _init @ 0001699c size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== entry @ 00017aac size=56 ==== */

void processEntry entry(void)

{
  int iVar1;
  
  iVar1 = DAT_00017ae8 + 0x17aba;
  if (*(char *)(DAT_00017ae4 + 0x17ab8) == '\0') {
    if (*(int *)(iVar1 + DAT_00017aec) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_00017af0 + 0x17ac8));
    }
    if (*(int *)(iVar1 + DAT_00017af4) != 0) {
      __deregister_frame_info(DAT_00017af8 + 0x17ad8);
    }
    *(undefined1 *)(DAT_00017afc + 0x17ae2) = 1;
  }
  return;
}


/* ==== _INIT_0 @ 00017b00 size=44 ==== */

void _INIT_0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_00017b2c + 0x17b0c;
  iVar1 = *(int *)(iVar3 + DAT_00017b30);
  if (iVar1 != 0) {
    __register_frame_info(DAT_00017b34 + 0x17b16,DAT_00017b38 + 0x17b18,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_00017b3c + 0x17b20) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_00017b40), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== bluetooth__get_bluetooth_interface @ 00017bac size=10 ==== */

void bluetooth__get_bluetooth_interface(void)

{
  (*(code *)&LAB_00017734)(DAT_00017bb4 + 0x17bb2);
  return;
}


/* ==== FUN_00017bb8 @ 00017bb8 size=40 ==== */

bool FUN_00017bb8(undefined4 param_1,undefined4 param_2)

{
  bool bVar1;
  
  bVar1 = *(int *)(DAT_00017be0 + 0x17bc2) == 0;
  if (bVar1) {
    extended_alog(DAT_00017be8 + 0x17bd6,0x256,6,DAT_00017bec + 0x17bda,DAT_00017be4 + 0x17bd2,
                  param_2);
  }
  return !bVar1;
}


/* ==== errno_to_status @ 00017da4 size=92 ==== */

undefined4 errno_to_status(int param_1)

{
  if (param_1 == 0xd) {
    return 9;
  }
  if (param_1 < 0xe) {
    if (param_1 == 1) {
      return 9;
    }
    if (param_1 < 2) {
      if (param_1 == 0) {
        return 0;
      }
    }
    else {
      if (param_1 == 0xb) {
        return 2;
      }
      if (param_1 == 0xc) {
        return 3;
      }
    }
  }
  else {
    if (param_1 == 0x30) {
      return 6;
    }
    if (param_1 < 0x31) {
      if (param_1 == 0x10) {
        return 4;
      }
      if (param_1 == 0x16) {
        return 7;
      }
    }
    else if ((param_1 == 0x101) || (param_1 == 0x104)) {
      return 10;
    }
  }
  return 1;
}


/* ==== FUN_00017e00 @ 00017e00 size=22 ==== */

undefined4 FUN_00017e00(void)

{
  undefined4 uVar1;
  undefined4 extraout_r2;
  undefined4 in_r3;
  undefined8 uVar2;
  
  uVar2 = FUN_00017bb8();
  if ((int)uVar2 == 0) {
    return 2;
  }
  uVar1 = (*(code *)PTR_errno_to_status_000371e0)
                    (0x30,(int)((ulonglong)uVar2 >> 0x20),extraout_r2,in_r3);
  return uVar1;
}


/* ==== FUN_00017e16 @ 00017e16 size=22 ==== */

undefined4 FUN_00017e16(void)

{
  undefined4 uVar1;
  undefined4 extraout_r2;
  undefined4 in_r3;
  undefined8 uVar2;
  
  uVar2 = FUN_00017bb8();
  if ((int)uVar2 == 0) {
    return 2;
  }
  uVar1 = (*(code *)PTR_errno_to_status_000371e0)
                    (0x30,(int)((ulonglong)uVar2 >> 0x20),extraout_r2,in_r3);
  return uVar1;
}


/* ==== FUN_00017e2c @ 00017e2c size=28 ==== */

undefined4 FUN_00017e2c(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = FUN_00017bb8();
  if (iVar2 == 0) {
    return 2;
  }
  btapi_cancel_pair_device(param_1);
  uVar1 = (*(code *)PTR_errno_to_status_000371e0)();
  return uVar1;
}


/* ==== FUN_00017e48 @ 00017e48 size=28 ==== */

undefined4 FUN_00017e48(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = FUN_00017bb8();
  if (iVar2 == 0) {
    return 2;
  }
  btapi_unbond_device(param_1);
  uVar1 = (*(code *)PTR_errno_to_status_000371e0)();
  return uVar1;
}


/* ==== FUN_00017e64 @ 00017e64 size=28 ==== */

undefined4 FUN_00017e64(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = FUN_00017bb8();
  if (iVar2 == 0) {
    return 2;
  }
  btapi_pair_device(param_1);
  uVar1 = (*(code *)PTR_errno_to_status_000371e0)();
  return uVar1;
}


/* ==== le_test_mode @ 000180d4 size=22 ==== */

undefined4 le_test_mode(void)

{
  undefined4 uVar1;
  undefined4 extraout_r2;
  undefined4 in_r3;
  undefined8 uVar2;
  
  uVar2 = FUN_00017bb8();
  if ((int)uVar2 == 0) {
    return 2;
  }
  uVar1 = (*(code *)PTR_errno_to_status_000371e0)
                    (0x30,(int)((ulonglong)uVar2 >> 0x20),extraout_r2,in_r3);
  return uVar1;
}


/* ==== dut_mode_send @ 000180ea size=22 ==== */

undefined4 dut_mode_send(void)

{
  undefined4 uVar1;
  undefined4 extraout_r2;
  undefined4 in_r3;
  undefined8 uVar2;
  
  uVar2 = FUN_00017bb8();
  if ((int)uVar2 == 0) {
    return 2;
  }
  uVar1 = (*(code *)PTR_errno_to_status_000371e0)
                    (0x30,(int)((ulonglong)uVar2 >> 0x20),extraout_r2,in_r3);
  return uVar1;
}


/* ==== dut_mode_configure @ 00018100 size=22 ==== */

undefined4 dut_mode_configure(void)

{
  undefined4 uVar1;
  undefined4 extraout_r2;
  undefined4 in_r3;
  undefined8 uVar2;
  
  uVar2 = FUN_00017bb8();
  if ((int)uVar2 == 0) {
    return 2;
  }
  uVar1 = (*(code *)PTR_errno_to_status_000371e0)
                    (0x30,(int)((ulonglong)uVar2 >> 0x20),extraout_r2,in_r3);
  return uVar1;
}


/* ==== get_remote_services @ 00018116 size=34 ==== */

undefined4 get_remote_services(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  if (param_1 == 0) {
    return 1;
  }
  iVar2 = FUN_00017bb8();
  if (iVar2 == 0) {
    return 2;
  }
  btapi_get_remote_services(param_1);
  uVar1 = (*(code *)PTR_errno_to_status_000371e0)();
  return uVar1;
}


/* ==== get_remote_service_record @ 00018138 size=54 ==== */

undefined4 get_remote_service_record(uint param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 1 - param_1;
  if (1 < param_1) {
    uVar3 = 0;
  }
  if (param_2 == 0) {
    uVar3 = uVar3 | 1;
  }
  if (uVar3 != 0) {
    return 1;
  }
  iVar2 = FUN_00017bb8();
  if (iVar2 == 0) {
    return 2;
  }
  btapi_get_remote_service_record(param_1,param_2);
  uVar1 = (*(code *)PTR_errno_to_status_000371e0)();
  return uVar1;
}


/* ==== set_remote_device_property @ 0001816e size=92 ==== */

undefined4 set_remote_device_property(uint param_1,int *param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 1 - param_1;
  if (1 < param_1) {
    uVar3 = 0;
  }
  if (param_2 == (int *)0x0) {
    uVar3 = uVar3 | 1;
  }
  uVar1 = 1;
  if (uVar3 == 0) {
    iVar2 = FUN_00017bb8(1);
    if (iVar2 != 0) {
      if (*param_2 == 10) {
        uVar1 = btapi_set_device_friendly_name(param_1,param_2[2]);
      }
      else {
        extended_alog(DAT_000181d0 + 0x181b0,0x34c,4,DAT_000181d4 + 0x181b6,DAT_000181cc + 0x181aa,
                      *param_2,param_3);
        uVar1 = 0x30;
      }
      uVar1 = (*(code *)PTR_errno_to_status_000371e0)(uVar1);
      return uVar1;
    }
    uVar1 = 2;
  }
  return uVar1;
}


/* ==== get_remote_device_property @ 000181d8 size=144 ==== */

undefined4 get_remote_device_property(int param_1,uint param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_1 == 0) {
    return 1;
  }
  iVar1 = FUN_00017bb8();
  if (iVar1 == 0) {
    return 2;
  }
  if (param_2 == 5) {
    uVar2 = btapi_get_device_tod(param_1);
    goto LAB_00016f58;
  }
  if (param_2 < 6) {
    if (param_2 == 3) {
      uVar2 = btapi_get_device_uuids(param_1);
      goto LAB_00016f58;
    }
    if (param_2 == 4) {
      uVar2 = btapi_get_device_cod(param_1);
      goto LAB_00016f58;
    }
  }
  else {
    if (param_2 == 0xb) {
      uVar2 = btapi_get_device_rssi(param_1);
      goto LAB_00016f58;
    }
    if (param_2 == 0xff) {
      uVar2 = btapi_get_device_timestamp(param_1);
      goto LAB_00016f58;
    }
    if (param_2 == 10) {
      uVar2 = btapi_get_device_name(param_1);
      goto LAB_00016f58;
    }
  }
  extended_alog(DAT_0001826c + 0x1824c,0x337,4,DAT_00018270 + 0x18250,DAT_00018268 + 0x18246,param_2
                ,param_3);
  uVar2 = 0x30;
LAB_00016f58:
  uVar2 = (*(code *)PTR_errno_to_status_000371e0)(uVar2);
  return uVar2;
}


/* ==== get_remote_device_properties @ 00018274 size=36 ==== */

undefined4 get_remote_device_properties(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  if (param_1 == 0) {
    return 1;
  }
  iVar2 = FUN_00017bb8();
  if (iVar2 == 0) {
    return 2;
  }
  btapi_get_device_properties(param_1);
  uVar1 = (*(code *)PTR_errno_to_status_000371e0)();
  return uVar1;
}


/* ==== bt_thread_init @ 00018296 size=18 ==== */

undefined4 bt_thread_init(void)

{
  (**(code **)(*(int *)(DAT_000182a8 + 0x182a0) + 0x28))(0);
  return 0;
}


/* ==== bt_thread_deinit @ 000182ac size=20 ==== */

void bt_thread_deinit(void)

{
  int *piVar1;
  
  piVar1 = (int *)(DAT_000182c0 + 0x182b6);
  (**(code **)(*piVar1 + 0x28))(1);
  *piVar1 = 0;
  return;
}


/* ==== bt_discovery_state @ 000182c4 size=70 ==== */

undefined4 bt_discovery_state(int param_1)

{
  int iVar1;
  code *pcVar2;
  
  if (param_1 == 0) {
    iVar1 = DAT_00018310 + 0x182d6;
  }
  else {
    iVar1 = DAT_0001830c + 0x182d0;
  }
  extended_alog(DAT_00018318 + 0x182e4,0x85,3,DAT_0001831c + 0x182ea,DAT_00018314 + 0x182de,iVar1);
  if (param_1 == 0) {
    pcVar2 = *(code **)(*(int *)(DAT_00018324 + 0x18302) + 0x14);
  }
  else {
    pcVar2 = *(code **)(*(int *)(DAT_00018320 + 0x182f6) + 0x14);
  }
  (*pcVar2)(param_1 != 0);
  return 0;
}


/* ==== bt_adapter_properties @ 00018328 size=338 ==== */

void bt_adapter_properties
               (void *param_1,char *param_2,undefined4 param_3,int param_4,undefined4 param_5,
               undefined4 param_6,undefined1 *param_7,int param_8,undefined1 *param_9,int param_10)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 local_ac;
  int local_a8;
  undefined4 local_a4 [2];
  undefined4 local_9c;
  int local_98 [2];
  undefined1 *local_90;
  int local_8c [2];
  char *local_84;
  int aiStack_80 [2];
  undefined1 *local_78;
  int aiStack_74 [2];
  undefined1 *local_6c;
  int aiStack_68 [2];
  undefined1 *local_60 [11];
  undefined1 auStack_34 [8];
  int local_2c;
  
  local_ac = param_6;
  piVar1 = *(int **)(DAT_00018480 + 0x1835e + DAT_0001847c);
  local_2c = *piVar1;
  local_a8 = param_4;
  local_a4[0] = param_3;
  memcpy(auStack_34,param_1,6);
  local_9c = param_5;
  iVar4 = 2;
  local_98[1] = 6;
  local_98[0] = 2;
  local_90 = auStack_34;
  if ((param_2 == (char *)0x0) || (*param_2 == '\0')) {
    iVar4 = 1;
  }
  else {
    local_8c[1] = strlen(param_2);
    local_8c[0] = 1;
    local_84 = param_2;
  }
  iVar5 = iVar4;
  if (local_a8 != -1) {
    iVar5 = iVar4 + 1;
    local_98[iVar4 * 3] = 4;
    local_98[iVar4 * 3 + 1] = 4;
    (&local_90)[iVar4 * 3] = (undefined1 *)&local_a8;
  }
  local_98[iVar5 * 3] = 5;
  local_98[iVar5 * 3 + 1] = 4;
  (&local_90)[iVar5 * 3] = (undefined1 *)local_a4;
  iVar4 = iVar5 + 1;
  local_98[iVar4 * 3] = 7;
  local_98[iVar4 * 3 + 1] = 4;
  iVar2 = iVar5 + 3;
  (&local_90)[iVar4 * 3] = (undefined1 *)&local_9c;
  iVar4 = iVar5 + 2;
  local_98[iVar4 * 3] = 9;
  local_98[iVar4 * 3 + 1] = 4;
  (&local_90)[iVar4 * 3] = (undefined1 *)&local_ac;
  iVar4 = iVar2;
  if (0 < param_8) {
    iVar4 = iVar5 + 4;
    local_98[iVar2 * 3] = 8;
    (&local_90)[iVar2 * 3] = param_7;
    local_98[iVar2 * 3 + 1] = param_8 * 6;
  }
  local_98[iVar4 * 3] = 3;
  local_98[iVar4 * 3 + 1] = param_10 << 4;
  piVar3 = (int *)(DAT_00018484 + 0x18426);
  (&local_90)[iVar4 * 3] = param_9;
  iVar5 = *piVar3;
  if ((iVar5 == 0) || (*(int *)(iVar5 + 8) == 0)) {
                    /* WARNING: Subroutine does not return */
    abort();
  }
  extended_hal_cback(DAT_0001848c + 0x18444,0xc4,3,DAT_00018494 + 0x18450,DAT_00018488 + 0x1843e,
                     DAT_00018490 + 0x1844a,0,iVar4 + 1,local_98);
  (**(code **)(*piVar3 + 8))(0,iVar4 + 1,local_98);
  if (local_2c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(0);
  }
  return;
}


/* ==== bt_adapter_radio_changed @ 00018498 size=114 ==== */

undefined4 bt_adapter_radio_changed(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  undefined4 uVar7;
  
  if (param_1 == 0) {
    piVar6 = (int *)(DAT_00018520 + 0x184d4);
    if ((*piVar6 == 0) || (*(int *)(*piVar6 + 4) == 0)) goto LAB_00018506;
    uVar2 = 0xd0;
    iVar3 = DAT_00018524 + 0x184e8;
    iVar1 = DAT_00018528 + 0x184ee;
    iVar4 = DAT_0001852c + 0x184f0;
    iVar5 = DAT_00018530 + 0x184f6;
    uVar7 = 0;
  }
  else {
    piVar6 = (int *)(DAT_0001850c + 0x184a6);
    if ((*piVar6 == 0) || (*(int *)(*piVar6 + 4) == 0)) {
LAB_00018506:
                    /* WARNING: Subroutine does not return */
      abort();
    }
    uVar2 = 0xce;
    uVar7 = 1;
    iVar3 = DAT_00018510 + 0x184c0;
    iVar1 = DAT_00018514 + 0x184c4;
    iVar4 = DAT_00018518 + 0x184c8;
    iVar5 = DAT_0001851c + 0x184ce;
  }
  extended_hal_cback(iVar1,uVar2,3,iVar5,iVar3,iVar4,uVar7);
  (**(code **)(*piVar6 + 4))(uVar7);
  return 0;
}


/* ==== bt_adapter_name @ 00018534 size=130 ==== */

void bt_adapter_name(char *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 local_28;
  size_t local_24;
  char *local_20;
  int local_1c;
  
  iVar1 = DAT_000185c0;
  piVar3 = *(int **)(DAT_000185b8 + 0x18542 + DAT_000185bc);
  local_1c = *piVar3;
  if (param_1 == (char *)0x0) {
    uVar2 = 0x16;
  }
  else {
    local_24 = strlen(param_1);
    local_28 = 1;
    iVar4 = *(int *)(iVar1 + 0x1855c);
    local_20 = param_1;
    if ((iVar4 == 0) || (*(int *)(iVar4 + 8) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_000185c8 + 0x1857c,0xde,3,DAT_000185d0 + 0x1858a,DAT_000185c4 + 0x18576,
                       DAT_000185cc + 0x18584,0,1,&local_28);
    (**(code **)(*(int *)(iVar1 + 0x1855c) + 8))(0,1,&local_28);
    uVar2 = 0;
  }
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}


/* ==== bt_adapter_bdaddr @ 000185d4 size=140 ==== */

void bt_adapter_bdaddr(void *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 local_30;
  undefined4 local_2c;
  undefined1 *local_28;
  undefined1 auStack_24 [8];
  int local_1c;
  
  iVar1 = DAT_00018668;
  piVar3 = *(int **)(DAT_00018660 + 0x185e4 + DAT_00018664);
  local_1c = *piVar3;
  if (param_1 == (void *)0x0) {
    uVar2 = 0x16;
  }
  else {
    memcpy(auStack_24,param_1,6);
    local_30 = 2;
    iVar4 = *(int *)(iVar1 + 0x18600);
    local_2c = 6;
    local_28 = auStack_24;
    if ((iVar4 == 0) || (*(int *)(iVar4 + 8) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_00018670 + 0x18624,0xed,3,DAT_00018678 + 0x18634,DAT_0001866c + 0x1861e,
                       DAT_00018674 + 0x1862c,0,1,&local_30);
    (**(code **)(*(int *)(iVar1 + 0x18600) + 8))(0,1,&local_30);
    uVar2 = 0;
  }
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}


/* ==== bt_adapter_scan_mode @ 0001867c size=128 ==== */

void bt_adapter_scan_mode(undefined4 param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 *local_28;
  undefined4 local_20;
  int local_1c;
  
  piVar3 = *(int **)(DAT_000186fc + 0x1868a + DAT_00018700);
  piVar2 = (int *)(DAT_00018704 + 0x18692);
  local_1c = *piVar3;
  local_30 = 7;
  local_2c = 4;
  local_28 = &local_20;
  iVar1 = *piVar2;
  local_20 = param_1;
  if ((iVar1 == 0) || (*(int *)(iVar1 + 8) == 0)) {
                    /* WARNING: Subroutine does not return */
    abort();
  }
  extended_hal_cback(DAT_0001870c + 0x186c2,0xf8,3,DAT_00018714 + 0x186d2,DAT_00018708 + 0x186bc,
                     DAT_00018710 + 0x186ca,0,1,&local_30);
  (**(code **)(*piVar2 + 8))(0,1,&local_30);
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(0);
  }
  return;
}


/* ==== bt_adapter_discovery_timeout @ 00018718 size=130 ==== */

void bt_adapter_discovery_timeout(undefined4 param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 *local_20;
  int local_1c;
  
  piVar3 = *(int **)(DAT_0001879c + 0x18726 + DAT_000187a0);
  local_1c = *piVar3;
  piVar2 = (int *)(DAT_000187a4 + 0x18734);
  local_28 = 9;
  local_24 = 4;
  local_20 = &local_2c;
  iVar1 = *piVar2;
  local_2c = param_1;
  if ((iVar1 == 0) || (*(int *)(iVar1 + 8) == 0)) {
                    /* WARNING: Subroutine does not return */
    abort();
  }
  extended_hal_cback(DAT_000187ac + 0x18760,0x102,3,DAT_000187b4 + 0x18770,DAT_000187a8 + 0x18758,
                     DAT_000187b0 + 0x18768,0,1,&local_28);
  (**(code **)(*piVar2 + 8))(0,1,&local_28);
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(0);
  }
  return;
}


/* ==== bt_adapter_uuids @ 000187b8 size=124 ==== */

void bt_adapter_uuids(undefined4 param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 local_28;
  int local_24;
  undefined4 local_20;
  int local_1c;
  
  local_24 = param_2 << 4;
  piVar3 = *(int **)(DAT_00018834 + 0x187c8 + DAT_00018838);
  piVar2 = (int *)(DAT_0001883c + 0x187d2);
  local_28 = 3;
  local_1c = *piVar3;
  iVar1 = *piVar2;
  local_20 = param_1;
  if ((iVar1 == 0) || (*(int *)(iVar1 + 8) == 0)) {
                    /* WARNING: Subroutine does not return */
    abort();
  }
  extended_hal_cback(DAT_00018844 + 0x187fc,0x10c,3,DAT_0001884c + 0x1880a,DAT_00018840 + 0x187f6,
                     DAT_00018848 + 0x18804,0,1,&local_28);
  (**(code **)(*piVar2 + 8))(0,1,&local_28);
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(0);
  }
  return;
}


/* ==== bt_adapter_cod @ 00018850 size=128 ==== */

void bt_adapter_cod(undefined4 param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 *local_20;
  int local_1c;
  
  piVar3 = *(int **)(DAT_000188d0 + 0x1885e + DAT_000188d4);
  local_1c = *piVar3;
  piVar2 = (int *)(DAT_000188d8 + 0x1886c);
  local_28 = 4;
  local_24 = 4;
  local_20 = &local_2c;
  iVar1 = *piVar2;
  local_2c = param_1;
  if ((iVar1 == 0) || (*(int *)(iVar1 + 8) == 0)) {
                    /* WARNING: Subroutine does not return */
    abort();
  }
  extended_hal_cback(DAT_000188e0 + 0x18896,0x116,3,DAT_000188e8 + 0x188a6,DAT_000188dc + 0x1888e,
                     DAT_000188e4 + 0x1889e,0,1,&local_28);
  (**(code **)(*piVar2 + 8))(0,1,&local_28);
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(0);
  }
  return;
}


/* ==== bt_adapter_tod @ 000188ec size=130 ==== */

void bt_adapter_tod(undefined4 param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 *local_20;
  int local_1c;
  
  piVar3 = *(int **)(DAT_00018970 + 0x188fa + DAT_00018974);
  local_1c = *piVar3;
  piVar2 = (int *)(DAT_00018978 + 0x18908);
  local_28 = 5;
  local_24 = 4;
  local_20 = &local_2c;
  iVar1 = *piVar2;
  local_2c = param_1;
  if ((iVar1 == 0) || (*(int *)(iVar1 + 8) == 0)) {
                    /* WARNING: Subroutine does not return */
    abort();
  }
  extended_hal_cback(DAT_00018980 + 0x18934,0x121,3,DAT_00018988 + 0x18944,DAT_0001897c + 0x1892c,
                     DAT_00018984 + 0x1893c,0,1,&local_28);
  (**(code **)(*piVar2 + 8))(0,1,&local_28);
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(0);
  }
  return;
}


/* ==== bt_adapter_bonded @ 0001898c size=192 ==== */

void bt_adapter_bonded(void *param_1,size_t param_2)

{
  void *__ptr;
  int *piVar1;
  int iVar2;
  size_t sVar3;
  void *__dest;
  int *piVar4;
  undefined4 local_30;
  int local_2c;
  void *local_28;
  int local_24;
  
  piVar1 = *(int **)(DAT_00018a4c + 0x1899c + DAT_00018a50);
  local_24 = *piVar1;
  if (((int)param_2 < 1) || (__ptr = calloc(param_2,6), __ptr == (void *)0x0)) {
    __ptr = (void *)0x0;
    local_2c = 0;
  }
  else {
    sVar3 = 0;
    __dest = __ptr;
    do {
      sVar3 = sVar3 + 1;
      memcpy(__dest,param_1,6);
      param_1 = (void *)((int)param_1 + 6);
      __dest = (void *)((int)__dest + 6);
    } while (sVar3 != param_2);
    local_2c = sVar3 * 6;
  }
  local_30 = 8;
  piVar4 = (int *)(DAT_00018a54 + 0x189e2);
  iVar2 = *piVar4;
  local_28 = __ptr;
  if ((iVar2 == 0) || (*(int *)(iVar2 + 8) == 0)) {
                    /* WARNING: Subroutine does not return */
    abort();
  }
  extended_hal_cback(DAT_00018a5c + 0x18a04,0x13c,3,DAT_00018a64 + 0x18a16,DAT_00018a58 + 0x189fc,
                     DAT_00018a60 + 0x18a0c,0,1,&local_30);
  (**(code **)(*piVar4 + 8))(0,1,&local_30);
  free(__ptr);
  if (local_24 != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(0);
  }
  return;
}


/* ==== bt_device_properties @ 00018a68 size=256 ==== */

void bt_device_properties
               (void *param_1,char *param_2,undefined4 param_3,int param_4,undefined1 *param_5,
               int param_6)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  int local_78;
  undefined4 local_74;
  int local_70 [2];
  undefined1 *local_68;
  int local_64 [2];
  char *local_5c;
  int aiStack_58 [2];
  undefined1 *local_50 [7];
  undefined1 auStack_34 [8];
  int local_2c;
  
  iVar5 = 2;
  piVar3 = *(int **)(DAT_00018b68 + 0x18a86 + DAT_00018b6c);
  local_2c = *piVar3;
  local_78 = param_4;
  local_74 = param_3;
  memcpy(auStack_34,param_1,6);
  local_70[0] = 2;
  local_70[1] = 6;
  local_68 = auStack_34;
  if ((param_2 == (char *)0x0) || (*param_2 == '\0')) {
    iVar5 = 1;
  }
  else {
    local_64[1] = strlen(param_2);
    local_64[0] = 1;
    local_5c = param_2;
  }
  iVar1 = iVar5 + 1;
  local_70[iVar5 * 3] = 5;
  local_70[iVar5 * 3 + 1] = 4;
  (&local_68)[iVar5 * 3] = (undefined1 *)&local_74;
  iVar2 = iVar1;
  if (local_78 != -1) {
    iVar2 = iVar5 + 2;
    local_70[iVar1 * 3] = 4;
    local_70[iVar1 * 3 + 1] = 4;
    (&local_68)[iVar1 * 3] = (undefined1 *)&local_78;
  }
  local_70[iVar2 * 3] = 3;
  piVar4 = (int *)(DAT_00018b70 + 0x18b06);
  (&local_68)[iVar2 * 3] = param_5;
  local_70[iVar2 * 3 + 1] = param_6 << 4;
  iVar5 = *piVar4;
  if ((iVar5 == 0) || (*(int *)(iVar5 + 0xc) == 0)) {
                    /* WARNING: Subroutine does not return */
    abort();
  }
  extended_hal_cback(DAT_00018b78 + 0x18b2c,0x164,3,DAT_00018b80 + 0x18b3c,DAT_00018b74 + 0x18b26,
                     DAT_00018b7c + 0x18b36,0,auStack_34,iVar2 + 1,local_70);
  (**(code **)(*piVar4 + 0xc))(0,auStack_34,iVar2 + 1,local_70);
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(0);
  }
  return;
}


/* ==== bt_device_service_list @ 00018b84 size=152 ==== */

void bt_device_service_list(int param_1,undefined4 param_2,int param_3)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined4 local_30;
  int local_2c;
  undefined4 local_28;
  int local_24;
  
  piVar2 = *(int **)(DAT_00018c1c + 0x18b94 + DAT_00018c20);
  local_24 = *piVar2;
  if (param_1 == 0) {
    uVar1 = 0x16;
  }
  else {
    memset(&local_30,0,0xc);
    local_30 = 3;
    piVar4 = (int *)(DAT_00018c24 + 0x18bbe);
    iVar3 = *piVar4;
    local_2c = param_3 << 4;
    local_28 = param_2;
    if ((iVar3 == 0) || (*(int *)(iVar3 + 0xc) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_00018c2c + 0x18bde,0x174,3,DAT_00018c34 + 0x18bee,DAT_00018c28 + 0x18bd8,
                       DAT_00018c30 + 0x18be8,0,param_1,1,&local_30);
    (**(code **)(*piVar4 + 0xc))(0,param_1,1,&local_30);
    uVar1 = 0;
  }
  if (local_24 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== bt_device_service_record @ 00018c38 size=206 ==== */

void bt_device_service_record(int param_1,void *param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined4 local_148;
  undefined4 local_144;
  undefined1 *local_140;
  undefined1 auStack_138 [16];
  undefined2 local_128;
  undefined1 auStack_126 [258];
  int local_24;
  
  piVar2 = *(int **)(DAT_00018d08 + 0x18c4e + DAT_00018d0c);
  local_24 = *piVar2;
  if (param_1 == 0) {
    uVar1 = 0x16;
  }
  else {
    memset(auStack_138,0,0x112);
    if (param_4 != -1) {
      if (param_3 != 0) {
        strlcpy(auStack_126,param_3,0x100);
      }
      local_128 = (undefined2)param_4;
    }
    if (param_2 != (void *)0x0) {
      memcpy(auStack_138,param_2,0x10);
    }
    local_148 = 6;
    local_144 = 0x112;
    local_140 = auStack_138;
    piVar4 = (int *)(DAT_00018d10 + 0x18c9a);
    iVar3 = *piVar4;
    if ((iVar3 == 0) || (*(int *)(iVar3 + 0xc) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_00018d18 + 0x18cbe,0x191,3,DAT_00018d20 + 0x18cd8,DAT_00018d14 + 0x18cb6,
                       DAT_00018d1c + 0x18cc4,param_4 == -1,param_1,1,&local_148);
    (**(code **)(*piVar4 + 0xc))(param_4 == -1,param_1,1,&local_148);
    uVar1 = 0;
  }
  if (local_24 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== bt_device_name @ 00018d24 size=240 ==== */

void bt_device_name(uint param_1,char *param_2)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  undefined4 local_30;
  size_t local_2c;
  char *local_28;
  int local_24;
  
  uVar4 = 1 - param_1;
  if (1 < param_1) {
    uVar4 = 0;
  }
  if (param_2 == (char *)0x0) {
    uVar4 = uVar4 | 1;
  }
  piVar2 = *(int **)(DAT_00018e14 + 0x18d34 + DAT_00018e18);
  uVar1 = 0x16;
  local_24 = *piVar2;
  if (uVar4 == 0) {
    if (*param_2 == '\0') {
      piVar5 = (int *)(DAT_00018e30 + 0x18dbc);
      iVar3 = *piVar5;
      if ((iVar3 == 0) || (*(int *)(iVar3 + 0xc) == 0)) goto LAB_00018dfc;
      extended_hal_cback(DAT_00018e38 + 0x18dda,0x1a1,3,DAT_00018e40 + 0x18de8,
                         DAT_00018e34 + 0x18dd4,DAT_00018e3c + 0x18de2,10,param_1,0,0);
      (**(code **)(*piVar5 + 0xc))(10,param_1,0,0);
      uVar1 = 0;
    }
    else {
      local_2c = strlen(param_2);
      local_30 = 1;
      piVar5 = (int *)(DAT_00018e1c + 0x18d6e);
      iVar3 = *piVar5;
      local_28 = param_2;
      if ((iVar3 == 0) || (*(int *)(iVar3 + 0xc) == 0)) {
LAB_00018dfc:
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_00018e24 + 0x18d92,0x19f,3,DAT_00018e2c + 0x18da2,
                         DAT_00018e20 + 0x18d8c,DAT_00018e28 + 0x18d9c,0,param_1,1,&local_30);
      (**(code **)(*piVar5 + 0xc))(0,param_1,1,&local_30);
      uVar1 = 0;
    }
  }
  if (local_24 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== bt_device_friendly_name @ 00018e44 size=160 ==== */

void bt_device_friendly_name(uint param_1,char *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  undefined4 local_30;
  size_t local_2c;
  char *local_28;
  int local_24;
  
  iVar1 = DAT_00018eec;
  uVar5 = 1 - param_1;
  if (1 < param_1) {
    uVar5 = 0;
  }
  if (param_2 == (char *)0x0) {
    uVar5 = uVar5 | 1;
  }
  piVar3 = *(int **)(DAT_00018ee4 + 0x18e54 + DAT_00018ee8);
  uVar2 = 0x16;
  local_24 = *piVar3;
  if (uVar5 == 0) {
    local_2c = strlen(param_2);
    local_30 = 10;
    iVar4 = *(int *)(iVar1 + 0x18e82);
    local_28 = param_2;
    if ((iVar4 == 0) || (*(int *)(iVar4 + 0xc) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_00018ef4 + 0x18ea6,0x1ae,3,DAT_00018efc + 0x18eb8,DAT_00018ef0 + 0x18ea0,
                       DAT_00018ef8 + 0x18eae,0,param_1,1,&local_30);
    (**(code **)(*(int *)(iVar1 + 0x18e82) + 0xc))(0,param_1,1,&local_30);
    uVar2 = 0;
  }
  if (local_24 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}


/* ==== bt_device_rssi @ 00018f00 size=144 ==== */

void bt_device_rssi(int param_1,undefined1 param_2)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined4 local_38;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 local_28 [4];
  int local_24;
  
  piVar2 = *(int **)(DAT_00018f90 + 0x18f0e + DAT_00018f94);
  local_24 = *piVar2;
  if (param_1 == 0) {
    uVar1 = 0x16;
  }
  else {
    local_38 = 0xb;
    local_30 = local_28;
    piVar4 = (int *)(DAT_00018f98 + 0x18f2a);
    iVar3 = *piVar4;
    local_34 = 1;
    local_28[0] = param_2;
    if ((iVar3 == 0) || (*(int *)(iVar3 + 0xc) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_00018fa0 + 0x18f52,0x1bc,3,DAT_00018fa8 + 0x18f62,DAT_00018f9c + 0x18f4a,
                       DAT_00018fa4 + 0x18f58,0,param_1,1,&local_38);
    (**(code **)(*piVar4 + 0xc))(0,param_1,1,&local_38);
    uVar1 = 0;
  }
  if (local_24 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== bt_device_found @ 00018fac size=304 ==== */

void bt_device_found(void *param_1,char *param_2,int param_3,int param_4,undefined4 param_5,
                    undefined1 *param_6,int param_7)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  undefined4 local_90;
  int local_8c;
  undefined1 local_88 [8];
  int local_80 [2];
  undefined1 *local_78;
  int local_74 [2];
  char *local_6c;
  int aiStack_68 [2];
  undefined1 *local_60 [11];
  undefined1 auStack_34 [8];
  int local_2c;
  
  local_90 = param_5;
  piVar2 = *(int **)(DAT_000190dc + 0x18fca + DAT_000190e0);
  local_2c = *piVar2;
  local_8c = param_3;
  if (param_1 == (void *)0x0) {
    uVar1 = 0x16;
  }
  else {
    memcpy(auStack_34,param_1,6);
    local_80[0] = 2;
    local_80[1] = 6;
    local_78 = auStack_34;
    if ((param_2 == (char *)0x0) || (*param_2 == '\0')) {
      iVar3 = 1;
    }
    else {
      local_74[1] = strlen(param_2);
      local_74[0] = 1;
      iVar3 = 2;
      local_6c = param_2;
    }
    iVar4 = iVar3;
    if (local_8c != 0xff) {
      iVar4 = iVar3 + 1;
      local_80[iVar3 * 3] = 4;
      local_80[iVar3 * 3 + 1] = 4;
      (&local_78)[iVar3 * 3] = (undefined1 *)&local_8c;
    }
    iVar3 = iVar4;
    if (param_4 + 0x7fU < 0xfe) {
      iVar3 = iVar4 + 1;
      local_80[iVar4 * 3] = 0xb;
      local_88[0] = (undefined1)param_4;
      local_80[iVar4 * 3 + 1] = 1;
      (&local_78)[iVar4 * 3] = local_88;
    }
    iVar5 = iVar3 + 1;
    local_80[iVar3 * 3] = 5;
    local_80[iVar3 * 3 + 1] = 4;
    (&local_78)[iVar3 * 3] = (undefined1 *)&local_90;
    iVar4 = iVar5;
    if (0 < param_7 && param_6 != (undefined1 *)0x0) {
      iVar4 = iVar3 + 2;
      local_80[iVar5 * 3] = 3;
      local_80[iVar5 * 3 + 1] = param_7 << 4;
      (&local_78)[iVar5 * 3] = param_6;
    }
    piVar6 = (int *)(DAT_000190e4 + 0x1908c);
    iVar3 = *piVar6;
    if ((iVar3 == 0) || (*(int *)(iVar3 + 0x10) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_000190ec + 0x190a8,0x1e6,3,DAT_000190f4 + 0x190b2,DAT_000190e8 + 0x190a2,
                       DAT_000190f0 + 0x190ac,iVar4,local_80);
    (**(code **)(*piVar6 + 0x10))(iVar4,local_80);
    uVar1 = 0;
  }
  if (local_2c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== bt_device_acl @ 000190f8 size=136 ==== */

void bt_device_acl(void *param_1,uint param_2)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined1 auStack_24 [8];
  int local_1c;
  
  piVar2 = *(int **)(DAT_00019180 + 0x1910a + DAT_00019184);
  local_1c = *piVar2;
  if (param_1 == (void *)0x0) {
    uVar1 = 0x16;
  }
  else {
    piVar4 = (int *)(DAT_00019188 + 0x19122);
    memcpy(auStack_24,param_1,6);
    iVar3 = *piVar4;
    if ((iVar3 == 0) || (*(int *)(iVar3 + 0x24) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_00019190 + 0x19146,0x1f5,3,DAT_00019198 + 0x19154,DAT_0001918c + 0x19140,
                       DAT_00019194 + 0x1914e,0,auStack_24,param_2 ^ 1);
    (**(code **)(*piVar4 + 0x24))(0,auStack_24,param_2 ^ 1);
    uVar1 = 0;
  }
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== bt_device_bonding @ 0001919c size=128 ==== */

void bt_device_bonding(void *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined1 auStack_24 [8];
  int local_1c;
  
  iVar1 = DAT_00019224;
  piVar3 = *(int **)(DAT_0001921c + 0x191ac + DAT_00019220);
  local_1c = *piVar3;
  if (param_1 == (void *)0x0) {
    uVar2 = 0x16;
  }
  else {
    memcpy(auStack_24,param_1,6);
    iVar4 = *(int *)(iVar1 + 0x191c4);
    if ((iVar4 == 0) || (*(int *)(iVar4 + 0x20) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_0001922c + 0x191e2,0x205,3,DAT_00019234 + 0x191f0,DAT_00019228 + 0x191dc,
                       DAT_00019230 + 0x191ea,0,auStack_24,1);
    (**(code **)(*(int *)(iVar1 + 0x191c4) + 0x20))(0,auStack_24,1);
    uVar2 = 0;
  }
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}


/* ==== bt_device_bonded @ 00019238 size=148 ==== */

void bt_device_bonded(void *param_1,int param_2)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  code *pcVar6;
  undefined1 auStack_24 [8];
  int local_1c;
  
  piVar2 = *(int **)(DAT_000192cc + 0x1924a + DAT_000192d0);
  local_1c = *piVar2;
  if (param_1 == (void *)0x0) {
    uVar4 = 0x16;
  }
  else {
    piVar5 = (int *)(DAT_000192d4 + 0x19262);
    memcpy(auStack_24,param_1,6);
    iVar3 = *piVar5;
    if ((iVar3 == 0) || (*(int *)(iVar3 + 0x20) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    if (param_2 == 0) {
      uVar4 = 2;
    }
    else {
      uVar4 = 0;
    }
    uVar1 = errno_to_status(param_2);
    extended_hal_cback(DAT_000192dc + 0x19292,0x215,3,DAT_000192e4 + 0x1929c,DAT_000192d8 + 0x1928a,
                       DAT_000192e0 + 0x19296,uVar1,auStack_24,uVar4);
    pcVar6 = *(code **)(*piVar5 + 0x20);
    uVar1 = errno_to_status(param_2);
    (*pcVar6)(uVar1,auStack_24,uVar4);
    uVar4 = 0;
  }
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== bt_device_unbonded @ 000192e8 size=148 ==== */

void bt_device_unbonded(void *param_1,int param_2)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  code *pcVar6;
  undefined1 auStack_24 [8];
  int local_1c;
  
  piVar2 = *(int **)(DAT_0001937c + 0x192fa + DAT_00019380);
  local_1c = *piVar2;
  if (param_1 == (void *)0x0) {
    uVar4 = 0x16;
  }
  else {
    piVar5 = (int *)(DAT_00019384 + 0x19312);
    memcpy(auStack_24,param_1,6);
    iVar3 = *piVar5;
    if ((iVar3 == 0) || (*(int *)(iVar3 + 0x20) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    if (param_2 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = 2;
    }
    uVar1 = errno_to_status(param_2);
    extended_hal_cback(DAT_0001938c + 0x19342,0x224,3,DAT_00019394 + 0x1934c,DAT_00019388 + 0x1933a,
                       DAT_00019390 + 0x19346,uVar1,auStack_24,uVar4);
    pcVar6 = *(code **)(*piVar5 + 0x20);
    uVar1 = errno_to_status(param_2);
    (*pcVar6)(uVar1,auStack_24,uVar4);
    uVar4 = 0;
  }
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== bt_device_timestamp @ 00019398 size=10 ==== */

undefined4 bt_device_timestamp(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    uVar1 = 0x16;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}


/* ==== bt_device_tod @ 000193a2 size=144 ==== */

void bt_device_tod(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 *local_28;
  int local_24;
  
  piVar2 = *(int **)(DAT_00019434 + 0x193b0 + DAT_00019438);
  local_24 = *piVar2;
  local_34 = param_2;
  if (param_1 == 0) {
    uVar1 = 0x16;
  }
  else {
    local_30 = 5;
    local_2c = 4;
    local_28 = &local_34;
    piVar4 = (int *)(DAT_0001943c + 0x193ce);
    iVar3 = *piVar4;
    if ((iVar3 == 0) || (*(int *)(iVar3 + 0xc) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_00019444 + 0x193f4,0x23b,3,DAT_0001944c + 0x19404,DAT_00019440 + 0x193e8,
                       DAT_00019448 + 0x193fa,0,param_1,1,&local_30);
    (**(code **)(*piVar4 + 0xc))(0,param_1,1,&local_30);
    uVar1 = 0;
  }
  if (local_24 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== bt_device_cod @ 00019450 size=156 ==== */

void bt_device_cod(int param_1,int param_2)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int local_2c [3];
  int *local_20;
  int local_1c;
  
  piVar2 = *(int **)(DAT_000194ec + 0x1945e + DAT_000194f0);
  local_1c = *piVar2;
  local_2c[0] = param_2;
  if (param_1 == 0) {
    uVar1 = 0x16;
  }
  else {
    local_2c[1] = 4;
    local_2c[2] = 4;
    local_20 = local_2c;
    piVar4 = (int *)(DAT_000194f4 + 0x1947a);
    iVar3 = *piVar4;
    if ((iVar3 == 0) || (*(int *)(iVar3 + 0xc) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_000194fc + 0x1949a,0x249,3,DAT_00019504 + 0x194b4,DAT_000194f8 + 0x19492,
                       DAT_00019500 + 0x1949c,param_2 == -1,param_1,1,local_2c + 1);
    (**(code **)(*piVar4 + 0xc))(local_2c[0] == -1,param_1,1,local_2c + 1);
    uVar1 = 0;
  }
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== FUN_00019508 @ 00019508 size=26 ==== */

void FUN_00019508(int param_1)

{
  if (param_1 == 0) {
    return;
  }
  if (*(void **)(param_1 + 4) != (void *)0x0) {
    free(*(void **)(param_1 + 4));
  }
  (*(code *)PTR_free_0003748c)(param_1);
  return;
}


/* ==== FUN_00019522 @ 00019522 size=90 ==== */

void FUN_00019522(void *param_1)

{
  int iVar1;
  void *__ptr;
  int iVar2;
  
  iVar1 = DAT_0001957c;
  bt_thread_deinit();
  free(param_1);
  btjobq_unregister(iVar1 + 0x19530);
  while( true ) {
    iVar2 = listdl_is_empty(iVar1 + 0x19548);
    if (iVar2 != 0) break;
    __ptr = (void *)listdl_pop_first(iVar1 + 0x19548);
    if (*(void **)((int)__ptr + 0xc) != (void *)0x0) {
      free(*(void **)((int)__ptr + 0xc));
    }
    if (*(void **)((int)__ptr + 0x10) != (void *)0x0) {
      free(*(void **)((int)__ptr + 0x10));
    }
    free(__ptr);
  }
  (*(code *)PTR_memset_000370dc)(iVar1 + 0x1953c,0,0x14);
  return;
}


/* ==== FUN_000196dc @ 000196dc size=72 ==== */

undefined4 FUN_000196dc(int param_1,char *param_2)

{
  int iVar1;
  int iVar2;
  char *__s2;
  int iVar3;
  
  iVar3 = DAT_00019724 + 0x19700;
  iVar1 = listdl_begin(iVar3);
  iVar3 = listdl_end(iVar3);
  do {
    if (iVar1 == iVar3) {
      return 0;
    }
    if (*(int *)(iVar1 + 8) == param_1) {
      __s2 = *(char **)(iVar1 + 0xc);
      if (param_2 == (char *)0x0) {
        if (__s2 == (char *)0x0) {
          return 1;
        }
      }
      else if ((__s2 != (char *)0x0) && (iVar2 = strcasecmp(param_2,__s2), iVar2 == 0)) {
        return 1;
      }
    }
    iVar1 = *(int *)(iVar1 + 4);
  } while( true );
}


/* ==== FUN_00019728 @ 00019728 size=36 ==== */

void FUN_00019728(int param_1)

{
  if (param_1 == 0) {
    return;
  }
  if (*(int *)(param_1 + 4) != 0) {
    bt_device_timestamp(*(int *)(param_1 + 4),0xffffffff);
    free(*(void **)(param_1 + 4));
  }
  (*(code *)PTR_free_0003748c)(param_1);
  return;
}


/* ==== FUN_0001974c @ 0001974c size=30 ==== */

void FUN_0001974c(void *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 extraout_r1;
  undefined4 extraout_r2;
  
  free(param_1);
  (*(code *)PTR_bt_adapter_tod_0003738c)(3,extraout_r1,extraout_r2,param_4);
  return;
}


/* ==== bdaddr_to_str @ 00019964 size=82 ==== */

undefined4 bdaddr_to_str(uint param_1,int param_2)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  undefined1 *puVar4;
  byte bVar5;
  char cVar6;
  
  uVar2 = 1 - param_1;
  if (1 < param_1) {
    uVar2 = 0;
  }
  if (param_2 == 0) {
    uVar2 = uVar2 | 1;
  }
  if (uVar2 != 0) {
    return 0x16;
  }
  iVar3 = 0;
  puVar4 = (undefined1 *)(param_2 + 2);
  do {
    bVar1 = *(byte *)(param_1 + iVar3) >> 4;
    bVar5 = *(byte *)(param_1 + iVar3) & 0xf;
    if (bVar1 < 10) {
      cVar6 = bVar1 + 0x30;
    }
    else {
      cVar6 = bVar1 + 0x37;
    }
    puVar4[-2] = cVar6;
    if (bVar5 < 10) {
      cVar6 = bVar5 + 0x30;
    }
    else {
      cVar6 = bVar5 + 0x37;
    }
    iVar3 = iVar3 + 1;
    puVar4[-1] = cVar6;
    *puVar4 = 0x3a;
    puVar4 = puVar4 + 3;
  } while (iVar3 != 6);
  *(undefined1 *)(param_2 + 0x11) = 0;
  return 0;
}


/* ==== str_to_bdaddr @ 00019cc8 size=52 ==== */

undefined4 str_to_bdaddr(char *param_1,int param_2)

{
  long lVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = 1 - (int)param_1;
  if ((char *)0x1 < param_1) {
    uVar2 = 0;
  }
  if (param_2 == 0) {
    uVar2 = uVar2 | 1;
  }
  if (uVar2 != 0) {
    return 0x16;
  }
  iVar3 = 0;
  do {
    lVar1 = strtol(param_1,(char **)0x0,0x10);
    *(char *)(param_2 + iVar3) = (char)lVar1;
    iVar3 = iVar3 + 1;
    param_1 = param_1 + 3;
  } while (iVar3 != 6);
  return 0;
}


/* ==== FUN_00019cfc @ 00019cfc size=148 ==== */

void FUN_00019cfc(int param_1)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  int *piVar4;
  undefined4 local_128;
  undefined2 local_124;
  undefined4 local_120;
  undefined1 auStack_11c [244];
  undefined4 local_28;
  undefined1 auStack_24 [16];
  int local_14;
  
  piVar4 = *(int **)(DAT_00019d90 + 0x19d08 + DAT_00019d94);
  local_14 = *piVar4;
  if (param_1 != 0) {
    local_28 = 0;
    memset(auStack_24,0,0xe);
    local_128 = 0;
    local_124 = 0;
    local_120 = 0;
    memset(auStack_11c,0,0xf4);
    iVar1 = bt_rdev_get_address(param_1,&local_28);
    if (iVar1 == 0) {
      str_to_bdaddr(&local_28,&local_128);
      bt_rdev_get_friendly_name(param_1,&local_120,0xf8);
      bt_device_name(&local_128,&local_120);
    }
    else {
      piVar2 = (int *)__get_errno_ptr();
      iVar1 = *piVar2;
      pcVar3 = strerror(iVar1);
      extended_alog(DAT_00019d9c + 0x19d60,0x233,6,DAT_00019da0 + 0x19d62,DAT_00019d98 + 0x19d58,
                    iVar1,pcVar3);
    }
  }
  if (local_14 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== asc_to_bin @ 00019ef0 size=84 ==== */

byte asc_to_bin(int param_1)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  
  if (param_1 == 0) {
    return 0;
  }
  iVar4 = 0;
  bVar2 = 0;
  do {
    cVar1 = *(char *)(param_1 + iVar4);
    bVar2 = bVar2 << 4;
    if ((*(ushort *)(**(int **)(DAT_00019f44 + 0x19efa + DAT_00019f48) + cVar1 * 2) & 0x20) == 0) {
      if ((byte)(cVar1 + 0x9fU) < 6) {
        bVar3 = cVar1 + 0xa9;
        goto LAB_00019f36;
      }
      if ((byte)(cVar1 + 0xbfU) < 6) {
        bVar3 = cVar1 - 0x37;
        goto LAB_00019f36;
      }
    }
    else {
      bVar3 = cVar1 - 0x30;
LAB_00019f36:
      bVar2 = bVar2 | bVar3;
    }
    iVar4 = iVar4 + 1;
    if (iVar4 == 2) {
      return bVar2;
    }
  } while( true );
}


/* ==== str_to_uuid @ 00019f4c size=390 ==== */

void str_to_uuid(char *param_1,int param_2,char *param_3,char *param_4)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  size_t sVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  char *pcVar8;
  int *piVar9;
  int iVar10;
  char local_40 [16];
  char acStack_30 [4];
  int local_2c;
  
  iVar10 = DAT_0001a0d4 + 0x19f64;
  piVar9 = *(int **)(iVar10 + DAT_0001a0d8);
  local_2c = *piVar9;
  uVar6 = 1 - (int)param_1;
  if ((char *)0x1 < param_1) {
    uVar6 = 0;
  }
  uVar2 = 0x16;
  if (param_3 == (char *)0x0) {
    uVar6 = uVar6 | 1;
  }
  if (uVar6 != 0) goto LAB_0001a0c0;
  iVar3 = strncasecmp(param_1,(char *)(DAT_0001a0dc + 0x19f8c),2);
  if (iVar3 == 0) {
    param_1 = param_1 + 2;
  }
  iVar3 = strncasecmp(param_1,(char *)(DAT_0001a0e0 + 0x19f9c),5);
  if ((iVar3 == 0) && (sVar4 = strlen(param_1), 5 < sVar4)) {
    param_1 = param_1 + 5;
  }
  iVar7 = 0;
  iVar3 = 0;
  while( true ) {
    pcVar8 = param_1 + 1;
    cVar1 = *param_1;
    iVar5 = (int)cVar1;
    if ((iVar5 == 0 || 0xf < iVar3) || (iVar5 == 0x5b)) break;
    param_1 = pcVar8;
    if ((int)((uint)*(ushort *)(**(int **)(iVar10 + DAT_0001a0e4) + iVar5 * 2) << 0x1f) < 0) {
      acStack_30[iVar7] = cVar1;
      if (iVar7 == 0) {
        iVar7 = 1;
      }
      else {
        cVar1 = asc_to_bin(acStack_30);
        local_40[iVar3] = cVar1;
        iVar7 = 0;
        iVar3 = iVar3 + 1;
      }
    }
  }
  if (param_2 == 0) {
    if (iVar3 == 2) {
      memcpy(param_3,(void *)(DAT_0001a0ec + 0x1a067),0x10);
      param_3[2] = local_40[0];
      param_3[3] = local_40[1];
    }
    else {
      iVar10 = 0;
      if (iVar3 != 0x10) goto LAB_0001a0ba;
      do {
        param_3[iVar10] = local_40[iVar10];
        iVar10 = iVar10 + 1;
      } while (iVar10 != 0x10);
    }
  }
  else if (iVar3 == 2) {
    memcpy(param_3,(void *)(DAT_0001a0e8 + 0x1a01c),0x10);
    param_3[0xd] = local_40[0];
    param_3[0xc] = local_40[1];
  }
  else {
    if (iVar3 != 0x10) {
LAB_0001a0ba:
      uVar2 = 0x30;
      goto LAB_0001a0c0;
    }
    pcVar8 = acStack_30;
    do {
      pcVar8 = pcVar8 + -1;
      *param_3 = *pcVar8;
      param_3 = param_3 + 1;
    } while (pcVar8 != local_40);
  }
  uVar2 = 0;
  if (param_4 != (char *)0x0) {
    if (*param_1 == '[') {
      iVar10 = sscanf(param_1,(char *)(DAT_0001a0f0 + 0x1a094),param_4);
      if (iVar10 != 1) {
        extended_alog(DAT_0001a0f8 + 0x1a0aa,0xc9,6,DAT_0001a0fc + 0x1a0ae,DAT_0001a0f4 + 0x1a0a6);
      }
      uVar2 = 0;
    }
    else {
      uVar2 = 0;
      *param_4 = '\0';
    }
  }
LAB_0001a0c0:
  if (local_2c != *piVar9) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}


/* ==== FUN_0001a100 @ 0001a100 size=492 ==== */

void FUN_0001a100(int param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int *piVar8;
  int iVar9;
  void *pvVar10;
  size_t __nmemb;
  undefined4 uVar11;
  int local_148 [2];
  undefined4 local_140;
  undefined2 local_13c;
  undefined1 auStack_138 [248];
  undefined4 local_40;
  undefined1 auStack_3c [16];
  int local_2c;
  
  piVar7 = *(int **)(DAT_0001a2ec + 0x1a10e + DAT_0001a2f0);
  local_2c = *piVar7;
  if (param_1 != 0) {
    local_40 = 0;
    memset(auStack_3c,0,0xe);
    local_140 = 0;
    local_13c = 0;
    memset(auStack_138,0,0xf8);
    iVar1 = bt_rdev_get_address(param_1,&local_40);
    if (iVar1 == 0) {
      str_to_bdaddr(&local_40,&local_140);
      local_148[0] = iVar1;
      iVar1 = bt_rdev_get_namestate(param_1,local_148);
      if (((iVar1 == 0) && (local_148[0] - 1U < 2)) &&
         (iVar1 = bt_rdev_get_remote_name(param_1,auStack_138,0xf8), iVar1 == -1)) {
        piVar2 = (int *)__get_errno_ptr();
        iVar1 = *piVar2;
        pcVar3 = strerror(iVar1);
        extended_alog(DAT_0001a304 + 0x1a1c0,0x18d,2,DAT_0001a308 + 0x1a1c2,DAT_0001a300 + 0x1a1b8,
                      iVar1,pcVar3);
      }
      iVar1 = bt_rdev_get_device_class(param_1,0);
      if (iVar1 == -1) {
        piVar2 = (int *)__get_errno_ptr();
        iVar9 = *piVar2;
        pcVar3 = strerror(iVar9);
        extended_alog(DAT_0001a310 + 0x1a1f6,0x194,2,DAT_0001a314 + 0x1a1f8,DAT_0001a30c + 0x1a1ee,
                      iVar9,pcVar3);
      }
      uVar4 = bt_rdev_get_type(param_1);
      if (uVar4 == 0xffffffff) {
        piVar2 = (int *)__get_errno_ptr();
        iVar1 = *piVar2;
        pvVar10 = (void *)0x0;
        pcVar3 = strerror(iVar1);
        extended_alog(DAT_0001a31c + 0x1a22a,0x199,3,DAT_0001a320 + 0x1a22c,DAT_0001a318 + 0x1a222,
                      iVar1,pcVar3);
      }
      else {
        if (uVar4 < 2) {
          piVar2 = (int *)bt_rdev_get_services_gatt();
          uVar11 = 2;
        }
        else {
          piVar2 = (int *)bt_rdev_get_services(param_1);
          uVar11 = 1;
        }
        pvVar10 = (void *)0x0;
        iVar9 = 0;
        if (piVar2 != (int *)0x0) {
          __nmemb = 0;
          piVar8 = piVar2;
          while (*piVar8 != 0) {
            __nmemb = __nmemb + 1;
            piVar8 = piVar8 + 1;
          }
          pvVar10 = calloc(__nmemb,0x10);
          if (pvVar10 == (void *)0x0) {
            iVar9 = 0;
          }
          else {
            iVar9 = 0;
            piVar8 = piVar2;
            for (iVar6 = 0; iVar6 < (int)__nmemb; iVar6 = iVar6 + 1) {
              iVar5 = str_to_uuid(*piVar8,0,(void *)((int)pvVar10 + iVar9 * 0x10),0);
              if (iVar5 == 0) {
                iVar9 = iVar9 + 1;
              }
              piVar8 = piVar8 + 1;
            }
          }
          bt_rdev_free_services(piVar2);
        }
        iVar6 = bt_rdev_is_dual_mode(param_1);
        if (iVar6 - 1U < 2) {
          uVar11 = 3;
        }
        bt_device_found(&local_140,auStack_138,iVar1,param_2,uVar11,pvVar10,iVar9);
      }
      if (local_2c == *piVar7) {
        (*(code *)PTR_free_0003748c)(pvVar10);
        return;
      }
      goto LAB_0001a2e2;
    }
    piVar2 = (int *)__get_errno_ptr();
    iVar1 = *piVar2;
    pcVar3 = strerror(iVar1);
    extended_alog(DAT_0001a2f8 + 0x1a16c,0x17f,3,DAT_0001a2fc + 0x1a16e,DAT_0001a2f4 + 0x1a164,iVar1
                  ,pcVar3);
  }
  if (local_2c == *piVar7) {
    return;
  }
LAB_0001a2e2:
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
}


/* ==== FUN_0001a324 @ 0001a324 size=386 ==== */

void FUN_0001a324(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  uchar *param6;
  int *piVar3;
  void *pvVar4;
  int iVar5;
  int *piVar6;
  uchar *param5;
  int *piVar7;
  size_t __nmemb;
  int iVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  uchar local_140 [8];
  undefined1 auStack_138 [248];
  char local_40 [20];
  int local_2c;
  
  piVar7 = *(int **)(DAT_0001a4a8 + 0x1a332 + DAT_0001a4ac);
  local_40[0] = '\0';
  local_40[1] = '\0';
  local_40[2] = '\0';
  local_40[3] = '\0';
  local_2c = *piVar7;
  memset(local_40 + 4,0,0xe);
  local_140[0] = '\0';
  local_140[1] = '\0';
  local_140[2] = '\0';
  local_140[3] = '\0';
  local_140[4] = '\0';
  local_140[5] = '\0';
  iVar1 = bt_ldev_get_address(local_40);
  if (iVar1 == 0) {
    param5 = local_140 + 3;
    param6 = local_140 + 4;
    sscanf(local_40,(char *)(DAT_0001a4bc + 0x1a3a4),local_140,local_140 + 1,local_140 + 2,param5,
           param6,local_140 + 5);
  }
  else {
    puVar2 = (undefined4 *)__get_errno_ptr();
    param5 = (uchar *)*puVar2;
    param6 = (uchar *)strerror((int)param5);
    extended_alog(DAT_0001a4b4 + 0x1a37c,299,6,DAT_0001a4b8 + 0x1a37e,DAT_0001a4b0 + 0x1a374,param5,
                  param6);
  }
  iVar1 = bt_ldev_get_friendly_name(auStack_138,0xf8);
  if (iVar1 == -1) {
    puVar2 = (undefined4 *)__get_errno_ptr();
    param5 = (uchar *)*puVar2;
    param6 = (uchar *)strerror((int)param5);
    extended_alog(DAT_0001a4c4 + 0x1a3d8,0x136,6,DAT_0001a4c8 + 0x1a3da,DAT_0001a4c0 + 0x1a3d0,
                  param5,param6);
  }
  iVar1 = bt_ldev_get_discoverable();
  if (iVar1 - 1U < 3) {
    iVar1 = DAT_0001a4cc + 0x1a3f4 + (iVar1 - 1U);
    uVar10 = *(undefined1 *)(iVar1 + 0x28);
    uVar9 = *(undefined1 *)(iVar1 + 0x30);
  }
  else {
    uVar10 = 0;
    uVar9 = uVar10;
  }
  piVar3 = (int *)bt_ldev_get_services();
  if (piVar3 == (int *)0x0) {
    extended_alog(DAT_0001a4d4 + 0x1a464,0x166,3,DAT_0001a4d8 + 0x1a468,DAT_0001a4d0 + 0x1a460,
                  param5,param6);
    pvVar4 = (void *)0x0;
    iVar1 = 0;
  }
  else {
    __nmemb = 0;
    piVar6 = piVar3;
    while (*piVar6 != 0) {
      __nmemb = __nmemb + 1;
      piVar6 = piVar6 + 1;
    }
    pvVar4 = calloc(__nmemb,0x10);
    if (pvVar4 == (void *)0x0) {
      iVar1 = 0;
    }
    else {
      iVar1 = 0;
      piVar6 = piVar3;
      for (iVar8 = 0; iVar8 < (int)__nmemb; iVar8 = iVar8 + 1) {
        iVar5 = str_to_uuid(*piVar6,0,(void *)((int)pvVar4 + iVar1 * 0x10),0);
        if (iVar5 == 0) {
          iVar1 = iVar1 + 1;
        }
        piVar6 = piVar6 + 1;
      }
    }
    bt_ldev_free_services(piVar3);
  }
  bt_adapter_properties
            (local_140,auStack_138,3,0xffffffff,uVar10,uVar9,param_1,param_2,pvVar4,iVar1);
  if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  (*(code *)PTR_free_0003748c)(pvVar4);
  return;
}


/* ==== FUN_0001a588 @ 0001a588 size=486 ==== */

void FUN_0001a588(int param_1)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  uint uVar4;
  void *pvVar5;
  int iVar6;
  int *piVar7;
  int *piVar8;
  int iVar9;
  size_t __nmemb;
  undefined4 uVar10;
  int iVar11;
  int local_148 [2];
  undefined4 local_140;
  undefined2 local_13c;
  undefined1 auStack_138 [248];
  undefined1 auStack_40 [20];
  int local_2c;
  
  piVar7 = *(int **)(DAT_0001a770 + 0x1a596 + DAT_0001a774);
  local_2c = *piVar7;
  if (param_1 != 0) {
    local_140 = 0;
    local_13c = 0;
    memset(auStack_138,0,0xf8);
    memset(auStack_40,0,0x12);
    local_148[0] = 0;
    iVar1 = bt_rdev_get_address(param_1,auStack_40);
    if (iVar1 == 0) {
      str_to_bdaddr(auStack_40,&local_140);
      iVar1 = bt_rdev_get_namestate(param_1,local_148);
      if (((iVar1 == 0) && (local_148[0] - 1U < 2)) &&
         (iVar1 = bt_rdev_get_remote_name(param_1,auStack_138,0xf8), iVar1 == -1)) {
        piVar2 = (int *)__get_errno_ptr();
        iVar1 = *piVar2;
        pcVar3 = strerror(iVar1);
        extended_alog(DAT_0001a788 + 0x1a642,0x25a,2,DAT_0001a78c + 0x1a644,DAT_0001a784 + 0x1a63a,
                      iVar1,pcVar3);
      }
      iVar1 = bt_rdev_get_device_class(param_1,0);
      if (iVar1 == -1) {
        piVar2 = (int *)__get_errno_ptr();
        iVar9 = *piVar2;
        pcVar3 = strerror(iVar9);
        extended_alog(DAT_0001a794 + 0x1a67a,0x261,2,DAT_0001a798 + 0x1a67c,DAT_0001a790 + 0x1a672,
                      iVar9,pcVar3);
      }
      uVar4 = bt_rdev_get_type(param_1);
      if (uVar4 == 0xffffffff) {
        piVar2 = (int *)__get_errno_ptr();
        iVar9 = *piVar2;
        uVar10 = 1;
        pcVar3 = strerror(iVar9);
        extended_alog(DAT_0001a7a0 + 0x1a6b2,0x266,2,DAT_0001a7a4 + 0x1a6b4,DAT_0001a79c + 0x1a6aa,
                      iVar9,pcVar3);
      }
      else if (uVar4 < 2) {
        uVar10 = 2;
      }
      else {
        uVar10 = 1;
      }
      iVar9 = bt_rdev_is_dual_mode(param_1);
      if (iVar9 - 1U < 2) {
        uVar10 = 3;
      }
      if (uVar4 < 2) {
        piVar2 = (int *)bt_rdev_get_services_gatt();
      }
      else {
        piVar2 = (int *)bt_rdev_get_services(param_1);
      }
      pvVar5 = (void *)0x0;
      iVar9 = 0;
      if (piVar2 != (int *)0x0) {
        __nmemb = 0;
        piVar8 = piVar2;
        while (*piVar8 != 0) {
          __nmemb = __nmemb + 1;
          piVar8 = piVar8 + 1;
        }
        pvVar5 = calloc(__nmemb,0x10);
        if (pvVar5 == (void *)0x0) {
          iVar9 = 0;
        }
        else {
          iVar9 = 0;
          piVar8 = piVar2;
          for (iVar11 = 0; iVar11 < (int)__nmemb; iVar11 = iVar11 + 1) {
            iVar6 = str_to_uuid(*piVar8,0,(void *)((int)pvVar5 + iVar9 * 0x10),0);
            if (iVar6 == 0) {
              iVar9 = iVar9 + 1;
            }
            piVar8 = piVar8 + 1;
          }
        }
        bt_rdev_free_services(piVar2);
      }
      bt_device_properties(&local_140,auStack_138,uVar10,iVar1,pvVar5,iVar9);
      if (local_2c == *piVar7) {
        (*(code *)PTR_free_0003748c)(pvVar5);
        return;
      }
      goto LAB_0001a764;
    }
    piVar2 = (int *)__get_errno_ptr();
    iVar1 = *piVar2;
    pcVar3 = strerror(iVar1);
    extended_alog(DAT_0001a77c + 0x1a5f0,0x24f,3,DAT_0001a780 + 0x1a5f2,DAT_0001a778 + 0x1a5e8,iVar1
                  ,pcVar3);
  }
  if (local_2c == *piVar7) {
    return;
  }
LAB_0001a764:
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
}


/* ==== FUN_0001a808 @ 0001a808 size=244 ==== */

void FUN_0001a808(int param_1)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  void *pvVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  size_t __nmemb;
  int iVar8;
  undefined4 local_40;
  undefined2 local_3c;
  undefined4 local_38;
  undefined1 auStack_34 [16];
  int local_24;
  
  piVar6 = *(int **)(DAT_0001a8fc + 0x1a816 + DAT_0001a900);
  local_24 = *piVar6;
  if (param_1 != 0) {
    local_38 = 0;
    memset(auStack_34,0,0xe);
    local_40 = 0;
    local_3c = 0;
    iVar1 = bt_rdev_get_address(param_1,&local_38);
    if (iVar1 == 0) {
      str_to_bdaddr(&local_38,&local_40);
      piVar2 = (int *)bt_rdev_get_services(param_1);
      pvVar4 = (void *)0x0;
      iVar1 = 0;
      if (piVar2 != (int *)0x0) {
        __nmemb = 0;
        piVar7 = piVar2;
        while (*piVar7 != 0) {
          __nmemb = __nmemb + 1;
          piVar7 = piVar7 + 1;
        }
        pvVar4 = calloc(__nmemb,0x10);
        if (pvVar4 == (void *)0x0) {
          iVar1 = 0;
        }
        else {
          iVar1 = 0;
          piVar7 = piVar2;
          for (iVar8 = 0; iVar8 < (int)__nmemb; iVar8 = iVar8 + 1) {
            iVar5 = str_to_uuid(*piVar7,0,(void *)((int)pvVar4 + iVar1 * 0x10),0);
            if (iVar5 == 0) {
              iVar1 = iVar1 + 1;
            }
            piVar7 = piVar7 + 1;
          }
        }
        bt_rdev_free_services(piVar2);
      }
      bt_device_service_list(&local_40,pvVar4,iVar1);
      if (local_24 == *piVar6) {
        (*(code *)PTR_free_0003748c)(pvVar4);
        return;
      }
      goto LAB_0001a8f2;
    }
    piVar2 = (int *)__get_errno_ptr();
    iVar1 = *piVar2;
    pcVar3 = strerror(iVar1);
    extended_alog(DAT_0001a908 + 0x1a866,0x1e6,6,DAT_0001a90c + 0x1a868,DAT_0001a904 + 0x1a85e,iVar1
                  ,pcVar3);
  }
  if (local_24 == *piVar6) {
    return;
  }
LAB_0001a8f2:
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
}


/* ==== FUN_0001a910 @ 0001a910 size=1446 ==== */

void FUN_0001a910(undefined4 param_1,char *param_2,char *param_3)

{
  void *pvVar1;
  char *pcVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  int iVar6;
  char *pcVar7;
  int iVar8;
  int *piVar9;
  int local_4c;
  undefined1 auStack_48 [8];
  undefined4 local_40;
  undefined2 local_3c;
  undefined4 local_38;
  undefined1 auStack_34 [16];
  int local_24;
  
  piVar9 = *(int **)(DAT_0001aee8 + 0x1a924 + DAT_0001aeec);
  local_24 = *piVar9;
  uVar5 = param_1;
  extended_alog(DAT_0001aef0 + 0x1a936,0x31d,2,DAT_0001aef8 + 0x1a94c,DAT_0001aef4 + 0x1a942,param_1
               );
  if (*(char *)(DAT_0001aefc + 0x1a96b) == '\0') {
    pvVar1 = calloc(1,0x14);
    if (pvVar1 != (void *)0x0) {
      *(undefined4 *)((int)pvVar1 + 8) = param_1;
      if (param_2 != (char *)0x0) {
        pcVar2 = strdup(param_2);
        *(char **)((int)pvVar1 + 0xc) = pcVar2;
        if (pcVar2 != (char *)0x0) goto LAB_0001a980;
        iVar6 = *piVar9;
LAB_0001a99e:
        if (local_24 == iVar6) {
          (*(code *)PTR_free_0003748c)(pvVar1);
          return;
        }
        goto LAB_0001aede;
      }
LAB_0001a980:
      if (param_3 != (char *)0x0) {
        pcVar2 = strdup(param_3);
        *(char **)((int)pvVar1 + 0x10) = pcVar2;
        if (pcVar2 == (char *)0x0) {
          if (*(void **)((int)pvVar1 + 0xc) != (void *)0x0) {
            free(*(void **)((int)pvVar1 + 0xc));
          }
          iVar6 = *piVar9;
          goto LAB_0001a99e;
        }
      }
      listdl_node_init(pvVar1);
      listdl_push_back((int)&USHORT_0001a9d8 + DAT_0001af00,pvVar1);
    }
    goto LAB_0001aed4;
  }
  switch(param_1) {
  case 0:
    iVar6 = bt_ldev_get_discoverable();
    extended_alog(DAT_0001afcc + 0x1ac9e,0x389,2,DAT_0001afd0 + 0x1aca2,DAT_0001afc8 + 0x1ac98,iVar6
                 );
    if (iVar6 < 1) {
LAB_0001acb6:
      uVar5 = 0;
    }
    else {
      uVar5 = 2;
      if (2 < iVar6) {
        if (iVar6 != 3) goto LAB_0001acb6;
        uVar5 = 1;
      }
    }
    bt_adapter_scan_mode(uVar5);
    goto switchD_0001a9cc_caseD_2;
  case 1:
    extended_alog(DAT_0001af70 + 0x1ab8c,0x366,2,DAT_0001af74 + 0x1ab90,DAT_0001af6c + 0x1ab88,uVar5
                 );
    FUN_0001b050();
  default:
    goto switchD_0001a9cc_caseD_2;
  case 4:
    pcVar2 = param_2;
    if (param_2 == (char *)0x0) {
      pcVar2 = (char *)(DAT_0001b004 + 0x1ad84);
    }
    pcVar7 = param_3;
    if (param_3 == (char *)0x0) {
      pcVar7 = (char *)(DAT_0001b008 + 0x1ad8c);
    }
    extended_alog(DAT_0001b010 + 0x1ad98,0x3bd,2,DAT_0001b014 + 0x1ada2,DAT_0001b00c + 0x1ad92,
                  pcVar2,pcVar7);
    if ((param_3 == (char *)0x0) || (*param_3 == '\0')) {
      pcVar2 = (char *)bt_rdev_get_device(param_2);
    }
    else {
      pcVar2 = (char *)bt_rdev_get_le_device();
    }
    if (pcVar2 != (char *)0x0) {
      local_38 = 0;
      memset(auStack_34,0,0xe);
      local_40 = 0;
      local_3c = 0;
      iVar3 = bt_rdev_get_address(pcVar2,&local_38);
      iVar6 = DAT_0001b024;
      if (iVar3 == 0) {
        str_to_bdaddr(&local_38,&local_40);
        if (*(char *)(iVar6 + 0x1ae25) == '\x01') {
          iVar3 = memcmp((void *)(iVar6 + 0x1ae26),&local_40,6);
          if (iVar3 == 0) {
            *(undefined1 *)(iVar6 + 0x1ae25) = 0;
            memset((void *)(iVar6 + 0x1ae26),0,6);
            *(undefined1 *)(iVar6 + 0x1ae2c) = 0;
            goto LAB_0001ac18;
          }
        }
        bt_device_bonded(&local_40,0);
      }
      else {
        piVar4 = (int *)__get_errno_ptr();
        iVar6 = *piVar4;
        pcVar7 = strerror(iVar6);
        extended_alog(DAT_0001b01c + 0x1ae04,0x213,6,DAT_0001b020 + 0x1ae06,DAT_0001b018 + 0x1adfc,
                      iVar6,pcVar7);
      }
      goto LAB_0001ac18;
    }
    break;
  case 5:
    pcVar2 = param_2;
    if (param_2 == (char *)0x0) {
      pcVar2 = (char *)(DAT_0001af1c + 0x1aa72);
    }
    pcVar7 = param_3;
    if (param_3 == (char *)0x0) {
      pcVar7 = (char *)(DAT_0001af20 + 0x1aa7c);
    }
    extended_alog(DAT_0001af28 + 0x1aa94,0x349,2,DAT_0001af2c + 0x1aa9e,DAT_0001af24 + 0x1aa8c,0,
                  pcVar2,pcVar7);
    if ((param_3 == (char *)0x0) || (*param_3 == '\0')) {
      pcVar2 = (char *)bt_rdev_get_device(param_2);
    }
    else {
      pcVar2 = (char *)bt_rdev_get_le_device();
    }
    iVar6 = 0xfffffff;
LAB_0001aaba:
    FUN_0001a100(pcVar2,iVar6);
    break;
  case 10:
    str_to_bdaddr(param_2,auStack_48);
    pcVar2 = param_2;
    if (param_2 == (char *)0x0) {
      pcVar2 = (char *)(DAT_0001af8c + 0x1abea);
    }
    if (param_3 == (char *)0x0) {
      param_3 = (char *)(DAT_0001af90 + 0x1abf0);
    }
    extended_alog(DAT_0001af98 + 0x1ac00,0x374,2,DAT_0001af9c + 0x1ac06,DAT_0001af94 + 0x1abfa,
                  pcVar2,param_3);
    bt_device_acl(auStack_48,1);
    pcVar2 = (char *)bt_rdev_get_device(param_2);
    goto LAB_0001ac18;
  case 0xb:
    str_to_bdaddr(param_2,auStack_48);
    if (param_2 == (char *)0x0) {
      param_2 = (char *)(DAT_0001afb4 + 0x1ac5c);
    }
    if (param_3 == (char *)0x0) {
      param_3 = (char *)(DAT_0001afb8 + 0x1ac62);
    }
    uVar5 = 0x382;
    iVar3 = DAT_0001afbc + 0x1ac6e;
    iVar6 = DAT_0001afc0 + 0x1ac74;
    iVar8 = DAT_0001afc4 + 0x1ac78;
    goto LAB_0001ac76;
  case 0xc:
    pcVar2 = (char *)bt_rdev_get_device(param_2);
    if (param_2 == (char *)0x0) {
      param_2 = (char *)(DAT_0001af58 + 0x1ab4e);
    }
    if (param_3 == (char *)0x0) {
      param_3 = (char *)(DAT_0001af5c + 0x1ab56);
    }
    uVar5 = 0x361;
    iVar3 = DAT_0001af60 + 0x1ab66;
    iVar6 = DAT_0001af64 + 0x1ab6c;
    iVar8 = DAT_0001af68 + 0x1ab70;
    pcVar7 = param_2;
    goto LAB_0001ab6e;
  case 0xd:
    str_to_bdaddr(param_2,auStack_48);
    pcVar2 = param_2;
    if (param_2 == (char *)0x0) {
      pcVar2 = (char *)(DAT_0001af78 + 0x1abaa);
    }
    if (param_3 == (char *)0x0) {
      param_3 = (char *)(DAT_0001af7c + 0x1abb0);
    }
    extended_alog(DAT_0001af84 + 0x1abc0,0x36b,2,DAT_0001af88 + 0x1abc6,DAT_0001af80 + 0x1abba,
                  pcVar2,param_3);
    bt_device_acl(auStack_48,1);
    pcVar2 = (char *)bt_rdev_get_le_device(param_2);
LAB_0001ac18:
    FUN_0001a588(pcVar2);
    break;
  case 0xe:
    str_to_bdaddr(param_2,auStack_48);
    if (param_2 == (char *)0x0) {
      param_2 = (char *)(DAT_0001afa0 + 0x1ac30);
    }
    if (param_3 == (char *)0x0) {
      param_3 = (char *)(DAT_0001afa4 + 0x1ac36);
    }
    uVar5 = 0x37c;
    iVar3 = DAT_0001afa8 + 0x1ac42;
    iVar6 = DAT_0001afac + 0x1ac48;
    iVar8 = DAT_0001afb0 + 0x1ac4c;
LAB_0001ac76:
    extended_alog(iVar6,uVar5,2,iVar8,iVar3,param_2,param_3);
    bt_device_acl(auStack_48,0);
    goto switchD_0001a9cc_caseD_2;
  case 0xf:
    pcVar2 = (char *)bt_rdev_get_le_device(param_2);
    if (param_2 == (char *)0x0) {
      param_2 = (char *)(DAT_0001af44 + 0x1ab14);
    }
    uVar5 = 0x35b;
    iVar3 = DAT_0001af4c + 0x1ab2e;
    iVar6 = DAT_0001af50 + 0x1ab36;
    iVar8 = DAT_0001af54 + 0x1ab3c;
    pcVar7 = pcVar2;
    param_3 = param_2;
LAB_0001ab6e:
    extended_alog(iVar6,uVar5,2,iVar8,iVar3,pcVar7,param_3);
    FUN_00019cfc(pcVar2);
    break;
  case 0x10:
    pcVar2 = param_2;
    if (param_2 == (char *)0x0) {
      pcVar2 = (char *)(DAT_0001b038 + 0x1ae7c);
    }
    extended_alog(DAT_0001b040 + 0x1ae8c,0x3d1,2,DAT_0001b044 + 0x1ae92,DAT_0001b03c + 0x1ae86,
                  pcVar2);
    pcVar2 = (char *)bt_rdev_get_device(param_2);
    goto LAB_0001ae9a;
  case 0x12:
    pcVar2 = param_2;
    if (param_2 == (char *)0x0) {
      pcVar2 = (char *)(DAT_0001b028 + 0x1ae52);
    }
    extended_alog(DAT_0001b030 + 0x1ae62,0x3ca,2,DAT_0001b034 + 0x1ae68,DAT_0001b02c + 0x1ae5c,
                  pcVar2);
    pcVar2 = (char *)bt_rdev_get_le_device(param_2);
LAB_0001ae9a:
    if (pcVar2 != (char *)0x0) {
      FUN_0001a808();
    }
    break;
  case 0x13:
    str_to_bdaddr(param_2,auStack_48);
    if (param_2 == (char *)0x0) {
      param_2 = (char *)(DAT_0001af30 + 0x1aad2);
    }
    if (param_3 == (char *)0x0) {
      param_3 = (char *)(DAT_0001af34 + 0x1aada);
    }
    extended_alog(DAT_0001af3c + 0x1aaf0,0x355,2,DAT_0001af40 + 0x1aaf6,DAT_0001af38 + 0x1aaea,
                  param_2,param_3);
    bt_device_unbonded(auStack_48,0);
    goto switchD_0001a9cc_caseD_2;
  case 0x14:
    pcVar2 = param_2;
    if (param_2 == (char *)0x0) {
      pcVar2 = (char *)(DAT_0001afd4 + 0x1acc8);
    }
    if (param_3 == (char *)0x0) {
      param_3 = (char *)(DAT_0001afd8 + 0x1acce);
    }
    extended_alog(DAT_0001afe0 + 0x1acde,0x39c,2,DAT_0001afe4 + 0x1ace4,DAT_0001afdc + 0x1acd8,
                  pcVar2,param_3);
    iVar6 = DAT_0001afe8;
    str_to_bdaddr(param_2,auStack_48);
    if ((*(char *)(iVar6 + 0x1ad01) != '\x01') ||
       (iVar3 = memcmp((void *)(iVar6 + 0x1ad02),auStack_48,6), iVar3 != 0)) {
      bt_device_bonding(auStack_48);
      goto switchD_0001a9cc_caseD_2;
    }
    *(undefined1 *)(iVar6 + 0x1ad08) = 1;
    pcVar2 = (char *)0x0;
    break;
  case 0x15:
    pcVar2 = param_2;
    if (param_2 == (char *)0x0) {
      pcVar2 = (char *)(DAT_0001afec + 0x1ad1e);
    }
    if (param_3 == (char *)0x0) {
      param_3 = (char *)(DAT_0001aff0 + 0x1ad24);
    }
    extended_alog(DAT_0001aff8 + 0x1ad34,0x3aa,2,DAT_0001affc + 0x1ad3a,DAT_0001aff4 + 0x1ad2e,
                  pcVar2,param_3);
    iVar6 = DAT_0001b000;
    str_to_bdaddr(param_2,auStack_48);
    if (*(char *)(iVar6 + 0x1ad57) == '\x01') {
      iVar3 = memcmp((void *)(iVar6 + 0x1ad58),auStack_48,6);
      if (iVar3 == 0) {
        *(undefined1 *)(iVar6 + 0x1ad57) = 0;
        memset((void *)(iVar6 + 0x1ad58),0,6);
        *(undefined1 *)(iVar6 + 0x1ad5e) = 0;
        pcVar2 = (char *)0x0;
        break;
      }
    }
    bt_device_bonded(auStack_48,1);
    goto switchD_0001a9cc_caseD_2;
  case 0x16:
    if (*(char *)(DAT_0001b048 + 0x1aeb6) == '\x01') {
      *(undefined1 *)(DAT_0001b048 + 0x1aeb6) = 2;
    }
switchD_0001a9cc_caseD_2:
    pcVar2 = (char *)0x0;
    break;
  case 0x17:
    pcVar2 = (char *)0x0;
    if (*(char *)(DAT_0001b04c + 0x1aeca) == '\x02') {
      *(undefined1 *)(DAT_0001b04c + 0x1aeca) = 0;
      bt_discovery_state(0);
    }
    break;
  case 0x18:
    pcVar2 = param_2;
    if (param_2 == (char *)0x0) {
      pcVar2 = (char *)(DAT_0001af04 + 0x1aa0e);
    }
    pcVar7 = param_3;
    if (param_3 == (char *)0x0) {
      pcVar7 = (char *)(DAT_0001af08 + 0x1aa18);
    }
    extended_alog(DAT_0001af10 + 0x1aa32,0x340,2,DAT_0001af14 + 0x1aa3c,DAT_0001af0c + 0x1aa2a,0,
                  pcVar2,pcVar7);
    pcVar2 = (char *)0x0;
    if (param_3 != (char *)0x0) {
      local_4c = 0xfffffff;
      sscanf(param_3,(char *)(DAT_0001af18 + 0x1aa58),&local_4c);
      pcVar2 = (char *)bt_rdev_get_device(param_2);
      iVar6 = local_4c;
      goto LAB_0001aaba;
    }
  }
  bt_rdev_free(pcVar2);
LAB_0001aed4:
  if (local_24 == *piVar9) {
    return;
  }
LAB_0001aede:
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
}


/* ==== FUN_0001b050 @ 0001b050 size=576 ==== */

void FUN_0001b050(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  void *pvVar6;
  undefined4 *puVar7;
  int *piVar8;
  int iVar9;
  void *pvVar10;
  int iVar11;
  int iVar12;
  size_t local_50 [2];
  undefined1 auStack_48 [8];
  undefined4 local_40;
  undefined1 auStack_3c [16];
  int local_2c;
  
  iVar9 = DAT_0001b298;
  iVar5 = 0;
  piVar8 = *(int **)(DAT_0001b290 + 0x1b05e + DAT_0001b294);
  local_50[0] = 0;
  local_2c = *piVar8;
  local_40 = 0;
  memset(auStack_3c,0,0xe);
  uVar1 = bt_ldev_get_power();
  if (*(byte *)(iVar9 + 0x1b081) != uVar1) {
    bt_adapter_radio_changed();
    if (uVar1 == 0) {
      *(undefined1 *)(iVar9 + 0x1b079) = 0;
      memset((void *)(iVar9 + 0x1b07a),0,6);
      *(undefined1 *)(iVar9 + 0x1b080) = 0;
    }
    else {
      local_50[0] = bt_disc_retrieve_count(2);
      if ((int)local_50[0] < 1) {
        pvVar6 = (void *)0x0;
      }
      else {
        pvVar6 = calloc(local_50[0],6);
        if (pvVar6 == (void *)0x0) {
          iVar5 = 0;
        }
        else {
          puVar2 = (undefined4 *)bt_disc_retrieve_devices(2,local_50);
          if (puVar2 == (undefined4 *)0x0) {
            iVar5 = 0;
          }
          else {
            pvVar10 = pvVar6;
            puVar7 = puVar2;
            for (; iVar5 < (int)local_50[0]; iVar5 = iVar5 + 1) {
              bt_rdev_get_address(*puVar7,&local_40);
              str_to_bdaddr(&local_40,pvVar10);
              pvVar10 = (void *)((int)pvVar10 + 6);
              puVar7 = puVar7 + 1;
            }
            bt_rdev_free_array(puVar2);
          }
        }
      }
      FUN_0001a324(pvVar6,iVar5);
      if (pvVar6 != (void *)0x0) {
        free(pvVar6);
      }
      local_50[0] = bt_disc_retrieve_count(2);
      if ((0 < (int)local_50[0]) &&
         (puVar2 = (undefined4 *)bt_disc_retrieve_devices(2,local_50), puVar2 != (undefined4 *)0x0))
      {
        puVar7 = puVar2;
        for (iVar5 = 0; iVar5 < (int)local_50[0]; iVar5 = iVar5 + 1) {
          FUN_0001a588(*puVar7);
          puVar7 = puVar7 + 1;
        }
        bt_rdev_free_array(puVar2);
      }
      local_50[0] = bt_disc_retrieve_count(1);
      if ((0 < (int)local_50[0]) &&
         (puVar2 = (undefined4 *)bt_disc_retrieve_devices(1,local_50), puVar2 != (undefined4 *)0x0))
      {
        puVar7 = puVar2;
        for (iVar5 = 0; iVar5 < (int)local_50[0]; iVar5 = iVar5 + 1) {
          FUN_0001a100(*puVar7,0xfffffff);
          puVar7 = puVar7 + 1;
        }
        bt_rdev_free_array(puVar2);
      }
    }
    *(char *)(DAT_0001b29c + 0x1b18f) = (char)uVar1;
    if (uVar1 != 0) {
      local_50[0] = bt_disc_retrieve_count(4);
      if ((0 < (int)local_50[0]) &&
         (puVar2 = (undefined4 *)bt_disc_retrieve_devices(4,local_50), puVar2 != (undefined4 *)0x0))
      {
        iVar9 = DAT_0001b2a0 + 0x1b1aa;
        iVar11 = DAT_0001b2a4 + 0x1b1ac;
        iVar12 = DAT_0001b2a8 + 0x1b1ae;
        puVar7 = puVar2;
        for (iVar5 = 0; iVar5 < (int)local_50[0]; iVar5 = iVar5 + 1) {
          uVar1 = bt_rdev_get_type(*puVar7);
          if (uVar1 < 2) {
            uVar3 = 0xd;
LAB_0001b1c4:
            iVar4 = FUN_000196dc(uVar3,&local_40);
            if (iVar4 == 0) {
              bt_rdev_get_address(*puVar7,&local_40);
              str_to_bdaddr(&local_40,auStack_48);
              extended_alog(iVar9,0x307,2,iVar11,iVar12,&local_40);
              bt_device_acl(auStack_48,1);
            }
          }
          else if (uVar1 == 0x20) {
            uVar3 = 10;
            goto LAB_0001b1c4;
          }
          puVar7 = puVar7 + 1;
        }
        bt_rdev_free_array(puVar2);
      }
      iVar5 = DAT_0001b2bc + 0x1b286;
      iVar11 = DAT_0001b2c0 + 0x1b272;
      iVar9 = DAT_0001b2c4 + 0x1b274;
      while (iVar12 = listdl_is_empty(iVar5), iVar12 == 0) {
        pvVar6 = (void *)listdl_pop_first(iVar5);
        iVar12 = *(int *)((int)pvVar6 + 0x10);
        if (*(int *)((int)pvVar6 + 0xc) == 0) {
          iVar4 = iVar11;
        }
        else {
          iVar4 = iVar9;
        }
        if (iVar12 == 0) {
          iVar12 = DAT_0001b2ac + 0x1b22a;
        }
        extended_alog(DAT_0001b2b4 + 0x1b23e,0x312,2,DAT_0001b2b8 + 0x1b240,DAT_0001b2b0 + 0x1b22e,
                      *(undefined4 *)((int)pvVar6 + 8),iVar4,iVar12);
        FUN_0001a910(*(undefined4 *)((int)pvVar6 + 8),*(undefined4 *)((int)pvVar6 + 0xc),
                     *(undefined4 *)((int)pvVar6 + 0x10));
        if (*(void **)((int)pvVar6 + 0xc) != (void *)0x0) {
          free(*(void **)((int)pvVar6 + 0xc));
        }
        if (*(void **)((int)pvVar6 + 0x10) != (void *)0x0) {
          free(*(void **)((int)pvVar6 + 0x10));
        }
        free(pvVar6);
      }
    }
  }
  if (local_2c != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== uuid_to_str @ 0001b490 size=340 ==== */

undefined4 uuid_to_str(byte *param_1,int param_2,int param_3,char *param_4)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  byte bVar13;
  byte bVar14;
  byte bVar15;
  byte bVar16;
  int iVar17;
  int iVar18;
  size_t sVar19;
  undefined4 uVar20;
  char *param1;
  int iVar21;
  
  if ((param_4 == (char *)0x0) ||
     (*param_4 = '\0', iVar17 = DAT_0001b5fc, iVar18 = DAT_0001b5e4, param_1 == (byte *)0x0)) {
    return 0x16;
  }
  if (param_3 == 0) {
    iVar18 = memcmp(param_1,(void *)(DAT_0001b5fc + 0x1b573),2);
    if ((iVar18 == 0) && (iVar18 = memcmp(param_1 + 4,(void *)(iVar17 + 0x1b583),0xc), iVar18 == 0))
    {
      sprintf(param_4,(char *)(DAT_0001b600 + 0x1b562),(uint)param_1[2],(uint)param_1[3]);
      uVar20 = 0xfc;
      iVar17 = DAT_0001b604 + 0x1b570;
      iVar18 = DAT_0001b608 + 0x1b576;
      iVar21 = DAT_0001b60c + 0x1b57a;
      goto LAB_0001b578;
    }
    bVar1 = param_1[2];
    bVar2 = *param_1;
    bVar3 = param_1[1];
    bVar4 = param_1[3];
    bVar5 = param_1[4];
    bVar6 = param_1[5];
    bVar7 = param_1[6];
    bVar8 = param_1[7];
    bVar9 = param_1[8];
    bVar10 = param_1[9];
    bVar11 = param_1[10];
    bVar12 = param_1[0xb];
    bVar13 = param_1[0xc];
    bVar14 = param_1[0xd];
    bVar15 = param_1[0xe];
    bVar16 = param_1[0xf];
    param1 = (char *)(DAT_0001b610 + 0x1b5c2);
  }
  else {
    iVar17 = memcmp(param_1 + 0xe,(void *)(DAT_0001b5e4 + 0x1b4ed),2);
    if ((iVar17 == 0) && (iVar18 = memcmp(param_1,(void *)(iVar18 + 0x1b4f0),0xc), iVar18 == 0)) {
      sprintf(param_4,(char *)(DAT_0001b5e8 + 0x1b4dc),(uint)param_1[0xd],(uint)param_1[0xc]);
      uVar20 = 0xe4;
      iVar17 = DAT_0001b5ec + 0x1b4ea;
      iVar18 = DAT_0001b5f0 + 0x1b4f0;
      iVar21 = DAT_0001b5f4 + 0x1b4f4;
LAB_0001b578:
      extended_alog(iVar18,uVar20,3,iVar21,iVar17,param_4);
      goto LAB_0001b5c4;
    }
    bVar1 = param_1[0xd];
    bVar2 = param_1[0xf];
    bVar3 = param_1[0xe];
    bVar4 = param_1[0xc];
    bVar5 = param_1[0xb];
    bVar6 = param_1[10];
    bVar7 = param_1[9];
    bVar8 = param_1[8];
    bVar9 = param_1[7];
    bVar10 = param_1[6];
    bVar11 = param_1[5];
    bVar12 = param_1[4];
    bVar13 = param_1[3];
    bVar14 = param_1[2];
    bVar15 = param_1[1];
    bVar16 = *param_1;
    param1 = (char *)(DAT_0001b5f8 + 0x1b538);
  }
  sprintf(param_4,param1,(uint)bVar2,(uint)bVar3,(uint)bVar1,(uint)bVar4,(uint)bVar5,(uint)bVar6,
          (uint)bVar7,(uint)bVar8,(uint)bVar9,(uint)bVar10,(uint)bVar11,(uint)bVar12,(uint)bVar13,
          (uint)bVar14,(uint)bVar15,(uint)bVar16);
LAB_0001b5c4:
  if (param_2 != 0) {
    sVar19 = strlen(param_4);
    sprintf(param_4 + sVar19,(char *)(DAT_0001b614 + 0x1b5d8),param_2);
  }
  return 0;
}


/* ==== btapi_set_power @ 0001b618 size=128 ==== */

int btapi_set_power(int param_1)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  
  iVar1 = bt_ldev_get_power();
  if (iVar1 == param_1) {
    piVar2 = calloc(1,0xc);
    iVar1 = DAT_0001b69c;
    if (piVar2 != (int *)0x0) {
      *piVar2 = DAT_0001b698 + 0x1b63c;
      iVar1 = btjobq_add_job_ext(piVar2,iVar1 + 0x1b65e);
      if (iVar1 != -1) goto LAB_0001b692;
      free(piVar2);
    }
    iVar1 = 0xc;
  }
  else {
    iVar1 = bt_ldev_set_power_async(param_1,DAT_0001b6a0 + 0x1b65a,param_1);
    if (iVar1 == -1) {
      piVar2 = (int *)__get_errno_ptr();
      iVar1 = *piVar2;
      pcVar3 = strerror(iVar1);
      extended_alog(DAT_0001b6a8 + 0x1b686,0x410,6,DAT_0001b6ac + 0x1b688,DAT_0001b6a4 + 0x1b67e,
                    iVar1,pcVar3);
      return *piVar2;
    }
LAB_0001b692:
    iVar1 = 0;
  }
  return iVar1;
}


/* ==== btapi_get_remote_service_record @ 0001b6b0 size=246 ==== */

void btapi_get_remote_service_record(void *param_1,void *param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *__ptr;
  void *pvVar4;
  int iVar5;
  int *piVar6;
  undefined4 local_30;
  undefined1 auStack_2c [16];
  int local_1c;
  
  uVar1 = 0x16;
  piVar6 = *(int **)(DAT_0001b7a8 + 0x1b6be + DAT_0001b7ac);
  local_1c = *piVar6;
  if (param_1 == (void *)0x0) goto LAB_0001b794;
  local_30 = 0;
  memset(auStack_2c,0,0xe);
  bdaddr_to_str(param_1,&local_30);
  iVar2 = bt_rdev_get_device(&local_30);
  if (iVar2 == 0) {
LAB_0001b778:
    puVar3 = (undefined4 *)__get_errno_ptr();
    uVar1 = *puVar3;
  }
  else {
    puVar3 = calloc(1,0x16);
    if (puVar3 != (undefined4 *)0x0) {
      memcpy(puVar3,param_1,6);
      if (param_2 != (void *)0x0) {
        memcpy((void *)((int)puVar3 + 6),param_2,0x10);
      }
      __ptr = calloc(2,4);
      if (__ptr == (undefined4 *)0x0) {
        __ptr = puVar3;
      }
      else {
        pvVar4 = calloc(1,0x27);
        *__ptr = pvVar4;
        if (pvVar4 != (void *)0x0) {
          uuid_to_str(param_2,0,0,pvVar4);
          iVar5 = bt_rdev_sdp_search_async(iVar2,__ptr,DAT_0001b7b0 + 0x1b75a,puVar3);
          if (iVar5 == 0) {
            bt_rdev_free(iVar2);
            free((void *)*__ptr);
            free(__ptr);
            uVar1 = 0;
            goto LAB_0001b794;
          }
          free((void *)*__ptr);
          free(__ptr);
          free(puVar3);
          bt_rdev_free(iVar2);
          goto LAB_0001b778;
        }
        free(puVar3);
      }
      free(__ptr);
    }
    bt_rdev_free(iVar2);
    uVar1 = 0xc;
  }
LAB_0001b794:
  if (local_1c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== btapi_get_remote_services @ 0001b7b4 size=144 ==== */

void btapi_get_remote_services(void *param_1)

{
  undefined4 uVar1;
  int iVar2;
  void *__dest;
  int iVar3;
  undefined4 *puVar4;
  int *piVar5;
  undefined4 local_30;
  undefined1 auStack_2c [16];
  int local_1c;
  
  uVar1 = 0x16;
  piVar5 = *(int **)(DAT_0001b844 + 0x1b7c0 + DAT_0001b848);
  local_1c = *piVar5;
  if (param_1 == (void *)0x0) goto LAB_0001b834;
  local_30 = 0;
  memset(auStack_2c,0,0xe);
  bdaddr_to_str(param_1,&local_30);
  iVar2 = bt_rdev_get_device(&local_30);
  if (iVar2 != 0) {
    __dest = calloc(1,6);
    if (__dest == (void *)0x0) {
      bt_rdev_free(iVar2);
      uVar1 = 0xc;
      goto LAB_0001b834;
    }
    memcpy(__dest,param_1,6);
    iVar3 = bt_rdev_refresh_services_async(iVar2,DAT_0001b84c + 0x1b812,__dest);
    if (iVar3 == 0) {
      bt_rdev_free(iVar2);
      uVar1 = 0;
      goto LAB_0001b834;
    }
    free(__dest);
    bt_rdev_free(iVar2);
  }
  puVar4 = (undefined4 *)__get_errno_ptr();
  uVar1 = *puVar4;
LAB_0001b834:
  if (local_1c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== btapi_start_discovery @ 0001b850 size=70 ==== */

undefined4 btapi_start_discovery(void)

{
  int *__ptr;
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  __ptr = calloc(1,0xc);
  iVar1 = DAT_0001b89c;
  if (__ptr == (int *)0x0) {
    uVar3 = 0xc;
  }
  else {
    *__ptr = DAT_0001b898 + 0x1b866;
    iVar1 = btjobq_add_job_ext(__ptr,iVar1 + 0x1b888);
    if (iVar1 == -1) {
      free(__ptr);
      return 0xc;
    }
    iVar1 = bt_disc_start_inquiry_async(1,DAT_0001b8a0 + 0x1b886,0);
    uVar3 = 0;
    if (iVar1 != 0) {
      puVar2 = (undefined4 *)__get_errno_ptr();
      return *puVar2;
    }
  }
  return uVar3;
}


/* ==== btapi_cancel_discovery @ 0001b8a4 size=16 ==== */

undefined4 btapi_cancel_discovery(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  iVar1 = bt_disc_cancel_inquiry();
  uVar3 = 0;
  if (iVar1 != 0) {
    puVar2 = (undefined4 *)__get_errno_ptr();
    uVar3 = *puVar2;
  }
  return uVar3;
}


/* ==== btapi_pair_device @ 0001b8b4 size=90 ==== */

undefined4 btapi_pair_device(void *param_1)

{
  int *__dest;
  int *piVar1;
  int iVar2;
  
  if (param_1 == (void *)0x0) {
    return 0x16;
  }
  __dest = calloc(1,6);
  if (__dest != (int *)0x0) {
    memcpy(__dest,param_1,6);
    piVar1 = calloc(1,0xc);
    iVar2 = DAT_0001b914;
    if (piVar1 != (int *)0x0) {
      *piVar1 = DAT_0001b910 + 0x1b8e6;
      piVar1[1] = (int)__dest;
      iVar2 = btjobq_add_job_ext(piVar1,iVar2 + 0x1b908);
      if (iVar2 != -1) {
        return 0;
      }
      free(__dest);
      __dest = piVar1;
    }
    free(__dest);
  }
  return 0xc;
}


/* ==== btapi_cancel_pair_device @ 0001b918 size=4 ==== */

undefined4 btapi_cancel_pair_device(void)

{
  return 0x30;
}


/* ==== btapi_unbond_device @ 0001b91c size=144 ==== */

void btapi_unbond_device(void *param_1)

{
  undefined4 uVar1;
  int iVar2;
  void *__dest;
  int iVar3;
  undefined4 *puVar4;
  int *piVar5;
  undefined4 local_30;
  undefined1 auStack_2c [16];
  int local_1c;
  
  uVar1 = 0x16;
  piVar5 = *(int **)(DAT_0001b9ac + 0x1b928 + DAT_0001b9b0);
  local_1c = *piVar5;
  if (param_1 == (void *)0x0) goto LAB_0001b99c;
  local_30 = 0;
  memset(auStack_2c,0,0xe);
  bdaddr_to_str(param_1,&local_30);
  iVar2 = bt_rdev_get_device(&local_30);
  if (iVar2 != 0) {
    __dest = calloc(1,6);
    if (__dest == (void *)0x0) {
      bt_rdev_free(iVar2);
      uVar1 = 0xc;
      goto LAB_0001b99c;
    }
    memcpy(__dest,param_1,6);
    iVar3 = bt_rdev_delete_async(iVar2,DAT_0001b9b4 + 0x1b97a,__dest);
    if (iVar3 == 0) {
      bt_rdev_free(iVar2);
      uVar1 = 0;
      goto LAB_0001b99c;
    }
    free(__dest);
    bt_rdev_free(iVar2);
  }
  puVar4 = (undefined4 *)__get_errno_ptr();
  uVar1 = *puVar4;
LAB_0001b99c:
  if (local_1c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== btapi_get_properties @ 0001b9b8 size=48 ==== */

undefined4 btapi_get_properties(void)

{
  int *__ptr;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  iVar1 = DAT_0001b9ec;
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001b9e8 + 0x1b9ce;
    iVar1 = btjobq_add_job_ext(__ptr,btapi_get_name + iVar1);
    if (iVar1 != -1) {
      return 0;
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_name @ 0001b9f0 size=48 ==== */

undefined4 btapi_get_name(void)

{
  int *__ptr;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  iVar1 = DAT_0001ba24;
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001ba20 + 0x1ba06;
    iVar1 = btjobq_add_job_ext(__ptr,btapi_set_name + iVar1);
    if (iVar1 != -1) {
      return 0;
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_set_name @ 0001ba28 size=48 ==== */

undefined4 btapi_set_name(void)

{
  int *__ptr;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  iVar1 = DAT_0001ba5c;
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001ba58 + 0x1ba3e;
    iVar1 = btjobq_add_job_ext(__ptr,btapi_get_bdaddr + iVar1);
    if (iVar1 != -1) {
      return 0;
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_bdaddr @ 0001ba60 size=48 ==== */

undefined4 btapi_get_bdaddr(void)

{
  int *__ptr;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  iVar1 = DAT_0001ba94;
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001ba90 + 0x1ba76;
    iVar1 = btjobq_add_job_ext(__ptr,btapi_get_discoverable + iVar1);
    if (iVar1 != -1) {
      return 0;
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_discoverable @ 0001ba98 size=48 ==== */

undefined4 btapi_get_discoverable(void)

{
  int *__ptr;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  iVar1 = DAT_0001bacc;
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001bac8 + 0x1baae;
    iVar1 = btjobq_add_job_ext(__ptr,btapi_set_discovery + iVar1);
    if (iVar1 != -1) {
      return 0;
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_set_discovery @ 0001bad0 size=74 ==== */

undefined4 btapi_set_discovery(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *__ptr;
  undefined4 extraout_r2;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  if (__ptr == (int *)0x0) {
    return 0xc;
  }
  iVar1 = DAT_0001bb1c + 0x1bae8;
  *__ptr = iVar1;
  if (param_1 == 1) {
    iVar1 = 3;
  }
  else {
    if (param_1 == 2) {
      __ptr[1] = 2;
      goto LAB_0001bafc;
    }
    iVar1 = 0;
  }
  __ptr[1] = iVar1;
LAB_0001bafc:
  iVar1 = btjobq_add_job_ext(__ptr,btapi_get_discoverable_timeout + DAT_0001bb20,extraout_r2,iVar1,
                             param_4);
  if (iVar1 == -1) {
    free(__ptr);
    return 0xc;
  }
  return 0;
}


/* ==== btapi_get_discoverable_timeout @ 0001bb24 size=48 ==== */

undefined4 btapi_get_discoverable_timeout(void)

{
  int *__ptr;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  iVar1 = DAT_0001bb58;
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001bb54 + 0x1bb3a;
    iVar1 = btjobq_add_job_ext(__ptr,btapi_set_discovery_timeout + iVar1);
    if (iVar1 != -1) {
      return 0;
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_set_discovery_timeout @ 0001bb5c size=48 ==== */

undefined4 btapi_set_discovery_timeout(void)

{
  int *__ptr;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  iVar1 = DAT_0001bb90;
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001bb8c + 0x1bb72;
    iVar1 = btjobq_add_job_ext(__ptr,btapi_get_uuids + iVar1);
    if (iVar1 != -1) {
      return 0;
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_uuids @ 0001bb94 size=48 ==== */

undefined4 btapi_get_uuids(void)

{
  int *__ptr;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  iVar1 = DAT_0001bbc8;
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001bbc4 + 0x1bbaa;
    iVar1 = btjobq_add_job_ext(__ptr,btapi_get_cod + iVar1);
    if (iVar1 != -1) {
      return 0;
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_cod @ 0001bbcc size=48 ==== */

undefined4 btapi_get_cod(void)

{
  int *__ptr;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  iVar1 = DAT_0001bc00;
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001bbfc + 0x1bbe2;
    iVar1 = btjobq_add_job_ext(__ptr,btapi_get_tod + iVar1);
    if (iVar1 != -1) {
      return 0;
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_tod @ 0001bc04 size=48 ==== */

undefined4 btapi_get_tod(void)

{
  int *__ptr;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  iVar1 = DAT_0001bc38;
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001bc34 + 0x1bc1a;
    iVar1 = btjobq_add_job_ext(__ptr,btapi_get_bonded + iVar1);
    if (iVar1 != -1) {
      return 0;
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_bonded @ 0001bc3c size=48 ==== */

undefined4 btapi_get_bonded(void)

{
  int *__ptr;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  iVar1 = DAT_0001bc70;
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001bc6c + 0x1bc52;
    iVar1 = btjobq_add_job_ext(__ptr,btapi_get_device_properties + iVar1);
    if (iVar1 != -1) {
      return 0;
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_device_properties @ 0001bc74 size=72 ==== */

undefined4 btapi_get_device_properties(void *param_1)

{
  int *__ptr;
  void *__dest;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001bcbc + 0x1bc8c;
    __dest = calloc(1,6);
    __ptr[1] = (int)__dest;
    if (__dest != (void *)0x0) {
      memcpy(__dest,param_1,6);
      iVar1 = btjobq_add_job_ext(__ptr,DAT_0001bcc0 + 0x1bcc6);
      if (iVar1 != -1) {
        return 0;
      }
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_device_uuids @ 0001bcc4 size=72 ==== */

undefined4 btapi_get_device_uuids(void *param_1)

{
  int *__ptr;
  void *__dest;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001bd0c + 0x1bcdc;
    __dest = calloc(1,6);
    __ptr[1] = (int)__dest;
    if (__dest != (void *)0x0) {
      memcpy(__dest,param_1,6);
      iVar1 = btjobq_add_job_ext(__ptr,DAT_0001bd10 + 0x1bd16);
      if (iVar1 != -1) {
        return 0;
      }
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_device_cod @ 0001bd14 size=72 ==== */

undefined4 btapi_get_device_cod(void *param_1)

{
  int *__ptr;
  void *__dest;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001bd5c + 0x1bd2c;
    __dest = calloc(1,6);
    __ptr[1] = (int)__dest;
    if (__dest != (void *)0x0) {
      memcpy(__dest,param_1,6);
      iVar1 = btjobq_add_job_ext(__ptr,DAT_0001bd60 + 0x1bd66);
      if (iVar1 != -1) {
        return 0;
      }
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_device_tod @ 0001bd64 size=72 ==== */

undefined4 btapi_get_device_tod(void *param_1)

{
  int *__ptr;
  void *__dest;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001bdac + 0x1bd7c;
    __dest = calloc(1,6);
    __ptr[1] = (int)__dest;
    if (__dest != (void *)0x0) {
      memcpy(__dest,param_1,6);
      iVar1 = btjobq_add_job_ext(__ptr,DAT_0001bdb0 + 0x1bdb6);
      if (iVar1 != -1) {
        return 0;
      }
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_device_timestamp @ 0001bdb4 size=72 ==== */

undefined4 btapi_get_device_timestamp(void *param_1)

{
  int *__ptr;
  void *__dest;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001bdfc + 0x1bdcc;
    __dest = calloc(1,6);
    __ptr[1] = (int)__dest;
    if (__dest != (void *)0x0) {
      memcpy(__dest,param_1,6);
      iVar1 = btjobq_add_job_ext(__ptr,DAT_0001be00 + 0x1be06);
      if (iVar1 != -1) {
        return 0;
      }
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_device_name @ 0001be04 size=72 ==== */

undefined4 btapi_get_device_name(void *param_1)

{
  int *__ptr;
  void *__dest;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001be4c + 0x1be1c;
    __dest = calloc(1,6);
    __ptr[1] = (int)__dest;
    if (__dest != (void *)0x0) {
      memcpy(__dest,param_1,6);
      iVar1 = btjobq_add_job_ext(__ptr,DAT_0001be50 + 0x1be56);
      if (iVar1 != -1) {
        return 0;
      }
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_set_device_friendly_name @ 0001be54 size=72 ==== */

undefined4 btapi_set_device_friendly_name(void *param_1)

{
  int *__ptr;
  void *__dest;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001be9c + 0x1be6c;
    __dest = calloc(1,6);
    __ptr[1] = (int)__dest;
    if (__dest != (void *)0x0) {
      memcpy(__dest,param_1,6);
      iVar1 = btjobq_add_job_ext(__ptr,DAT_0001bea0 + 0x1bea6);
      if (iVar1 != -1) {
        return 0;
      }
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_get_device_rssi @ 0001bea4 size=72 ==== */

undefined4 btapi_get_device_rssi(void *param_1)

{
  int *__ptr;
  void *__dest;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_0001beec + 0x1bebc;
    __dest = calloc(1,6);
    __ptr[1] = (int)__dest;
    if (__dest != (void *)0x0) {
      memcpy(__dest,param_1,6);
      iVar1 = btjobq_add_job_ext(__ptr,DAT_0001bef0 + 0x1bef6);
      if (iVar1 != -1) {
        return 0;
      }
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btapi_init @ 0001bef4 size=68 ==== */

undefined4 btapi_init(void)

{
  int *__ptr;
  undefined4 extraout_r2;
  undefined4 in_r3;
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_0001bf38;
  *(int *)(DAT_0001bf38 + 0x1bf26) = DAT_0001bf3c + 0x1bf00;
  iVar2 = iVar2 + 0x1bf1e;
  btjobq_register(iVar2);
  __ptr = calloc(1,0xc);
  if (__ptr != (int *)0x0) {
    iVar1 = DAT_0001bf40 + 0x1bf1c;
    *__ptr = iVar1;
    iVar1 = btjobq_add_job_ext(__ptr,iVar2,extraout_r2,iVar1,in_r3);
    if (iVar1 != -1) {
      return 0;
    }
    free(__ptr);
    btjobq_unregister(iVar2);
  }
  return 0xc;
}


/* ==== btapi_deinit @ 0001bf44 size=82 ==== */

undefined4 btapi_deinit(void)

{
  int iVar1;
  int *__ptr;
  int iVar2;
  int iVar3;
  
  bt_device_deinit();
  __ptr = calloc(1,0xc);
  iVar1 = DAT_0001bf9c;
  if (__ptr == (int *)0x0) {
    return 0xc;
  }
  iVar2 = DAT_0001bf98 + 0x1bf5e;
  iVar3 = DAT_0001bf9c + 0x1bf60;
  *__ptr = iVar2;
  *(int *)(iVar1 + 0x1bf68) = iVar2;
  btjobq_register(iVar3);
  iVar2 = btjobq_add_job_ext(__ptr,iVar3);
  if (iVar2 == -1) {
    free(__ptr);
    return 0xc;
  }
  sched_yield();
  btjobq_yield();
  btjobq_unregister(iVar1 + 0x1bf80);
  return 0;
}


/* ==== FUN_0001bfa0 @ 0001bfa0 size=80 ==== */

undefined4 FUN_0001bfa0(uint param_1,int param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  if (param_2 == 0 || 3 < param_1) {
    return 0xffffffff;
  }
  uVar2 = 1 << (param_1 & 0xff);
  if ((uVar2 & *(uint *)(param_2 + 0x80)) == 0) {
    return 0xffffffff;
  }
  *(uint *)(param_2 + 0x80) = *(uint *)(param_2 + 0x80) & ~uVar2;
  param_2 = param_1 * 0xc + param_2;
  uVar1 = *(undefined4 *)(param_2 + 0x50);
  *(undefined4 *)(param_2 + 0x58) = 0;
  *(undefined4 *)(param_2 + 0x50) = 0xffffffff;
  *(undefined2 *)(param_2 + 0x54) = 0;
  *(undefined2 *)(param_2 + 0x56) = 0;
  return uVar1;
}


/* ==== FUN_0001bff0 @ 0001bff0 size=50 ==== */

undefined4 FUN_0001bff0(undefined1 *param_1)

{
  if ((param_1 != (undefined1 *)0x0) && (*(int *)(param_1 + 4) != 0)) {
    extended_alog(DAT_0001c02c + 0x1c018,0x404,3,DAT_0001c030 + 0x1c01a,DAT_0001c024 + 0x1c002,
                  DAT_0001c028 + 0x1c008,*param_1,*(int *)(param_1 + 4));
  }
  return 0xfe;
}


/* ==== FUN_0001c2b8 @ 0001c2b8 size=214 ==== */

void FUN_0001c2b8(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  extended_alog(DAT_0001c398 + 0x1c2da,0x1d4,3,DAT_0001c39c + 0x1c2e0,DAT_0001c390 + 0x1c2c8,
                DAT_0001c394 + 0x1c336,param_1);
  if (param_1 == 0) {
    return;
  }
  close(*(int *)(param_1 + 0x4c));
  close(*(int *)(param_1 + 0x48));
  FUN_0001bfa0(0,param_1);
  FUN_0001bfa0(3,param_1);
  iVar1 = FUN_0001bfa0(1,param_1);
  if (iVar1 != -1) {
    close(iVar1);
  }
  iVar1 = FUN_0001bfa0(2,param_1);
  if (iVar1 != -1) {
    close(iVar1);
  }
  pthread_mutex_destroy((pthread_mutex_t *)(param_1 + 0x40));
  if (param_2 != 0) {
    piVar3 = (int *)(DAT_0001c3a0 + 0x1c336);
    pthread_mutex_lock((pthread_mutex_t *)(DAT_0001c3a0 + 0x1c3ba));
    iVar1 = DAT_0001c3a4;
    iVar2 = 0;
    do {
      piVar3 = piVar3 + 1;
      if (*piVar3 == param_1) {
        *(undefined4 *)(DAT_0001c3a4 + 0x1c34e + (iVar2 + 2) * 4) = 0;
        *(int *)(iVar1 + 0x1c352) = *(int *)(iVar1 + 0x1c352) + -1;
        break;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 != 0x20);
    iVar1 = DAT_0001c3a8;
    pthread_mutex_unlock((pthread_mutex_t *)(DAT_0001c3a8 + 0x1c3ec));
    pthread_cond_signal((pthread_cond_t *)(iVar1 + 0x1c3f4));
  }
  free(*(void **)(param_1 + 8));
  free(*(void **)(param_1 + 0xc));
  (*(code *)PTR_free_0003748c)(param_1);
  return;
}


/* ==== FUN_0001c3ac @ 0001c3ac size=34 ==== */

void FUN_0001c3ac(uint param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 1 - param_1;
  if (1 < param_1) {
    uVar1 = 0;
  }
  if (param_2 == 0) {
    uVar1 = uVar1 | 1;
  }
  if (uVar1 == 0) {
                    /* WARNING: Could not recover jumptable at 0x00016a04. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)PTR_sm_run_state_handler_00037020)(param_2 + 0x24,param_1);
    return;
  }
  return;
}


/* ==== FUN_0001c3cc @ 0001c3cc size=140 ==== */

undefined4 FUN_0001c3cc(void *param_1,int param_2,int param_3)

{
  ssize_t sVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = 1 - (int)param_1;
  if ((void *)0x1 < param_1) {
    uVar3 = 0;
  }
  if (param_2 < 1) {
    uVar3 = uVar3 | 1;
  }
  if ((uVar3 == 0) && (param_3 != 0)) {
    pthread_mutex_lock((pthread_mutex_t *)(param_3 + 0x40));
    iVar4 = 0;
    do {
      if ((param_1 == (void *)0x0) || (*(int *)((int)param_1 + 0xc) == 0)) {
LAB_0001c43e:
        uVar2 = 0;
        goto LAB_0001c440;
      }
      sVar1 = send(*(int *)(*(int *)((int)param_1 + 0xc) + 0x48),param_1,0x10,0);
      if (sVar1 != 0x10) {
        __android_log_print(5,DAT_0001c468 + 0x1c436,DAT_0001c46c + 0x1c43a,
                            &UNK_0001c4aa + DAT_0001c464,sVar1);
        goto LAB_0001c43e;
      }
      iVar4 = iVar4 + 1;
      param_1 = (void *)((int)param_1 + 0x10);
    } while (iVar4 < param_2);
    uVar2 = 1;
LAB_0001c440:
    pthread_mutex_unlock((pthread_mutex_t *)(param_3 + 0x40));
  }
  else {
    uVar2 = 0;
    extended_alog(DAT_0001c45c + 0x1c3fe,0x54b,6,DAT_0001c460 + 0x1c404,DAT_0001c458 + 0x1c3f8,
                  param_1,param_2,param_3);
  }
  return uVar2;
}


/* ==== FUN_0001c700 @ 0001c700 size=172 ==== */

undefined4 FUN_0001c700(undefined4 param_1,uint param_2,int param_3)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = DAT_0001c7ac + 0x1c718;
  iVar3 = DAT_0001c7b4 + 0x1c7c8;
  extended_alog(DAT_0001c7b8 + 0x1c72a,0x4db,3,iVar4,DAT_0001c7b0 + 0x1c71e,iVar3,param_2,param_1);
  if (param_3 == 0 || 3 < param_2) {
    __android_log_print(5,iVar4,DAT_0001c7bc + 0x1c750,iVar3);
    uVar1 = 0x16;
  }
  else {
    uVar2 = 1 << (param_2 & 0xff);
    if ((uVar2 & *(uint *)(param_3 + 0x80)) == 0) {
      *(uint *)(param_3 + 0x80) = *(uint *)(param_3 + 0x80) | uVar2;
      memset((void *)(param_3 + param_2 * 0xc + 0x50),0,8);
      param_3 = param_3 + param_2 * 0xc;
      *(undefined4 *)(param_3 + 0x50) = param_1;
      *(uint *)(param_3 + 0x58) = param_2;
      *(undefined2 *)(param_3 + 0x54) = 0x1065;
      *(undefined2 *)(param_3 + 0x56) = 0;
      uVar1 = 0;
    }
    else {
      __android_log_print(5,iVar4,DAT_0001c7c0 + 0x1c772,iVar3);
      uVar1 = 0x10;
    }
  }
  return uVar1;
}


/* ==== FUN_0001c7c4 @ 0001c7c4 size=426 ==== */

void FUN_0001c7c4(int param_1,void *param_2,byte *param_3,undefined4 param_4,char *param_5,
                 int param_6)

{
  bool bVar1;
  undefined1 *puVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  undefined1 *puVar6;
  int *piVar7;
  int *piVar8;
  int local_34;
  undefined4 local_30;
  int local_2c;
  
  piVar8 = *(int **)(DAT_0001c970 + 0x1c7da + DAT_0001c974);
  local_2c = *piVar8;
  puVar2 = calloc(1,0x8c);
  puVar6 = puVar2;
  if (puVar2 == (undefined1 *)0x0) {
    extended_alog(DAT_0001c97c + 0x1c808,0x184,6,DAT_0001c984 + 0x1c814,DAT_0001c978 + 0x1c804,
                  DAT_0001c980 + 0x1c8cc);
    goto LAB_0001c958;
  }
  *puVar2 = (char)param_1;
  if (param_1 == 0) {
    if (param_2 != (void *)0x0) {
      memcpy(puVar2 + 0x10,param_2,6);
      goto LAB_0001c842;
    }
    __android_log_print(5,DAT_0001c98c + 0x1c83a,DAT_0001c990 + 0x1c83e,DAT_0001c988 + 0x1c8f8);
  }
  else {
LAB_0001c842:
    pcVar3 = calloc(1,0x34);
    *(char **)(puVar2 + 8) = pcVar3;
    if (pcVar3 != (char *)0x0) {
      snprintf(pcVar3,0x34,(char *)(DAT_0001c994 + 0x1c89a),(uint)*param_3,(uint)param_3[1],
               (uint)param_3[2],(uint)param_3[3],(uint)param_3[4],(uint)param_3[5],(uint)param_3[6],
               (uint)param_3[7],(uint)param_3[8],(uint)param_3[9],(uint)param_3[10],
               (uint)param_3[0xb],(uint)param_3[0xc],(uint)param_3[0xd],(uint)param_3[0xe],
               (uint)param_3[0xf],param_6);
      extended_alog(DAT_0001c99c + 0x1c8ae,0x1a3,3,DAT_0001c9a0 + 0x1c8b6,DAT_0001c998 + 0x1c8aa,
                    *(undefined4 *)(puVar2 + 8));
      iVar4 = DAT_0001c9a4;
      *(undefined4 *)(puVar2 + 0x48) = 0xffffffff;
      *(undefined4 *)(puVar2 + 0x4c) = 0xffffffff;
      *(undefined4 *)(puVar2 + 4) = param_4;
      local_34 = *(int *)((int)&DAT_0001c9a0 + iVar4);
      local_30 = *(undefined4 *)((int)&DAT_0001c9a4 + iVar4);
      iVar4 = socketpair(1,1,0,&local_34);
      if (iVar4 != -1) {
        if (param_5 != (char *)0x0) {
          pcVar3 = strdup(param_5);
          *(char **)(puVar2 + 0xc) = pcVar3;
        }
        *(int *)(puVar2 + 0x48) = local_34;
        *(undefined4 *)(puVar2 + 0x4c) = local_30;
        iVar4 = pthread_mutex_init((pthread_mutex_t *)(puVar2 + 0x40),(pthread_mutexattr_t *)0x0);
        if ((iVar4 == 0) && (iVar4 = FUN_0001c700(local_30,0,puVar2), iVar4 == 0)) {
          piVar7 = (int *)(DAT_0001c9a8 + 0x1c91c);
          pthread_mutex_lock((pthread_mutex_t *)((int)&DAT_0001c9a0 + DAT_0001c9a8));
          iVar4 = 0;
          do {
            piVar7 = piVar7 + 1;
            if (*piVar7 == 0) {
              iVar5 = DAT_0001c9ac + 0x1c92e;
              *(int *)(DAT_0001c9ac + 0x1c932) = *(int *)(DAT_0001c9ac + 0x1c932) + 1;
              *(undefined1 **)(iVar5 + (iVar4 + 2) * 4) = puVar2;
              bVar1 = true;
              goto LAB_0001c942;
            }
            iVar4 = iVar4 + 1;
          } while (iVar4 != 0x20);
          bVar1 = false;
LAB_0001c942:
          pthread_mutex_unlock((pthread_mutex_t *)(DAT_0001c9b0 + 0x1c9d0));
          if (bVar1) goto LAB_0001c958;
        }
      }
    }
  }
  puVar6 = (undefined1 *)0x0;
  FUN_0001c2b8(puVar2,0);
LAB_0001c958:
  if (local_2c != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(puVar6);
  }
  return;
}


/* ==== FUN_0001d68c @ 0001d68c size=352 ==== */

void FUN_0001d68c(undefined4 param_1,int param_2,int param_3,int param_4,int *param_5,
                 undefined4 param_6,undefined4 param_7)

{
  undefined4 uVar1;
  void *__arg;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 local_90;
  int local_8c;
  undefined4 local_88;
  void *local_84;
  pthread_attr_t apStack_80 [2];
  int local_34;
  undefined4 local_30;
  int local_2c;
  
  piVar3 = *(int **)(DAT_0001d7ec + 0x1d6a2 + DAT_0001d7f0);
  local_2c = *piVar3;
  if ((param_2 == 1) && (((param_3 != 0 || (param_4 - 1U < 0x1e)) && (param_5 != (int *)0x0)))) {
    uVar1 = 1;
    iVar4 = DAT_0001d7f4 + 0x1d6d6;
    iVar5 = DAT_0001d7f8 + 0x1d6da;
    extended_alog(iVar4,0xa7,3,iVar5,DAT_0001d7fc + 0x1d6de,param_4,param_6,1,param_7);
    extended_hexdump(iVar4,0xa9,3,iVar5,param_3,0x10);
    __arg = (void *)FUN_0001c7c4(0,param_1,param_3,param_4,0,param_7);
    if (__arg != (void *)0x0) {
      local_34 = *(int *)((int)&DAT_0001d7fc + DAT_0001d800 + 2);
      local_30 = *(undefined4 *)((int)&DAT_0001d800 + DAT_0001d800 + 2);
      iVar4 = socketpair(1,1,0,&local_34);
      if (iVar4 == -1) {
        piVar2 = (int *)__get_errno_ptr();
        iVar4 = *piVar2;
LAB_0001d752:
        uVar1 = errno_to_status(iVar4);
      }
      else {
        iVar4 = FUN_0001c700(local_30,2,__arg);
        if (iVar4 != 0) goto LAB_0001d752;
        *param_5 = local_34;
        sm_init((int)__arg + 0x24,DAT_0001d808 + 0x1d77a,0,0,DAT_0001d804 + 0x1d770,8,
                DAT_0001d804 + 0x1d7b0,10);
        pthread_attr_init(apStack_80);
        pthread_attr_setdetachstate(apStack_80,1);
        iVar4 = pthread_create((pthread_t *)((int)__arg + 0x84),apStack_80,
                               (__start_routine *)(DAT_0001d80c + 0x1d79c),__arg);
        pthread_attr_destroy(apStack_80);
        if (iVar4 != 0) goto LAB_0001d752;
        local_90 = 2;
        local_88 = 1;
        local_8c = iVar4;
        local_84 = __arg;
        iVar4 = FUN_0001c3cc(&local_90,1,__arg);
        if (iVar4 != 0) {
          uVar1 = 0;
          goto LAB_0001d7d8;
        }
      }
      *param_5 = -1;
      FUN_0001c2b8(__arg,1);
      goto LAB_0001d7d8;
    }
    uVar1 = 0xc;
  }
  else {
    uVar1 = 0x16;
  }
  uVar1 = errno_to_status(uVar1);
LAB_0001d7d8:
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== FUN_0001d810 @ 0001d810 size=784 ==== */

void FUN_0001d810(int param_1,int param_2,int param_3,int param_4,int *param_5,undefined4 param_6,
                 undefined4 param_7)

{
  undefined4 uVar1;
  void *__arg;
  int iVar2;
  int iVar3;
  ssize_t sVar4;
  int *piVar5;
  int iVar6;
  char *pcVar7;
  int *piVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  undefined4 local_90;
  int local_8c;
  int local_88;
  void *local_84;
  pthread_attr_t apStack_80 [2];
  int local_34;
  int local_30;
  int local_2c;
  
  piVar8 = *(int **)(DAT_0001db24 + 0x1d826 + DAT_0001db28);
  local_2c = *piVar8;
  if ((param_1 == 1) && (((param_3 != 0 || (param_4 - 1U < 0x1e)) && (param_5 != (int *)0x0)))) {
    iVar2 = param_2;
    if (param_2 == 0) {
      iVar2 = DAT_0001db2c + 0x1d85a;
    }
    iVar10 = DAT_0001db30 + 0x1d864;
    iVar9 = DAT_0001db34 + 0x1d868;
    uVar11 = 1;
    uVar1 = param_7;
    extended_alog(iVar10,0xf9,3,iVar9,DAT_0001db38 + 0x1d86c,param_4,param_6,iVar2,1,param_7);
    extended_hexdump(iVar10,0xfa,3,iVar9,param_3,0x10);
    __arg = (void *)FUN_0001c7c4(1,0,param_3,param_4,param_2,param_7);
    if (__arg != (void *)0x0) {
      local_34 = *(int *)(DAT_0001db40 + 0x1d9a4);
      local_30 = *(int *)(DAT_0001db40 + 0x1d9a8);
      iVar3 = socketpair(1,1,0,&local_34);
      if (iVar3 == -1) {
        extended_alog(iVar10,0x10a,6,iVar9,DAT_0001db44 + 0x1d8f0,param_7,param_6,iVar2,uVar11,uVar1
                     );
LAB_0001da70:
        piVar5 = (int *)__get_errno_ptr();
        iVar6 = *piVar5;
      }
      else {
        iVar6 = FUN_0001c700(local_30,1,__arg);
        iVar3 = DAT_0001db50;
        iVar2 = DAT_0001db4c;
        if (iVar6 == 0) {
          sched_yield();
          iVar9 = 0;
          do {
            if (0x1c < *(int *)((int)__arg + 4) - 1U) {
              *(undefined4 *)((int)__arg + 4) = 3;
              iVar10 = bt_spp_open_server(*(undefined4 *)((int)__arg + 0xc),
                                          *(undefined4 *)((int)__arg + 8),0,iVar2 + 0x1d930,__arg);
              if (iVar10 != 0) goto LAB_0001d9ba;
              pcVar7 = strstr(*(char **)((int)__arg + 8),(char *)(DAT_0001db58 + 0x1d97c));
              if (pcVar7 != (char *)0x0) {
                *pcVar7 = '\0';
              }
              iVar2 = bt_spp_get_service_port
                                (0xffffffff,*(undefined4 *)((int)__arg + 8),(int)__arg + 4);
              if (iVar2 != 0) {
                piVar5 = (int *)__get_errno_ptr();
                iVar2 = *piVar5;
                pcVar7 = strerror(iVar2);
                extended_alog(DAT_0001db60 + 0x1d9b4,0x12f,6,DAT_0001db64 + 0x1d9b6,
                              DAT_0001db5c + 0x1d9ac,iVar2,pcVar7);
              }
LAB_0001d9de:
              iVar2 = DAT_0001db68;
              *param_5 = local_34;
              sm_init((int)__arg + 0x24,iVar2 + 0x1d9f2,0,0,DAT_0001db6c + 0x1d9f8,8,
                      DAT_0001db6c + 0x1dad8,0xe);
              pthread_attr_init(apStack_80);
              pthread_attr_setdetachstate(apStack_80,1);
              iVar6 = pthread_create((pthread_t *)((int)__arg + 0x84),apStack_80,
                                     (__start_routine *)(DAT_0001db70 + 0x1da22),__arg);
              pthread_attr_destroy(apStack_80);
              if (iVar6 != 0) {
                extended_alog(DAT_0001db78 + 0x1da40,0x159,6,DAT_0001db7c + 0x1da44,
                              DAT_0001db74 + 0x1da3c);
                goto LAB_0001da76;
              }
              sVar4 = send(local_30,(void *)((int)__arg + 4),4,0);
              if (sVar4 < 4) {
                __android_log_print(5,DAT_0001db84 + 0x1da68,DAT_0001db88 + 0x1da6e,
                                    DAT_0001db80 + 0x1dbde);
                goto LAB_0001da70;
              }
              local_90 = 2;
              local_8c = iVar6;
              local_88 = iVar6;
              local_84 = __arg;
              iVar9 = FUN_0001c3cc(&local_90,1,__arg);
              iVar2 = 0;
              if (iVar9 != 0) goto LAB_0001dae2;
              iVar2 = 1;
              extended_alog(DAT_0001db90 + 0x1daa8,0x16a,3,DAT_0001db94 + 0x1daac,
                            DAT_0001db8c + 0x1daa4);
              goto LAB_0001daae;
            }
            iVar10 = bt_spp_open_server_ex
                               (*(undefined4 *)((int)__arg + 0xc),*(undefined4 *)((int)__arg + 8),
                                *(int *)((int)__arg + 4),0,iVar3 + 0x1d932,__arg);
            if (iVar10 == 0) {
              pcVar7 = strstr(*(char **)((int)__arg + 8),(char *)(DAT_0001db54 + 0x1d956));
              if (pcVar7 != (char *)0x0) {
                *pcVar7 = '\0';
              }
              goto LAB_0001d9de;
            }
LAB_0001d9ba:
            if (iVar10 != -1) goto LAB_0001d9de;
            piVar5 = (int *)__get_errno_ptr();
            if (*piVar5 != 0x1f) break;
            if (iVar9 != 2) {
              usleep(DAT_0001db20);
            }
            iVar9 = iVar9 + 1;
          } while (iVar9 != 3);
          iVar2 = *piVar5;
          pcVar7 = strerror(iVar2);
          extended_alog(DAT_0001dba8 + 0x1db0e,0x140,6,DAT_0001dbac + 0x1db10,DAT_0001dba4 + 0x1db06
                        ,iVar2,pcVar7);
          iVar6 = *piVar5;
        }
        else {
          extended_alog(iVar10,0x112,6,iVar9,DAT_0001db48 + 0x1d914);
        }
      }
LAB_0001da76:
      iVar2 = errno_to_status(iVar6);
LAB_0001daae:
      pcVar7 = strerror(iVar2);
      extended_alog(DAT_0001db9c + 0x1dacc,0x173,3,DAT_0001dba0 + 0x1dace,DAT_0001db98 + 0x1dac4,
                    iVar2,pcVar7);
      *param_5 = -1;
      FUN_0001c2b8(__arg,1);
      goto LAB_0001dae2;
    }
    extended_alog(iVar10,0x102,6,iVar9,DAT_0001db3c + 0x1d8b6,param_7,param_6,iVar2,uVar11,uVar1);
    uVar1 = 0xc;
  }
  else {
    uVar1 = 0x16;
  }
  iVar2 = errno_to_status(uVar1);
LAB_0001dae2:
  if (local_2c != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar2);
  }
  return;
}


/* ==== FUN_0001dbb0 @ 0001dbb0 size=374 ==== */

void FUN_0001dbb0(int param_1,void *param_2,int param_3)

{
  int __fd;
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  ssize_t sVar5;
  int *piVar6;
  char *pcVar7;
  int *piVar8;
  undefined4 uVar9;
  size_t sVar10;
  int *piVar11;
  int aiStack_68 [6];
  msghdr mStack_50;
  iovec local_34;
  int local_2c;
  
  piVar8 = *(int **)(DAT_0001dd28 + 0x1dbc6 + DAT_0001dd2c);
  local_2c = *piVar8;
  uVar9 = 0xffffffff;
  aiStack_68[5] = param_3;
  memset(&mStack_50,0,0x1c);
  iVar1 = __cmsg_alignbytes();
  uVar2 = __cmsg_alignbytes();
  iVar3 = __cmsg_alignbytes();
  uVar4 = __cmsg_alignbytes();
  __fd = aiStack_68[5];
  uVar2 = (iVar3 + 1U & ~uVar4) + (iVar1 + 0xcU & ~uVar2);
  iVar1 = -(uVar2 + 0xe & 0xfffffff8);
  piVar6 = (int *)((int)aiStack_68 + iVar1 + 0x10);
  if (param_1 != -1 && aiStack_68[5] != -1) {
    piVar11 = piVar6;
    if (uVar2 < 0xc) {
      piVar11 = (int *)0x0;
    }
    mStack_50.msg_control = piVar6;
    mStack_50.msg_controllen = uVar2;
    piVar11[1] = 0xffff;
    piVar11[2] = 1;
    iVar3 = __cmsg_alignbytes();
    uVar2 = __cmsg_alignbytes();
    *piVar11 = (iVar3 + 0xcU & ~uVar2) + 4;
    iVar3 = __cmsg_alignbytes();
    uVar2 = __cmsg_alignbytes();
    sVar10 = 0x10;
    memcpy((void *)((iVar3 + 0xcU & ~uVar2) + (int)piVar11),aiStack_68 + 5,4);
    do {
      mStack_50.msg_iovlen = 1;
      mStack_50.msg_iov = &local_34;
      local_34.iov_base = param_2;
      local_34.iov_len = sVar10;
      while (sVar5 = sendmsg(param_1,&mStack_50,0x800), sVar5 < 0) {
        piVar6 = (int *)__get_errno_ptr();
        iVar3 = *piVar6;
        if (iVar3 != 4) {
          aiStack_68[4] = iVar3;
          pcVar7 = strerror(iVar3);
          uVar9 = 0xffffffff;
          *(int *)((int)aiStack_68 + iVar1 + 8) = aiStack_68[4];
          *(char **)((int)aiStack_68 + iVar1 + 0xc) = pcVar7;
          *(int *)((int)aiStack_68 + iVar1) = __fd;
          *(ssize_t *)((int)aiStack_68 + iVar1 + 4) = sVar5;
          __android_log_print(5,DAT_0001dd3c + 0x1dd0c,DAT_0001dd40 + 0x1dd10,param_1);
          goto LAB_0001dcc2;
        }
      }
      sVar10 = sVar10 - sVar5;
      param_2 = (void *)((int)param_2 + sVar5);
      memset(&mStack_50,0,0x1c);
    } while (0 < (int)sVar10);
    uVar9 = 0x10;
LAB_0001dcc2:
    *(int *)((int)aiStack_68 + iVar1) = DAT_0001dd30 + 0x1dcd0;
    *(int *)((int)aiStack_68 + iVar1 + 4) = __fd;
    extended_alog(DAT_0001dd34 + 0x1dcd6,0x458,3,DAT_0001dd38 + 0x1dcda);
    close(__fd);
  }
  if (local_2c != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar9);
  }
  return;
}


/* ==== btsock_get_interface @ 0001e0a8 size=18 ==== */

int btsock_get_interface(void)

{
  int iVar1;
  
  iVar1 = 0;
  if (btsock_get_interface[DAT_0001e0bc + 6] != (code)0x0) {
    iVar1 = DAT_0001e0c0 + 0x1e276;
  }
  return iVar1;
}


/* ==== btsock_init @ 0001e0c4 size=208 ==== */

undefined4 btsock_init(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  pthread_mutex_t *__mutex;
  char *__s;
  
  iVar1 = DAT_0001e194;
  __s = (char *)(DAT_0001e194 + 0x1e0cc);
  if (*__s != '\0') {
    __android_log_print(5,DAT_0001e19c + 0x1e0dc,DAT_0001e1a0 + 0x1e0e2,DAT_0001e198 + 0x1e282,
                        param_1,param_2,param_3);
    return 4;
  }
  __mutex = (pthread_mutex_t *)(DAT_0001e194 + 0x1e154);
  memset(__s,0,0x98);
  iVar3 = pthread_mutex_init(__mutex,(pthread_mutexattr_t *)0x0);
  if (iVar3 == 0) {
    iVar3 = pthread_cond_init((pthread_cond_t *)(iVar1 + 0x1e15c),(pthread_condattr_t *)0x0);
    if (iVar3 == 0) {
      iVar3 = bt_spp_init();
      if (iVar3 == 0) {
        *__s = '\x01';
        return 0;
      }
      piVar4 = (int *)__get_errno_ptr();
      __android_log_print(5,DAT_0001e1bc + 0x1e16a,DAT_0001e1c0 + 0x1e16c,DAT_0001e1c4 + 0x1e316,
                          *piVar4);
      pthread_mutex_destroy(__mutex);
      pthread_mutex_destroy((pthread_mutex_t *)(iVar1 + 0x1e15c));
      iVar3 = *piVar4;
    }
    else {
      __android_log_print(5,DAT_0001e1b4 + 0x1e13a,DAT_0001e1b8 + 0x1e13e,DAT_0001e1b0 + 0x1e2de,
                          iVar3,param_2,param_3);
      pthread_mutex_destroy(__mutex);
    }
  }
  else {
    __android_log_print(5,DAT_0001e1a8 + 0x1e110,DAT_0001e1ac + 0x1e114,DAT_0001e1a4 + 0x1e2b4,iVar3
                        ,param_2,param_3);
  }
  uVar2 = (*(code *)PTR_errno_to_status_000371e0)(iVar3);
  return uVar2;
}


/* ==== btsock_deinit @ 0001e1c8 size=302 ==== */

void btsock_deinit(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  undefined1 *puVar8;
  undefined4 *puVar9;
  pthread_cond_t *__cond;
  timespec local_2c;
  undefined4 local_24;
  undefined4 local_20;
  int local_1c;
  
  iVar1 = DAT_0001e314;
  iVar3 = DAT_0001e310;
  piVar5 = *(int **)(DAT_0001e2f8 + 0x1e1d6 + DAT_0001e2fc);
  local_1c = *piVar5;
  if (*(char *)(DAT_0001e300 + 0x1e1dc) == '\0') {
    __android_log_print(5,DAT_0001e308 + 0x1e1f2,DAT_0001e30c + 0x1e1f8,DAT_0001e304 + 0x1e3a8);
  }
  else {
    puVar9 = (undefined4 *)(DAT_0001e300 + 0x1e1e0);
    pthread_mutex_lock((pthread_mutex_t *)(DAT_0001e300 + 0x1e264));
    iVar7 = 0;
    while( true ) {
      iVar2 = DAT_0001e31c;
      if (*(int *)(DAT_0001e31c + 0x1e248) <= iVar7) break;
      puVar9 = puVar9 + 1;
      local_20 = *puVar9;
      local_2c.tv_sec = 0;
      local_2c.tv_nsec = 0;
      local_24 = 0;
      iVar2 = FUN_0001c3cc(&local_2c,1);
      if (iVar2 == 0) {
        __android_log_print(5,iVar1 + 0x1e212,DAT_0001e318 + 0x1e23a,iVar3 + 0x1e3c6);
      }
      iVar7 = iVar7 + 1;
    }
    if (*(int *)(DAT_0001e31c + 0x1e248) != 0) {
      __cond = (pthread_cond_t *)(DAT_0001e31c + 0x1e2d4);
      do {
        clock_gettime(0,&local_2c);
        local_2c.tv_sec = local_2c.tv_sec + 10;
        iVar3 = pthread_cond_timedwait(__cond,(pthread_mutex_t *)(iVar2 + 0x1e2cc),&local_2c);
        uVar6 = *(uint *)(iVar2 + 0x1e248);
        uVar4 = 1 - uVar6;
        if (1 < uVar6) {
          uVar4 = 0;
        }
        if (iVar3 != 0) {
          uVar4 = uVar4 | 1;
        }
      } while (uVar4 == 0);
      __android_log_print(5,DAT_0001e324 + 0x1e290,DAT_0001e328 + 0x1e294,
                          &LAB_0001e444 + DAT_0001e320,uVar6,iVar3);
    }
    pthread_mutex_unlock((pthread_mutex_t *)((int)&DAT_0001e328 + DAT_0001e32c));
    iVar3 = bt_spp_deinit();
    if (iVar3 != 0) {
      puVar9 = (undefined4 *)__get_errno_ptr();
      __android_log_print(5,DAT_0001e330 + 0x1e2be,DAT_0001e334 + 0x1e2c0,DAT_0001e338 + 0x1e47a,
                          *puVar9);
    }
    iVar3 = DAT_0001e33c;
    puVar8 = (undefined1 *)(DAT_0001e33c + 0x1e2ce);
    pthread_mutex_destroy((pthread_mutex_t *)(DAT_0001e33c + 0x1e356));
    pthread_cond_destroy((pthread_cond_t *)(iVar3 + 0x1e35e));
    *puVar8 = 0;
  }
  if (local_1c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(0);
  }
  return;
}


/* ==== hfpg_audio_connected_cb @ 0001e340 size=2 ==== */

void hfpg_audio_connected_cb(void)

{
  return;
}


/* ==== hfpg_audio_disconnected_cb @ 0001e342 size=2 ==== */

void hfpg_audio_disconnected_cb(void)

{
  return;
}


/* ==== FUN_0001e370 @ 0001e370 size=26 ==== */

void FUN_0001e370(int param_1)

{
  if (param_1 == 0) {
    return;
  }
  if (*(void **)(param_1 + 4) != (void *)0x0) {
    free(*(void **)(param_1 + 4));
  }
  (*(code *)PTR_free_0003748c)(param_1);
  return;
}


/* ==== hfpg_connected_cb @ 0001e570 size=142 ==== */

void hfpg_connected_cb(int param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined1 auStack_2c [8];
  int local_24;
  
  piVar2 = *(int **)(DAT_0001e600 + 0x1e580 + DAT_0001e604);
  iVar5 = DAT_0001e608 + 0x1e58c;
  local_24 = *piVar2;
  iVar4 = DAT_0001e60c + 0x1e594;
  extended_alog(iVar5,0xa5,3,iVar4,DAT_0001e610 + 0x1e59a);
  if (param_1 != 0) {
    piVar3 = (int *)(DAT_0001e614 + 0x1e5ae);
    str_to_bdaddr(param_1,auStack_2c);
    iVar1 = *piVar3;
    if ((iVar1 == 0) || (*(int *)(iVar1 + 4) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(iVar5,0xaf,3,iVar4,DAT_0001e618 + 0x1e5cc,DAT_0001e61c + 0x1e5d4,2,auStack_2c
                      );
    (**(code **)(*piVar3 + 4))(2,auStack_2c);
  }
  if (local_24 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0001e734 @ 0001e734 size=92 ==== */

void FUN_0001e734(void)

{
  undefined1 uVar1;
  int iVar2;
  int *piVar3;
  char *pcVar4;
  int *piVar5;
  undefined1 local_15;
  int local_14;
  
  piVar5 = *(int **)(DAT_0001e790 + 0x1e740 + DAT_0001e794);
  local_15 = 0;
  local_14 = *piVar5;
  iVar2 = audio_manager_get_android_btsco_status(&local_15);
  if (iVar2 == 0) {
    uVar1 = local_15;
  }
  else {
    piVar3 = (int *)__get_errno_ptr();
    iVar2 = *piVar3;
    pcVar4 = strerror(iVar2);
    extended_alog(DAT_0001e79c + 0x1e774,0x33,6,DAT_0001e7a0 + 0x1e776,DAT_0001e798 + 0x1e76c,iVar2,
                  pcVar4);
    uVar1 = 0;
  }
  if (local_14 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== FUN_0001e7a4 @ 0001e7a4 size=126 ==== */

void FUN_0001e7a4(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = DAT_0001e824 + 0x1e7b6;
  iVar3 = DAT_0001e828 + 0x1e7ba;
  extended_alog(iVar4,0x23c,3,iVar3,DAT_0001e82c + 0x1e7bc,param_2,param_3);
  if (*(int *)(DAT_0001e830 + 0x1e7c8) == 0) {
    return;
  }
  btjobq_unregister(DAT_0001e830 + 0x1e7cc);
  bt_hfpg_deinit();
  iVar1 = FUN_0001e734();
  if (iVar1 == 0) {
    uVar2 = 0x24c;
    iVar1 = DAT_0001e83c + 0x1e810;
  }
  else {
    extended_alog(iVar4,0x246,3,iVar3,DAT_0001e834 + 0x1e7e8,param_2,param_3);
    iVar1 = audio_manager_set_android_btsco_status(0);
    if (iVar1 == 0) goto LAB_0001e818;
    uVar2 = 0x249;
    iVar1 = DAT_0001e838 + 0x1e802;
  }
  extended_alog(iVar4,uVar2,3,iVar3,iVar1);
LAB_0001e818:
  *(undefined4 *)(DAT_0001e840 + 0x1e820) = 0;
  return;
}


/* ==== hfpg_slc_cb @ 0001e844 size=186 ==== */

void hfpg_slc_cb(int param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined1 auStack_24 [8];
  int local_1c;
  
  piVar3 = *(int **)(DAT_0001e900 + 0x1e852 + DAT_0001e904);
  iVar4 = DAT_0001e908 + 0x1e85e;
  local_1c = *piVar3;
  iVar2 = DAT_0001e90c + 0x1e864;
  extended_alog(iVar4,0xce,3,iVar2,DAT_0001e910 + 0x1e86a);
  if (param_1 != 0) {
    iVar1 = FUN_0001e734();
    if (iVar1 != 0) {
      extended_alog(iVar4,0xd8,2,iVar2,DAT_0001e914 + 0x1e886);
      iVar1 = audio_manager_set_android_btsco_status(0);
      if (iVar1 != 0) {
        extended_alog(iVar4,0xdb,6,iVar2,DAT_0001e918 + 0x1e8a0);
      }
    }
    iVar2 = DAT_0001e91c;
    str_to_bdaddr(param_1,auStack_24);
    iVar4 = *(int *)(iVar2 + 0x1e8b6);
    if ((iVar4 == 0) || (*(int *)(iVar4 + 4) == 0)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_0001e924 + 0x1e8d2,0xe2,3,DAT_0001e92c + 0x1e8dc,DAT_0001e920 + 0x1e8cc,
                       DAT_0001e928 + 0x1e8d6,3,auStack_24);
    (**(code **)(*(int *)(iVar2 + 0x1e8b6) + 4))(3,auStack_24);
  }
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== hfpg_disconnected_cb @ 0001e930 size=256 ==== */

void hfpg_disconnected_cb(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined1 auStack_24 [8];
  int local_1c;
  
  piVar2 = *(int **)(DAT_0001ea30 + 0x1e940 + DAT_0001ea34);
  iVar4 = DAT_0001ea38 + 0x1e94c;
  local_1c = *piVar2;
  iVar3 = DAT_0001ea3c + 0x1e954;
  extended_alog(iVar4,0xb4,3,iVar3,DAT_0001ea40 + 0x1e95a);
  if (param_1 != 0) {
    str_to_bdaddr(param_1,auStack_24);
    iVar1 = FUN_0001e734();
    if (iVar1 != 0) {
      extended_alog(iVar4,0xc0,3,iVar3,DAT_0001ea44 + 0x1e982);
      iVar1 = audio_manager_set_android_btsco_status(0);
      if (iVar1 != 0) {
        extended_alog(iVar4,0xc3,3,iVar3,DAT_0001ea48 + 0x1e99c);
      }
      piVar5 = (int *)(DAT_0001ea4c + 0x1e9a8);
      iVar3 = *piVar5;
      if ((iVar3 == 0) || (*(int *)(iVar3 + 8) == 0)) goto LAB_0001ea18;
      extended_hal_cback(DAT_0001ea54 + 0x1e9c8,0xc6,3,DAT_0001ea5c + 0x1e9d2,DAT_0001ea50 + 0x1e9c2
                         ,DAT_0001ea58 + 0x1e9cc,0,auStack_24);
      (**(code **)(*piVar5 + 8))(0,auStack_24);
    }
    piVar5 = (int *)(DAT_0001ea60 + 0x1e9e4);
    iVar3 = *piVar5;
    if ((iVar3 == 0) || (*(int *)(iVar3 + 4) == 0)) {
LAB_0001ea18:
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_0001ea68 + 0x1ea00,0xc9,3,DAT_0001ea70 + 0x1ea0a,DAT_0001ea64 + 0x1e9fa,
                       DAT_0001ea6c + 0x1ea04,0,auStack_24);
    (**(code **)(*piVar5 + 4))(0,auStack_24);
  }
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0001ea74 @ 0001ea74 size=116 ==== */

undefined8 FUN_0001ea74(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *__ptr;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = FUN_0001e734();
  if (iVar1 == 0) {
    iVar2 = DAT_0001eae8 + 0x1ea8a;
    extended_alog(DAT_0001eaec + 0x1ea8e,0x8c,2,DAT_0001eaf0 + 0x1ea92,iVar2,param_2,param_3);
    uVar3 = 0;
  }
  else {
    iVar2 = DAT_0001eaf4 + 0x1eaa2;
    extended_alog(DAT_0001eaf8 + 0x1eaa6,0x90,3,DAT_0001eafc + 0x1eaaa,iVar2,param_2,param_3);
    iVar1 = audio_manager_set_android_btsco_status(0);
    if (iVar1 == 0) {
      __ptr = calloc(1,0xc);
      iVar1 = DAT_0001eb04;
      if (__ptr == (int *)0x0) {
        uVar3 = 0xc;
      }
      else {
        *__ptr = DAT_0001eb00 + 0x1eaca;
        iVar1 = btjobq_add_job_ext(__ptr,iVar1 + 0x1ead0);
        uVar3 = 0;
        if (iVar1 == -1) {
          free(__ptr);
        }
      }
    }
    else {
      uVar3 = 0x16;
    }
  }
  return CONCAT44(iVar2,uVar3);
}


/* ==== FUN_0001eb16 @ 0001eb16 size=104 ==== */

undefined4 FUN_0001eb16(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int *__ptr;
  
  iVar1 = FUN_0001e734();
  if (iVar1 == 0) {
    extended_alog(DAT_0001eb90 + 0x1eb46,0x60,3,DAT_0001eb94 + 0x1eb4a,DAT_0001eb8c + 0x1eb42,
                  param_2);
    __ptr = calloc(1,0xc);
    if (__ptr == (int *)0x0) {
      return 0xc;
    }
    iVar1 = DAT_0001eb98 + 0x1eb68;
    *__ptr = DAT_0001eb9c + 0x1eb66;
    iVar1 = btjobq_add_job_ext(__ptr,iVar1);
    if (iVar1 == -1) {
      free(__ptr);
    }
    sched_yield();
  }
  else {
    extended_alog(DAT_0001eb84 + 0x1eb2e,0x5c,2,DAT_0001eb88 + 0x1eb32,DAT_0001eb80 + 0x1eb2a,
                  param_2);
  }
  return 0;
}


/* ==== bt_hf_get_interface @ 0001ed04 size=40 ==== */

undefined8 bt_hf_get_interface(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = DAT_0001ed2c + 0x1ed14;
  extended_alog(DAT_0001ed30 + 0x1ed1a,0x273,3,DAT_0001ed38 + 0x1ed24,iVar1,
                (int)&DAT_0001ed2c + DAT_0001ed34,param_3);
  return CONCAT44(iVar1,(int)&DAT_0001ed2c + DAT_0001ed3c);
}


/* ==== FUN_0001ed48 @ 0001ed48 size=54 ==== */

void FUN_0001ed48(void)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = DAT_0001ed8c;
  piVar2 = (int *)(DAT_0001ed8c + 0x1ed64);
  extended_alog(DAT_0001ed84 + 0x1ed5c,0xd3,3,DAT_0001ed90 + 0x1ed68,DAT_0001ed80 + 0x1ed56,
                DAT_0001ed88 + 0x1ed60);
  if (*piVar2 != 0) {
    bt_a2dp_deinit();
    btjobq_unregister(iVar1 + 0x1ed68);
    *piVar2 = 0;
  }
  return;
}


/* ==== bt_av_get_interface @ 0001f1ac size=38 ==== */

undefined8 bt_av_get_interface(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = DAT_0001f1d4 + 0x1f1ba;
  extended_alog(DAT_0001f1d8 + 0x1f1c0,0xf1,3,DAT_0001f1e0 + 0x1f1ca,iVar1,DAT_0001f1dc + 0x1f1e2,
                param_3);
  return CONCAT44(iVar1,&UNK_0001f1d2 + DAT_0001f1e4);
}


/* ==== sm_run_state_handler @ 0001f2c0 size=276 ==== */

void sm_run_state_handler(undefined4 *param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  undefined1 uVar3;
  uint uVar4;
  int iVar5;
  code *pcVar6;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  int iVar7;
  undefined4 unaff_r6;
  
  if (param_1 == (undefined4 *)0x0) {
    return;
  }
  for (iVar5 = 0; iVar5 < (int)param_1[3]; iVar5 = iVar5 + 1) {
    if (*(char *)(param_1[5] + iVar5 * 8) == *(char *)(param_1 + 1)) {
      pcVar6 = *(code **)(param_1[5] + iVar5 * 8 + 4);
      uVar1 = (*pcVar6)(param_2,param_1[2],*(char *)(param_1 + 1),pcVar6,param_1,param_2,param_3,
                        param_4);
      goto LAB_0001f1e8;
    }
  }
  param_2 = *param_1;
  param_3 = (uint)*(byte *)(param_1 + 1);
  extended_alog(DAT_0001f324 + 0x1f302,0x40,6,DAT_0001f328 + 0x1f30e,DAT_0001f320 + 0x1f2fe,param_2,
                param_3);
  uVar1 = 0xff;
LAB_0001f1e8:
  uVar4 = 1 - (int)param_1;
  if ((undefined4 *)0x1 < param_1) {
    uVar4 = 0;
  }
  if (uVar1 == 0xfe) {
    uVar4 = uVar4 | 1;
  }
  if (uVar4 == 0) {
    if (uVar1 == 0xff) {
      extended_alog(DAT_0001f2b8 + 0x1f28c,0x21,3,DAT_0001f2bc + 0x1f294,DAT_0001f2b4 + 0x1f288,
                    *param_1);
      *(undefined1 *)(param_1 + 1) = 0xff;
    }
    else {
      for (iVar5 = 0; iVar5 < (int)param_1[4]; iVar5 = iVar5 + 1) {
        iVar7 = iVar5 * 0x10;
        iVar2 = param_1[6] + iVar7;
        if ((*(char *)(param_1[6] + iVar7) == *(char *)(param_1 + 1)) &&
           (*(byte *)(iVar2 + 1) == uVar1)) {
          extended_alog(DAT_0001f2a0 + 0x1f230,0x29,3,DAT_0001f2a4 + 0x1f246,DAT_0001f29c + 0x1f22c,
                        *param_1,*(undefined4 *)(iVar2 + 4),*(undefined4 *)(iVar2 + 0xc),
                        *(undefined4 *)(iVar2 + 8),param_2,param_3,unaff_r4,unaff_r5,unaff_r6);
          uVar3 = *(undefined1 *)(param_1[6] + iVar7 + 2);
          goto LAB_0001f278;
        }
      }
      extended_alog(DAT_0001f2ac + 0x1f268,0x2f,6,DAT_0001f2b0 + 0x1f274,DAT_0001f2a8 + 0x1f264,
                    *param_1,*(undefined1 *)(param_1 + 1),uVar1);
      uVar3 = 0xff;
LAB_0001f278:
      *(undefined1 *)(param_1 + 1) = uVar3;
    }
  }
  return;
}


/* ==== sm_set_state @ 0001f32c size=6 ==== */

void sm_set_state(int param_1,undefined1 param_2)

{
  if (param_1 != 0) {
    *(undefined1 *)(param_1 + 4) = param_2;
  }
  return;
}


/* ==== sm_set_extra_data @ 0001f332 size=6 ==== */

void sm_set_extra_data(int param_1,undefined4 param_2)

{
  if (param_1 != 0) {
    *(undefined4 *)(param_1 + 8) = param_2;
  }
  return;
}


/* ==== sm_init @ 0001f338 size=42 ==== */

void sm_init(undefined4 *param_1,undefined4 param_2,undefined1 param_3,undefined4 param_4,
            undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  if (param_1 != (undefined4 *)0x0) {
    param_1[2] = param_4;
    *param_1 = param_2;
    *(undefined1 *)(param_1 + 1) = param_3;
    param_1[5] = param_5;
    *(ulonglong *)(param_1 + 3) = CONCAT44(param_8,param_6);
    param_1[6] = param_7;
  }
  return;
}


/* ==== errno_to_atterror @ 0001f364 size=74 ==== */

undefined4 errno_to_atterror(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (param_1 != 0) {
    if ((param_1 == 0x10) || (param_1 == 0xb)) {
      return 0x84;
    }
    if (param_1 == 0x30) {
      return 6;
    }
    if (param_1 == 1 || param_1 == 0xd) {
      return 5;
    }
    if (param_1 == 0xc) {
      return 0x80;
    }
    if (param_1 != 0x13) {
      if (param_1 == 0x16) {
        uVar1 = 0x87;
      }
      else {
        uVar1 = 0x85;
      }
      return uVar1;
    }
    uVar1 = 10;
  }
  return uVar1;
}


/* ==== FUN_0001f600 @ 0001f600 size=98 ==== */

undefined4 FUN_0001f600(undefined4 param_1,uint param_2,int param_3)

{
  undefined4 uVar1;
  uint uVar2;
  
  if (*(int *)(DAT_0001f664 + 0x1f60c) == 0) {
    extended_alog(DAT_0001f66c + 0x1f624,0x2d2,6,DAT_0001f674 + 0x1f630,DAT_0001f668 + 0x1f620,
                  DAT_0001f670 + 0x1f6f8);
    uVar1 = 2;
  }
  else {
    uVar2 = 1 - param_2;
    if (1 < param_2) {
      uVar2 = 0;
    }
    if (param_3 == 0) {
      uVar2 = uVar2 | 1;
    }
    if (uVar2 == 0) {
      btgattc_write_characteristic();
      uVar1 = (*(code *)PTR_errno_to_status_000371e0)();
      return uVar1;
    }
    uVar1 = 7;
  }
  return uVar1;
}


/* ==== btgatt_client_read_remote_rssi_cb @ 0001fa20 size=104 ==== */

undefined4
btgatt_client_read_remote_rssi_cb
          (undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  
  if (param_2 == 0) {
    uVar1 = 0x16;
  }
  else {
    piVar3 = (int *)(DAT_0001fa88 + 0x1fa36);
    iVar2 = *piVar3;
    if (iVar2 == 0) {
      uVar1 = 0xb;
    }
    else {
      if (*(int *)(*(int *)(iVar2 + 4) + 0x40) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_0001fa90 + 0x1fa52,0x4d,3,DAT_0001fa98 + 0x1fa62,DAT_0001fa8c + 0x1fa48
                         ,DAT_0001fa94 + 0x1fa5c,param_1,param_2,param_3,param_4);
      (**(code **)(*(int *)(*piVar3 + 4) + 0x40))(param_1,param_2,param_3,param_4);
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* ==== btgatt_client_notify_cb @ 0001fa9c size=248 ==== */

void btgatt_client_notify_cb
               (undefined4 param_1,void *param_2,void *param_3,void *param_4,ushort param_5,
               void *param_6,undefined1 param_7)

{
  uint uVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  undefined1 auStack_2b4 [600];
  undefined1 auStack_5c [6];
  undefined1 auStack_56 [18];
  undefined1 auStack_44 [18];
  ushort local_32;
  undefined1 local_30;
  int local_2c;
  
  piVar3 = *(int **)(DAT_0001fb94 + 0x1fab4 + DAT_0001fb98);
  local_2c = *piVar3;
  uVar1 = 1 - (int)param_3;
  if ((void *)0x1 < param_3) {
    uVar1 = 0;
  }
  if (param_4 == (void *)0x0) {
    uVar1 = uVar1 | 1;
  }
  if (uVar1 == 0) {
    uVar1 = 1 - (int)param_2;
    if ((void *)0x1 < param_2) {
      uVar1 = 0;
    }
    if (param_6 == (void *)0x0) {
      uVar1 = uVar1 | 1;
    }
    if (uVar1 == 0) {
      piVar5 = (int *)(DAT_0001fb9c + 0x1faf8);
      iVar4 = *piVar5;
      if (iVar4 == 0) {
        uVar2 = 0xb;
      }
      else {
        memcpy(auStack_2b4,param_6,(uint)param_5);
        local_32 = param_5;
        local_30 = param_7;
        memcpy(auStack_56,param_3,0x12);
        memcpy(auStack_44,param_4,0x11);
        memcpy(auStack_5c,param_2,6);
        if (*(int *)(*(int *)(iVar4 + 4) + 0x28) == 0) {
                    /* WARNING: Subroutine does not return */
          abort();
        }
        extended_hal_cback(DAT_0001fba4 + 0x1fb56,0x6a,3,DAT_0001fbac + 0x1fb60,
                           DAT_0001fba0 + 0x1fb50,DAT_0001fba8 + 0x1fb5a,param_1,auStack_2b4);
        (**(code **)(*(int *)(*piVar5 + 4) + 0x28))(param_1,auStack_2b4);
        uVar2 = 0;
      }
      goto LAB_0001fb7e;
    }
  }
  uVar2 = 0x16;
LAB_0001fb7e:
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}


/* ==== btgatt_client_reg_for_notification_cb @ 0001fbb0 size=128 ==== */

undefined4
btgatt_client_reg_for_notification_cb
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4,int param_5)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  
  uVar4 = 1 - param_4;
  if (1 < param_4) {
    uVar4 = 0;
  }
  if (param_5 == 0) {
    uVar4 = uVar4 | 1;
  }
  uVar1 = 0x16;
  if (uVar4 == 0) {
    piVar3 = (int *)(DAT_0001fc30 + 0x1fbe0);
    iVar2 = *piVar3;
    if (iVar2 == 0) {
      uVar1 = 0xb;
    }
    else {
      if (*(int *)(*(int *)(iVar2 + 4) + 0x24) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_0001fc38 + 0x1fbfa,0x80,3,DAT_0001fc40 + 0x1fc0c,DAT_0001fc34 + 0x1fbf4
                         ,DAT_0001fc3c + 0x1fc04,param_1,param_2,param_3,param_4,param_5);
      (**(code **)(*(int *)(*piVar3 + 4) + 0x24))(param_1,param_2,param_3,param_4,param_5);
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* ==== btgatt_client_read_descriptor_cb @ 0001fc44 size=260 ==== */

void btgatt_client_read_descriptor_cb
               (undefined4 param_1,undefined4 param_2,void *param_3,void *param_4,void *param_5,
               void *param_6,ushort param_7,undefined2 param_8,undefined1 param_9)

{
  undefined4 uVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  undefined1 auStack_2c0 [18];
  undefined1 auStack_2ae [17];
  undefined1 auStack_29d [17];
  undefined1 auStack_28c [600];
  ushort local_34;
  undefined2 local_32;
  undefined1 local_30;
  int local_2c;
  
  uVar2 = 1 - (int)param_3;
  if ((void *)0x1 < param_3) {
    uVar2 = 0;
  }
  if (param_4 == (void *)0x0) {
    uVar2 = uVar2 | 1;
  }
  piVar3 = *(int **)(DAT_0001fd4c + 0x1fc82 + DAT_0001fd48);
  local_2c = *piVar3;
  if ((uVar2 == 0) && (param_5 != (void *)0x0)) {
    iVar4 = *(int *)(DAT_0001fd50 + 0x1fc98);
    if (iVar4 == 0) {
      uVar1 = 0xb;
    }
    else {
      memset(auStack_2c0,0,0x292);
      memcpy(auStack_2c0,param_3,0x12);
      memcpy(auStack_2ae,param_4,0x11);
      memcpy(auStack_29d,param_5,0x10);
      if (param_6 != (void *)0x0) {
        memcpy(auStack_28c,param_6,(uint)param_7);
      }
      local_34 = param_7;
      local_32 = param_8;
      local_30 = param_9;
      if (*(int *)(*(int *)(iVar4 + 4) + 0x34) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_0001fd58 + 0x1fd04,0xa3,3,DAT_0001fd60 + 0x1fd10,DAT_0001fd54 + 0x1fcfc
                         ,DAT_0001fd5c + 0x1fd0a,param_1,param_2,auStack_2c0);
      (**(code **)(*(int *)(*(int *)(DAT_0001fd64 + 0x1fd1e) + 4) + 0x34))
                (param_1,param_2,auStack_2c0);
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0x16;
  }
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== btgatt_client_read_characteristic_cb @ 0001fd68 size=236 ==== */

void btgatt_client_read_characteristic_cb
               (undefined4 param_1,undefined4 param_2,void *param_3,void *param_4,void *param_5,
               ushort param_6,undefined2 param_7,undefined1 param_8)

{
  undefined4 uVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  undefined1 auStack_2c0 [18];
  undefined1 auStack_2ae [34];
  undefined1 auStack_28c [600];
  ushort local_34;
  undefined2 local_32;
  undefined1 local_30;
  int local_2c;
  
  uVar2 = 1 - (int)param_3;
  if ((void *)0x1 < param_3) {
    uVar2 = 0;
  }
  if (param_4 == (void *)0x0) {
    uVar2 = uVar2 | 1;
  }
  uVar1 = 0x16;
  piVar3 = *(int **)(DAT_0001fe58 + 0x1fda0 + DAT_0001fe54);
  local_2c = *piVar3;
  if (uVar2 == 0) {
    iVar4 = *(int *)(DAT_0001fe5c + 0x1fdb4);
    if (iVar4 == 0) {
      uVar1 = 0xb;
    }
    else {
      memset(auStack_2c0,0,0x292);
      memcpy(auStack_2c0,param_3,0x12);
      memcpy(auStack_2ae,param_4,0x11);
      if (param_5 != (void *)0x0) {
        memcpy(auStack_28c,param_5,(uint)param_6);
      }
      local_34 = param_6;
      local_32 = param_7;
      local_30 = param_8;
      if (*(int *)(*(int *)(iVar4 + 4) + 0x2c) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_0001fe64 + 0x1fe14,0xc4,3,DAT_0001fe6c + 0x1fe20,DAT_0001fe60 + 0x1fe0c
                         ,DAT_0001fe68 + 0x1fe1a,param_1,param_2,auStack_2c0);
      (**(code **)(*(int *)(*(int *)(DAT_0001fe70 + 0x1fe2e) + 4) + 0x2c))
                (param_1,param_2,auStack_2c0);
      uVar1 = 0;
    }
  }
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== btgatt_client_write_descriptor_cb @ 0001fe74 size=226 ==== */

void btgatt_client_write_descriptor_cb
               (undefined4 param_1,undefined4 param_2,void *param_3,void *param_4,void *param_5,
               undefined1 param_6)

{
  undefined4 uVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  undefined1 auStack_60 [18];
  undefined1 auStack_4e [17];
  undefined1 auStack_3d [16];
  undefined1 local_2d;
  int local_2c;
  
  uVar3 = 1 - (int)param_3;
  if ((void *)0x1 < param_3) {
    uVar3 = 0;
  }
  if (param_4 == (void *)0x0) {
    uVar3 = uVar3 | 1;
  }
  piVar2 = *(int **)(DAT_0001ff58 + 0x1fe90 + DAT_0001ff5c);
  local_2c = *piVar2;
  if ((uVar3 == 0) && (param_5 != (void *)0x0)) {
    piVar5 = (int *)(DAT_0001ff60 + 0x1febc);
    iVar4 = *piVar5;
    if (iVar4 == 0) {
      uVar1 = 0xb;
    }
    else {
      memset(auStack_60,0,0x34);
      memcpy(auStack_60,param_3,0x12);
      memcpy(auStack_4e,param_4,0x11);
      memcpy(auStack_3d,param_5,0x10);
      local_2d = param_6;
      if (*(int *)(*(int *)(iVar4 + 4) + 0x38) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_0001ff68 + 0x1ff14,0xe1,3,DAT_0001ff70 + 0x1ff22,DAT_0001ff64 + 0x1ff0a
                         ,DAT_0001ff6c + 0x1ff1c,param_1,param_2,auStack_60);
      (**(code **)(*(int *)(*piVar5 + 4) + 0x38))(param_1,param_2,auStack_60);
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0x16;
  }
  if (local_2c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== btgatt_client_write_characteristic_cb @ 0001ff74 size=202 ==== */

void btgatt_client_write_characteristic_cb
               (undefined4 param_1,undefined4 param_2,void *param_3,void *param_4,undefined1 param_5
               )

{
  undefined4 uVar1;
  int *piVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  undefined1 auStack_60 [18];
  undefined1 auStack_4e [33];
  undefined1 local_2d;
  int local_2c;
  
  uVar3 = 1 - (int)param_3;
  if ((void *)0x1 < param_3) {
    uVar3 = 0;
  }
  if (param_4 == (void *)0x0) {
    uVar3 = uVar3 | 1;
  }
  piVar2 = *(int **)(DAT_00020040 + 0x1ff8e + DAT_00020044);
  uVar1 = 0x16;
  local_2c = *piVar2;
  if (uVar3 == 0) {
    piVar4 = (int *)(DAT_00020048 + 0x1ffb2);
    iVar5 = *piVar4;
    if (iVar5 == 0) {
      uVar1 = 0xb;
    }
    else {
      memset(auStack_60,0,0x34);
      memcpy(auStack_60,param_3,0x12);
      memcpy(auStack_4e,param_4,0x11);
      local_2d = param_5;
      if (*(int *)(*(int *)(iVar5 + 4) + 0x30) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_00020050 + 0x20004,0xfd,3,DAT_00020058 + 0x20010,DAT_0002004c + 0x1fffc
                         ,DAT_00020054 + 0x2000a,param_1,param_2,auStack_60);
      (**(code **)(*(int *)(*piVar4 + 4) + 0x30))(param_1,param_2,auStack_60);
      uVar1 = 0;
    }
  }
  if (local_2c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== btgatt_client_execute_write_cb @ 0002005c size=80 ==== */

undefined4 btgatt_client_execute_write_cb(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  
  piVar3 = (int *)(DAT_000200ac + 0x20068);
  iVar2 = *piVar3;
  if (iVar2 == 0) {
    uVar1 = 0xb;
  }
  else {
    if (*(int *)(*(int *)(iVar2 + 4) + 0x3c) == 0) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_000200b4 + 0x20088,0x10d,3,DAT_000200bc + 0x20090,DAT_000200b0 + 0x2007c,
                       DAT_000200b8 + 0x2008a,param_1,param_2);
    (**(code **)(*(int *)(*piVar3 + 4) + 0x3c))(param_1,param_2);
    uVar1 = 0;
  }
  return uVar1;
}


/* ==== btgatt_client_get_descriptors_cb @ 000200c0 size=136 ==== */

undefined4
btgatt_client_get_descriptors_cb
          (undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  
  uVar4 = 1 - param_3;
  if (1 < param_3) {
    uVar4 = 0;
  }
  if (param_4 == 0) {
    uVar4 = uVar4 | 1;
  }
  if ((uVar4 == 0) && (param_5 != 0)) {
    piVar3 = (int *)(DAT_00020148 + 0x200f2);
    iVar2 = *piVar3;
    if (iVar2 == 0) {
      uVar1 = 0xb;
    }
    else {
      if (*(int *)(*(int *)(iVar2 + 4) + 0x1c) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_00020150 + 0x20110,0x123,3,DAT_00020158 + 0x20120,
                         DAT_0002014c + 0x20104,DAT_00020154 + 0x20118,param_1,param_2,param_3,
                         param_4,param_5);
      (**(code **)(*(int *)(*piVar3 + 4) + 0x1c))(param_1,param_2,param_3,param_4,param_5);
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0x16;
  }
  return uVar1;
}


/* ==== btgatt_client_get_included_services_cb @ 0002015c size=106 ==== */

undefined4
btgatt_client_get_included_services_cb
          (undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  
  if (param_3 == 0) {
    uVar1 = 0x16;
  }
  else {
    piVar3 = (int *)(DAT_000201c8 + 0x20172);
    iVar2 = *piVar3;
    if (iVar2 == 0) {
      uVar1 = 0xb;
    }
    else {
      if (*(int *)(*(int *)(iVar2 + 4) + 0x20) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_000201d0 + 0x20190,0x139,3,DAT_000201d8 + 0x201a0,
                         DAT_000201cc + 0x20184,DAT_000201d4 + 0x2019a,param_1,param_2,param_3,
                         param_4);
      (**(code **)(*(int *)(*piVar3 + 4) + 0x20))(param_1,param_2,param_3,param_4);
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* ==== btgatt_client_get_characteristic_cb @ 000201dc size=120 ==== */

undefined4
btgatt_client_get_characteristic_cb
          (undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  
  if (param_3 == 0) {
    uVar1 = 0x16;
  }
  else {
    piVar3 = (int *)(DAT_00020254 + 0x201f8);
    iVar2 = *piVar3;
    if (iVar2 == 0) {
      uVar1 = 0xb;
    }
    else {
      if (*(int *)(*(int *)(iVar2 + 4) + 0x18) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_0002025c + 0x20216,0x150,3,DAT_00020264 + 0x2022a,
                         DAT_00020258 + 0x2020a,DAT_00020260 + 0x20220,param_1,param_2,param_3,
                         param_4,param_5);
      (**(code **)(*(int *)(*piVar3 + 4) + 0x18))(param_1,param_2,param_3,param_4,param_5);
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* ==== btgatt_client_search_result_cb @ 00020268 size=86 ==== */

undefined4 btgatt_client_search_result_cb(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  
  if (param_2 == 0) {
    uVar1 = 0x16;
  }
  else {
    piVar3 = (int *)(DAT_000202c0 + 0x20276);
    iVar2 = *piVar3;
    if (iVar2 == 0) {
      uVar1 = 0xb;
    }
    else {
      if (*(int *)(*(int *)(iVar2 + 4) + 0x14) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_000202c8 + 0x20296,0x165,3,DAT_000202d0 + 0x2029e,
                         DAT_000202c4 + 0x2028a,DAT_000202cc + 0x20298,param_1,param_2);
      (**(code **)(*(int *)(*piVar3 + 4) + 0x14))(param_1,param_2);
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* ==== btgatt_client_search_complete_cb @ 000202d4 size=80 ==== */

undefined4 btgatt_client_search_complete_cb(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  
  piVar3 = (int *)(DAT_00020324 + 0x202e0);
  iVar2 = *piVar3;
  if (iVar2 == 0) {
    uVar1 = 0xb;
  }
  else {
    if (*(int *)(*(int *)(iVar2 + 4) + 0x10) == 0) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    extended_hal_cback(DAT_0002032c + 0x20300,0x175,3,DAT_00020334 + 0x20308,DAT_00020328 + 0x202f4,
                       DAT_00020330 + 0x20302,param_1,param_2);
    (**(code **)(*(int *)(*piVar3 + 4) + 0x10))(param_1,param_2);
    uVar1 = 0;
  }
  return uVar1;
}


/* ==== btgatt_client_connect_cb @ 00020338 size=104 ==== */

undefined4
btgatt_client_connect_cb(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  
  if (param_4 == 0) {
    uVar1 = 0x16;
  }
  else {
    piVar3 = (int *)(DAT_000203a0 + 0x2034e);
    iVar2 = *piVar3;
    if (iVar2 == 0) {
      uVar1 = 0xb;
    }
    else {
      if (*(int *)(*(int *)(iVar2 + 4) + 8) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_000203a8 + 0x2036c,0x18a,3,DAT_000203b0 + 0x2037a,
                         DAT_000203a4 + 0x20360,DAT_000203ac + 0x20374,param_1,param_2,param_3,
                         param_4);
      (**(code **)(*(int *)(*piVar3 + 4) + 8))(param_1,param_2,param_3,param_4);
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* ==== btgatt_client_disconnect_cb @ 000203b4 size=104 ==== */

undefined4
btgatt_client_disconnect_cb(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  
  if (param_4 == 0) {
    uVar1 = 0x16;
  }
  else {
    piVar3 = (int *)(DAT_0002041c + 0x203ca);
    iVar2 = *piVar3;
    if (iVar2 == 0) {
      uVar1 = 0xb;
    }
    else {
      if (*(int *)(*(int *)(iVar2 + 4) + 0xc) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_00020424 + 0x203e8,0x1a0,3,DAT_0002042c + 0x203f6,
                         DAT_00020420 + 0x203dc,DAT_00020428 + 0x203f0,param_1,param_2,param_3,
                         param_4);
      (**(code **)(*(int *)(*piVar3 + 4) + 0xc))(param_1,param_2,param_3,param_4);
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* ==== btgatt_client_register_cb @ 00020430 size=94 ==== */

undefined4 btgatt_client_register_cb(undefined4 param_1,undefined4 param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  
  if (param_3 == 0) {
    uVar1 = 0x16;
  }
  else {
    piVar3 = (int *)(DAT_00020490 + 0x20442);
    iVar2 = *piVar3;
    if (iVar2 == 0) {
      uVar1 = 0xb;
    }
    else {
      if (**(int **)(iVar2 + 4) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_00020498 + 0x20460,0x1b6,3,DAT_000204a0 + 0x2046c,
                         DAT_00020494 + 0x20454,DAT_0002049c + 0x20466,param_1,param_2,param_3);
      (*(code *)**(undefined4 **)(*piVar3 + 4))(param_1,param_2,param_3);
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* ==== btgatt_client_scan_result_cb @ 000204a4 size=118 ==== */

undefined4 btgatt_client_scan_result_cb(uint param_1,undefined4 param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  
  uVar4 = 1 - param_1;
  if (1 < param_1) {
    uVar4 = 0;
  }
  if (param_3 == 0) {
    uVar4 = uVar4 | 1;
  }
  uVar1 = 0x16;
  if (uVar4 == 0) {
    piVar3 = (int *)(DAT_0002051c + 0x204d0);
    iVar2 = *piVar3;
    if (iVar2 == 0) {
      uVar1 = 0xb;
    }
    else {
      if (*(int *)(*(int *)(iVar2 + 4) + 4) == 0) {
                    /* WARNING: Subroutine does not return */
        abort();
      }
      extended_hal_cback(DAT_00020524 + 0x204ec,0x1cb,3,DAT_0002052c + 0x204fa,
                         DAT_00020520 + 0x204e6,DAT_00020528 + 0x204f4,param_1,param_2,param_3);
      (**(code **)(*(int *)(*piVar3 + 4) + 4))(param_1,param_2,param_3);
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* ==== btgatt_client_init @ 00020530 size=16 ==== */

undefined4 btgatt_client_init(undefined4 param_1)

{
  *(undefined4 *)(DAT_00020540 + 0x20538) = param_1;
  btgattc_init();
  return 0;
}


/* ==== btgatt_client_deinit @ 00020544 size=16 ==== */

void btgatt_client_deinit(void)

{
  btgattc_deinit();
  *(undefined4 *)(DAT_00020554 + 0x20552) = 0;
  return;
}


/* ==== btgatt_client_get_interface @ 00020558 size=46 ==== */

undefined4 btgatt_client_get_interface(void)

{
  int iVar1;
  
  iVar1 = DAT_00020594 + 0x20578;
  extended_alog(DAT_0002058c + 0x2056e,0x394,3,DAT_00020598 + 0x2057e,DAT_00020588 + 0x20568,
                DAT_00020590 + 0x207aa);
  return *(undefined4 *)(iVar1 + DAT_0002059c);
}


/* ==== FUN_000205a0 @ 000205a0 size=108 ==== */

undefined4 FUN_000205a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (*(int *)(DAT_0002060c + 0x205b2) == 0) {
    extended_alog(DAT_00020614 + 0x205c6,0x255,3,DAT_0002061c + 0x205d0,DAT_00020610 + 0x205c2,
                  DAT_00020618 + 0x205ca);
    return 2;
  }
  extended_alog(DAT_00020624 + 0x205f2,0x25b,3,DAT_00020628 + 0x205f4,DAT_00020620 + 0x205e6,param_1
                ,param_2,param_3);
  btgatts_send_response(param_1,param_2,param_3,param_4);
  uVar1 = (*(code *)PTR_errno_to_status_000371e0)();
  return uVar1;
}


/* ==== FUN_0002062c @ 0002062c size=132 ==== */

undefined4
FUN_0002062c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5,undefined4 param_6)

{
  undefined4 uVar1;
  
  if (*(int *)(DAT_000206b0 + 0x20644) == 0) {
    extended_alog(DAT_000206b8 + 0x2065a,0x241,3,DAT_000206c0 + 0x20666,DAT_000206b4 + 0x20656,
                  DAT_000206bc + 0x2067e);
    return 2;
  }
  uVar1 = btgatts_send_indication(param_1,param_2,param_3,param_4,param_5,param_6);
  extended_alog(DAT_000206c8 + 0x20698,0x248,3,DAT_000206cc + 0x206a2,DAT_000206c4 + 0x20690,param_1
                ,param_2,param_3,param_4,param_5);
  uVar1 = (*(code *)PTR_errno_to_status_000371e0)(uVar1);
  return uVar1;
}


/* ==== btgatt_server_response_confirmation_cb @ 00020a70 size=58 ==== */

undefined4
btgatt_server_response_confirmation_cb
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = 0xb;
  piVar2 = (int *)(DAT_00020aac + 0x20a7e);
  if (*piVar2 != 0) {
    extended_alog(DAT_00020ab4 + 0x20a94,0x45,3,DAT_00020ab8 + 0x20a98,DAT_00020ab0 + 0x20a8e,
                  param_1,param_2,param_4);
    (**(code **)(*piVar2 + 0x30))(param_1,param_2);
    uVar1 = 0;
  }
  return uVar1;
}


/* ==== btgatt_server_request_exec_write_cb @ 00020abc size=78 ==== */

undefined4
btgatt_server_request_exec_write_cb
          (undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = 0x16;
  if (param_3 != 0) {
    uVar1 = 0xb;
    piVar2 = (int *)(DAT_00020b0c + 0x20ad4);
    if (*piVar2 != 0) {
      extended_alog(DAT_00020b14 + 0x20aee,0x61,3,DAT_00020b18 + 0x20af2,DAT_00020b10 + 0x20ae4,
                    param_1,param_2,param_4);
      (**(code **)(*piVar2 + 0x2c))(param_1,param_2,param_3,param_4);
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* ==== btgatt_server_request_write_cb @ 00020b1c size=114 ==== */

undefined4
btgatt_server_request_write_cb
          (undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5,
          undefined4 param_6,undefined1 param_7,undefined1 param_8,undefined4 param_9)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = 0x16;
  if (param_3 != 0) {
    uVar1 = 0xb;
    piVar2 = (int *)(DAT_00020b90 + 0x20b42);
    if (*piVar2 != 0) {
      extended_alog(DAT_00020b98 + 0x20b5a,0x7d,3,DAT_00020b9c + 0x20b60,DAT_00020b94 + 0x20b50,
                    param_1,param_2,param_4,param_5,param_6,param_7,param_8);
      (**(code **)(*piVar2 + 0x28))
                (param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9);
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* ==== btgatt_server_request_read_cb @ 00020ba0 size=100 ==== */

undefined4
btgatt_server_request_read_cb
          (undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5,
          undefined1 param_6)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = 0x16;
  if (param_3 != 0) {
    uVar1 = 0xb;
    piVar2 = (int *)(DAT_00020c04 + 0x20bc2);
    if (*piVar2 != 0) {
      extended_alog(DAT_00020c0c + 0x20bda,0x99,3,DAT_00020c10 + 0x20be6,DAT_00020c08 + 0x20bd2,
                    param_1,param_2,param_4,param_5,param_6);
      (**(code **)(*piVar2 + 0x24))(param_1,param_2,param_3,param_4,param_5,param_6);
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* ==== btgatt_server_connection_cb @ 00020c14 size=76 ==== */

undefined4
btgatt_server_connection_cb(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = 0x16;
  if (param_4 != 0) {
    uVar1 = 0xb;
    piVar2 = (int *)(DAT_00020c60 + 0x20c2c);
    if (*piVar2 != 0) {
      extended_alog(DAT_00020c68 + 0x20c42,0xb5,3,DAT_00020c6c + 0x20c48,DAT_00020c64 + 0x20c3a,
                    param_1,param_2,param_3);
      (**(code **)(*piVar2 + 4))(param_1,param_2,param_3,param_4);
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* ==== btgatt_server_service_deleted_cb @ 00020c70 size=66 ==== */

undefined4
btgatt_server_service_deleted_cb(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = 0xb;
  piVar2 = (int *)(DAT_00020cb4 + 0x20c82);
  if (*piVar2 != 0) {
    extended_alog(DAT_00020cbc + 0x20c98,0xc9,3,DAT_00020cc0 + 0x20c9e,DAT_00020cb8 + 0x20c90,
                  param_1,param_2,param_3);
    (**(code **)(*piVar2 + 0x20))(param_1,param_2,param_3);
    uVar1 = 0;
  }
  return uVar1;
}


/* ==== btgatt_server_service_stopped_cb @ 00020cc4 size=66 ==== */

undefined4
btgatt_server_service_stopped_cb(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = 0xb;
  piVar2 = (int *)(DAT_00020d08 + 0x20cd6);
  if (*piVar2 != 0) {
    extended_alog(DAT_00020d10 + 0x20cec,0xdc,3,DAT_00020d14 + 0x20cf2,DAT_00020d0c + 0x20ce4,
                  param_1,param_2,param_3);
    (**(code **)(*piVar2 + 0x1c))(param_1,param_2,param_3);
    uVar1 = 0;
  }
  return uVar1;
}


/* ==== btgatt_server_service_started_cb @ 00020d18 size=66 ==== */

undefined4
btgatt_server_service_started_cb(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = 0xb;
  piVar2 = (int *)(DAT_00020d5c + 0x20d2a);
  if (*piVar2 != 0) {
    extended_alog(DAT_00020d64 + 0x20d40,0xef,3,DAT_00020d68 + 0x20d46,DAT_00020d60 + 0x20d38,
                  param_1,param_2,param_3);
    (**(code **)(*piVar2 + 0x18))(param_1,param_2,param_3);
    uVar1 = 0;
  }
  return uVar1;
}


/* ==== btgatt_server_add_included_service_cb @ 00020d6c size=80 ==== */

undefined4
btgatt_server_add_included_service_cb
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = 0xb;
  piVar2 = (int *)(DAT_00020dbc + 0x20d82);
  if (*piVar2 != 0) {
    extended_alog(DAT_00020dc4 + 0x20d9a,0x102,3,DAT_00020dc8 + 0x20da4,DAT_00020dc0 + 0x20d92,
                  param_1,param_2,param_3,param_4);
    (**(code **)(*piVar2 + 0xc))(param_1,param_2,param_3,param_4);
    uVar1 = 0;
  }
  return uVar1;
}


/* ==== btgatt_server_add_descriptor_cb @ 00020dcc size=130 ==== */

void btgatt_server_add_descriptor_cb
               (undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,
               undefined4 param_5)

{
  undefined4 uVar1;
  int *piVar2;
  int *piVar3;
  undefined1 auStack_5c [48];
  int local_2c;
  
  uVar1 = 0x16;
  piVar2 = *(int **)(DAT_00020e50 + 0x20de2 + DAT_00020e54);
  local_2c = *piVar2;
  if (param_3 != 0) {
    uVar1 = 0xb;
    piVar3 = (int *)(DAT_00020e58 + 0x20df6);
    if (*piVar3 != 0) {
      uuid_to_str(param_3,0,1,auStack_5c);
      extended_alog(DAT_00020e60 + 0x20e1e,0x11d,3,DAT_00020e64 + 0x20e26,DAT_00020e5c + 0x20e16,
                    param_1,param_2,auStack_5c,param_4,param_5);
      (**(code **)(*piVar3 + 0x14))(param_1,param_2,param_3,param_4,param_5);
      uVar1 = 0;
    }
  }
  if (local_2c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== btgatt_server_add_characteristic_cb @ 00020e68 size=130 ==== */

void btgatt_server_add_characteristic_cb
               (undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,
               undefined4 param_5)

{
  undefined4 uVar1;
  int *piVar2;
  int *piVar3;
  undefined1 auStack_5c [48];
  int local_2c;
  
  uVar1 = 0x16;
  piVar2 = *(int **)(DAT_00020eec + 0x20e7e + DAT_00020ef0);
  local_2c = *piVar2;
  if (param_3 != 0) {
    uVar1 = 0xb;
    piVar3 = (int *)(DAT_00020ef4 + 0x20e92);
    if (*piVar3 != 0) {
      uuid_to_str(param_3,0,1,auStack_5c);
      extended_alog(DAT_00020efc + 0x20eba,0x138,3,DAT_00020f00 + 0x20ec2,DAT_00020ef8 + 0x20eb2,
                    param_1,param_2,auStack_5c,param_4,param_5);
      (**(code **)(*piVar3 + 0x10))(param_1,param_2,param_3,param_4,param_5);
      uVar1 = 0;
    }
  }
  if (local_2c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== btgatt_server_add_service_cb @ 00020f04 size=128 ==== */

void btgatt_server_add_service_cb
               (undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int *piVar2;
  int *piVar3;
  undefined1 auStack_54 [48];
  int local_24;
  
  uVar1 = 0x16;
  piVar2 = *(int **)(DAT_00020f84 + 0x20f1a + DAT_00020f88);
  local_24 = *piVar2;
  if (param_3 != 0) {
    uVar1 = 0xb;
    piVar3 = (int *)(DAT_00020f8c + 0x20f2c);
    if (*piVar3 != 0) {
      uuid_to_str(param_3,0,1,auStack_54);
      extended_alog(DAT_00020f94 + 0x20f56,0x152,3,DAT_00020f98 + 0x20f5e,DAT_00020f90 + 0x20f4c,
                    param_1,param_2,auStack_54,*(undefined1 *)(param_3 + 0x10),param_4);
      (**(code **)(*piVar3 + 8))(param_1,param_2,param_3,param_4);
      uVar1 = 0;
    }
  }
  if (local_24 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== btgatt_server_register_cb @ 00020f9c size=28 ==== */

undefined4 btgatt_server_register_cb(undefined4 param_1,undefined4 param_2,int param_3)

{
  if (param_3 == 0) {
    return 0x16;
  }
  if (*(undefined4 **)(DAT_00020fb8 + 0x20fa6) == (undefined4 *)0x0) {
    return 0xb;
  }
  (*(code *)**(undefined4 **)(DAT_00020fb8 + 0x20fa6))();
  return 0;
}


/* ==== btgatt_server_init @ 00020fbc size=16 ==== */

undefined4 btgatt_server_init(undefined4 param_1)

{
  *(undefined4 *)(DAT_00020fcc + 0x20fc4) = param_1;
  btgatts_init();
  return 0;
}


/* ==== btgatt_server_deinit @ 00020fd0 size=16 ==== */

void btgatt_server_deinit(void)

{
  btgatts_deinit();
  *(undefined4 *)(DAT_00020fe0 + 0x20fde) = 0;
  return;
}


/* ==== btgatt_server_get_interface @ 00020fe4 size=10 ==== */

undefined4 btgatt_server_get_interface(void)

{
  return *(undefined4 *)(DAT_00020ff0 + 0x20fec + DAT_00020ff4);
}


/* ==== FUN_00020ff8 @ 00020ff8 size=62 ==== */

uint FUN_00020ff8(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = DAT_00021038 + 0x21006;
  uVar1 = listdl_begin(iVar4);
  uVar2 = listdl_end(iVar4);
  uVar3 = 1 - uVar1;
  if (1 < uVar1) {
    uVar3 = 0;
  }
  if (uVar2 == 0) {
    uVar3 = uVar3 | 1;
  }
  if (uVar3 == 0) {
    for (; uVar1 != uVar2; uVar1 = *(uint *)(uVar1 + 4)) {
      if (*(int *)(uVar1 + 8) == param_1) {
        return uVar1;
      }
    }
  }
  return 0;
}


/* ==== FUN_0002103c @ 0002103c size=68 ==== */

int FUN_0002103c(int param_1,int param_2,void *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_1 != 0) {
    iVar1 = listdl_begin(param_1 + 0x2c);
    iVar2 = listdl_end(param_1 + 0x2c);
    for (; iVar1 != iVar2; iVar1 = *(int *)(iVar1 + 4)) {
      if (param_3 == (void *)0x0) {
        if (param_2 == *(int *)(iVar1 + 0x1c)) {
          return iVar1;
        }
      }
      else {
        iVar3 = memcmp(param_3,(void *)(iVar1 + 0x25),0x12);
        if (iVar3 == 0) {
          return iVar1;
        }
      }
    }
  }
  return 0;
}


/* ==== FUN_00021080 @ 00021080 size=64 ==== */

int FUN_00021080(uint param_1,void *param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = 1 - param_1;
  if (1 < param_1) {
    uVar3 = 0;
  }
  if (param_2 == (void *)0x0) {
    uVar3 = uVar3 | 1;
  }
  iVar2 = 0;
  iVar4 = 0;
  if (uVar3 == 0) {
    for (; iVar2 < (int)(uint)*(ushort *)(param_1 + 0x4c); iVar2 = iVar2 + 1) {
      iVar1 = *(int *)(param_1 + 0x48) + iVar4;
      iVar4 = iVar4 + 0x48;
      iVar1 = memcmp((void *)(iVar1 + 0x2e),param_2,0x11);
      if (iVar1 == 0) {
        return iVar2;
      }
    }
  }
  return -1;
}


/* ==== FUN_000210c0 @ 000210c0 size=26 ==== */

void FUN_000210c0(int param_1)

{
  if (param_1 == 0) {
    return;
  }
  if (*(void **)(param_1 + 4) != (void *)0x0) {
    free(*(void **)(param_1 + 4));
  }
  (*(code *)PTR_free_0003748c)(param_1);
  return;
}


/* ==== FUN_000210da @ 000210da size=86 ==== */

int FUN_000210da(int param_1,char *param_2,void *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = DAT_00021130 + 0x210f6;
  iVar1 = listdl_begin(iVar3);
  iVar3 = listdl_end(iVar3);
  do {
    if (iVar1 == iVar3) {
      return 0;
    }
    if (param_3 == (void *)0x0) {
      if (param_2 != (char *)0x0) {
        iVar2 = strcmp(param_2,(char *)(iVar1 + 9));
        goto LAB_00021118;
      }
      if (param_1 == *(int *)(iVar1 + 0x24)) {
        return iVar1;
      }
    }
    else {
      iVar2 = memcmp(param_3,(void *)(iVar1 + 0x1b),6);
LAB_00021118:
      if (iVar2 == 0) {
        return iVar1;
      }
    }
    iVar1 = *(int *)(iVar1 + 4);
  } while( true );
}


/* ==== FUN_00021134 @ 00021134 size=270 ==== */

undefined4 FUN_00021134(int param_1)

{
  void *__ptr;
  int iVar1;
  int *piVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  if (param_1 == 0) {
    uVar4 = 0x16;
  }
  else {
    iVar7 = DAT_00021248 + 0x211d8;
    iVar6 = DAT_0002124c + 0x211da;
    iVar8 = DAT_00021250 + 0x211dc;
    while( true ) {
      iVar1 = listdl_is_empty(param_1 + 0x2c);
      if (iVar1 != 0) break;
      __ptr = (void *)listdl_pop_first(param_1 + 0x2c);
      free(*(void **)((int)__ptr + 0x40));
      iVar1 = 0;
      for (iVar9 = 0; iVar9 < (int)(uint)*(ushort *)((int)__ptr + 0x4c); iVar9 = iVar9 + 1) {
        iVar5 = *(int *)((int)__ptr + 0x48) + iVar1;
        iVar1 = iVar1 + 0x48;
        free(*(void **)(iVar5 + 0x40));
      }
      free(*(void **)((int)__ptr + 0x48));
      extended_alog(iVar7,0x188,3,iVar6,iVar8,*(undefined4 *)((int)__ptr + 0x1c));
      iVar1 = bt_gatt_disconnect_instance(*(undefined4 *)((int)__ptr + 0x1c));
      if (iVar1 != 0) {
        piVar2 = (int *)__get_errno_ptr();
        iVar1 = *piVar2;
        if (iVar1 != 0x13) {
          uVar4 = *(undefined4 *)((int)__ptr + 0x1c);
          pcVar3 = strerror(iVar1);
          extended_alog(iVar7,0x18c,6,iVar6,DAT_00021244 + 0x211bc,uVar4,iVar1,pcVar3);
        }
      }
      free(__ptr);
    }
    if (*(int *)(param_1 + 0x24) == -1) {
      iVar6 = bt_gatt_disconnect_service(param_1 + 9,DAT_00021254 + 0x211fa);
    }
    else {
      iVar6 = bt_gatt_disconnect_instance();
    }
    uVar4 = 0;
    if (iVar6 != 0) {
      piVar2 = (int *)__get_errno_ptr();
      iVar6 = *piVar2;
      if (iVar6 != 0x13) {
        uVar4 = *(undefined4 *)(param_1 + 0x24);
        pcVar3 = strerror(iVar6);
        extended_alog(DAT_0002125c + 0x21230,0x19a,6,DAT_00021260 + 0x21232,DAT_00021258 + 0x21226,
                      uVar4,iVar6,pcVar3);
      }
      uVar4 = 0;
    }
  }
  return uVar4;
}


/* ==== FUN_00021264 @ 00021264 size=112 ==== */

undefined4 FUN_00021264(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  void *__ptr;
  undefined4 uVar1;
  int iVar2;
  
  if (param_3 == -1) {
    iVar2 = DAT_000212d4 + 0x21276;
  }
  else {
    iVar2 = DAT_000212d8 + 0x2127c;
  }
  extended_alog(DAT_000212e0 + 0x21292,0x1a4,3,DAT_000212e4 + 0x21294,DAT_000212dc + 0x2128a,param_2
                ,iVar2,param_4);
  uVar1 = 0;
  if (param_1 == 0) {
    uVar1 = param_2;
  }
  __ptr = (void *)FUN_000210da(uVar1,param_1,0);
  uVar1 = 0x16;
  if (__ptr != (void *)0x0) {
    iVar2 = *(int *)((int)__ptr + 0x34) + -1;
    *(int *)((int)__ptr + 0x34) = iVar2;
    if ((param_3 == -1) || (iVar2 < 1)) {
      listdl_node_unlist(__ptr);
      FUN_00021134(__ptr);
      free(__ptr);
    }
    uVar1 = 0;
  }
  return uVar1;
}


/* ==== FUN_00021b92 @ 00021b92 size=86 ==== */

void FUN_00021b92(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  if (param_1 == 0) {
    return;
  }
  uVar1 = errno_to_atterror(0);
  iVar3 = *(int *)(param_1 + 4);
  if (iVar3 != 0) {
    pthread_mutex_lock((pthread_mutex_t *)(DAT_00021be8 + 0x21bc8));
    iVar2 = FUN_000210da(*(undefined4 *)(iVar3 + 8),0,0);
    if (iVar2 == 0) {
      uVar1 = errno_to_atterror(0x13);
    }
    pthread_mutex_unlock((pthread_mutex_t *)(DAT_00021bec + 0x21be6));
    btgatt_client_execute_write_cb(*(undefined4 *)(iVar3 + 8),uVar1);
    free(*(void **)(param_1 + 4));
  }
  (*(code *)PTR_free_0003748c)(param_1);
  return;
}


/* ==== FUN_00021fe8 @ 00021fe8 size=300 ==== */

int FUN_00021fe8(void)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  void *__ptr;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = DAT_00022114 + 0x21ff6;
  iVar1 = listdl_begin(iVar4);
  iVar4 = listdl_end(iVar4);
  while( true ) {
    if (iVar1 == iVar4) {
      iVar1 = 0;
      if (*(char *)((int)&DAT_0002213c + DAT_0002214c) != '\0') {
        iVar6 = DAT_00022134 + 0x22088;
        iVar5 = DAT_00022138 + 0x2208a;
        extended_alog(iVar6,0x2a6,3,iVar5,DAT_0002213c + 0x2208e);
        iVar4 = bt_le_remove_scan_device(DAT_00022140 + 0x2209a);
        iVar1 = 0;
        if (iVar4 != 0) {
          piVar2 = (int *)__get_errno_ptr();
          iVar1 = *piVar2;
          pcVar3 = strerror(iVar1);
          extended_alog(iVar6,0x2a8,6,iVar5,DAT_00022144 + 0x220be,iVar1,pcVar3);
          iVar1 = *piVar2;
        }
        iVar4 = DAT_00022148;
        iVar5 = DAT_00022148 + 0x220e2;
        pthread_mutex_lock((pthread_mutex_t *)(DAT_00022148 + 0x220ea));
        while (iVar6 = listdl_is_empty(iVar5), iVar6 == 0) {
          __ptr = (void *)listdl_pop_first(iVar5);
          free(__ptr);
        }
        pthread_mutex_unlock((pthread_mutex_t *)(iVar4 + 0x220ea));
        *(undefined1 *)(iVar4 + 0x220fe) = 0;
      }
      return iVar1;
    }
    if (*(char *)(iVar1 + 0x1c) != '\0') break;
    iVar1 = *(int *)(iVar1 + 4);
  }
  if (*(char *)(DAT_00022118 + 0x22044) != '\0') {
    return 0;
  }
  iVar6 = DAT_0002211c + 0x2202a;
  iVar5 = DAT_00022120 + 0x2202c;
  extended_alog(iVar6,0x29e,3,iVar5,DAT_00022124 + 0x22030);
  iVar4 = bt_le_add_scan_device(DAT_00022128 + 0x2203e,0);
  iVar1 = 0;
  if (iVar4 != 0) {
    piVar2 = (int *)__get_errno_ptr();
    iVar1 = *piVar2;
    pcVar3 = strerror(iVar1);
    extended_alog(iVar6,0x2a0,6,iVar5,DAT_0002212c + 0x22062,iVar1,pcVar3);
    iVar1 = *piVar2;
  }
  *(undefined1 *)(DAT_00022130 + 0x220a4) = 1;
  return iVar1;
}


/* ==== FUN_00022150 @ 00022150 size=118 ==== */

void FUN_00022150(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 uVar3;
  void *__src;
  int iVar4;
  
  if (param_1 == 0) {
    return;
  }
  __src = *(void **)(param_1 + 4);
  if (__src != (void *)0x0) {
    pvVar2 = malloc(0x20);
    iVar1 = DAT_000221c8;
    uVar3 = 0xc;
    iVar4 = 0;
    if (pvVar2 != (void *)0x0) {
      listdl_node_init(pvVar2,pvVar2);
      memcpy((void *)((int)pvVar2 + 0xc),__src,0x10);
      pthread_mutex_lock((pthread_mutex_t *)(iVar1 + 0x2219a));
      iVar4 = *(int *)(iVar1 + 0x2217e);
      *(int *)((int)pvVar2 + 8) = iVar4;
      *(int *)(iVar1 + 0x2217e) = iVar4 + 1;
      listdl_push_back(iVar1 + 0x22182,pvVar2);
      pthread_mutex_unlock((pthread_mutex_t *)(iVar1 + 0x2219a));
      uVar3 = 0;
    }
    btgatt_client_register_cb(uVar3,iVar4,__src);
    free(*(void **)(param_1 + 4));
  }
  (*(code *)PTR_free_0003748c)(param_1);
  return;
}


/* ==== btgattc_notifications_cb @ 000221cc size=166 ==== */

void btgattc_notifications_cb(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = DAT_00022278 + 0x221fc;
  extended_alog(DAT_0002227c + 0x221f8,0x356,2,DAT_00022280 + 0x221fe,DAT_00022274 + 0x221e4,param_1
                ,param_2,param_4);
  iVar1 = listdl_begin(iVar5);
  iVar5 = listdl_end(iVar5);
  while( true ) {
    if (iVar1 == iVar5) {
      return;
    }
    iVar2 = FUN_0002103c(iVar1,param_1,0);
    if (iVar2 != 0) break;
    iVar1 = *(int *)(iVar1 + 4);
  }
  iVar3 = 0;
  iVar5 = 0;
  while( true ) {
    if ((int)(uint)*(ushort *)(iVar2 + 0x4c) <= iVar5) {
      return;
    }
    iVar4 = *(int *)(iVar2 + 0x48) + iVar3;
    iVar3 = iVar3 + 0x48;
    if (*(ushort *)(iVar4 + 0x2c) == param_2) break;
    iVar5 = iVar5 + 1;
  }
  btgatt_client_notify_cb
            (*(undefined4 *)(iVar1 + 0x24),iVar1 + 0x1b,iVar2 + 0x25,iVar4 + 0x2e,param_4,param_3,
             (*(byte *)(iVar4 + 0x2a) & 0x1f) >> 4);
  return;
}


/* ==== FUN_00022284 @ 00022284 size=48 ==== */

undefined4 FUN_00022284(uint param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 1 - param_1;
  if (1 < param_1) {
    uVar1 = 0;
  }
  if (param_2 == 0) {
    uVar1 = uVar1 | 1;
  }
  if (uVar1 == 0) {
    listdl_node_init(param_2);
    listdl_push_back(param_1 + 0x38,param_2);
    return 0;
  }
  return 0x16;
}


/* ==== FUN_000222b4 @ 000222b4 size=284 ==== */

void FUN_000222b4(undefined4 param_1,undefined4 param_2,int param_3,void *param_4,size_t param_5)

{
  void *pvVar1;
  void *pvVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  undefined4 local_74;
  undefined2 uStack_70;
  undefined1 auStack_6c [64];
  int local_2c;
  
  piVar4 = *(int **)(DAT_000223d0 + 0x222ca + DAT_000223d4);
  local_2c = *piVar4;
  extended_alog(DAT_000223d8 + 0x222d8,0x25b,3,DAT_000223e0 + 0x222ea,DAT_000223dc + 0x222e2,param_3
               );
  iVar3 = DAT_000223e4;
  if (param_5 != 0) {
    str_to_bdaddr(param_1,&local_74);
    iVar5 = iVar3 + 0x22314;
    pthread_mutex_lock((pthread_mutex_t *)(iVar3 + 0x2231c));
    pvVar1 = (void *)listdl_begin(iVar5);
    pvVar2 = (void *)listdl_end(iVar5);
    for (; pvVar1 != pvVar2; pvVar1 = *(void **)((int)pvVar1 + 4)) {
      iVar3 = memcmp(&local_74,(void *)((int)pvVar1 + 8),6);
      if (iVar3 == 0) goto LAB_00022336;
    }
    pvVar1 = (void *)0x0;
LAB_00022336:
    if (param_3 == 4) {
      if (pvVar1 == (void *)0x0) {
        pvVar1 = calloc(1,0x34);
        if (pvVar1 == (void *)0x0) goto LAB_000223bc;
        *(undefined4 *)((int)pvVar1 + 8) = local_74;
        *(undefined2 *)((int)pvVar1 + 0xc) = uStack_70;
        listdl_node_init(pvVar1);
        listdl_push_back(DAT_000223e8 + 0x22374,pvVar1);
      }
      memcpy((void *)((int)pvVar1 + 0xe),param_4,param_5);
      iVar3 = DAT_000223ec;
      *(size_t *)((int)pvVar1 + 0x30) = param_5;
      pthread_mutex_unlock((pthread_mutex_t *)(iVar3 + 0x22394));
    }
    else {
      memset(auStack_6c,0,0x3e);
      memcpy(auStack_6c,param_4,param_5);
      if (pvVar1 != (void *)0x0) {
        memcpy(auStack_6c + param_5,(void *)((int)pvVar1 + 0xe),*(size_t *)((int)pvVar1 + 0x30));
        param_5 = param_5 + *(int *)((int)pvVar1 + 0x30);
      }
      pthread_mutex_unlock((pthread_mutex_t *)(DAT_000223f0 + 0x223c8));
      btgatt_client_scan_result_cb(&local_74,param_2,auStack_6c,param_5);
    }
  }
LAB_000223bc:
  if (local_2c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_000223f4 @ 000223f4 size=210 ==== */

void FUN_000223f4(uint param_1,char *param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int *piVar4;
  pthread_mutex_t *__mutex;
  undefined1 auStack_2c [8];
  int local_24;
  
  piVar4 = *(int **)(DAT_000224c8 + 0x2240a + DAT_000224cc);
  local_24 = *piVar4;
  uVar3 = 1 - param_1;
  if (1 < param_1) {
    uVar3 = 0;
  }
  if (param_2 == (char *)0x0) {
    uVar3 = uVar3 | 1;
  }
  if (uVar3 == 0) {
    iVar1 = strcmp(param_2,(char *)(DAT_000224d0 + 0x2242e));
    if (iVar1 == 0) {
      btgatts_service_disconnected(param_1,param_2,param_3,param_4,param_5);
    }
    else {
      uVar2 = errno_to_atterror(param_4);
      str_to_bdaddr(param_1,auStack_2c);
      extended_alog(DAT_000224d8 + 0x2246a,0x33d,2,DAT_000224dc + 0x22476,DAT_000224d4 + 0x22462,
                    param_1,param_2,param_3,uVar2,param_4,param_5);
      iVar1 = strcmp(param_2,(char *)(DAT_000224e0 + 0x22482));
      if (iVar1 == 0) {
        __mutex = (pthread_mutex_t *)(DAT_000224e4 + 0x224aa);
        pthread_mutex_lock(__mutex);
        FUN_00021264(0,param_3,0xffffffff);
        pthread_mutex_unlock(__mutex);
        btgatt_client_disconnect_cb(param_3,uVar2,param_5,auStack_2c);
      }
    }
  }
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_00022820 @ 00022820 size=108 ==== */

undefined4 FUN_00022820(uint param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = 1 - param_1;
  if (1 < param_1) {
    uVar3 = 0;
  }
  if (param_2 == 0) {
    uVar3 = uVar3 | 1;
  }
  iVar4 = DAT_0002288c + 0x22840;
  if (uVar3 != 0) {
    return 0x16;
  }
  iVar1 = bt_rdev_get_device(param_2 + 9);
  if (iVar1 == 0) {
    return 0x13;
  }
  iVar2 = bt_rdev_is_encrypted();
  if ((iVar2 != -1) &&
     (((iVar2 != 0 ||
       (iVar4 = bt_rdev_pair_async(iVar1,*(undefined4 *)(iVar4 + DAT_00022890),param_1), iVar4 != -1
       )) && (param_3 != 0)))) {
    *(bool *)param_3 = iVar2 != 0;
  }
  bt_rdev_free(iVar1);
  return 0;
}


/* ==== FUN_00022894 @ 00022894 size=290 ==== */

void FUN_00022894(void *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  char *pcVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int *piVar7;
  undefined4 uVar8;
  char local_25;
  int local_24;
  
  piVar7 = *(int **)(DAT_000229b8 + 0x228a2 + DAT_000229bc);
  local_24 = *piVar7;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_000229c0 + 0x228ca));
  iVar1 = FUN_000210da(*(undefined4 *)((int)param_1 + 8),0,0);
  iVar2 = FUN_0002103c(iVar1,0,(int)param_1 + 0xc);
  if (((iVar1 != 0) && (iVar2 != 0)) && (*(short *)(iVar2 + 0x4c) != 0)) {
    if (*(int *)((int)param_1 + 0x30) != 0) {
      local_25 = '\0';
      iVar1 = FUN_00022820(param_1,iVar1,&local_25);
      if ((iVar1 != 0) || (local_25 == '\0')) goto LAB_00022966;
    }
    iVar1 = FUN_00021080(iVar2,(int)param_1 + 0x1e);
    if ((-1 < iVar1) && (iVar1 < (int)(uint)*(ushort *)(iVar2 + 0x4c))) {
      iVar2 = bt_gatt_read_value_async
                        (*(undefined4 *)(iVar2 + 0x1c),
                         *(undefined2 *)(iVar1 * 0x48 + *(int *)(iVar2 + 0x48) + 0x2c),0,
                         DAT_000229c4 + 0x22926,param_1);
      iVar1 = 0;
      if (iVar2 != 0) {
        piVar3 = (int *)__get_errno_ptr();
        iVar1 = *piVar3;
        pcVar4 = strerror(iVar1);
        extended_alog(DAT_000229cc + 0x2295c,0x88f,6,DAT_000229d0 + 0x2295e,DAT_000229c8 + 0x22954,
                      iVar1,pcVar4);
        iVar1 = *piVar3;
      }
      goto LAB_00022966;
    }
  }
  iVar1 = 0x13;
LAB_00022966:
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_000229d4 + 0x22988));
  if (iVar1 != 0) {
    uVar8 = *(undefined4 *)((int)param_1 + 8);
    uVar5 = errno_to_atterror(iVar1);
    uVar6 = errno_to_atterror(iVar1);
    btgatt_client_read_characteristic_cb
              (uVar8,uVar5,(int)param_1 + 0xc,(int)param_1 + 0x1e,0,0,0,uVar6);
    free(param_1);
  }
  if (local_24 != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== FUN_000229d8 @ 000229d8 size=356 ==== */

void FUN_000229d8(void *param_1)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  char *pcVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  uint uVar9;
  int *piVar10;
  int iVar11;
  undefined4 uVar12;
  int iVar13;
  char local_2d;
  int local_2c;
  
  piVar10 = *(int **)(DAT_00022b3c + 0x229e6 + DAT_00022b40);
  local_2c = *piVar10;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_00022b44 + 0x22a0e));
  iVar2 = FUN_000210da(*(undefined4 *)((int)param_1 + 8),0,0);
  iVar3 = FUN_0002103c(iVar2,0,(int)param_1 + 0xc);
  if (((iVar2 != 0) && (iVar3 != 0)) && (*(short *)(iVar3 + 0x4c) != 0)) {
    if (*(int *)((int)param_1 + 0x40) != 0) {
      local_2d = '\0';
      iVar2 = FUN_00022820(param_1,iVar2,&local_2d);
      if ((iVar2 != 0) || (local_2d == '\0')) goto LAB_00022ae6;
    }
    iVar2 = FUN_00021080(iVar3,(int)param_1 + 0x1e);
    if ((-1 < iVar2) && (iVar2 < (int)(uint)*(ushort *)(iVar3 + 0x4c))) {
      iVar11 = 0;
      uVar9 = 0;
      while( true ) {
        iVar13 = *(int *)(iVar3 + 0x48) + iVar2 * 0x48;
        uVar1 = *(ushort *)(iVar13 + 0x44);
        if ((int)(uint)uVar1 <= (int)uVar9) break;
        iVar8 = *(int *)(iVar13 + 0x40) + iVar11;
        iVar11 = iVar11 + 0x3a;
        iVar8 = memcmp((void *)((int)param_1 + 0x2f),(void *)(iVar8 + 0x2a),0x10);
        if (iVar8 == 0) break;
        uVar9 = uVar9 + 1;
      }
      if (uVar9 != uVar1) {
        iVar3 = bt_gatt_read_value_async
                          (*(undefined4 *)(iVar3 + 0x1c),
                           *(undefined2 *)(uVar9 * 0x3a + *(int *)(iVar13 + 0x40) + 0x28),0,
                           DAT_00022b48 + 0x22aaa,param_1);
        iVar2 = 0;
        if (iVar3 != 0) {
          piVar4 = (int *)__get_errno_ptr();
          iVar2 = *piVar4;
          pcVar5 = strerror(iVar2);
          extended_alog(DAT_00022b50 + 0x22adc,0x8de,6,DAT_00022b54 + 0x22ade,DAT_00022b4c + 0x22ad4
                        ,iVar2,pcVar5);
          iVar2 = *piVar4;
        }
        goto LAB_00022ae6;
      }
    }
  }
  iVar2 = 0x13;
LAB_00022ae6:
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_00022b58 + 0x22b08));
  if (iVar2 != 0) {
    uVar12 = *(undefined4 *)((int)param_1 + 8);
    uVar6 = errno_to_atterror(iVar2);
    uVar7 = errno_to_atterror(iVar2);
    btgatt_client_read_descriptor_cb
              (uVar12,uVar6,(int)param_1 + 0xc,(int)param_1 + 0x1e,(int)param_1 + 0x2f,0,0,0,uVar7);
    free(param_1);
  }
  if (local_2c != *piVar10) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar2);
  }
  return;
}


/* ==== FUN_00022b5c @ 00022b5c size=430 ==== */

void FUN_00022b5c(void *param_1)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  char *pcVar6;
  undefined4 uVar7;
  int iVar8;
  int *piVar9;
  undefined4 uVar10;
  int iVar11;
  char local_25;
  int local_24;
  
  iVar8 = (int)param_1 + 0xc;
  iVar11 = DAT_00022d0c + 0x22b72;
  piVar9 = *(int **)(iVar11 + DAT_00022d10);
  local_24 = *piVar9;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_00022d14 + 0x22b96));
  iVar2 = FUN_000210da(*(undefined4 *)((int)param_1 + 8),0,0);
  iVar3 = FUN_0002103c(iVar2,0,iVar8);
  if (((iVar2 != 0) && (iVar3 != 0)) && (*(short *)(iVar3 + 0x4c) != 0)) {
    if (*(int *)((int)param_1 + 0x38) != 0) {
      local_25 = '\0';
      iVar2 = FUN_00022820(param_1,iVar2,&local_25);
      if ((iVar2 != 0) || (local_25 == '\0')) goto LAB_00022cb8;
    }
    iVar4 = FUN_00021080(iVar3,(int)param_1 + 0x1e);
    if ((-1 < iVar4) && (iVar4 < (int)(uint)*(ushort *)(iVar3 + 0x4c))) {
      if (*(int *)((int)param_1 + 0x30) - 2U < 2) {
        iVar3 = bt_gatt_write_value_async
                          (*(undefined4 *)(iVar3 + 0x1c),
                           *(undefined2 *)(iVar4 * 0x48 + *(int *)(iVar3 + 0x48) + 0x2c),0,
                           *(undefined4 *)((int)param_1 + 0x3c),*(undefined4 *)((int)param_1 + 0x34)
                           ,*(undefined4 *)(iVar11 + DAT_00022d18),param_1);
        iVar2 = 0;
        if (iVar3 == 0) goto LAB_00022cb8;
        piVar5 = (int *)__get_errno_ptr();
        iVar4 = *piVar5;
        pcVar6 = strerror(iVar4);
        uVar7 = 0x7ce;
        iVar3 = DAT_00022d1c + 0x22c3c;
        iVar2 = DAT_00022d20 + 0x22c44;
        iVar11 = DAT_00022d24 + 0x22c46;
      }
      else {
        iVar2 = 0x30;
        if (*(int *)((int)param_1 + 0x30) != 1) goto LAB_00022cb8;
        iVar2 = bt_gatt_write_value_noresp
                          (*(undefined4 *)(iVar3 + 0x1c),
                           *(undefined2 *)(iVar4 * 0x48 + *(int *)(iVar3 + 0x48) + 0x2c),0,
                           *(undefined4 *)((int)param_1 + 0x3c),*(undefined4 *)((int)param_1 + 0x34)
                          );
        if (iVar2 == 0) {
          btgatt_client_write_characteristic_cb
                    (*(undefined4 *)((int)param_1 + 8),0,iVar8,(int)param_1 + 0x1e,0);
          free(*(void **)((int)param_1 + 0x3c));
          free(param_1);
          iVar2 = 0;
          goto LAB_00022cb8;
        }
        piVar5 = (int *)__get_errno_ptr();
        iVar4 = *piVar5;
        pcVar6 = strerror(iVar4);
        uVar7 = 0x7d5;
        iVar3 = DAT_00022d28 + 0x22c8a;
        iVar2 = DAT_00022d2c + 0x22c92;
        iVar11 = DAT_00022d30 + 0x22c94;
      }
      extended_alog(iVar2,uVar7,6,iVar11,iVar3,iVar4,pcVar6);
      iVar2 = *piVar5;
      goto LAB_00022cb8;
    }
  }
  iVar2 = 0x13;
LAB_00022cb8:
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_00022d34 + 0x22cda));
  if (iVar2 != 0) {
    uVar10 = *(undefined4 *)((int)param_1 + 8);
    uVar7 = errno_to_atterror(iVar2);
    uVar1 = errno_to_atterror(iVar2);
    btgatt_client_write_characteristic_cb(uVar10,uVar7,iVar8,(int)param_1 + 0x1e,uVar1);
    free(*(void **)((int)param_1 + 0x3c));
    free(param_1);
  }
  if (local_24 != *piVar9) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar2);
  }
  return;
}


/* ==== FUN_00022d38 @ 00022d38 size=538 ==== */

void FUN_00022d38(void *param_1)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  char *pcVar6;
  undefined4 uVar7;
  int iVar8;
  uint uVar9;
  int *piVar10;
  int iVar11;
  undefined4 uVar12;
  int iVar13;
  int iVar14;
  char local_2d;
  int local_2c;
  
  iVar8 = (int)param_1 + 0xc;
  iVar14 = DAT_00022f54 + 0x22d4e;
  piVar10 = *(int **)(iVar14 + DAT_00022f58);
  local_2c = *piVar10;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_00022f5c + 0x22d72));
  iVar2 = FUN_000210da(*(undefined4 *)((int)param_1 + 8),0,0);
  iVar3 = FUN_0002103c(iVar2,0,iVar8);
  if (((iVar2 != 0) && (iVar3 != 0)) && (*(short *)(iVar3 + 0x4c) != 0)) {
    if (*(int *)((int)param_1 + 0x48) != 0) {
      local_2d = '\0';
      iVar2 = FUN_00022820(param_1,iVar2,&local_2d);
      if ((iVar2 != 0) || (local_2d == '\0')) goto LAB_00022efa;
    }
    iVar2 = FUN_00021080(iVar3);
    if ((-1 < iVar2) && (iVar2 < (int)(uint)*(ushort *)(iVar3 + 0x4c))) {
      iVar11 = 0;
      for (uVar9 = 0; iVar13 = *(int *)(iVar3 + 0x48),
          (int)uVar9 < (int)(uint)*(ushort *)(iVar13 + iVar11 + 0x44); uVar9 = uVar9 + 1) {
        iVar11 = iVar11 + 0x48;
        iVar4 = memcmp((void *)((int)param_1 + 0x2f),
                       (void *)(uVar9 * 0x3a + *(int *)(iVar13 + iVar2 * 0x48 + 0x40) + 0x2a),0x10);
        if (iVar4 == 0) break;
      }
      iVar13 = iVar13 + iVar2 * 0x48;
      if (uVar9 != *(ushort *)(iVar13 + 0x44)) {
        if (*(int *)((int)param_1 + 0x40) - 2U < 2) {
          iVar3 = bt_gatt_write_value_async
                            (*(undefined4 *)(iVar3 + 0x1c),
                             *(undefined2 *)(uVar9 * 0x3a + *(int *)(iVar13 + 0x40) + 0x28),0,
                             *(undefined4 *)((int)param_1 + 0x4c),
                             *(undefined4 *)((int)param_1 + 0x44),
                             *(undefined4 *)(iVar14 + DAT_00022f60),param_1);
          iVar2 = 0;
          if (iVar3 == 0) goto LAB_00022efa;
          piVar5 = (int *)__get_errno_ptr();
          iVar11 = *piVar5;
          pcVar6 = strerror(iVar11);
          uVar7 = 0x835;
          iVar3 = DAT_00022f64 + 0x22e82;
          iVar2 = DAT_00022f68 + 0x22e8a;
          iVar14 = DAT_00022f6c + 0x22e8c;
        }
        else {
          iVar2 = 0x30;
          if (*(int *)((int)param_1 + 0x40) != 1) goto LAB_00022efa;
          iVar2 = bt_gatt_write_value_noresp
                            (*(undefined4 *)(iVar3 + 0x1c),*(undefined2 *)(iVar13 + 0x2c),0,
                             *(undefined4 *)((int)param_1 + 0x4c),
                             *(undefined4 *)((int)param_1 + 0x44));
          if (iVar2 == 0) {
            btgatt_client_write_descriptor_cb
                      (*(undefined4 *)((int)param_1 + 8),0,iVar8,(int)param_1 + 0x1e,
                       (int)param_1 + 0x2f,0);
            free(*(void **)((int)param_1 + 0x4c));
            free(param_1);
            iVar2 = 0;
            goto LAB_00022efa;
          }
          piVar5 = (int *)__get_errno_ptr();
          iVar11 = *piVar5;
          pcVar6 = strerror(iVar11);
          uVar7 = 0x83d;
          iVar3 = DAT_00022f70 + 0x22ec6;
          iVar2 = DAT_00022f74 + 0x22ece;
          iVar14 = DAT_00022f78 + 0x22ed0;
        }
        extended_alog(iVar2,uVar7,6,iVar14,iVar3,iVar11,pcVar6);
        iVar2 = *piVar5;
        goto LAB_00022efa;
      }
    }
  }
  iVar2 = 0x13;
LAB_00022efa:
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_00022f7c + 0x22f1c));
  if (iVar2 != 0) {
    uVar12 = *(undefined4 *)((int)param_1 + 8);
    uVar7 = errno_to_atterror(iVar2);
    uVar1 = errno_to_atterror(iVar2);
    btgatt_client_write_descriptor_cb
              (uVar12,uVar7,iVar8,(int)param_1 + 0x1e,(int)param_1 + 0x2f,uVar1);
    free(*(void **)((int)param_1 + 0x4c));
    free(param_1);
  }
  if (local_2c != *piVar10) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar2);
  }
  return;
}


/* ==== FUN_00022f80 @ 00022f80 size=246 ==== */

int FUN_00022f80(undefined4 param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  void *__ptr;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar7 = 0x16;
  if (param_2 != 0) {
    pthread_mutex_lock((pthread_mutex_t *)(DAT_00023080 + 0x22fb0));
    uVar3 = FUN_000210da(param_1,0,0);
    iVar4 = FUN_0002103c(uVar3,0,param_2);
    iVar2 = DAT_00023088;
    iVar6 = DAT_00023084;
    iVar7 = 0;
    if (iVar4 != 0) {
      iVar7 = 0;
      __ptr = (void *)listdl_pop_first(iVar4 + 0x38);
      while (__ptr != (void *)0x0) {
        pthread_mutex_unlock((pthread_mutex_t *)(iVar6 + 0x22fe4));
        switch(*(undefined1 *)((int)__ptr + 0x50)) {
        case 4:
          iVar7 = FUN_00022b5c();
          break;
        case 5:
          iVar7 = FUN_00022d38();
          break;
        default:
          iVar7 = 0x30;
          free(__ptr);
          break;
        case 10:
          iVar7 = FUN_00022894();
          break;
        case 0xb:
          iVar7 = FUN_000229d8();
        }
        pthread_mutex_lock((pthread_mutex_t *)(&BYTE_00022fec + iVar2));
        uVar3 = FUN_000210da(param_1,0,0);
        iVar5 = FUN_0002103c(uVar3,0,param_2);
        if (iVar5 == 0) {
          iVar7 = 0x13;
          goto LAB_0002306e;
        }
        if (iVar7 == 0) {
          bVar1 = true;
          goto LAB_00023040;
        }
        __ptr = (void *)listdl_pop_first(iVar5 + 0x38);
      }
      bVar1 = false;
LAB_00023040:
      *(bool *)(iVar4 + 0x37) = bVar1;
      if (bVar1) {
        iVar6 = DAT_0002308c + 0x2304c;
      }
      else {
        iVar6 = DAT_00023090 + 0x23052;
      }
      extended_alog(DAT_00023098 + 0x23062,0x94c,3,DAT_0002309c + 0x23068,DAT_00023094 + 0x2305c,
                    iVar6);
    }
LAB_0002306e:
    pthread_mutex_unlock((pthread_mutex_t *)((int)&DAT_00023090 + DAT_000230a0));
  }
  return iVar7;
}


/* ==== FUN_000230a4 @ 000230a4 size=138 ==== */

void FUN_000230a4(void)

{
  undefined4 in_r3;
  undefined4 uVar1;
  undefined2 in_stack_00000000;
  undefined4 in_stack_00000008;
  int in_stack_0000000c;
  
  if (in_stack_0000000c == 0) {
    return;
  }
  if (*(char *)(in_stack_0000000c + 0x50) == '\n') {
    btgatt_client_read_characteristic_cb
              (*(undefined4 *)(in_stack_0000000c + 8),in_stack_00000008,in_stack_0000000c + 0xc,
               in_stack_0000000c + 0x1e,in_r3,in_stack_00000000,0,in_stack_00000008);
  }
  else {
    if (*(char *)(in_stack_0000000c + 0x50) != '\v') goto LAB_00017788;
    uVar1 = 0;
    if (*(char *)(in_stack_0000000c + 0x3c) == ')') {
      if (*(char *)(in_stack_0000000c + 0x3b) == '\x05') {
        uVar1 = 0x2905;
      }
      else {
        uVar1 = 0;
      }
    }
    btgatt_client_read_descriptor_cb
              (*(undefined4 *)(in_stack_0000000c + 8),in_stack_00000008,in_stack_0000000c + 0xc,
               in_stack_0000000c + 0x1e,in_stack_0000000c + 0x2f,in_r3,in_stack_00000000,uVar1,
               in_stack_00000008);
  }
  FUN_00022f80(*(undefined4 *)(in_stack_0000000c + 8),in_stack_0000000c + 0xc);
LAB_00017788:
  (*(code *)PTR_free_0003748c)(in_stack_0000000c);
  return;
}


/* ==== btgattc_pair_cb @ 0002312e size=398 ==== */

void btgattc_pair_cb(int param_1,int param_2)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  void *__ptr;
  undefined4 uVar6;
  int *piVar7;
  undefined1 auStack_30 [20];
  int local_1c;
  
  piVar7 = *(int **)(DAT_000232bc + 0x2313c + DAT_000232c0);
  local_1c = *piVar7;
  puVar2 = (undefined4 *)__get_errno_ptr();
  iVar3 = errno_to_atterror(*puVar2);
  if (param_1 == 0) {
    if (local_1c == *piVar7) {
      return;
    }
    goto LAB_000232b2;
  }
  if (param_2 == 0) {
    memset(auStack_30,0,0x12);
    pthread_mutex_lock((pthread_mutex_t *)(DAT_000232c4 + 0x2318a));
    iVar4 = FUN_000210da(*(undefined4 *)(param_1 + 8),0,0);
    if (iVar4 != 0) {
      strlcpy(auStack_30,iVar4 + 9,0x12);
    }
    pthread_mutex_lock((pthread_mutex_t *)(DAT_000232c8 + 0x231ac));
    iVar4 = bt_rdev_get_device(auStack_30);
    if (iVar4 != 0) {
      iVar5 = bt_rdev_is_encrypted();
      if (iVar5 < 1) {
        iVar3 = 0x89;
      }
      bt_rdev_free(iVar4);
      goto LAB_000231b6;
    }
    errno_to_atterror(0x13);
    goto LAB_00023294;
  }
LAB_000231b6:
  cVar1 = *(char *)(param_1 + 0x50);
  if (cVar1 == '\n') {
    if (iVar3 == 0) {
      iVar3 = FUN_00022894(param_1);
LAB_0002322c:
      if (iVar3 == 0) goto LAB_00023294;
    }
    else {
      btgatt_client_read_characteristic_cb
                (*(undefined4 *)(param_1 + 8),iVar3,param_1 + 0xc,param_1 + 0x1e,0,0,0,iVar3);
    }
LAB_0002328a:
    FUN_00022f80(*(undefined4 *)(param_1 + 8),param_1 + 0xc);
  }
  else {
    if (cVar1 == '\v') {
      uVar6 = 0;
      if (*(char *)(param_1 + 0x3c) == ')') {
        if (*(char *)(param_1 + 0x3b) == '\x05') {
          uVar6 = 0x2905;
        }
        else {
          uVar6 = 0;
        }
      }
      if (iVar3 == 0) {
        iVar3 = FUN_000229d8(param_1);
        goto LAB_0002322c;
      }
      btgatt_client_read_descriptor_cb
                (*(undefined4 *)(param_1 + 8),iVar3,param_1 + 0xc,param_1 + 0x1e,param_1 + 0x2f,0,0,
                 uVar6,iVar3);
      goto LAB_0002328a;
    }
    if (cVar1 == '\x04') {
      if (iVar3 == 0) {
        iVar3 = FUN_00022b5c(param_1);
        if (iVar3 == 0) goto LAB_00023294;
      }
      else {
        btgatt_client_write_characteristic_cb
                  (*(undefined4 *)(param_1 + 8),param_2,param_1 + 0xc,param_1 + 0x1e,0);
      }
      __ptr = *(void **)(param_1 + 0x3c);
LAB_00023286:
      free(__ptr);
      goto LAB_0002328a;
    }
    if (cVar1 == '\x05') {
      if (iVar3 == 0) {
        iVar3 = FUN_00022d38(param_1);
        if (iVar3 == 0) goto LAB_00023294;
      }
      else {
        btgatt_client_write_descriptor_cb
                  (*(undefined4 *)(param_1 + 8),param_2,param_1 + 0xc,param_1 + 0x1e,param_1 + 0x2f,
                   0);
      }
      __ptr = *(void **)(param_1 + 0x4c);
      goto LAB_00023286;
    }
  }
LAB_00023294:
  if (local_1c == *piVar7) {
    (*(code *)PTR_free_0003748c)(param_1);
    return;
  }
LAB_000232b2:
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
}


/* ==== btgatt_write_value_cb @ 000232cc size=102 ==== */

void btgatt_write_value_cb(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  void *__ptr;
  
  if (param_4 == 0) {
    return;
  }
  if (*(char *)(param_4 + 0x50) == '\x04') {
    btgatt_client_write_characteristic_cb
              (*(undefined4 *)(param_4 + 8),param_3,param_4 + 0xc,param_4 + 0x1e,0,param_2);
    __ptr = *(void **)(param_4 + 0x3c);
  }
  else {
    if (*(char *)(param_4 + 0x50) != '\x05') goto LAB_00017788;
    btgatt_client_write_descriptor_cb
              (*(undefined4 *)(param_4 + 8),param_3,param_4 + 0xc,param_4 + 0x1e,param_4 + 0x2f,0,
               param_3);
    __ptr = *(void **)(param_4 + 0x4c);
  }
  free(__ptr);
  FUN_00022f80(*(undefined4 *)(param_4 + 8),param_4 + 0xc);
LAB_00017788:
  (*(code *)PTR_free_0003748c)(param_4);
  return;
}


/* ==== btgattc_scan @ 00023332 size=80 ==== */

undefined4 btgattc_scan(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  pthread_mutex_lock((pthread_mutex_t *)(DAT_00023384 + 0x2335c));
  iVar2 = FUN_00020ff8(param_1);
  iVar1 = DAT_00023388;
  if (iVar2 == 0) {
    uVar3 = 0x13;
  }
  else {
    *(char *)(iVar2 + 0x1c) = (char)param_2;
    uVar3 = 0;
    extended_alog(DAT_0002338c + 0x23366,0x3ab,3,DAT_00023390 + 0x23368,iVar1 + 0x2335c,param_1,
                  param_2);
    FUN_00021fe8();
  }
  pthread_mutex_unlock((pthread_mutex_t *)((int)&DAT_00023394 + DAT_00023394));
  return uVar3;
}


/* ==== btgattc_register @ 00023398 size=72 ==== */

undefined4 btgattc_register(void *param_1)

{
  int *__ptr;
  void *__dest;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_000233e0 + 0x233b0;
    __dest = calloc(1,0x10);
    __ptr[1] = (int)__dest;
    if (__dest != (void *)0x0) {
      memcpy(__dest,param_1,0x10);
      iVar1 = btjobq_add_job_ext(__ptr,DAT_000233e4 + 0x233ee);
      if (iVar1 != -1) {
        return 0;
      }
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btgattc_unregister @ 000233e8 size=118 ==== */

undefined4 btgattc_unregister(int param_1)

{
  int iVar1;
  void *__ptr;
  void *__ptr_00;
  void *pvVar2;
  void *pvVar3;
  
  iVar1 = DAT_00023460;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_00023460 + 0x23410));
  __ptr = (void *)FUN_00020ff8(param_1);
  if (__ptr != (void *)0x0) {
    listdl_node_unlist();
    __ptr_00 = (void *)listdl_begin(iVar1 + 0x23400);
    pvVar2 = (void *)listdl_end(iVar1 + 0x23400);
    while (__ptr_00 != pvVar2) {
      pvVar3 = *(void **)((int)__ptr_00 + 4);
      if (*(int *)((int)__ptr_00 + 0x28) == param_1) {
        listdl_node_unlist(__ptr_00);
        FUN_00021134(__ptr_00);
        free(__ptr_00);
      }
      __ptr_00 = pvVar3;
    }
  }
  FUN_00021fe8();
  pthread_mutex_unlock((pthread_mutex_t *)((int)&DAT_00023460 + DAT_00023464 + 2));
  if (__ptr == (void *)0x0) {
    return 0x13;
  }
  free(__ptr);
  return 0;
}


/* ==== btgattc_open @ 00023468 size=686 ==== */

void btgattc_open(undefined1 *param_1,void *param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  uint uVar4;
  int iVar5;
  pthread_mutex_t *ppVar6;
  int iVar7;
  int *piVar8;
  undefined1 *puVar9;
  char acStack_98 [8];
  int local_90;
  undefined1 *puStack_8c;
  undefined1 *local_88;
  int local_84;
  uint local_80;
  uint local_7c;
  uint local_78;
  uint local_74;
  int *local_70;
  int local_6c;
  int local_68;
  int local_64;
  undefined4 local_60;
  undefined4 uStack_5c;
  undefined4 local_58;
  undefined4 uStack_54;
  undefined4 local_50;
  ushort local_48;
  ushort local_46;
  ushort local_44;
  ushort local_42;
  undefined1 auStack_40 [20];
  int local_2c;
  
  piVar8 = *(int **)(DAT_00023718 + 0x23488 + DAT_0002371c);
  local_2c = *piVar8;
  local_6c = param_4;
  local_68 = param_3;
  bdaddr_to_str(param_2,auStack_40);
  local_64 = DAT_00023720 + 0x2349a;
  ppVar6 = (pthread_mutex_t *)(DAT_00023720 + 0x234b6);
  pthread_mutex_lock(ppVar6);
  iVar1 = FUN_000210da(0,0,param_2);
  local_70 = piVar8;
  if (iVar1 == 0) {
    iVar1 = FUN_00020ff8(param_1);
    if ((iVar1 != 0) && (iVar2 = FUN_000210da(0,auStack_40,0), iVar2 == 0)) {
      iVar2 = DAT_00023728 + 0x23564;
      iVar7 = DAT_0002372c + 0x23566;
      local_90 = DAT_00023730 + 0x2356a;
      puStack_8c = auStack_40;
      local_88 = param_1;
      extended_alog(iVar2,0x15f,3,iVar7);
      pvVar3 = calloc(1,0x38);
      if (pvVar3 == (void *)0x0) {
        local_90 = DAT_00023734 + 0x2358c;
        extended_alog(iVar2,0x164,3,iVar7);
      }
      else {
        strlcpy((int)pvVar3 + 9,auStack_40,0x12);
        str_to_bdaddr(auStack_40,(int)pvVar3 + 0x1b);
        *(undefined4 *)((int)pvVar3 + 0x24) = 0xffffffff;
        *(undefined1 **)((int)pvVar3 + 0x28) = param_1;
        *(undefined4 *)((int)pvVar3 + 0x34) = 1;
        listdl_init((int)pvVar3 + 0x2c);
        listdl_push_back(local_64 + 0xc,pvVar3);
      }
    }
    pthread_mutex_unlock((pthread_mutex_t *)(DAT_00023738 + 0x235f2));
    iVar7 = DAT_0002373c;
    iVar2 = 0x16;
    if (iVar1 == 0) goto LAB_000236fe;
    memcpy(&local_48,(void *)(DAT_0002373c + 0x235f6),8);
    local_60 = *(undefined4 *)(iVar7 + 0x235fe);
    uStack_5c = *(undefined4 *)(iVar7 + 0x23602);
    local_58 = *(undefined4 *)(iVar7 + 0x23606);
    uStack_54 = *(undefined4 *)(iVar7 + 0x2360a);
    local_50 = *(undefined4 *)(iVar7 + 0x2360e);
    if (local_68 == 0) {
      local_50 = 0xffffffff;
      local_58 = 30000;
    }
    local_90 = DAT_00023740 + 0x2362a;
    iVar1 = DAT_00023744 + 0x23632;
    local_80 = (uint)local_48;
    iVar7 = DAT_00023748 + 0x23636;
    local_84 = local_68;
    local_7c = (uint)local_46;
    local_78 = (uint)local_44;
    local_74 = (uint)local_42;
    puStack_8c = param_1;
    local_88 = auStack_40;
    extended_alog(iVar1,0xa3a,3,iVar7);
    uVar4 = __stackavail();
    if (0xa0 < uVar4) {
      if (acStack_98 != (char *)0x0) {
        snprintf(acStack_98,0x1e,(char *)(DAT_0002374c + 0x23672),(char *)(DAT_00023750 + 0x23674),
                 local_6c);
        extended_alog(iVar1,0xa45,3,iVar7);
        iVar5 = bt_gatt_connect_service(auStack_40,acStack_98,&local_60,&local_48);
        iVar2 = 0;
        if (iVar5 != 0) {
          piVar8 = (int *)__get_errno_ptr();
          strerror(*piVar8);
          ppVar6 = (pthread_mutex_t *)(DAT_0002375c + 0x236ea);
          extended_alog(iVar1,0xa4a,6,iVar7);
          pthread_mutex_lock(ppVar6);
          FUN_00021264(auStack_40,0xffffffff,param_1);
          pthread_mutex_unlock(ppVar6);
          iVar2 = *piVar8;
        }
        goto LAB_000236fe;
      }
    }
  }
  else {
    puVar9 = *(undefined1 **)(iVar1 + 0x28);
    if ((puVar9 != param_1) || (*(char *)(iVar1 + 8) != '\x01')) {
      pthread_mutex_unlock(ppVar6);
      iVar2 = 0x10;
      goto LAB_000236fe;
    }
    pvVar3 = calloc(1,0x54);
    if (pvVar3 != (void *)0x0) {
      *(undefined4 *)((int)pvVar3 + 8) = *(undefined4 *)(iVar1 + 0x24);
      pthread_mutex_unlock(ppVar6);
      *(undefined1 *)((int)pvVar3 + 0x50) = 0xc;
      memcpy((void *)((int)pvVar3 + 0xc),param_2,6);
      *(undefined1 **)((int)pvVar3 + 0x14) = puVar9;
      piVar8 = calloc(1,0xc);
      iVar1 = DAT_00023724;
      if (piVar8 != (int *)0x0) {
        piVar8[1] = (int)pvVar3;
        *piVar8 = iVar1 + 0x23520;
        iVar1 = btjobq_add_job_ext(piVar8,local_64 + 0x24);
        if (iVar1 != -1) {
          iVar2 = 0;
          goto LAB_000236fe;
        }
        free(piVar8);
      }
      iVar2 = 0xc;
      goto LAB_000236fe;
    }
    pthread_mutex_unlock(ppVar6);
  }
  iVar2 = 0xc;
LAB_000236fe:
  if (local_2c != *local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar2);
  }
  return;
}


/* ==== btgattc_close @ 00023760 size=126 ==== */

undefined4 btgattc_close(undefined4 param_1,void *param_2,undefined4 param_3)

{
  int iVar1;
  void *__ptr;
  int *__ptr_00;
  int iVar2;
  
  __ptr = calloc(1,0x54);
  if (__ptr != (void *)0x0) {
    extended_alog(DAT_000237e4 + 0x2378a,0xa61,3,DAT_000237e8 + 0x2378e,DAT_000237e0 + 0x23784,
                  param_1,param_3);
    *(undefined1 *)((int)__ptr + 0x50) = 0xd;
    *(undefined4 *)((int)__ptr + 8) = param_3;
    memcpy((void *)((int)__ptr + 0xc),param_2,6);
    *(undefined4 *)((int)__ptr + 0x14) = param_1;
    __ptr_00 = calloc(1,0xc);
    iVar1 = DAT_000237f0;
    iVar2 = DAT_000237ec;
    if (__ptr_00 != (int *)0x0) {
      __ptr_00[1] = (int)__ptr;
      *__ptr_00 = iVar2 + 0x237bc;
      iVar2 = btjobq_add_job_ext(__ptr_00,iVar1 + 0x237e2);
      if (iVar2 != -1) {
        return 0;
      }
      free(__ptr_00);
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btgattc_search_service @ 000237f4 size=236 ==== */

void btgattc_search_service(undefined4 param_1,void *param_2)

{
  int iVar1;
  undefined4 uVar2;
  void *__ptr;
  int *piVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  undefined1 auStack_30 [20];
  int local_1c;
  
  piVar5 = *(int **)(DAT_000238e0 + 0x23800 + DAT_000238e4);
  local_1c = *piVar5;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_000238e8 + 0x23826));
  iVar1 = FUN_000210da(param_1,0,0);
  if (iVar1 != 0) {
    strlcpy(auStack_30,iVar1 + 9,0x12);
  }
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_000238ec + 0x2384e));
  uVar2 = 0x13;
  if (iVar1 != 0) {
    __ptr = calloc(1,0x54);
    uVar2 = 0xc;
    if (__ptr != (void *)0x0) {
      *(undefined4 *)((int)__ptr + 8) = param_1;
      *(undefined1 *)((int)__ptr + 0x50) = 8;
      if (param_2 != (void *)0x0) {
        memcpy((void *)((int)__ptr + 0xc),param_2,0x10);
        *(undefined1 *)((int)__ptr + 0x1c) = 1;
      }
      iVar1 = bt_rdev_get_device(auStack_30);
      if (iVar1 == 0) {
        piVar3 = (int *)__get_errno_ptr();
        iVar6 = *piVar3;
      }
      else {
        extended_alog(DAT_000238f4 + 0x2388a,0xaa4,3,DAT_000238f8 + 0x2388e,DAT_000238f0 + 0x23886);
        iVar4 = bt_rdev_refresh_gatt_services_async(iVar1,DAT_000238fc + 0x2389a,__ptr);
        iVar6 = 0;
        if (iVar4 != 0) {
          piVar3 = (int *)__get_errno_ptr();
          iVar6 = *piVar3;
        }
        bt_rdev_free(iVar1);
      }
      if (iVar6 != 0) {
        free(__ptr);
      }
      extended_alog(DAT_00023904 + 0x238c8,0xab0,3,DAT_00023908 + 0x238cc,DAT_00023900 + 0x238c2,
                    iVar6);
      uVar2 = 0;
    }
  }
  if (local_1c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}


/* ==== btgattc_get_characteristic @ 0002390c size=508 ==== */

void btgattc_get_characteristic(undefined4 param_1,void *param_2,void *param_3)

{
  void *__ptr;
  int iVar1;
  int iVar2;
  int *piVar3;
  char *pcVar4;
  undefined4 uVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined1 auStack_54 [48];
  int local_24;
  
  piVar6 = *(int **)(DAT_00023b08 + 0x2391c + DAT_00023b0c);
  local_24 = *piVar6;
  if (param_2 == (void *)0x0) {
    iVar7 = 0x16;
    goto LAB_00023af2;
  }
  __ptr = calloc(1,0x54);
  if (__ptr == (void *)0x0) {
    iVar7 = 0xc;
    goto LAB_00023af2;
  }
  *(undefined4 *)((int)__ptr + 8) = param_1;
  *(undefined1 *)((int)__ptr + 0x50) = 2;
  memcpy((void *)((int)__ptr + 0xc),param_2,0x12);
  *(undefined1 *)((int)__ptr + 0x2f) = 1;
  if (param_3 != (void *)0x0) {
    memcpy((void *)((int)__ptr + 0x1e),param_3,0x11);
    *(undefined1 *)((int)__ptr + 0x2f) = 0;
  }
  iVar7 = DAT_00023b10;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_00023b10 + 0x2398c));
  iVar1 = FUN_000210da(param_1,0,0);
  if (iVar1 == 0) {
    iVar7 = 0x13;
    extended_alog(DAT_00023b18 + 0x23998,0xad4,3,DAT_00023b1c + 0x2399c,DAT_00023b14 + 0x23994);
  }
  else {
    iVar2 = FUN_0002103c(iVar1,0,param_2);
    iVar8 = DAT_00023b20;
    if (iVar2 == 0) {
      uuid_to_str(param_2,*(undefined1 *)((int)param_2 + 0x10),1,auStack_54);
      iVar8 = iVar8 + 0x239d0;
      iVar9 = DAT_00023b24 + 0x239d6;
      extended_alog(iVar8,0xae0,3,iVar9,DAT_00023b28 + 0x239d8,auStack_54);
      iVar7 = bt_gatt_connect_service(iVar1 + 9,auStack_54,0,0,__ptr);
      if (iVar7 == 0) {
LAB_00023ad2:
        iVar7 = 0;
      }
      else {
        piVar3 = (int *)__get_errno_ptr();
        iVar1 = *piVar3;
        pcVar4 = strerror(iVar1);
        uVar5 = 0xae2;
        iVar7 = DAT_00023b2c + 0x23a12;
LAB_00023a6e:
        extended_alog(iVar8,uVar5,6,iVar9,iVar7,iVar1,pcVar4);
        iVar7 = *piVar3;
      }
    }
    else {
      if (*(short *)(iVar2 + 0x4c) == 0) {
        iVar8 = DAT_00023b30 + 0x23a2e;
        iVar9 = DAT_00023b34 + 0x23a30;
        extended_alog(iVar8,0xaea,3,iVar9,DAT_00023b38 + 0x23a34);
        iVar7 = bt_gatt_characteristics_async
                          (*(undefined4 *)(iVar2 + 0x1c),DAT_00023b3c + 0x23a44,__ptr);
        if (iVar7 == 0) goto LAB_00023ad2;
        piVar3 = (int *)__get_errno_ptr();
        iVar1 = *piVar3;
        pcVar4 = strerror(iVar1);
        uVar5 = 0xaec;
        iVar7 = DAT_00023b40 + 0x23a6a;
        goto LAB_00023a6e;
      }
      piVar3 = calloc(1,0xc);
      iVar1 = DAT_00023b50;
      if (piVar3 == (int *)0x0) {
        extended_alog(DAT_00023b48 + 0x23a94,0xaf6,6,DAT_00023b4c + 0x23a98,DAT_00023b44 + 0x23a90);
      }
      else {
        piVar3[1] = (int)__ptr;
        *piVar3 = iVar1 + 0x23aa8;
        iVar7 = btjobq_add_job_ext(piVar3,iVar7 + 0x23994);
        if (iVar7 != -1) {
          iVar7 = 0;
          goto LAB_00023ad8;
        }
        extended_alog(DAT_00023b58 + 0x23ac2,0xb00,6,DAT_00023b5c + 0x23ac6,DAT_00023b54 + 0x23abe);
        free(piVar3);
      }
      iVar7 = 0xc;
    }
  }
LAB_00023ad8:
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_00023b60 + 0x23afa));
  if (iVar7 != 0) {
    free(__ptr);
  }
LAB_00023af2:
  if (local_24 != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar7);
  }
  return;
}


/* ==== btgattc_get_included_services @ 00023b64 size=284 ==== */

void btgattc_get_included_services(undefined4 param_1,void *param_2)

{
  void *__ptr;
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  undefined1 auStack_5c [48];
  int local_2c;
  
  piVar4 = *(int **)(DAT_00023c80 + 0x23b72 + DAT_00023c84);
  local_2c = *piVar4;
  if (param_2 == (void *)0x0) {
    iVar5 = 0x16;
    goto LAB_00023c6a;
  }
  __ptr = calloc(1,0x54);
  iVar2 = DAT_00023c88;
  if (__ptr == (void *)0x0) {
    iVar5 = 0xc;
    goto LAB_00023c6a;
  }
  *(undefined4 *)((int)__ptr + 8) = param_1;
  *(undefined1 *)((int)__ptr + 0x50) = 1;
  memcpy((void *)((int)__ptr + 0xc),param_2,0x12);
  *(undefined1 *)((int)__ptr + 0x30) = 1;
  memcpy((void *)((int)__ptr + 0x1e),param_2,0x12);
  *(undefined1 *)((int)__ptr + 0x30) = 0;
  pthread_mutex_lock((pthread_mutex_t *)(iVar2 + 0x23bc4));
  iVar5 = 0x13;
  iVar1 = FUN_000210da(param_1,0,0);
  if (iVar1 != 0) {
    iVar5 = FUN_0002103c(iVar1,0,param_2);
    if (iVar5 == 0) {
      uuid_to_str(param_2,*(undefined1 *)((int)param_2 + 0x10),1,auStack_5c);
      iVar2 = bt_gatt_connect_service(iVar1 + 9,auStack_5c,0,0,__ptr);
    }
    else {
      if (*(short *)(iVar5 + 0x44) != 0) {
        piVar3 = calloc(1,0xc);
        iVar5 = DAT_00023c90;
        if (piVar3 != (int *)0x0) {
          piVar3[1] = (int)__ptr;
          *piVar3 = iVar5 + 0x23c3c;
          iVar5 = btjobq_add_job_ext(piVar3,iVar2 + 0x23bcc);
          if (iVar5 != -1) {
            iVar5 = 0;
            goto LAB_00023c50;
          }
          free(piVar3);
        }
        iVar5 = 0xc;
        goto LAB_00023c50;
      }
      iVar2 = bt_gatt_included_services_async
                        (*(undefined4 *)(iVar5 + 0x1c),DAT_00023c8c + 0x23c16,__ptr);
    }
    iVar5 = 0;
    if (iVar2 != 0) {
      piVar3 = (int *)__get_errno_ptr();
      iVar5 = *piVar3;
    }
  }
LAB_00023c50:
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_00023c94 + 0x23c72));
  if (iVar5 != 0) {
    free(__ptr);
  }
LAB_00023c6a:
  if (local_2c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar5);
  }
  return;
}


/* ==== btgattc_get_descriptors @ 00023c98 size=314 ==== */

int btgattc_get_descriptors(undefined4 param_1,void *param_2,void *param_3,void *param_4)

{
  void *__ptr;
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  char *pcVar5;
  int iVar6;
  
  if (param_2 == (void *)0x0) {
    return 0x16;
  }
  __ptr = calloc(1,0x54);
  if (__ptr == (void *)0x0) {
    return 0xc;
  }
  *(undefined4 *)((int)__ptr + 8) = param_1;
  *(undefined1 *)((int)__ptr + 0x50) = 3;
  memcpy((void *)((int)__ptr + 0xc),param_2,0x12);
  memcpy((void *)((int)__ptr + 0x1e),param_3,0x11);
  *(undefined1 *)((int)__ptr + 0x3f) = 1;
  if (param_4 != (void *)0x0) {
    memcpy((void *)((int)__ptr + 0x2f),param_4,0x10);
    *(undefined1 *)((int)__ptr + 0x3f) = 0;
  }
  iVar6 = DAT_00023dd4;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_00023dd4 + 0x23d1c));
  uVar1 = FUN_000210da(param_1,0,0);
  iVar2 = FUN_0002103c(uVar1,0,param_2);
  if (((iVar2 == 0) || (iVar3 = FUN_00021080(iVar2,param_3), iVar3 < 0)) ||
     ((int)(uint)*(ushort *)(iVar2 + 0x4c) <= iVar3)) {
    iVar6 = 0x13;
  }
  else {
    iVar3 = iVar3 * 0x48 + *(int *)(iVar2 + 0x48);
    if (*(short *)(iVar3 + 0x44) == 0) {
      iVar2 = bt_gatt_descriptors_async
                        (*(undefined4 *)(iVar2 + 0x1c),iVar3,DAT_00023dd8 + 0x23d48,__ptr);
      iVar6 = 0;
      if (iVar2 != 0) {
        piVar4 = (int *)__get_errno_ptr();
        iVar6 = *piVar4;
        pcVar5 = strerror(iVar6);
        extended_alog(DAT_00023de0 + 0x23d76,0xb8f,6,DAT_00023de4 + 0x23d78,DAT_00023ddc + 0x23d6e,
                      iVar6,pcVar5);
        iVar6 = *piVar4;
      }
    }
    else {
      piVar4 = calloc(1,0xc);
      iVar2 = DAT_00023de8;
      if (piVar4 != (int *)0x0) {
        piVar4[1] = (int)__ptr;
        *piVar4 = iVar2 + 0x23d96;
        iVar6 = btjobq_add_job_ext(piVar4,iVar6 + 0x23d24);
        if (iVar6 != -1) {
          iVar6 = 0;
          goto LAB_00023db0;
        }
        free(piVar4);
      }
      iVar6 = 0xc;
    }
  }
LAB_00023db0:
  pthread_mutex_unlock((pthread_mutex_t *)(&UNK_00023dd2 + DAT_00023dec));
  if (iVar6 != 0) {
    free(__ptr);
  }
  return iVar6;
}


/* ==== btgattc_write_characteristic @ 00023df0 size=568 ==== */

void btgattc_write_characteristic
               (undefined4 param_1,void *param_2,void *param_3,int param_4,size_t param_5,
               int param_6,void *param_7)

{
  void *__ptr;
  void *__dest;
  int iVar1;
  int *piVar2;
  char *pcVar3;
  undefined4 uVar4;
  int *piVar5;
  int __errnum;
  int iVar6;
  int iVar7;
  char local_2d;
  int local_2c;
  
  iVar7 = DAT_00024028 + 0x23e0c;
  piVar5 = *(int **)(iVar7 + DAT_0002402c);
  local_2c = *piVar5;
  if (param_2 == (void *)0x0) {
    iVar6 = 0x16;
    goto LAB_00024012;
  }
  __ptr = calloc(1,0x54);
  if (__ptr != (void *)0x0) {
    *(undefined4 *)((int)__ptr + 8) = param_1;
    *(undefined1 *)((int)__ptr + 0x50) = 4;
    memcpy((void *)((int)__ptr + 0xc),param_2,0x12);
    memcpy((void *)((int)__ptr + 0x1e),param_3,0x11);
    *(int *)((int)__ptr + 0x30) = param_4;
    *(size_t *)((int)__ptr + 0x34) = param_5;
    __dest = calloc(1,param_5);
    *(void **)((int)__ptr + 0x3c) = __dest;
    if (__dest != (void *)0x0) {
      memcpy(__dest,param_7,param_5);
      pthread_mutex_lock((pthread_mutex_t *)(DAT_00024030 + 0x23e94));
      iVar6 = FUN_000210da(param_1,0,0);
      iVar1 = FUN_0002103c(iVar6,0,param_2);
      if (((iVar6 == 0) || (iVar1 == 0)) || (*(short *)(iVar1 + 0x4c) == 0)) {
LAB_00023fe0:
        iVar6 = 0x13;
      }
      else if (*(char *)(iVar1 + 0x37) == '\0') {
        if (param_6 == 0) {
LAB_00023ee4:
          iVar6 = FUN_00021080(iVar1,param_3);
          if ((iVar6 < 0) || ((int)(uint)*(ushort *)(iVar1 + 0x4c) <= iVar6)) goto LAB_00023fe0;
          if (param_4 - 2U < 2) {
            iVar7 = bt_gatt_write_value_async
                              (*(undefined4 *)(iVar1 + 0x1c),
                               *(undefined2 *)(iVar6 * 0x48 + *(int *)(iVar1 + 0x48) + 0x2c),0,
                               param_7,param_5,*(undefined4 *)(iVar7 + DAT_00024034),__ptr);
            if (iVar7 == 0) {
              *(undefined1 *)(iVar1 + 0x37) = 1;
              iVar6 = 0;
            }
            else {
              piVar2 = (int *)__get_errno_ptr();
              __errnum = *piVar2;
              pcVar3 = strerror(__errnum);
              uVar4 = 0xc00;
              iVar6 = DAT_00024038 + 0x23f44;
              iVar7 = DAT_0002403c + 0x23f4c;
              iVar1 = DAT_00024040 + 0x23f4e;
LAB_00023fb0:
              extended_alog(iVar7,uVar4,6,iVar1,iVar6,__errnum,pcVar3);
              iVar6 = *piVar2;
            }
          }
          else if (param_4 == 1) {
            piVar2 = calloc(1,0xc);
            if (piVar2 != (int *)0x0) {
              *piVar2 = DAT_00024044 + 0x23f6e;
              piVar2[1] = (int)__ptr;
              iVar7 = bt_gatt_write_value_noresp
                                (*(undefined4 *)(iVar1 + 0x1c),
                                 *(undefined2 *)(iVar6 * 0x48 + *(int *)(iVar1 + 0x48) + 0x2c),0,
                                 param_7,param_5);
              if (iVar7 != 0) {
                piVar2 = (int *)__get_errno_ptr();
                __errnum = *piVar2;
                pcVar3 = strerror(__errnum);
                uVar4 = 0xc12;
                iVar6 = DAT_00024048 + 0x23fa8;
                iVar7 = DAT_0002404c + 0x23fb0;
                iVar1 = DAT_00024050 + 0x23fb2;
                goto LAB_00023fb0;
              }
              iVar7 = btjobq_add_job_ext(piVar2,DAT_00024054 + 0x23fe6);
              if (iVar7 != -1) {
                iVar6 = 0;
                goto LAB_00023fea;
              }
              free(piVar2);
            }
            iVar6 = 0xc;
          }
          else {
            iVar6 = 0x30;
          }
        }
        else {
          local_2d = *(char *)(iVar1 + 0x37);
          iVar6 = FUN_00022820(__ptr,iVar6,&local_2d);
          if (iVar6 == 0) {
            if (local_2d != '\0') goto LAB_00023ee4;
            *(undefined1 *)(iVar1 + 0x37) = 1;
          }
        }
      }
      else {
        iVar6 = 0;
        FUN_00022284(iVar1,__ptr);
      }
LAB_00023fea:
      pthread_mutex_unlock((pthread_mutex_t *)(DAT_00024058 + 0x2400c));
      if (iVar6 != 0) {
        free(*(void **)((int)__ptr + 0x3c));
        free(__ptr);
      }
      goto LAB_00024012;
    }
    free(__ptr);
  }
  iVar6 = 0xc;
LAB_00024012:
  if (local_2c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar6);
  }
  return;
}


/* ==== btgattc_write_descriptor @ 0002405c size=742 ==== */

void btgattc_write_descriptor
               (undefined4 param_1,void *param_2,void *param_3,void *param_4,int param_5,
               size_t param_6,int param_7,void *param_8)

{
  void *__ptr;
  void *__dest;
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  char *pcVar6;
  undefined4 uVar7;
  int iVar8;
  int *piVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  char local_2d;
  int local_2c;
  
  uVar12 = 1 - (int)param_2;
  if ((void *)0x1 < param_2) {
    uVar12 = 0;
  }
  if (param_3 == (void *)0x0) {
    uVar12 = uVar12 | 1;
  }
  iVar8 = DAT_00024344 + 0x24092;
  piVar9 = *(int **)(iVar8 + DAT_00024348);
  local_2c = *piVar9;
  if ((uVar12 != 0) || (param_4 == (void *)0x0)) {
    iVar10 = 0x16;
    goto LAB_0002432c;
  }
  __ptr = calloc(1,0x54);
  if (__ptr != (void *)0x0) {
    *(undefined4 *)((int)__ptr + 8) = param_1;
    *(undefined1 *)((int)__ptr + 0x50) = 5;
    memcpy((void *)((int)__ptr + 0xc),param_2,0x12);
    memcpy((void *)((int)__ptr + 0x1e),param_3,0x11);
    memcpy((void *)((int)__ptr + 0x2f),param_4,0x10);
    *(int *)((int)__ptr + 0x40) = param_5;
    *(size_t *)((int)__ptr + 0x44) = param_6;
    __dest = calloc(1,param_6);
    *(void **)((int)__ptr + 0x4c) = __dest;
    if (__dest != (void *)0x0) {
      memcpy(__dest,param_8,param_6);
      pthread_mutex_lock((pthread_mutex_t *)(DAT_0002434c + 0x24132));
      iVar1 = FUN_000210da(param_1,0,0);
      iVar2 = FUN_0002103c(iVar1,0,param_2);
      if (((iVar1 == 0) || (iVar2 == 0)) || (*(short *)(iVar2 + 0x4c) == 0)) goto LAB_000242fc;
      if (*(char *)(iVar2 + 0x37) == '\0') {
        if (param_7 == 0) {
LAB_00024176:
          iVar3 = FUN_00021080(iVar2,param_3);
          if ((-1 < iVar3) && (iVar3 < (int)(uint)*(ushort *)(iVar2 + 0x4c))) {
            iVar10 = 0;
            iVar3 = iVar3 * 0x48;
            for (uVar12 = 0; iVar11 = *(int *)(iVar2 + 0x48),
                (int)uVar12 < (int)(uint)*(ushort *)(iVar11 + iVar10 + 0x44); uVar12 = uVar12 + 1) {
              iVar10 = iVar10 + 0x48;
              iVar4 = memcmp((void *)((int)__ptr + 0x2f),
                             (void *)(uVar12 * 0x3a + *(int *)(iVar11 + iVar3 + 0x40) + 0x2a),0x10);
              if (iVar4 == 0) break;
            }
            if (uVar12 != *(ushort *)(iVar11 + iVar3 + 0x44)) {
              if (param_7 != 0) {
                local_2d = '\0';
                iVar10 = FUN_00022820(__ptr,iVar1,&local_2d);
                if (iVar10 != 0) goto LAB_00024306;
                if (local_2d == '\0') goto LAB_00024208;
              }
              if (param_5 - 2U < 2) {
                iVar8 = bt_gatt_write_value_async
                                  (*(undefined4 *)(iVar2 + 0x1c),
                                   *(undefined2 *)
                                    (uVar12 * 0x3a + *(int *)(iVar3 + *(int *)(iVar2 + 0x48) + 0x40)
                                    + 0x28),0,param_8,param_6,*(undefined4 *)(iVar8 + DAT_00024350),
                                   __ptr);
                if (iVar8 == 0) {
                  *(undefined1 *)(iVar2 + 0x37) = 1;
                  iVar10 = 0;
                }
                else {
                  piVar5 = (int *)__get_errno_ptr();
                  iVar2 = *piVar5;
                  pcVar6 = strerror(iVar2);
                  uVar7 = 0xca0;
                  iVar10 = DAT_00024354 + 0x24262;
                  iVar8 = DAT_00024358 + 0x2426a;
                  iVar1 = DAT_0002435c + 0x2426c;
LAB_000242d2:
                  extended_alog(iVar8,uVar7,6,iVar1,iVar10,iVar2,pcVar6);
                  iVar10 = *piVar5;
                }
              }
              else {
                iVar10 = 0x30;
                if (param_5 == 1) {
                  piVar5 = calloc(1,0xc);
                  if (piVar5 != (int *)0x0) {
                    *piVar5 = DAT_00024360 + 0x2428a;
                    piVar5[1] = (int)__ptr;
                    iVar8 = bt_gatt_write_value_noresp
                                      (*(undefined4 *)(iVar2 + 0x1c),
                                       *(undefined2 *)
                                        (uVar12 * 0x3a +
                                         *(int *)(iVar3 + *(int *)(iVar2 + 0x48) + 0x40) + 0x28),0,
                                       param_8,param_6);
                    if (iVar8 != 0) {
                      piVar5 = (int *)__get_errno_ptr();
                      iVar2 = *piVar5;
                      pcVar6 = strerror(iVar2);
                      uVar7 = 0xcb3;
                      iVar10 = DAT_00024364 + 0x242ca;
                      iVar8 = DAT_00024368 + 0x242d2;
                      iVar1 = DAT_0002436c + 0x242d4;
                      goto LAB_000242d2;
                    }
                    iVar8 = btjobq_add_job_ext(piVar5,DAT_00024370 + 0x24306);
                    if (iVar8 != -1) goto LAB_00024304;
                    free(piVar5);
                  }
                  iVar10 = 0xc;
                }
              }
              goto LAB_00024306;
            }
          }
LAB_000242fc:
          iVar10 = 0x13;
        }
        else {
          local_2d = *(char *)(iVar2 + 0x37);
          iVar10 = FUN_00022820(__ptr,iVar1,&local_2d);
          if (iVar10 == 0) {
            if (local_2d != '\0') goto LAB_00024176;
LAB_00024208:
            *(undefined1 *)(iVar2 + 0x37) = 1;
          }
        }
      }
      else {
        FUN_00022284(iVar2,__ptr);
LAB_00024304:
        iVar10 = 0;
      }
LAB_00024306:
      pthread_mutex_unlock((pthread_mutex_t *)(DAT_00024374 + 0x2432a));
      if (iVar10 != 0) {
        free(*(void **)((int)__ptr + 0x4c));
        free(__ptr);
      }
      goto LAB_0002432c;
    }
    free(__ptr);
  }
  iVar10 = 0xc;
LAB_0002432c:
  if (local_2c != *piVar9) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar10);
  }
  return;
}


/* ==== btgattc_execute_write @ 00024378 size=130 ==== */

int btgattc_execute_write(undefined4 param_1,undefined4 param_2)

{
  void *__ptr;
  int iVar1;
  int *__ptr_00;
  int iVar2;
  
  __ptr = calloc(1,0x54);
  if (__ptr == (void *)0x0) {
    return 0xc;
  }
  *(undefined4 *)((int)__ptr + 0xc) = param_2;
  iVar2 = DAT_000243fc;
  *(undefined4 *)((int)__ptr + 8) = param_1;
  *(undefined1 *)((int)__ptr + 0x50) = 0xe;
  pthread_mutex_lock((pthread_mutex_t *)(iVar2 + 0x243b8));
  iVar1 = FUN_000210da(param_1,0,0);
  if (iVar1 == 0) {
    iVar2 = 0x13;
  }
  else {
    __ptr_00 = calloc(1,0xc);
    iVar1 = DAT_00024400;
    if (__ptr_00 != (int *)0x0) {
      __ptr_00[1] = (int)__ptr;
      *__ptr_00 = iVar1 + 0x243c6;
      iVar2 = btjobq_add_job_ext(__ptr_00,iVar2 + 0x243c0);
      if (iVar2 != -1) {
        iVar2 = 0;
        goto LAB_000243e0;
      }
      free(__ptr_00);
    }
    iVar2 = 0xc;
  }
LAB_000243e0:
  pthread_mutex_unlock((pthread_mutex_t *)((int)&DAT_00024400 + DAT_00024404 + 2));
  if (iVar2 != 0) {
    free(__ptr);
  }
  return iVar2;
}


/* ==== btgattc_read_characteristic @ 00024408 size=342 ==== */

void btgattc_read_characteristic(undefined4 param_1,void *param_2,void *param_3,int param_4)

{
  void *__ptr;
  int iVar1;
  int iVar2;
  int *piVar3;
  char *pcVar4;
  int *piVar5;
  char local_25;
  int local_24;
  
  piVar5 = *(int **)(DAT_00024560 + 0x2441e + DAT_00024564);
  local_24 = *piVar5;
  if (param_2 == (void *)0x0) {
    iVar1 = 0x16;
    goto LAB_00024548;
  }
  __ptr = calloc(1,0x54);
  if (__ptr == (void *)0x0) {
    iVar1 = 0xc;
    goto LAB_00024548;
  }
  *(undefined4 *)((int)__ptr + 8) = param_1;
  *(undefined1 *)((int)__ptr + 0x50) = 10;
  memcpy((void *)((int)__ptr + 0xc),param_2,0x12);
  memcpy((void *)((int)__ptr + 0x1e),param_3,0x11);
  iVar1 = DAT_00024568;
  *(int *)((int)__ptr + 0x30) = param_4;
  pthread_mutex_lock((pthread_mutex_t *)(iVar1 + 0x24480));
  iVar1 = FUN_000210da(param_1,0,0);
  iVar2 = FUN_0002103c(iVar1,0,param_2);
  if (((iVar1 == 0) || (iVar2 == 0)) || (*(short *)(iVar2 + 0x4c) == 0)) {
LAB_0002452c:
    iVar1 = 0x13;
  }
  else if (*(char *)(iVar2 + 0x37) == '\0') {
    if (param_4 == 0) {
LAB_000244c6:
      iVar1 = FUN_00021080(iVar2,param_3);
      if ((iVar1 < 0) || ((int)(uint)*(ushort *)(iVar2 + 0x4c) <= iVar1)) goto LAB_0002452c;
      iVar1 = bt_gatt_read_value_async
                        (*(undefined4 *)(iVar2 + 0x1c),
                         *(undefined2 *)(iVar1 * 0x48 + *(int *)(iVar2 + 0x48) + 0x2c),0,
                         DAT_0002456c + 0x244ea,__ptr);
      if (iVar1 == 0) {
        *(undefined1 *)(iVar2 + 0x37) = 1;
        iVar1 = 0;
      }
      else {
        piVar3 = (int *)__get_errno_ptr();
        iVar1 = *piVar3;
        pcVar4 = strerror(iVar1);
        extended_alog(DAT_00024574 + 0x2451a,0xd51,6,DAT_00024578 + 0x2451c,DAT_00024570 + 0x24512,
                      iVar1,pcVar4);
        iVar1 = *piVar3;
      }
    }
    else {
      local_25 = *(char *)(iVar2 + 0x37);
      iVar1 = FUN_00022820(__ptr,iVar1,&local_25);
      if (iVar1 == 0) {
        if (local_25 != '\0') goto LAB_000244c6;
        *(undefined1 *)(iVar2 + 0x37) = 1;
      }
    }
  }
  else {
    iVar1 = 0;
    FUN_00022284(iVar2,__ptr);
  }
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_0002457c + 0x24550));
  if (iVar1 != 0) {
    free(__ptr);
  }
LAB_00024548:
  if (local_24 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== btgattc_read_descriptor @ 00024580 size=416 ==== */

void btgattc_read_descriptor
               (undefined4 param_1,void *param_2,void *param_3,void *param_4,int param_5)

{
  ushort uVar1;
  void *__ptr;
  int iVar2;
  int iVar3;
  int *piVar4;
  char *pcVar5;
  int iVar6;
  int *piVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  char local_2d;
  int local_2c;
  
  piVar7 = *(int **)(DAT_00024720 + 0x24596 + DAT_00024724);
  local_2c = *piVar7;
  if (param_2 == (void *)0x0) {
    iVar2 = 0x16;
    goto LAB_0002470a;
  }
  __ptr = calloc(1,0x54);
  if (__ptr == (void *)0x0) {
    iVar2 = 0xc;
    goto LAB_0002470a;
  }
  *(undefined4 *)((int)__ptr + 8) = param_1;
  *(undefined1 *)((int)__ptr + 0x50) = 0xb;
  memcpy((void *)((int)__ptr + 0xc),param_2,0x12);
  memcpy((void *)((int)__ptr + 0x1e),param_3,0x11);
  memcpy((void *)((int)__ptr + 0x2f),param_4,0x10);
  iVar2 = DAT_00024728;
  *(int *)((int)__ptr + 0x40) = param_5;
  pthread_mutex_lock((pthread_mutex_t *)(iVar2 + 0x2460a));
  iVar2 = FUN_000210da(param_1,0,0);
  iVar3 = FUN_0002103c(iVar2,0,param_2);
  if (((iVar2 == 0) || (iVar3 == 0)) || (*(short *)(iVar3 + 0x4c) == 0)) goto LAB_000246ee;
  if (*(char *)(iVar3 + 0x37) == '\0') {
    if (param_5 == 0) {
LAB_00024650:
      iVar2 = FUN_00021080(iVar3,param_3);
      if ((-1 < iVar2) && (iVar2 < (int)(uint)*(ushort *)(iVar3 + 0x4c))) {
        iVar9 = 0;
        uVar8 = 0;
        while( true ) {
          iVar10 = *(int *)(iVar3 + 0x48) + iVar2 * 0x48;
          uVar1 = *(ushort *)(iVar10 + 0x44);
          if ((int)(uint)uVar1 <= (int)uVar8) break;
          iVar6 = *(int *)(iVar10 + 0x40) + iVar9;
          iVar9 = iVar9 + 0x3a;
          iVar6 = memcmp((void *)((int)__ptr + 0x2f),(void *)(iVar6 + 0x2a),0x10);
          if (iVar6 == 0) break;
          uVar8 = uVar8 + 1;
        }
        if (uVar8 != uVar1) {
          iVar2 = bt_gatt_read_value_async
                            (*(undefined4 *)(iVar3 + 0x1c),
                             *(undefined2 *)(uVar8 * 0x3a + *(int *)(iVar10 + 0x40) + 0x28),0,
                             DAT_0002472c + 0x246ac,__ptr);
          if (iVar2 == 0) {
            *(undefined1 *)(iVar3 + 0x37) = 1;
            iVar2 = 0;
          }
          else {
            piVar4 = (int *)__get_errno_ptr();
            iVar2 = *piVar4;
            pcVar5 = strerror(iVar2);
            extended_alog(DAT_00024734 + 0x246dc,0xdb5,6,DAT_00024738 + 0x246de,
                          DAT_00024730 + 0x246d4,iVar2,pcVar5);
            iVar2 = *piVar4;
          }
          goto LAB_000246f0;
        }
      }
LAB_000246ee:
      iVar2 = 0x13;
    }
    else {
      local_2d = *(char *)(iVar3 + 0x37);
      iVar2 = FUN_00022820(__ptr,iVar2,&local_2d);
      if (iVar2 == 0) {
        if (local_2d != '\0') goto LAB_00024650;
        *(undefined1 *)(iVar3 + 0x37) = 1;
      }
    }
  }
  else {
    iVar2 = 0;
    FUN_00022284(iVar3,__ptr);
  }
LAB_000246f0:
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_0002473c + 0x24712));
  if (iVar2 != 0) {
    free(__ptr);
  }
LAB_0002470a:
  if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar2);
  }
  return;
}


/* ==== btgattc_reg_for_notifications @ 00024740 size=250 ==== */

void btgattc_reg_for_notifications(undefined4 param_1,int param_2,void *param_3,void *param_4)

{
  int iVar1;
  int iVar2;
  void *__ptr;
  int *__ptr_00;
  int iVar3;
  int *piVar4;
  uint uVar5;
  undefined4 uVar6;
  undefined1 auStack_38 [20];
  int local_24;
  
  iVar3 = DAT_00024844;
  uVar5 = 1 - (int)param_3;
  if ((void *)0x1 < param_3) {
    uVar5 = 0;
  }
  if (param_4 == (void *)0x0) {
    uVar5 = uVar5 | 1;
  }
  piVar4 = *(int **)(DAT_0002483c + 0x2475a + DAT_00024840);
  local_24 = *piVar4;
  if ((uVar5 != 0) || (param_2 == 0)) {
    uVar6 = 0x16;
    goto LAB_00024824;
  }
  bdaddr_to_str(param_2,auStack_38);
  pthread_mutex_lock((pthread_mutex_t *)(iVar3 + 0x2479c));
  iVar1 = FUN_000210da(0,auStack_38,0);
  iVar2 = FUN_0002103c(iVar1,0,param_3);
  if ((((iVar1 == 0) || (iVar2 == 0)) || (*(ushort *)(iVar2 + 0x4c) == 0)) ||
     (*(ushort *)(iVar2 + 0x4c) <= (ushort)*(byte *)((int)param_4 + 0x10))) {
    uVar6 = 0x13;
  }
  else {
    __ptr = calloc(1,0x54);
    if (__ptr != (void *)0x0) {
      *(undefined4 *)((int)__ptr + 8) = *(undefined4 *)(iVar1 + 0x24);
      *(undefined1 *)((int)__ptr + 0x50) = 6;
      memcpy((void *)((int)__ptr + 0xc),param_3,0x12);
      memcpy((void *)((int)__ptr + 0x1e),param_4,0x11);
      __ptr_00 = calloc(1,0xc);
      iVar1 = DAT_00024848;
      if (__ptr_00 != (int *)0x0) {
        __ptr_00[1] = (int)__ptr;
        *__ptr_00 = iVar1 + 0x247fa;
        iVar3 = btjobq_add_job_ext(__ptr_00,iVar3 + 0x247a4);
        uVar6 = 0;
        if (iVar3 != -1) goto LAB_00024816;
        free(__ptr_00);
      }
      free(__ptr);
    }
    uVar6 = 0xc;
  }
LAB_00024816:
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_0002484c + 0x24838));
LAB_00024824:
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar6);
  }
  return;
}


/* ==== btgattc_dereg_for_notifications @ 00024850 size=200 ==== */

undefined4
btgattc_dereg_for_notifications(undefined4 param_1,int param_2,void *param_3,void *param_4)

{
  int iVar1;
  int iVar2;
  void *__ptr;
  int *__ptr_00;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  
  iVar3 = DAT_00024918;
  uVar4 = 1 - (int)param_3;
  if ((void *)0x1 < param_3) {
    uVar4 = 0;
  }
  if (param_4 == (void *)0x0) {
    uVar4 = uVar4 | 1;
  }
  if ((uVar4 != 0) || (param_2 == 0)) {
    return 0x16;
  }
  pthread_mutex_lock((pthread_mutex_t *)(DAT_00024918 + 0x24894));
  iVar1 = FUN_000210da(0,0,param_2);
  iVar2 = FUN_0002103c(iVar1,0,param_3);
  if (((iVar1 == 0) || (iVar2 == 0)) || (*(short *)(iVar2 + 0x4c) == 0)) {
    uVar5 = 0x13;
  }
  else {
    __ptr = calloc(1,0x54);
    if (__ptr != (void *)0x0) {
      *(undefined4 *)((int)__ptr + 8) = *(undefined4 *)(iVar1 + 0x24);
      *(undefined1 *)((int)__ptr + 0x50) = 7;
      memcpy((void *)((int)__ptr + 0xc),param_3,0x12);
      memcpy((void *)((int)__ptr + 0x1e),param_4,0x11);
      __ptr_00 = calloc(1,0xc);
      iVar1 = DAT_0002491c;
      if (__ptr_00 != (int *)0x0) {
        __ptr_00[1] = (int)__ptr;
        *__ptr_00 = iVar1 + 0x248e8;
        iVar3 = btjobq_add_job_ext(__ptr_00,iVar3 + 0x2489c);
        uVar5 = 0;
        if (iVar3 != -1) goto LAB_00024904;
        free(__ptr_00);
      }
      free(__ptr);
    }
    uVar5 = 0xc;
  }
LAB_00024904:
  pthread_mutex_unlock((pthread_mutex_t *)(btgattc_refresh + DAT_00024920 + 2));
  return uVar5;
}


/* ==== btgattc_refresh @ 00024924 size=88 ==== */

void btgattc_refresh(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined1 auStack_28 [20];
  int local_14;
  
  uVar5 = 0x16;
  piVar4 = *(int **)(DAT_0002497c + 0x24930 + DAT_00024980);
  local_14 = *piVar4;
  if (param_2 != 0) {
    bdaddr_to_str(param_2,auStack_28);
    iVar1 = bt_rdev_get_device(auStack_28);
    if (iVar1 == 0) {
      puVar2 = (undefined4 *)__get_errno_ptr();
      uVar5 = *puVar2;
    }
    else {
      iVar3 = bt_rdev_clear_gatt_cache();
      if (iVar3 == -1) {
        puVar2 = (undefined4 *)__get_errno_ptr();
        uVar5 = *puVar2;
      }
      else {
        uVar5 = 0;
      }
      bt_rdev_free(iVar1);
    }
  }
  if (local_14 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar5);
  }
  return;
}


/* ==== btgattc_get_device_type @ 00024984 size=136 ==== */

void btgattc_get_device_type(int param_1)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  char *pcVar4;
  int *piVar5;
  int iVar6;
  undefined4 uVar7;
  undefined1 auStack_28 [20];
  int local_14;
  
  piVar5 = *(int **)(DAT_00024a0c + 0x24990 + DAT_00024a10);
  local_14 = *piVar5;
  uVar7 = 0;
  if (param_1 == 0) goto LAB_000249fc;
  bdaddr_to_str(param_1,auStack_28);
  iVar1 = bt_rdev_get_device(auStack_28);
  if (iVar1 == 0) {
LAB_000249f2:
    uVar7 = 1;
  }
  else {
    uVar2 = bt_rdev_get_type();
    if (uVar2 == 0xffffffff) {
      piVar3 = (int *)__get_errno_ptr();
      iVar6 = *piVar3;
      pcVar4 = strerror(iVar6);
      extended_alog(DAT_00024a18 + 0x249d4,0xe7b,3,DAT_00024a1c + 0x249d6,DAT_00024a14 + 0x249cc,
                    iVar6,pcVar4);
      goto LAB_000249f2;
    }
    if (uVar2 < 2) {
      uVar7 = 2;
    }
    else {
      uVar7 = 1;
    }
    iVar6 = bt_rdev_is_dual_mode(iVar1);
    if (iVar6 - 1U < 2) {
      uVar7 = 3;
    }
  }
  bt_rdev_free(iVar1);
LAB_000249fc:
  if (local_14 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar7);
  }
  return;
}


/* ==== btgattc_read_remote_rssi @ 00024a20 size=140 ==== */

undefined4 btgattc_read_remote_rssi(undefined4 param_1,int param_2)

{
  int iVar1;
  void *__ptr;
  int *__ptr_00;
  int iVar2;
  pthread_mutex_t *__mutex;
  
  iVar2 = DAT_00024aac;
  if (param_2 != 0) {
    __mutex = (pthread_mutex_t *)(DAT_00024aac + 0x24a4e);
    pthread_mutex_lock(__mutex);
    iVar1 = FUN_00020ff8(param_1);
    pthread_mutex_unlock(__mutex);
    if (iVar1 != 0) {
      __ptr = calloc(1,0x54);
      if (__ptr != (void *)0x0) {
        *(undefined1 *)((int)__ptr + 0x50) = 9;
        bdaddr_to_str(param_2,(int)__ptr + 0x10);
        *(undefined4 *)((int)__ptr + 0xc) = param_1;
        __ptr_00 = calloc(1,0xc);
        iVar1 = DAT_00024ab0;
        if (__ptr_00 != (int *)0x0) {
          __ptr_00[1] = (int)__ptr;
          *__ptr_00 = iVar1 + 0x24a84;
          iVar2 = btjobq_add_job_ext(__ptr_00,iVar2 + 0x24a56);
          if (iVar2 != -1) {
            return 0;
          }
          free(__ptr_00);
        }
        free(__ptr);
      }
      return 0xc;
    }
  }
  return 0x16;
}


/* ==== btgattc_init @ 00024ab4 size=104 ==== */

undefined4 btgattc_init(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  
  iVar2 = DAT_00024b20;
  iVar1 = DAT_00024b1c;
  puVar4 = (undefined4 *)(DAT_00024b1c + 0x24ac2);
  listdl_init(DAT_00024b1c + 0x24ac6);
  listdl_init(iVar1 + 0x24ace);
  listdl_init(iVar1 + 0x24ad6);
  pthread_mutex_init((pthread_mutex_t *)(iVar1 + 0x24ade),(pthread_mutexattr_t *)0x0);
  iVar3 = DAT_00024b24;
  *(undefined1 *)(iVar1 + 0x24af2) = 0;
  *(int *)(iVar1 + 0x24aee) = iVar3 + 0x24af0;
  btjobq_register(iVar1 + 0x24ae6);
  iVar1 = DAT_00024b28;
  *puVar4 = 1;
  _bt_gatt_init(iVar1 + 0x24b00,0x900);
  _bt_le_init(*(undefined4 *)(iVar2 + 0x24ace + DAT_00024b2c),0x10001);
  bt_le_set_scan_params(0x12,0x12,1);
  return 0;
}


/* ==== btgattc_deinit @ 00024b30 size=156 ==== */

undefined4 btgattc_deinit(void)

{
  void *pvVar1;
  void *pvVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  void *pvVar6;
  
  iVar4 = DAT_00024bcc + 0x24b44;
  btjobq_unregister(DAT_00024bcc + 0x24b5c);
  bt_gatt_deinit();
  bt_le_deinit();
  pvVar1 = (void *)listdl_begin(iVar4);
  pvVar2 = (void *)listdl_end(iVar4);
  while (pvVar1 != pvVar2) {
    pvVar6 = *(void **)((int)pvVar1 + 4);
    listdl_node_unlist(pvVar1);
    free(pvVar1);
    pvVar1 = pvVar6;
  }
  iVar4 = DAT_00024bd0 + 0x24b78;
  pvVar1 = (void *)listdl_begin(iVar4);
  pvVar2 = (void *)listdl_end(iVar4);
  while (iVar4 = DAT_00024bd4, pvVar1 != pvVar2) {
    pvVar6 = *(void **)((int)pvVar1 + 4);
    listdl_node_unlist(pvVar1);
    free(pvVar1);
    pvVar1 = pvVar6;
  }
  iVar5 = DAT_00024bd4 + 0x24bc2;
  while (iVar3 = listdl_is_empty(iVar5), iVar3 == 0) {
    pvVar1 = (void *)listdl_pop_first(iVar5);
    free(pvVar1);
  }
  FUN_00024bd8[iVar4 + 6] = (code)0x0;
  pthread_mutex_destroy((pthread_mutex_t *)(iVar4 + 0x24bca));
  return 0;
}


/* ==== FUN_00024bd8 @ 00024bd8 size=26 ==== */

void FUN_00024bd8(int param_1)

{
  if (param_1 == 0) {
    return;
  }
  if (*(void **)(param_1 + 4) != (void *)0x0) {
    free(*(void **)(param_1 + 4));
  }
  (*(code *)PTR_free_0003748c)(param_1);
  return;
}


/* ==== FUN_00024bf2 @ 00024bf2 size=44 ==== */

int FUN_00024bf2(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_00024c20 + 0x24c00;
  iVar1 = listdl_begin(iVar2);
  iVar2 = listdl_end(iVar2);
  while( true ) {
    if (iVar1 == iVar2) {
      return 0;
    }
    if (*(ushort *)(iVar1 + 8) == param_1) break;
    iVar1 = *(int *)(iVar1 + 4);
  }
  return iVar1;
}


/* ==== FUN_00024c24 @ 00024c24 size=104 ==== */

int FUN_00024c24(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = FUN_00024c8c;
  iVar1 = _FUN_00024c8c;
  if (param_1 != 0) {
    iVar4 = listdl_begin(param_1 + 0x24);
    iVar3 = iRam00024c94;
    iVar5 = listdl_end(param_1 + 0x24);
    for (; iVar4 != iVar5; iVar4 = *(int *)(iVar4 + 4)) {
      extended_alog(iVar3 + 0x24c56,0xe1,3,iVar1 + 0x24c4c,iVar2 + 0x24c52,param_2,
                    *(undefined4 *)(iVar4 + 0x10),*(undefined4 *)(iVar4 + 0x14));
      if ((*(int *)(iVar4 + 0x10) <= param_2) && (param_2 <= *(int *)(iVar4 + 0x14))) {
        return iVar4;
      }
    }
  }
  return 0;
}


/* ==== FUN_00024c8c @ 00024c8c size=12 ==== */

int FUN_00024c8c(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  if (param_1 != 0) {
    iVar1 = listdl_begin(param_1 + 0x24);
    iVar2 = listdl_end(param_1 + 0x24);
    for (; iVar1 != iVar2; iVar1 = *(int *)(iVar1 + 4)) {
      if (param_2 == *(int *)(iVar1 + 0x38)) {
        return iVar1;
      }
    }
  }
  return 0;
}


/* ==== FUN_00024c98 @ 00024c98 size=46 ==== */

int FUN_00024c98(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  if (param_1 != 0) {
    iVar1 = listdl_begin(param_1 + 0x24);
    iVar2 = listdl_end(param_1 + 0x24);
    for (; iVar1 != iVar2; iVar1 = *(int *)(iVar1 + 4)) {
      if (param_2 == *(int *)(iVar1 + 0x38)) {
        return iVar1;
      }
    }
  }
  return 0;
}


/* ==== FUN_00024cc6 @ 00024cc6 size=194 ==== */

void FUN_00024cc6(int param_1)

{
  int iVar1;
  void *__ptr;
  undefined4 uVar2;
  int iVar3;
  void *__src;
  short sVar4;
  int iVar5;
  short *psVar6;
  
  if (param_1 == 0) {
    return;
  }
  __src = *(void **)(param_1 + 4);
  if (__src != (void *)0x0) {
    __ptr = malloc(0x34);
    iVar1 = DAT_00024d88;
    uVar2 = 0xc;
    sVar4 = 0;
    if (__ptr != (void *)0x0) {
      listdl_node_init(__ptr,__ptr);
      psVar6 = (short *)(iVar1 + 0x24cfc);
      memcpy((void *)((int)__ptr + 10),__src,0x10);
      *(undefined4 *)((int)__ptr + 0x1c) = 1;
      iVar5 = 0xffff;
      *(undefined4 *)((int)__ptr + 0x20) = 1;
      listdl_init((int)__ptr + 0x24);
      listdl_init((int)__ptr + 0x2c);
      pthread_mutex_lock((pthread_mutex_t *)(iVar1 + 0x24d08));
      do {
        iVar3 = FUN_00024bf2(*psVar6);
        if (iVar3 == 0) {
          sVar4 = *psVar6;
          *(short *)((int)__ptr + 8) = sVar4;
          *psVar6 = sVar4 + 1;
          listdl_push_back(iVar1 + 0x24d00,__ptr);
          uVar2 = 0;
          goto LAB_00024d4a;
        }
        iVar5 = iVar5 + -1;
        *psVar6 = *psVar6 + 1;
      } while (iVar5 != 0);
      uVar2 = 0xc;
      free(__ptr);
      sVar4 = 0;
LAB_00024d4a:
      pthread_mutex_unlock((pthread_mutex_t *)(DAT_00024d8c + 0x24d5c));
    }
    btgatt_server_register_cb(uVar2,sVar4,__src);
    free(*(void **)(param_1 + 4));
  }
  (*(code *)PTR_free_0003748c)(param_1);
  return;
}


/* ==== FUN_00024d90 @ 00024d90 size=188 ==== */

void FUN_00024d90(int param_1)

{
  void *__ptr;
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  if (param_1 == 0) {
    return;
  }
  iVar6 = *(int *)(param_1 + 4);
  if (iVar6 != 0) {
    pthread_mutex_lock((pthread_mutex_t *)(DAT_00024e4c + 0x24db2));
    __ptr = calloc(1,0x44);
    if (__ptr == (void *)0x0) {
      uVar2 = 0xc;
      iVar7 = 0;
    }
    else {
      listdl_init((int)__ptr + 0x3c);
      listdl_node_init(__ptr);
      *(undefined4 *)((int)__ptr + 8) = 1;
      *(undefined4 *)((int)__ptr + 0x38) = 0xffffffff;
      uVar2 = *(undefined4 *)(iVar6 + 0x10);
      uVar3 = *(undefined4 *)(iVar6 + 0x14);
      uVar4 = *(undefined4 *)(iVar6 + 0x18);
      *(undefined4 *)((int)__ptr + 0x18) = *(undefined4 *)(iVar6 + 0xc);
      *(undefined4 *)((int)__ptr + 0x1c) = uVar2;
      *(undefined4 *)((int)__ptr + 0x20) = uVar3;
      *(undefined4 *)((int)__ptr + 0x24) = uVar4;
      uVar2 = *(undefined4 *)(iVar6 + 0x20);
      uVar3 = *(undefined4 *)(iVar6 + 0x24);
      *(undefined4 *)((int)__ptr + 0x28) = *(undefined4 *)(iVar6 + 0x1c);
      *(undefined4 *)((int)__ptr + 0x2c) = uVar2;
      *(undefined4 *)((int)__ptr + 0x30) = uVar3;
      iVar1 = FUN_00024bf2(*(undefined2 *)(iVar6 + 8));
      if (iVar1 == 0) {
        free(__ptr);
        uVar2 = 0x13;
        iVar7 = 0;
      }
      else {
        *(undefined4 *)((int)__ptr + 0xc) = *(undefined4 *)((int)__ptr + 0x30);
        iVar7 = *(int *)(iVar1 + 0x1c);
        iVar5 = iVar7 + *(int *)((int)__ptr + 0x2c);
        *(int *)((int)__ptr + 0x10) = iVar7;
        *(int *)((int)__ptr + 0x14) = iVar5 + -1;
        uVar2 = 0;
        *(int *)(iVar1 + 0x1c) = iVar5;
        listdl_push_back(iVar1 + 0x24,__ptr);
      }
    }
    pthread_mutex_unlock((pthread_mutex_t *)(DAT_00024e50 + 0x24e32));
    btgatt_server_add_service_cb(uVar2,*(undefined2 *)(iVar6 + 8),iVar6 + 0xc,iVar7);
    free(*(void **)(param_1 + 4));
  }
  (*(code *)PTR_free_0003748c)(param_1);
  return;
}


/* ==== FUN_00025906 @ 00025906 size=116 ==== */

int FUN_00025906(int param_1,int param_2,char *param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar3 = DAT_00025984;
  iVar2 = DAT_00025980;
  iVar1 = DAT_0002597c;
  if (param_1 != 0) {
    iVar4 = listdl_begin(param_1 + 0x2c);
    iVar5 = listdl_end(param_1 + 0x2c);
    for (; iVar4 != iVar5; iVar4 = *(int *)(iVar4 + 4)) {
      if (param_3 == (char *)0x0) {
        extended_alog(iVar1 + 0x25936,0x10d,3,iVar2 + 0x2593a,iVar3 + 0x2593c,param_2,
                      *(undefined4 *)(iVar4 + 0x24),param_4);
        if (param_2 == *(int *)(iVar4 + 0x24)) {
          return iVar4;
        }
      }
      else {
        iVar6 = strcmp(param_3,(char *)(iVar4 + 8));
        if (iVar6 == 0) {
          return iVar4;
        }
      }
    }
  }
  return 0;
}


/* ==== service_write_req_cb @ 00025988 size=762 ==== */

void service_write_req_cb
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4,
               undefined1 param_5,undefined1 param_6,undefined4 param_7,undefined2 param_8,
               uint param_9)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  void *pvVar4;
  undefined4 uVar5;
  uint uVar6;
  pthread_mutex_t *__mutex;
  int iVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  undefined4 local_34;
  undefined2 local_30;
  int local_2c;
  
  piVar10 = *(int **)(DAT_00025c84 + 0x259b4 + DAT_00025c88);
  local_2c = *piVar10;
  iVar8 = DAT_00025c8c + 0x259d2;
  iVar9 = DAT_00025c90 + 0x259d4;
  extended_alog(iVar8,0x175,3,iVar9,DAT_00025c94 + 0x259e8,param_1,param_2,param_3,param_4,param_8,
                param_9);
  local_34 = 0;
  local_30 = 0;
  __mutex = (pthread_mutex_t *)(DAT_00025c98 + 0x25a12);
  pthread_mutex_lock(__mutex);
  iVar1 = FUN_00024bf2(param_9 & 0xffff);
  if (iVar1 == 0) {
    pthread_mutex_unlock(__mutex);
    iVar1 = bt_gatt_srv_send_write_rsp(param_1,param_2,param_3,param_4,0xe);
    if (iVar1 != -1) goto LAB_00025c6e;
    piVar2 = (int *)__get_errno_ptr();
    iVar7 = *piVar2;
    pcVar3 = strerror(iVar7);
    uVar5 = 0x184;
    iVar1 = DAT_00025c9c + 0x25a58;
  }
  else {
    iVar7 = FUN_00024c98(iVar1,param_1);
    if (iVar7 == 0) {
      pthread_mutex_unlock(__mutex);
      iVar1 = bt_gatt_srv_send_write_rsp(param_1,param_2,param_3,param_4,0xe);
      if (iVar1 != -1) goto LAB_00025c6e;
      piVar2 = (int *)__get_errno_ptr();
      iVar7 = *piVar2;
      pcVar3 = strerror(iVar7);
      uVar5 = 0x18e;
      iVar1 = DAT_00025ca0 + 0x25a9c;
    }
    else {
      pvVar4 = (void *)FUN_00025906(iVar1,0,param_2);
      if (pvVar4 == (void *)0x0) {
        extended_alog(iVar8,0x19a,3,iVar9,DAT_00025ca4 + 0x25ac2,param_2,param_1);
        pvVar4 = calloc(1,0x28);
        if (pvVar4 == (void *)0x0) {
          pthread_mutex_unlock(__mutex);
          iVar1 = bt_gatt_srv_send_write_rsp(param_1,param_2,param_3,param_4,0xe);
          if (iVar1 != -1) goto LAB_00025c6e;
          piVar2 = (int *)__get_errno_ptr();
          iVar7 = *piVar2;
          pcVar3 = strerror(iVar7);
          uVar5 = 0x1a1;
          iVar1 = DAT_00025ca8 + 0x25b0c;
          goto LAB_00025c14;
        }
        strlcpy((int)pvVar4 + 8,param_2,0x12);
        *(char *)((int)pvVar4 + 0x1a) = (char)param_3;
        str_to_bdaddr(param_2,(int)pvVar4 + 0x1b);
        *(undefined4 *)((int)pvVar4 + 0x24) = param_1;
        listdl_push_back(iVar1 + 0x2c,pvVar4);
      }
      iVar8 = *(int *)(iVar7 + 0x34);
      if (iVar8 == 0) {
        pthread_mutex_unlock((pthread_mutex_t *)(DAT_00025cac + 0x25b54));
        iVar1 = bt_gatt_srv_send_write_rsp(param_1,param_2,param_3,param_4,0xe);
        if (iVar1 != -1) goto LAB_00025c6e;
        piVar2 = (int *)__get_errno_ptr();
        iVar7 = *piVar2;
        pcVar3 = strerror(iVar7);
        uVar5 = 0x1b4;
        iVar1 = DAT_00025cb0 + 0x25b7e;
        iVar8 = DAT_00025cb4 + 0x25b86;
        iVar9 = DAT_00025cb8 + 0x25b88;
      }
      else {
        uVar5 = *(undefined4 *)((int)pvVar4 + 0x24);
        iVar9 = iVar8;
        for (uVar6 = 1; (int)uVar6 < (int)(uint)*(ushort *)(iVar8 + 0x30); uVar6 = uVar6 + 1) {
          if ((*(int *)(iVar9 + 0x94) == 2) && (*(ushort *)(iVar9 + 0x9e) == param_4)) {
            iVar9 = (uint)*(ushort *)(iVar9 + 0x90) + *(int *)(iVar7 + 0x10);
            goto LAB_00025bce;
          }
          if (param_4 == *(ushort *)(iVar9 + 0x90)) {
            iVar9 = param_4 + *(int *)(iVar7 + 0x10);
            goto LAB_00025bce;
          }
          iVar9 = iVar9 + 0x68;
        }
        iVar9 = 0;
LAB_00025bce:
        if (uVar6 != *(ushort *)(iVar8 + 0x30)) {
          memcpy(&local_34,(void *)((int)pvVar4 + 0x1b),6);
          uVar6 = *(uint *)(iVar1 + 0x20);
          iVar8 = uVar6 + 1;
          *(int *)(iVar1 + 0x20) = iVar8;
          if (0x7ff < iVar8) {
            *(undefined4 *)(iVar1 + 0x20) = 0;
          }
          pthread_mutex_unlock((pthread_mutex_t *)(DAT_00025ccc + 0x25c56));
          btgatt_server_request_write_cb
                    (uVar5,(uVar6 & 0x7ff) << 1 | 1 | param_9 << 0x10,&local_34,iVar9,param_5,
                     param_8,param_6,0,param_7);
          goto LAB_00025c6e;
        }
        pthread_mutex_unlock((pthread_mutex_t *)(DAT_00025cbc + 0x25be4));
        iVar1 = bt_gatt_srv_send_write_rsp(param_1,param_2,param_3,param_4,10);
        if (iVar1 != -1) goto LAB_00025c6e;
        piVar2 = (int *)__get_errno_ptr();
        iVar7 = *piVar2;
        pcVar3 = strerror(iVar7);
        uVar5 = 0x1ce;
        iVar1 = DAT_00025cc0 + 0x25c0c;
        iVar8 = DAT_00025cc4 + 0x25c14;
        iVar9 = DAT_00025cc8 + 0x25c16;
      }
    }
  }
LAB_00025c14:
  extended_alog(iVar8,uVar5,6,iVar9,iVar1,iVar7,pcVar3);
LAB_00025c6e:
  if (local_2c != *piVar10) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== service_read_req_cb @ 00025cd0 size=694 ==== */

void service_read_req_cb(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4,
                        undefined2 param_5,ushort param_6,uint param_7)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  void *pvVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  uint uVar8;
  pthread_mutex_t *__mutex;
  int iVar9;
  int *piVar10;
  int iVar11;
  undefined4 local_34;
  undefined2 local_30;
  int local_2c;
  
  piVar10 = *(int **)(DAT_00025f88 + 0x25cf8 + DAT_00025f8c);
  iVar11 = DAT_00025f90 + 0x25d06;
  local_2c = *piVar10;
  iVar5 = DAT_00025f94 + 0x25d10;
  extended_alog(iVar11,0x1e7,3,iVar5,DAT_00025f98 + 0x25d26,param_1,param_2,param_3,param_4,
                (uint)param_6,param_7);
  local_34 = 0;
  local_30 = 0;
  __mutex = (pthread_mutex_t *)(DAT_00025f9c + 0x25d4e);
  pthread_mutex_lock(__mutex);
  iVar1 = FUN_00024bf2(param_7 & 0xffff);
  if (iVar1 == 0) {
    pthread_mutex_unlock(__mutex);
    iVar1 = bt_gatt_srv_send_read_rsp(param_1,param_2,param_3,param_4,0xe,0,0);
    if (iVar1 != -1) goto LAB_00025f72;
    piVar2 = (int *)__get_errno_ptr();
    iVar9 = *piVar2;
    pcVar3 = strerror(iVar9);
    uVar6 = 0x1f6;
    iVar1 = DAT_00025fa0 + 0x25d94;
  }
  else {
    iVar9 = FUN_00024c98(iVar1,param_1);
    if (iVar9 == 0) {
      pthread_mutex_unlock(__mutex);
      iVar1 = bt_gatt_srv_send_read_rsp(param_1,param_2,param_3,param_4,0xe,0,0);
      if (iVar1 != -1) goto LAB_00025f72;
      piVar2 = (int *)__get_errno_ptr();
      iVar9 = *piVar2;
      pcVar3 = strerror(iVar9);
      uVar6 = 0x200;
      iVar1 = DAT_00025fa4 + 0x25dde;
    }
    else {
      pvVar4 = (void *)FUN_00025906(iVar1,0,param_2);
      if (pvVar4 == (void *)0x0) {
        extended_alog(iVar11,0x20c,3,iVar5,DAT_00025fa8 + 0x25e00,param_2,param_1);
        pvVar4 = calloc(1,0x28);
        if (pvVar4 == (void *)0x0) {
          pthread_mutex_unlock(__mutex);
          iVar1 = bt_gatt_srv_send_write_rsp(param_1,param_2,param_3,param_4,0xe);
          if (iVar1 != -1) goto LAB_00025f72;
          piVar2 = (int *)__get_errno_ptr();
          iVar9 = *piVar2;
          pcVar3 = strerror(iVar9);
          uVar6 = 0x213;
          iVar1 = DAT_00025fac + 0x25e4a;
          goto LAB_00025f0c;
        }
        strlcpy((int)pvVar4 + 8,param_2,0x12);
        *(char *)((int)pvVar4 + 0x1a) = (char)param_3;
        str_to_bdaddr(param_2,(int)pvVar4 + 0x1b);
        *(undefined4 *)((int)pvVar4 + 0x24) = param_1;
        listdl_push_back(iVar1 + 0x2c,pvVar4);
      }
      uVar6 = *(undefined4 *)((int)pvVar4 + 0x24);
      uVar7 = (uint)*(ushort *)(*(int *)(iVar9 + 0x34) + 0x30);
      iVar11 = *(int *)(iVar9 + 0x34);
      for (uVar8 = 1; (int)uVar8 < (int)uVar7; uVar8 = uVar8 + 1) {
        if ((*(int *)(iVar11 + 0x94) == 2) && (*(ushort *)(iVar11 + 0x9e) == param_4)) {
          iVar11 = (uint)*(ushort *)(iVar11 + 0x90) + *(int *)(iVar9 + 0x10);
          goto LAB_00025ec0;
        }
        if (param_4 == *(ushort *)(iVar11 + 0x90)) {
          iVar11 = param_4 + *(int *)(iVar9 + 0x10);
          goto LAB_00025ec0;
        }
        iVar11 = iVar11 + 0x68;
      }
      iVar11 = 0;
LAB_00025ec0:
      if (uVar8 != uVar7) {
        memcpy(&local_34,(void *)((int)pvVar4 + 0x1b),6);
        uVar7 = *(uint *)(iVar1 + 0x20);
        iVar5 = uVar7 + 1;
        *(int *)(iVar1 + 0x20) = iVar5;
        if (0x7ff < iVar5) {
          *(undefined4 *)(iVar1 + 0x20) = 0;
        }
        pthread_mutex_unlock((pthread_mutex_t *)(DAT_00025fc0 + 0x25f4a));
        iVar1 = bt_gatt_srv_get_mtu(param_1,param_2,param_3);
        if (iVar1 == -1) {
          iVar1 = 0x17;
        }
        btgatt_server_request_read_cb
                  (uVar6,(uVar7 & 0x7ff) << 1 | param_7 << 0x10,&local_34,iVar11,param_5,
                   iVar1 + -2 <= (int)(uint)param_6);
        goto LAB_00025f72;
      }
      pthread_mutex_unlock((pthread_mutex_t *)(DAT_00025fb0 + 0x25ed6));
      iVar1 = bt_gatt_srv_send_read_rsp(param_1,param_2,param_3,param_4,10,0,0);
      if (iVar1 != -1) goto LAB_00025f72;
      piVar2 = (int *)__get_errno_ptr();
      iVar9 = *piVar2;
      pcVar3 = strerror(iVar9);
      uVar6 = 0x236;
      iVar1 = DAT_00025fb4 + 0x25f04;
      iVar11 = DAT_00025fb8 + 0x25f0c;
      iVar5 = DAT_00025fbc + 0x25f0e;
    }
  }
LAB_00025f0c:
  extended_alog(iVar11,uVar6,6,iVar5,iVar1,iVar9,pcVar3);
LAB_00025f72:
  if (local_2c != *piVar10) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== service_connected_cb @ 00025fc4 size=278 ==== */

void service_connected_cb(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  pthread_mutex_t *__mutex;
  int iVar4;
  int iVar5;
  int *piVar6;
  uint in_stack_00000008;
  undefined4 uVar7;
  undefined4 uVar8;
  uint uVar9;
  undefined4 local_34;
  undefined2 local_30;
  int local_2c;
  
  piVar6 = *(int **)(DAT_000260dc + 0x25fd8 + DAT_000260e0);
  iVar5 = DAT_000260e4 + 0x25fe6;
  iVar4 = DAT_000260e8 + 0x25fea;
  local_2c = *piVar6;
  __mutex = (pthread_mutex_t *)(DAT_000260ec + 0x26002);
  uVar9 = in_stack_00000008;
  extended_alog(iVar5,0x122,3,iVar4,DAT_000260f0 + 0x26008,param_2,param_3,in_stack_00000008);
  local_34 = 0;
  local_30 = 0;
  pthread_mutex_lock(__mutex);
  iVar1 = FUN_00024bf2(in_stack_00000008 & 0xffff);
  if ((iVar1 == 0) || (iVar2 = FUN_00025906(iVar1,0,param_2), iVar2 != 0)) {
    pthread_mutex_unlock(__mutex);
  }
  else {
    uVar7 = param_2;
    uVar8 = param_1;
    extended_alog(iVar5,0x138,3,iVar4,DAT_000260f4 + 0x26050,param_2,param_1,uVar9);
    pvVar3 = calloc(1,0x28);
    if (pvVar3 == (void *)0x0) {
      pthread_mutex_unlock(__mutex);
      extended_alog(iVar5,0x13e,3,iVar4,DAT_000260f8 + 0x26078,uVar7,uVar8);
    }
    else {
      strlcpy((int)pvVar3 + 8,param_2,0x12);
      *(char *)((int)pvVar3 + 0x1a) = (char)param_3;
      str_to_bdaddr(param_2,&local_34);
      memcpy((void *)((int)pvVar3 + 0x1b),&local_34,6);
      *(undefined4 *)((int)pvVar3 + 0x24) = param_1;
      listdl_push_back(iVar1 + 0x2c,pvVar3);
      pthread_mutex_unlock(__mutex);
      btgatt_server_connection_cb(param_1,in_stack_00000008,1,&local_34);
    }
  }
  if (local_2c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== service_disconnected_cb @ 000260fc size=116 ==== */

void service_disconnected_cb(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  pthread_mutex_t *__mutex;
  
  __mutex = (pthread_mutex_t *)(DAT_00026174 + 0x26124);
  extended_alog(DAT_00026178 + 0x2611c,0x154,3,DAT_0002617c + 0x26122,DAT_00026170 + 0x2610e,param_2
                ,param_3,param_4);
  pthread_mutex_lock(__mutex);
  iVar1 = FUN_00024bf2(param_4 & 0xffff);
  if ((iVar1 == 0) || (iVar1 = FUN_00025906(iVar1,0,param_2), iVar1 == 0)) {
    (*(code *)PTR_pthread_mutex_unlock_00037410)(__mutex);
    return;
  }
  listdl_node_unlist();
  pthread_mutex_unlock(__mutex);
  btgatt_server_connection_cb(*(undefined4 *)(iVar1 + 0x24),param_4,0,iVar1 + 0x1b);
  (*(code *)PTR_free_0003748c)(iVar1);
  return;
}


/* ==== btgatts_service_connected @ 00026180 size=88 ==== */

void btgatts_service_connected(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  undefined4 in_stack_0000000c;
  undefined4 local_1c;
  undefined2 local_18;
  int local_14;
  
  piVar1 = *(int **)(DAT_000261d8 + 0x2618c + DAT_000261dc);
  local_14 = *piVar1;
  if (param_4 == 0) {
    extended_alog(DAT_000261e4 + 0x261a6,0x25c,3,DAT_000261e8 + 0x261aa,DAT_000261e0 + 0x261a2);
  }
  else {
    local_1c = 0;
    local_18 = 0;
    str_to_bdaddr(param_1,&local_1c);
    btgatt_server_connection_cb(0,in_stack_0000000c,0,&local_1c);
  }
  if (local_14 != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== btgatts_service_disconnected @ 000261ec size=26 ==== */

void btgatts_service_disconnected(void)

{
  int iStack00000000;
  
  iStack00000000 = DAT_00026204 + 0x261fa;
  extended_alog(DAT_00026208 + 0x261fe,0x26c,3,DAT_0002620c + 0x26202);
  return;
}


/* ==== btgatts_send_indication @ 00026210 size=260 ==== */

void btgatts_send_indication
               (undefined2 param_1,int param_2,undefined4 param_3,undefined2 param_4,int param_5,
               undefined4 param_6)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  void *__ptr;
  undefined4 *puVar5;
  pthread_mutex_t *__mutex;
  int *piVar6;
  uint uVar7;
  undefined4 uVar8;
  undefined1 auStack_40 [20];
  int local_2c;
  
  piVar6 = *(int **)(DAT_00026314 + 0x2622a + DAT_00026318);
  __mutex = (pthread_mutex_t *)(DAT_0002631c + 0x2623e);
  local_2c = *piVar6;
  pthread_mutex_lock(__mutex);
  iVar2 = FUN_00024bf2(param_1);
  if (((iVar2 == 0) || (iVar3 = FUN_00024c24(iVar2,param_2), iVar3 == 0)) ||
     (iVar2 = FUN_00025906(iVar2,param_3,0), iVar2 == 0)) {
    pthread_mutex_unlock(__mutex);
    uVar4 = 0x13;
    goto LAB_00026300;
  }
  uVar8 = *(undefined4 *)(iVar3 + 0x38);
  strlcpy(auStack_40,iVar2 + 8,0x12);
  uVar1 = *(undefined1 *)(iVar2 + 0x1a);
  uVar7 = param_2 + (1U - *(int *)(iVar3 + 0x10) & 0xffff) & 0xffff;
  pthread_mutex_unlock(__mutex);
  if (param_5 == 0) {
    iVar2 = bt_gatt_srv_send_notification_async(uVar8,auStack_40,uVar1,uVar7,param_6,param_4,0,0);
    uVar4 = 0;
    if (iVar2 == 0) goto LAB_00026300;
  }
  else {
    __ptr = calloc(1,0x2c);
    uVar4 = 0xc;
    if (__ptr == (void *)0x0) goto LAB_00026300;
    *(undefined1 *)((int)__ptr + 0x28) = 9;
    *(undefined2 *)((int)__ptr + 8) = param_1;
    *(undefined4 *)((int)__ptr + 0x10) = param_3;
    *(int *)((int)__ptr + 0xc) = param_2;
    iVar2 = bt_gatt_srv_send_indication_async
                      (uVar8,auStack_40,uVar1,uVar7,param_6,param_4,DAT_00026320 + 0x262ce,__ptr);
    uVar4 = 0;
    if (iVar2 == 0) goto LAB_00026300;
    free(__ptr);
  }
  puVar5 = (undefined4 *)__get_errno_ptr();
  uVar4 = *puVar5;
LAB_00026300:
  if (local_2c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== btgatts_send_response @ 00026324 size=336 ==== */

void btgatts_send_response(undefined4 param_1,uint param_2,undefined4 param_3,int param_4)

{
  undefined1 uVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  char *pcVar6;
  int iVar7;
  int *piVar8;
  int __errnum;
  pthread_mutex_t *__mutex;
  undefined4 uVar9;
  uint uVar10;
  undefined1 auStack_40 [20];
  int local_2c;
  
  iVar3 = 0x16;
  piVar8 = *(int **)(DAT_00026474 + 0x2633a + DAT_00026478);
  local_2c = *piVar8;
  if (param_4 != 0) {
    uVar2 = *(ushort *)(param_4 + 600);
    __mutex = (pthread_mutex_t *)(DAT_0002647c + 0x2635e);
    pthread_mutex_lock(__mutex);
    iVar3 = FUN_00024bf2(param_2 >> 0x10);
    if (((iVar3 == 0) || (iVar4 = FUN_00024c24(iVar3,(uint)uVar2), iVar4 == 0)) ||
       (iVar3 = FUN_00025906(iVar3,param_1,0), iVar3 == 0)) {
      pthread_mutex_unlock(__mutex);
      iVar3 = 0x13;
    }
    else {
      uVar9 = *(undefined4 *)(iVar4 + 0x38);
      strlcpy(auStack_40,iVar3 + 8,0x12);
      uVar1 = *(undefined1 *)(iVar3 + 0x1a);
      uVar10 = (uint)uVar2 - *(int *)(iVar4 + 0x10) & 0xffff;
      iVar3 = *(int *)(iVar4 + 0x34);
      for (iVar7 = 1; iVar7 < (int)(uint)*(ushort *)(*(int *)(iVar4 + 0x34) + 0x30);
          iVar7 = iVar7 + 1) {
        if (*(ushort *)(iVar3 + 0x90) == uVar10) {
          if (*(int *)(iVar3 + 0x94) == 2) {
            uVar10 = (uint)*(ushort *)(iVar3 + 0x9e);
          }
          break;
        }
        iVar3 = iVar3 + 0x68;
      }
      pthread_mutex_unlock((pthread_mutex_t *)(DAT_00026480 + 0x263da));
      if ((param_2 & 1) == 0) {
        iVar3 = bt_gatt_srv_send_read_rsp
                          (uVar9,auStack_40,uVar1,uVar10,param_3,param_4,
                           *(undefined2 *)(param_4 + 0x25c));
        if (iVar3 != -1) {
          iVar3 = 0;
          goto LAB_00026460;
        }
        piVar5 = (int *)__get_errno_ptr(0);
        __errnum = *piVar5;
        pcVar6 = strerror(__errnum);
        uVar9 = 0x5ed;
        iVar4 = DAT_00026490 + 0x2644e;
        iVar3 = DAT_00026494 + 0x26456;
        iVar7 = DAT_00026498 + 0x26458;
      }
      else {
        iVar3 = bt_gatt_srv_send_write_rsp(uVar9,auStack_40,uVar1,uVar10);
        if (iVar3 != -1) {
          iVar3 = 0;
          goto LAB_00026460;
        }
        piVar5 = (int *)__get_errno_ptr();
        __errnum = *piVar5;
        pcVar6 = strerror(__errnum);
        uVar9 = 0x5e8;
        iVar4 = DAT_00026484 + 0x2640a;
        iVar3 = DAT_00026488 + 0x26412;
        iVar7 = DAT_0002648c + 0x26414;
      }
      extended_alog(iVar3,uVar9,6,iVar7,iVar4,__errnum,pcVar6);
      iVar3 = *piVar5;
    }
  }
LAB_00026460:
  if (local_2c != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar3);
  }
  return;
}


/* ==== btgatts_open @ 0002649c size=472 ==== */

void btgatts_open(uint param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  char *pcVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int *piVar8;
  int iVar9;
  pthread_mutex_t *__mutex;
  int iVar10;
  undefined4 local_78;
  undefined4 uStack_74;
  undefined4 local_70;
  undefined4 uStack_6c;
  undefined4 local_68;
  undefined8 local_60;
  ushort local_58 [4];
  ushort local_50 [4];
  ushort local_48 [4];
  ushort local_40 [4];
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar8 = *(int **)(DAT_00026674 + 0x264ac + DAT_00026678);
  local_24 = *piVar8;
  __mutex = (pthread_mutex_t *)(DAT_0002667c + 0x264c4);
  pthread_mutex_lock(__mutex);
  iVar1 = FUN_00024bf2(param_1 & 0xffff);
  pthread_mutex_unlock(__mutex);
  iVar2 = DAT_00026680;
  if (iVar1 == 0) {
    iVar2 = 0x16;
    goto LAB_0002665e;
  }
  memcpy(&local_60,(void *)(DAT_00026680 + 0x264ea),8);
  local_78 = *(undefined4 *)(iVar2 + 0x264f2);
  uStack_74 = *(undefined4 *)(iVar2 + 0x264f6);
  local_70 = *(undefined4 *)(iVar2 + 0x264fa);
  uStack_6c = *(undefined4 *)(iVar2 + 0x264fe);
  local_68 = *(undefined4 *)(iVar2 + 0x26502);
  if (param_3 == 0) {
    local_68 = 0xffffffff;
    local_70 = 30000;
  }
  bdaddr_to_str(param_2,auStack_38);
  iVar2 = bt_rdev_get_le_device(auStack_38);
  if (iVar2 != 0) {
    local_58[0] = 0;
    local_50[0] = 0;
    local_48[0] = 0;
    local_40[0] = 0;
    iVar1 = bt_rdev_get_le_conn_params(iVar2,local_58,local_50,local_48,local_40);
    if (iVar1 == 0) {
      uVar6 = (uint)local_58[0];
      uVar7 = (uint)local_50[0];
      if ((((uVar6 <= uVar7) && (5 < uVar6)) && (uVar6 < 0xc81)) && ((5 < uVar7 && (uVar7 < 0xc81)))
         ) {
        if (local_48[0] < 0x1f5) {
          uVar5 = (uint)local_40[0];
          if (((9 < uVar5) && (uVar5 < 0xc81)) && ((local_48[0] + 1) * uVar7 * 0x7d <= uVar5 * 1000)
             ) {
            local_60 = CONCAT26(local_40[0],CONCAT24(local_48[0],CONCAT22(local_50[0],local_58[0])))
            ;
            goto LAB_000265da;
          }
        }
      }
      extended_alog(DAT_00026688 + 0x265a8,0x631,3,DAT_0002668c + 0x265be,DAT_00026684 + 0x265a2,
                    uVar6,uVar7,local_48[0],local_40[0]);
    }
LAB_000265da:
    bt_rdev_free(iVar2);
  }
  iVar9 = DAT_00026694 + 0x265fa;
  iVar10 = DAT_00026698 + 0x26600;
  uVar6 = (uint)local_60._2_2_;
  uVar7 = (uint)local_60._4_2_;
  uVar5 = (uint)local_60._6_2_;
  extended_alog(iVar9,0x63e,3,iVar10,DAT_00026690 + 0x265f2,param_1,auStack_38,param_3,
                (undefined2)local_60,uVar6,uVar7,uVar5);
  iVar1 = bt_gatt_connect_service(auStack_38,DAT_0002669c + 0x2662a,&local_78,&local_60,param_1);
  iVar2 = 0;
  if (iVar1 != 0) {
    piVar3 = (int *)__get_errno_ptr();
    iVar2 = *piVar3;
    if (iVar2 != 0) {
      pcVar4 = strerror(iVar2);
      extended_alog(iVar9,0x647,6,iVar10,DAT_000266a0 + 0x26650,param_1,auStack_38,iVar2,pcVar4,
                    uVar6,uVar7,uVar5);
    }
  }
LAB_0002665e:
  if (local_24 != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar2);
  }
  return;
}


/* ==== btgatts_close @ 000266a4 size=100 ==== */

void btgatts_close(undefined4 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  char *pcVar4;
  int *piVar5;
  undefined1 auStack_28 [20];
  int local_14;
  
  iVar1 = 0x16;
  piVar5 = *(int **)(DAT_00026708 + 0x266b2 + DAT_0002670c);
  local_14 = *piVar5;
  if (param_2 != 0) {
    bdaddr_to_str(param_2,auStack_28);
    iVar2 = bt_gatt_disconnect_service(auStack_28,DAT_00026710 + 0x266c8);
    iVar1 = 0;
    if (iVar2 != 0) {
      piVar3 = (int *)__get_errno_ptr();
      iVar1 = *piVar3;
      pcVar4 = strerror(iVar1);
      extended_alog(DAT_00026718 + 0x266f2,0x65b,6,DAT_0002671c + 0x266f4,DAT_00026714 + 0x266ea,
                    iVar1,pcVar4);
      iVar1 = *piVar3;
    }
  }
  if (local_14 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== btgatts_delete_service @ 00026720 size=136 ==== */

undefined4 btgatts_delete_service(undefined2 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  void *__ptr;
  int *__ptr_00;
  int iVar3;
  pthread_mutex_t *__mutex;
  
  iVar3 = DAT_000267a8;
  __mutex = (pthread_mutex_t *)(DAT_000267a8 + 0x2673c);
  pthread_mutex_lock(__mutex);
  uVar1 = FUN_00024bf2(param_1);
  iVar2 = FUN_00024c24(uVar1,param_2);
  pthread_mutex_unlock(__mutex);
  if (iVar2 == 0) {
    return 0x13;
  }
  __ptr = calloc(1,0x2c);
  if (__ptr != (void *)0x0) {
    *(undefined4 *)((int)__ptr + 0xc) = param_2;
    *(undefined2 *)((int)__ptr + 8) = param_1;
    *(undefined1 *)((int)__ptr + 0x28) = 7;
    __ptr_00 = calloc(1,0xc);
    iVar2 = DAT_000267ac;
    if (__ptr_00 != (int *)0x0) {
      __ptr_00[1] = (int)__ptr;
      *__ptr_00 = iVar2 + 0x26780;
      iVar3 = btjobq_add_job_ext(__ptr_00,iVar3 + 0x26744);
      if (iVar3 != -1) {
        return 0;
      }
      free(__ptr_00);
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btgatts_stop_service @ 000267b0 size=136 ==== */

undefined4 btgatts_stop_service(undefined2 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  void *__ptr;
  int *__ptr_00;
  int iVar3;
  pthread_mutex_t *__mutex;
  
  iVar3 = DAT_00026838;
  __mutex = (pthread_mutex_t *)(DAT_00026838 + 0x267cc);
  pthread_mutex_lock(__mutex);
  uVar1 = FUN_00024bf2(param_1);
  iVar2 = FUN_00024c24(uVar1,param_2);
  pthread_mutex_unlock(__mutex);
  if (iVar2 == 0) {
    return 0x13;
  }
  __ptr = calloc(1,0x2c);
  if (__ptr != (void *)0x0) {
    *(undefined4 *)((int)__ptr + 0xc) = param_2;
    *(undefined2 *)((int)__ptr + 8) = param_1;
    *(undefined1 *)((int)__ptr + 0x28) = 6;
    __ptr_00 = calloc(1,0xc);
    iVar2 = DAT_0002683c;
    if (__ptr_00 != (int *)0x0) {
      __ptr_00[1] = (int)__ptr;
      *__ptr_00 = iVar2 + 0x26810;
      iVar3 = btjobq_add_job_ext(__ptr_00,iVar3 + 0x267d4);
      if (iVar3 != -1) {
        return 0;
      }
      free(__ptr_00);
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btgatts_start_service @ 00026840 size=142 ==== */

undefined4 btgatts_start_service(undefined2 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  void *__ptr;
  int *__ptr_00;
  int iVar3;
  pthread_mutex_t *__mutex;
  
  iVar3 = DAT_000268d0;
  __mutex = (pthread_mutex_t *)(DAT_000268d0 + 0x2685e);
  pthread_mutex_lock(__mutex);
  uVar1 = FUN_00024bf2(param_1);
  iVar2 = FUN_00024c24(uVar1,param_2);
  pthread_mutex_unlock(__mutex);
  if (iVar2 == 0) {
    return 0x13;
  }
  __ptr = calloc(1,0x2c);
  if (__ptr != (void *)0x0) {
    *(undefined4 *)((int)__ptr + 0xc) = param_2;
    *(undefined2 *)((int)__ptr + 8) = param_1;
    *(undefined1 *)((int)__ptr + 0x28) = 5;
    *(undefined4 *)((int)__ptr + 0x10) = param_3;
    __ptr_00 = calloc(1,0xc);
    iVar2 = DAT_000268d4;
    if (__ptr_00 != (int *)0x0) {
      __ptr_00[1] = (int)__ptr;
      *__ptr_00 = iVar2 + 0x268a6;
      iVar3 = btjobq_add_job_ext(__ptr_00,iVar3 + 0x26866);
      if (iVar3 != -1) {
        return 0;
      }
      free(__ptr_00);
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btgatts_add_included_service @ 000268d8 size=142 ==== */

undefined4 btgatts_add_included_service(undefined2 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  void *__ptr;
  int *__ptr_00;
  int iVar3;
  pthread_mutex_t *__mutex;
  
  iVar3 = DAT_00026968;
  __mutex = (pthread_mutex_t *)(DAT_00026968 + 0x268f6);
  pthread_mutex_lock(__mutex);
  uVar1 = FUN_00024bf2(param_1);
  iVar2 = FUN_00024c24(uVar1,param_2);
  pthread_mutex_unlock(__mutex);
  if (iVar2 == 0) {
    return 0x13;
  }
  __ptr = calloc(1,0x2c);
  if (__ptr != (void *)0x0) {
    *(undefined4 *)((int)__ptr + 0xc) = param_2;
    *(undefined2 *)((int)__ptr + 8) = param_1;
    *(undefined1 *)((int)__ptr + 0x28) = 4;
    *(undefined4 *)((int)__ptr + 0x10) = param_3;
    __ptr_00 = calloc(1,0xc);
    iVar2 = DAT_0002696c;
    if (__ptr_00 != (int *)0x0) {
      __ptr_00[1] = (int)__ptr;
      *__ptr_00 = iVar2 + 0x2693e;
      iVar3 = btjobq_add_job_ext(__ptr_00,iVar3 + 0x268fe);
      if (iVar3 != -1) {
        return 0;
      }
      free(__ptr_00);
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btgatts_add_descriptor @ 00026970 size=166 ==== */

undefined4
btgatts_add_descriptor(undefined2 param_1,undefined4 param_2,void *param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  void *__ptr;
  int *__ptr_00;
  int iVar3;
  pthread_mutex_t *__mutex;
  
  iVar3 = DAT_00026a18;
  if (param_3 == (void *)0x0) {
    return 0x16;
  }
  __mutex = (pthread_mutex_t *)(DAT_00026a18 + 0x26994);
  pthread_mutex_lock(__mutex);
  uVar1 = FUN_00024bf2(param_1);
  iVar2 = FUN_00024c24(uVar1,param_2);
  pthread_mutex_unlock(__mutex);
  if (iVar2 == 0) {
    return 0x13;
  }
  __ptr = calloc(1,0x2c);
  if (__ptr != (void *)0x0) {
    *(undefined4 *)((int)__ptr + 0xc) = param_2;
    *(undefined1 *)((int)__ptr + 0x28) = 3;
    *(undefined2 *)((int)__ptr + 8) = param_1;
    memcpy((void *)((int)__ptr + 0x10),param_3,0x10);
    *(undefined4 *)((int)__ptr + 0x20) = param_4;
    __ptr_00 = calloc(1,0xc);
    iVar2 = DAT_00026a1c;
    if (__ptr_00 != (int *)0x0) {
      __ptr_00[1] = (int)__ptr;
      *__ptr_00 = iVar2 + 0x269e8;
      iVar3 = btjobq_add_job_ext(__ptr_00,iVar3 + 0x2699c);
      if (iVar3 != -1) {
        return 0;
      }
      free(__ptr_00);
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btgatts_add_characteristic @ 00026a20 size=172 ==== */

undefined4
btgatts_add_characteristic
          (undefined2 param_1,undefined4 param_2,void *param_3,undefined4 param_4,undefined4 param_5
          )

{
  undefined4 uVar1;
  int iVar2;
  void *__ptr;
  int *__ptr_00;
  int iVar3;
  pthread_mutex_t *__mutex;
  
  iVar3 = DAT_00026acc;
  if (param_3 == (void *)0x0) {
    return 0x16;
  }
  __mutex = (pthread_mutex_t *)(DAT_00026acc + 0x26a44);
  pthread_mutex_lock(__mutex);
  uVar1 = FUN_00024bf2(param_1);
  iVar2 = FUN_00024c24(uVar1,param_2);
  pthread_mutex_unlock(__mutex);
  if (iVar2 == 0) {
    return 0x13;
  }
  __ptr = calloc(1,0x2c);
  if (__ptr != (void *)0x0) {
    *(undefined4 *)((int)__ptr + 0xc) = param_2;
    *(undefined1 *)((int)__ptr + 0x28) = 2;
    *(undefined2 *)((int)__ptr + 8) = param_1;
    memcpy((void *)((int)__ptr + 0x10),param_3,0x10);
    *(undefined4 *)((int)__ptr + 0x20) = param_4;
    *(undefined4 *)((int)__ptr + 0x24) = param_5;
    __ptr_00 = calloc(1,0xc);
    iVar2 = DAT_00026ad0;
    if (__ptr_00 != (int *)0x0) {
      __ptr_00[1] = (int)__ptr;
      *__ptr_00 = iVar2 + 0x26a9e;
      iVar3 = btjobq_add_job_ext(__ptr_00,iVar3 + 0x26a4c);
      if (iVar3 != -1) {
        return 0;
      }
      free(__ptr_00);
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btgatts_add_service @ 00026ad4 size=152 ==== */

undefined4
btgatts_add_service(undefined2 param_1,void *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  void *__ptr;
  int *__ptr_00;
  int iVar2;
  pthread_mutex_t *__mutex;
  
  iVar2 = DAT_00026b6c;
  __mutex = (pthread_mutex_t *)(DAT_00026b6c + 0x26af6);
  pthread_mutex_lock(__mutex);
  iVar1 = FUN_00024bf2(param_1);
  pthread_mutex_unlock(__mutex);
  if (iVar1 == 0) {
    return 0x13;
  }
  __ptr = calloc(1,0x2c);
  if (__ptr != (void *)0x0) {
    *(undefined2 *)((int)__ptr + 8) = param_1;
    *(undefined1 *)((int)__ptr + 0x28) = 1;
    memcpy((void *)((int)__ptr + 0xc),param_2,0x12);
    *(undefined4 *)((int)__ptr + 0x20) = param_3;
    *(undefined4 *)((int)__ptr + 0x24) = param_4;
    __ptr_00 = calloc(1,0xc);
    iVar1 = DAT_00026b70;
    if (__ptr_00 != (int *)0x0) {
      __ptr_00[1] = (int)__ptr;
      *__ptr_00 = iVar1 + 0x26b44;
      iVar2 = btjobq_add_job_ext(__ptr_00,iVar2 + 0x26afe);
      if (iVar2 != -1) {
        return 0;
      }
      free(__ptr_00);
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btgatts_register @ 00026b74 size=72 ==== */

undefined4 btgatts_register(void *param_1)

{
  int *__ptr;
  void *__dest;
  int iVar1;
  
  __ptr = calloc(1,0xc);
  if (__ptr != (int *)0x0) {
    *__ptr = DAT_00026bbc + 0x26b8c;
    __dest = calloc(1,0x10);
    __ptr[1] = (int)__dest;
    if (__dest != (void *)0x0) {
      memcpy(__dest,param_1,0x10);
      iVar1 = btjobq_add_job_ext(__ptr,DAT_00026bc0 + 0x26bba);
      if (iVar1 != -1) {
        return 0;
      }
    }
    free(__ptr);
  }
  return 0xc;
}


/* ==== btgatts_unregister @ 00026bc4 size=184 ==== */

undefined8 btgatts_unregister(uint param_1,undefined4 param_2,undefined4 param_3)

{
  void *__ptr;
  void *__ptr_00;
  int iVar1;
  void *pvVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar4 = DAT_00026c7c + 0x26bd4;
  extended_alog(DAT_00026c80 + 0x26bde,0x815,3,DAT_00026c84 + 0x26be0,iVar4,param_1,param_3);
  pthread_mutex_lock((pthread_mutex_t *)(DAT_00026c88 + 0x26bf4));
  __ptr = (void *)FUN_00024bf2(param_1 & 0xffff);
  if (__ptr != (void *)0x0) {
    listdl_node_unlist();
    while (iVar1 = listdl_is_empty((int)__ptr + 0x24), iVar1 == 0) {
      pvVar2 = (void *)listdl_pop_first((int)__ptr + 0x24);
      if (*(int *)((int)pvVar2 + 0x38) != -1) {
        bt_gatt_srv_deregister_service();
      }
      if (*(void **)((int)pvVar2 + 0x34) != (void *)0x0) {
        free(*(void **)((int)pvVar2 + 0x34));
      }
      while (iVar1 = listdl_is_empty((int)pvVar2 + 0x3c), iVar1 == 0) {
        __ptr_00 = (void *)listdl_pop_first((int)pvVar2 + 0x3c);
        free(__ptr_00);
      }
      free(pvVar2);
    }
    while (iVar1 = listdl_is_empty((int)__ptr + 0x2c), iVar1 == 0) {
      pvVar2 = (void *)listdl_pop_first((int)__ptr + 0x2c);
      free(pvVar2);
    }
  }
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_00026c8c + 0x26c76));
  uVar3 = 0x13;
  if (__ptr != (void *)0x0) {
    free(__ptr);
    uVar3 = 0;
  }
  return CONCAT44(iVar4,uVar3);
}


/* ==== btgatts_init @ 00026c90 size=52 ==== */

undefined4 btgatts_init(void)

{
  int iVar1;
  undefined2 *puVar2;
  
  iVar1 = DAT_00026cc4;
  puVar2 = (undefined2 *)(DAT_00026cc4 + 0x26c98);
  listdl_init(DAT_00026cc4 + 0x26c9c);
  pthread_mutex_init((pthread_mutex_t *)(iVar1 + 0x26ca4),(pthread_mutexattr_t *)0x0);
  *(int *)(iVar1 + 0x26cb4) = DAT_00026cc8 + 0x26cb0;
  btjobq_register(iVar1 + 0x26cac);
  *puVar2 = 1;
  _bt_gatt_srv_init(0x10000);
  return 0;
}


/* ==== btgatts_deinit @ 00026ccc size=86 ==== */

undefined4 btgatts_deinit(void)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  pthread_mutex_t *ppVar4;
  int iVar5;
  
  iVar2 = DAT_00026d24;
  ppVar4 = (pthread_mutex_t *)(DAT_00026d24 + 0x26ce0);
  btjobq_unregister(DAT_00026d24 + 0x26ce8);
  iVar5 = iVar2 + 0x26cd8;
  pthread_mutex_lock(ppVar4);
  while (iVar3 = listdl_is_empty(iVar5), iVar3 == 0) {
    iVar3 = listdl_begin(iVar5);
    uVar1 = *(undefined2 *)(iVar3 + 8);
    pthread_mutex_unlock(ppVar4);
    btgatts_unregister(uVar1);
    pthread_mutex_lock(ppVar4);
  }
  ppVar4 = (pthread_mutex_t *)(iVar2 + 0x26ce0);
  pthread_mutex_unlock(ppVar4);
  pthread_mutex_destroy(ppVar4);
  bt_gatt_srv_deinit();
  return 0;
}


/* ==== btgatt_get_interface @ 00026d74 size=22 ==== */

int btgatt_get_interface(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = DAT_00026d8c;
  uVar2 = btgatt_client_get_interface();
  *(undefined4 *)((int)&DAT_00026d8c + iVar1) = uVar2;
  uVar2 = btgatt_server_get_interface();
  *(undefined4 *)(FUN_00026d90 + iVar1) = uVar2;
  return iVar1 + 0x26d80;
}


/* ==== FUN_00026d90 @ 00026d90 size=38 ==== */

undefined * FUN_00026d90(undefined4 param_1)

{
  switch(param_1) {
  case 0:
    return (undefined *)(DAT_00026dbc + 0x26da2);
  case 1:
    return &UNK_00026dba + DAT_00026dcc;
  case 2:
    return (undefined *)(DAT_00026dc0 + 0x26da8);
  case 3:
    return (undefined *)(DAT_00026dc4 + 0x26dae);
  default:
    return (undefined *)(DAT_00026dc8 + 0x26db4);
  }
}


/* ==== FUN_00026dd0 @ 00026dd0 size=92 ==== */

void FUN_00026dd0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  pthread_t pVar1;
  
  *param_7 = *param_7 + 4;
  pVar1 = pthread_self();
  __aeabi_idivmod(pVar1,10000);
  (*(code *)PTR_extended_alog_00037018)(param_1,param_2,param_3,param_4);
  return;
}


/* ==== FUN_00027138 @ 00027138 size=88 ==== */

void FUN_00027138(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_00027194 + 0x27158;
  iVar1 = DAT_00027198 + 0x2715a;
  extended_alog(iVar2,0xffffffff,3,iVar1,DAT_00027190 + 0x27150,DAT_0002719c + 0x271f0,param_1,
                param_4);
  extended_hexdump(iVar2,0xffffffff,3,iVar1,param_2,param_3);
  (**(code **)(*(int *)(DAT_000271a0 + 0x27186) + 0x5c))(param_1,param_2,param_3);
  return;
}


/* ==== FUN_000271a4 @ 000271a4 size=88 ==== */

void FUN_000271a4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_00027200 + 0x271c4;
  iVar1 = DAT_00027204 + 0x271c6;
  extended_alog(iVar2,0xffffffff,3,iVar1,DAT_000271fc + 0x271bc,(int)&DAT_0002726c + DAT_00027208,
                param_1,param_4);
  extended_hexdump(iVar2,0xffffffff,3,iVar1,param_2,param_3);
  (**(code **)(*(int *)(DAT_0002720c + 0x271f2) + 0x58))(param_1,param_2,param_3);
  return;
}


/* ==== bt_status_toa @ 00027210 size=80 ==== */

int bt_status_toa(undefined4 param_1)

{
  switch(param_1) {
  case 0:
    return DAT_0002726c + 0x2722a;
  case 1:
    return (int)&DAT_0002726c + DAT_00027298;
  case 2:
    return DAT_00027270 + 0x27230;
  case 3:
    return DAT_00027274 + 0x27236;
  case 4:
    return DAT_00027278 + 0x2723c;
  case 5:
    return DAT_0002727c + 0x27242;
  case 6:
    return DAT_00027280 + 0x27248;
  case 7:
    return DAT_00027284 + 0x2724e;
  case 8:
    return DAT_00027288 + 0x27254;
  case 9:
    return DAT_0002728c + 0x2725a;
  case 10:
    return DAT_00027290 + 0x27260;
  default:
    return DAT_00027294 + 0x27266;
  }
}


/* ==== FUN_0002729c @ 0002729c size=64 ==== */

void FUN_0002729c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = puVar2 + 1;
  uVar1 = *puVar2;
  *param_7 = puVar2 + 2;
  bt_status_toa(uVar1);
  (*(code *)PTR_extended_alog_00037018)(param_1,param_2,param_3,param_4);
  return;
}


/* ==== bt_bdaddr_toa @ 000272e0 size=66 ==== */

int bt_bdaddr_toa(int param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  undefined1 *puVar3;
  int iVar4;
  char cVar5;
  
  iVar4 = 0;
  puVar3 = (undefined1 *)(param_2 + 2);
  do {
    bVar1 = *(byte *)(param_1 + iVar4) >> 4;
    bVar2 = *(byte *)(param_1 + iVar4) & 0xf;
    if (bVar1 < 10) {
      cVar5 = bVar1 + 0x30;
    }
    else {
      cVar5 = bVar1 + 0x37;
    }
    puVar3[-2] = cVar5;
    if (bVar2 < 10) {
      cVar5 = bVar2 + 0x30;
    }
    else {
      cVar5 = bVar2 + 0x37;
    }
    iVar4 = iVar4 + 1;
    puVar3[-1] = cVar5;
    *puVar3 = 0x3a;
    puVar3 = puVar3 + 3;
  } while (iVar4 != 6);
  *(undefined1 *)(param_2 + 0x11) = 0;
  return param_2;
}


/* ==== FUN_00027322 @ 00027322 size=162 ==== */

void FUN_00027322(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined1 auStack_40 [20];
  int local_2c;
  
  piVar3 = *(int **)(DAT_000273c4 + 0x27338 + DAT_000273c8);
  puVar6 = (undefined4 *)*param_7;
  local_2c = *piVar3;
  *param_7 = (int)(puVar6 + 1);
  uVar4 = *puVar6;
  *param_7 = (int)(puVar6 + 2);
  uVar5 = puVar6[1];
  *param_7 = (int)(puVar6 + 3);
  uVar2 = puVar6[2];
  *param_7 = (int)(puVar6 + 4);
  uVar1 = puVar6[3];
  *param_7 = (int)(puVar6 + 5);
  uVar1 = FUN_00026d90(uVar1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_000273cc + 0x27382,uVar2,uVar1,puVar6[4]);
  uVar1 = bt_bdaddr_toa(uVar4,auStack_40);
  extended_alog(param_1,param_2,2,param_4,DAT_000273d0 + 0x273ac,uVar1,uVar5);
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_000273d4 @ 000273d4 size=132 ==== */

void FUN_000273d4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar3 = *(int **)(DAT_00027458 + 0x273e8 + DAT_0002745c);
  local_24 = *piVar3;
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar4 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar5 = puVar2[1];
  *param_7 = (int)(puVar2 + 3);
  uVar1 = puVar2[2];
  *param_7 = (int)(puVar2 + 4);
  extended_alog(param_1,param_2,param_3,param_4,DAT_00027460 + 0x2741a,uVar1,puVar2[3]);
  uVar1 = bt_bdaddr_toa(uVar4,auStack_38);
  extended_alog(param_1,param_2,2,param_4,DAT_00027464 + 0x27440,uVar1,uVar5);
  if (local_24 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_000276ac @ 000276ac size=154 ==== */

void FUN_000276ac(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar4 = *(int **)(DAT_00027748 + 0x276c2 + DAT_0002774c);
  iVar3 = DAT_00027750 + 0x276d2;
  iVar2 = DAT_00027754 + 0x276d4;
  local_24 = *piVar4;
  extended_alog(iVar3,0xffffffff,3,iVar2,DAT_00027758 + 0x276e0,DAT_0002775c + 0x277a6);
  uVar1 = bt_bdaddr_toa(param_1,auStack_38);
  extended_alog(iVar3,0xffffffff,2,iVar2,DAT_00027760 + 0x27706,uVar1);
  extended_hexdump(iVar3,0xffffffff,3,iVar2,param_4,param_3);
  (**(code **)(*(int *)(DAT_00027764 + 0x2772c) + 0x48))(param_1,param_2,param_3,param_4);
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== bt_uuid_toa @ 00027b38 size=164 ==== */

char * bt_uuid_toa(byte *param_1,char *param_2,int param_3)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  byte bVar13;
  byte bVar14;
  byte bVar15;
  byte bVar16;
  char *param1;
  
  if (param_1 == (byte *)0x0) {
    param_2 = (char *)(DAT_00027be4 + 0x27bd8);
  }
  else {
    if (param_3 == 0) {
      bVar1 = param_1[2];
      bVar2 = *param_1;
      bVar3 = param_1[1];
      bVar4 = param_1[3];
      bVar5 = param_1[4];
      bVar6 = param_1[5];
      bVar7 = param_1[6];
      bVar8 = param_1[7];
      bVar9 = param_1[8];
      bVar10 = param_1[9];
      bVar11 = param_1[10];
      bVar12 = param_1[0xb];
      bVar13 = param_1[0xc];
      bVar14 = param_1[0xd];
      bVar15 = param_1[0xe];
      bVar16 = param_1[0xf];
      param1 = (char *)(DAT_00027be0 + 0x27bce);
    }
    else {
      bVar1 = param_1[0xd];
      bVar2 = param_1[0xf];
      bVar3 = param_1[0xe];
      bVar4 = param_1[0xc];
      bVar5 = param_1[0xb];
      bVar6 = param_1[10];
      bVar7 = param_1[9];
      bVar8 = param_1[8];
      bVar9 = param_1[7];
      bVar10 = param_1[6];
      bVar11 = param_1[5];
      bVar12 = param_1[4];
      bVar13 = param_1[3];
      bVar14 = param_1[2];
      bVar15 = param_1[1];
      bVar16 = *param_1;
      param1 = (char *)(DAT_00027bdc + 0x27b8a);
    }
    sprintf(param_2,param1,(uint)bVar2,(uint)bVar3,(uint)bVar1,(uint)bVar4,(uint)bVar5,(uint)bVar6,
            (uint)bVar7,(uint)bVar8,(uint)bVar9,(uint)bVar10,(uint)bVar11,(uint)bVar12,(uint)bVar13,
            (uint)bVar14,(uint)bVar15,(uint)bVar16);
  }
  return param_2;
}


/* ==== bt_service_toa @ 00027be8 size=1606 ==== */

undefined * bt_service_toa(uint param_1)

{
  if (param_1 == 0x112f) {
    return (undefined *)(DAT_000282f4 + 0x280f6);
  }
  if (param_1 < 0x1130) {
    if (param_1 == 0x1115) {
      return (undefined *)(DAT_0002828c + 0x2805a);
    }
    if (param_1 < 0x1116) {
      if (param_1 == 0x1108) {
        return (undefined *)(DAT_00028258 + 0x2800c);
      }
      if (param_1 < 0x1109) {
        if (param_1 == 0x1102) {
          return (undefined *)(DAT_00028240 + 0x27fe8);
        }
        if (param_1 < 0x1103) {
          if (param_1 == 0x1001) {
            return (undefined *)(DAT_00028234 + 0x27fd6);
          }
          if (param_1 < 0x1002) {
            if (param_1 == 0) {
              return (undefined *)(DAT_00028230 + 0x27fd0);
            }
            if (param_1 == 0x1000) {
              return &UNK_0002822e + DAT_000283c4;
            }
          }
          else {
            if (param_1 == 0x1002) {
              return (undefined *)(DAT_00028238 + 0x27fdc);
            }
            if (param_1 == 0x1101) {
              return (undefined *)(DAT_0002823c + 0x27fe2);
            }
          }
        }
        else {
          if (param_1 == 0x1105) {
            return (undefined *)(DAT_0002824c + 0x27ffa);
          }
          if (param_1 < 0x1106) {
            if (param_1 == 0x1103) {
              return (undefined *)(DAT_00028244 + 0x27fee);
            }
            if (param_1 == 0x1104) {
              return (undefined *)(DAT_00028248 + 0x27ff4);
            }
          }
          else {
            if (param_1 == 0x1106) {
              return (undefined *)(DAT_00028250 + 0x28000);
            }
            if (param_1 == 0x1107) {
              return (undefined *)(DAT_00028254 + 0x28006);
            }
          }
        }
      }
      else {
        if (param_1 == 0x110e) {
          return (undefined *)(DAT_00028270 + 0x28030);
        }
        if (param_1 < 0x110f) {
          if (param_1 == 0x110b) {
            return (undefined *)(DAT_00028264 + 0x2801e);
          }
          if (param_1 < 0x110c) {
            if (param_1 == 0x1109) {
              return (undefined *)(DAT_0002825c + 0x28012);
            }
            if (param_1 == 0x110a) {
              return (undefined *)(DAT_00028260 + 0x28018);
            }
          }
          else {
            if (param_1 == 0x110c) {
              return (undefined *)(DAT_00028268 + 0x28024);
            }
            if (param_1 == 0x110d) {
              return (undefined *)(DAT_0002826c + 0x2802a);
            }
          }
        }
        else {
          if (param_1 == 0x1111) {
            return (undefined *)(DAT_0002827c + 0x28042);
          }
          if (0x1111 < param_1) {
            if (param_1 == 0x1113) {
              return (undefined *)(DAT_00028284 + 0x2804e);
            }
            if (param_1 < 0x1114) {
              return (undefined *)(DAT_00028280 + 0x28048);
            }
            return (undefined *)(DAT_00028288 + 0x28054);
          }
          if (param_1 == 0x110f) {
            return (undefined *)(DAT_00028274 + 0x28036);
          }
          if (param_1 == 0x1110) {
            return (undefined *)(DAT_00028278 + 0x2803c);
          }
        }
      }
    }
    else {
      if (param_1 == 0x1122) {
        return (undefined *)(DAT_000282c0 + 0x280a8);
      }
      if (param_1 < 0x1123) {
        if (param_1 == 0x111b) {
          return (undefined *)(DAT_000282a4 + 0x2807e);
        }
        if (param_1 < 0x111c) {
          if (param_1 == 0x1118) {
            return (undefined *)(DAT_00028298 + 0x2806c);
          }
          if (param_1 < 0x1119) {
            if (param_1 == 0x1116) {
              return (undefined *)(DAT_00028290 + 0x28060);
            }
            if (param_1 == 0x1117) {
              return (undefined *)(DAT_00028294 + 0x28066);
            }
          }
          else {
            if (param_1 == 0x1119) {
              return (undefined *)(DAT_0002829c + 0x28072);
            }
            if (param_1 == 0x111a) {
              return (undefined *)(DAT_000282a0 + 0x28078);
            }
          }
        }
        else {
          if (param_1 == 0x111e) {
            return (undefined *)(DAT_000282b0 + 0x28090);
          }
          if (0x111e < param_1) {
            if (param_1 == 0x1120) {
              return (undefined *)(DAT_000282b8 + 0x2809c);
            }
            if (param_1 < 0x1121) {
              return (undefined *)(DAT_000282b4 + 0x28096);
            }
            return (undefined *)(DAT_000282bc + 0x280a2);
          }
          if (param_1 == 0x111c) {
            return (undefined *)(DAT_000282a8 + 0x28084);
          }
          if (param_1 == 0x111d) {
            return (undefined *)(DAT_000282ac + 0x2808a);
          }
        }
      }
      else {
        if (param_1 == 0x1128) {
          return (undefined *)(DAT_000282d8 + 0x280cc);
        }
        if (param_1 < 0x1129) {
          if (param_1 == 0x1125) {
            return (undefined *)(DAT_000282cc + 0x280ba);
          }
          if (param_1 < 0x1126) {
            if (param_1 == 0x1123) {
              return (undefined *)(DAT_000282c4 + 0x280ae);
            }
            if (param_1 == 0x1124) {
              return (undefined *)(DAT_000282c8 + 0x280b4);
            }
          }
          else {
            if (param_1 == 0x1126) {
              return (undefined *)(DAT_000282d0 + 0x280c0);
            }
            if (param_1 == 0x1127) {
              return (undefined *)(DAT_000282d4 + 0x280c6);
            }
          }
        }
        else {
          if (param_1 == 0x112b) {
            return (undefined *)(DAT_000282e4 + 0x280de);
          }
          if (0x112b < param_1) {
            if (param_1 == 0x112d) {
              return (undefined *)(DAT_000282ec + 0x280ea);
            }
            if (param_1 < 0x112e) {
              return (undefined *)(DAT_000282e8 + 0x280e4);
            }
            return (undefined *)(DAT_000282f0 + 0x280f0);
          }
          if (param_1 == 0x1129) {
            return (undefined *)(DAT_000282dc + 0x280d2);
          }
          if (param_1 == 0x112a) {
            return (undefined *)(DAT_000282e0 + 0x280d8);
          }
        }
      }
    }
  }
  else {
    if (param_1 == 0x1305) {
      return (undefined *)(DAT_00028358 + 0x2818c);
    }
    if (param_1 < 0x1306) {
      if (param_1 == 0x113b) {
        return (undefined *)(DAT_00028324 + 0x2813e);
      }
      if (param_1 < 0x113c) {
        if (param_1 == 0x1135) {
          return (undefined *)(DAT_0002830c + 0x2811a);
        }
        if (param_1 < 0x1136) {
          if (param_1 == 0x1132) {
            return (undefined *)(DAT_00028300 + 0x28108);
          }
          if (param_1 < 0x1133) {
            if (param_1 == 0x1130) {
              return (undefined *)(DAT_000282f8 + 0x280fc);
            }
            if (param_1 == 0x1131) {
              return (undefined *)(DAT_000282fc + 0x28102);
            }
          }
          else {
            if (param_1 == 0x1133) {
              return (undefined *)(DAT_00028304 + 0x2810e);
            }
            if (param_1 == 0x1134) {
              return (undefined *)(DAT_00028308 + 0x28114);
            }
          }
        }
        else {
          if (param_1 == 0x1138) {
            return (undefined *)(DAT_00028318 + 0x2812c);
          }
          if (param_1 < 0x1139) {
            if (param_1 == 0x1136) {
              return (undefined *)(DAT_00028310 + 0x28120);
            }
            if (param_1 == 0x1137) {
              return (undefined *)(DAT_00028314 + 0x28126);
            }
          }
          else {
            if (param_1 == 0x1139) {
              return (undefined *)(DAT_0002831c + 0x28132);
            }
            if (param_1 == 0x113a) {
              return (undefined *)(DAT_00028320 + 0x28138);
            }
          }
        }
      }
      else {
        if (param_1 == 0x1205) {
          return (undefined *)(DAT_0002833c + 0x28162);
        }
        if (param_1 < 0x1206) {
          if (param_1 == 0x1202) {
            return (undefined *)(DAT_00028330 + 0x28150);
          }
          if (param_1 < 0x1203) {
            if (param_1 == 0x1200) {
              return (undefined *)(DAT_00028328 + 0x28144);
            }
            if (param_1 == 0x1201) {
              return (undefined *)(DAT_0002832c + 0x2814a);
            }
          }
          else {
            if (param_1 == 0x1203) {
              return (undefined *)(DAT_00028334 + 0x28156);
            }
            if (param_1 == 0x1204) {
              return (undefined *)(DAT_00028338 + 0x2815c);
            }
          }
        }
        else {
          if (param_1 == 0x1301) {
            return (undefined *)(DAT_00028348 + 0x28174);
          }
          if (0x1301 < param_1) {
            if (param_1 == 0x1303) {
              return (undefined *)(DAT_00028350 + 0x28180);
            }
            if (param_1 < 0x1304) {
              return (undefined *)(DAT_0002834c + 0x2817a);
            }
            return (undefined *)(DAT_00028354 + 0x28186);
          }
          if (param_1 == 0x1206) {
            return (undefined *)(DAT_00028340 + 0x28168);
          }
          if (param_1 == 0x1300) {
            return (undefined *)(DAT_00028344 + 0x2816e);
          }
        }
      }
    }
    else {
      if (param_1 == 0x1809) {
        return (undefined *)(DAT_0002838c + 0x281da);
      }
      if (param_1 < 0x180a) {
        if (param_1 == 0x1802) {
          return (undefined *)(DAT_00028370 + 0x281b0);
        }
        if (param_1 < 0x1803) {
          if (param_1 == 0x1402) {
            return (undefined *)(DAT_00028364 + 0x2819e);
          }
          if (param_1 < 0x1403) {
            if (param_1 == 0x1400) {
              return (undefined *)(DAT_0002835c + 0x28192);
            }
            if (param_1 == 0x1401) {
              return (undefined *)(DAT_00028360 + 0x28198);
            }
          }
          else {
            if (param_1 == 0x1800) {
              return (undefined *)(DAT_00028368 + 0x281a4);
            }
            if (param_1 == 0x1801) {
              return (undefined *)(DAT_0002836c + 0x281aa);
            }
          }
        }
        else {
          if (param_1 == 0x1805) {
            return (undefined *)(DAT_0002837c + 0x281c2);
          }
          if (0x1805 < param_1) {
            if (param_1 == 0x1807) {
              return (undefined *)(DAT_00028384 + 0x281ce);
            }
            if (param_1 < 0x1808) {
              return (undefined *)(DAT_00028380 + 0x281c8);
            }
            return (undefined *)(DAT_00028388 + 0x281d4);
          }
          if (param_1 == 0x1803) {
            return (undefined *)(DAT_00028374 + 0x281b6);
          }
          if (param_1 == 0x1804) {
            return (undefined *)(DAT_00028378 + 0x281bc);
          }
        }
      }
      else {
        if (param_1 == 0x1811) {
          return (undefined *)(DAT_000283a4 + 0x281fe);
        }
        if (param_1 < 0x1812) {
          if (param_1 == 0x180e) {
            return (undefined *)(DAT_00028398 + 0x281ec);
          }
          if (param_1 < 0x180f) {
            if (param_1 == 0x180a) {
              return (undefined *)(DAT_00028390 + 0x281e0);
            }
            if (param_1 == 0x180d) {
              return (undefined *)(DAT_00028394 + 0x281e6);
            }
          }
          else {
            if (param_1 == 0x180f) {
              return (undefined *)(DAT_0002839c + 0x281f2);
            }
            if (param_1 == 0x1810) {
              return (undefined *)(DAT_000283a0 + 0x281f8);
            }
          }
        }
        else {
          if (param_1 == 0x1814) {
            return (undefined *)(DAT_000283b0 + 0x28210);
          }
          if (param_1 < 0x1815) {
            if (param_1 == 0x1812) {
              return (undefined *)(DAT_000283a8 + 0x28204);
            }
            if (param_1 == 0x1813) {
              return (undefined *)(DAT_000283ac + 0x2820a);
            }
          }
          else {
            if (param_1 == 0x1818) {
              return (undefined *)(DAT_000283b8 + 0x2821c);
            }
            if (param_1 == 0x1819) {
              return (undefined *)(DAT_000283bc + 0x28222);
            }
            if (param_1 == 0x1816) {
              return (undefined *)(DAT_000283b4 + 0x28216);
            }
          }
        }
      }
    }
  }
  return (undefined *)(DAT_000283c0 + 0x28228);
}


/* ==== bt_property_type_toa @ 000283c8 size=142 ==== */

undefined * bt_property_type_toa(uint param_1)

{
  if (param_1 == 7) {
    return (undefined *)(DAT_0002846c + 0x28426);
  }
  if (param_1 < 8) {
    if (param_1 == 3) {
      return (undefined *)(DAT_0002845c + 0x2840e);
    }
    if (3 < param_1) {
      if (param_1 == 5) {
        return (undefined *)(DAT_00028464 + 0x2841a);
      }
      if (param_1 < 6) {
        return (undefined *)(DAT_00028460 + 0x28414);
      }
      return (undefined *)(DAT_00028468 + 0x28420);
    }
    if (param_1 == 1) {
      return (undefined *)(DAT_00028458 + 0x28408);
    }
    if (param_1 == 2) {
      return &UNK_00028456 + DAT_0002848c;
    }
  }
  else {
    if (param_1 == 10) {
      return (undefined *)(DAT_00028478 + 0x28438);
    }
    if (param_1 < 0xb) {
      if (param_1 == 8) {
        return (undefined *)(DAT_00028470 + 0x2842c);
      }
      if (param_1 == 9) {
        return (undefined *)(DAT_00028474 + 0x28432);
      }
    }
    else {
      if (param_1 == 0xc) {
        return (undefined *)(DAT_00028480 + 0x28444);
      }
      if (param_1 < 0xc) {
        return (undefined *)(DAT_0002847c + 0x2843e);
      }
      if (param_1 == 0xff) {
        return (undefined *)(DAT_00028484 + 0x2844a);
      }
    }
  }
  return (undefined *)(DAT_00028488 + 0x28450);
}


/* ==== manufacturer_toa @ 00028588 size=38 ==== */

undefined * manufacturer_toa(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(ushort *)(DAT_000285b0 + 0x28592 + iVar1 * 8) == param_1) {
      return *(undefined **)(DAT_000285b0 + 0x28592 + iVar1 * 8 + 4);
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 0x182);
  return &UNK_000285ae + DAT_000285b4;
}


/* ==== FUN_000285b8 @ 000285b8 size=638 ==== */

void FUN_000285b8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 *param_5)

{
  uint uVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  undefined1 auStack_40 [20];
  int local_2c;
  
  iVar6 = DAT_0002889c;
  iVar4 = DAT_00028868;
  piVar3 = *(int **)(DAT_00028850 + 0x285ce + DAT_00028854);
  local_2c = *piVar3;
  if (((param_5 == (undefined4 *)0x0) || (uVar1 = param_5[1], uVar1 == 0)) ||
     (piVar5 = (int *)param_5[2], piVar5 == (int *)0x0)) {
    piVar5 = (int *)bt_property_type_toa(*param_5);
    iVar4 = DAT_00028858 + 0x285ee;
    goto LAB_00028806;
  }
  switch(*param_5) {
  case 1:
    iVar4 = DAT_0002885c + 0x2861c;
    break;
  case 2:
    piVar5 = (int *)bt_bdaddr_toa(piVar5,auStack_40);
    param_3 = 2;
    iVar4 = DAT_00028860 + 0x28632;
    break;
  case 3:
    extended_alog(param_1,param_2,param_3,param_4,DAT_00028864 + 0x28648,uVar1 >> 4);
    for (iVar6 = 0; iVar6 < (int)(uVar1 >> 4); iVar6 = iVar6 + 1) {
      extended_alog(param_1,param_2,param_3,param_4,iVar4 + 0x28658,iVar6,(char)*piVar5,
                    *(char *)((int)piVar5 + 1),*(char *)((int)piVar5 + 2),*(char *)((int)piVar5 + 3)
                    ,(char)piVar5[1],*(char *)((int)piVar5 + 5),*(char *)((int)piVar5 + 6),
                    *(char *)((int)piVar5 + 7),(char)piVar5[2],*(char *)((int)piVar5 + 9),
                    *(char *)((int)piVar5 + 10),*(char *)((int)piVar5 + 0xb),(char)piVar5[3],
                    *(char *)((int)piVar5 + 0xd),*(char *)((int)piVar5 + 0xe),
                    *(char *)((int)piVar5 + 0xf));
      piVar5 = piVar5 + 4;
    }
    goto switchD_000285fa_default;
  case 4:
    iVar4 = DAT_0002886c + 0x286de;
    goto LAB_000287e4;
  case 5:
    iVar4 = *piVar5;
    if (iVar4 == 2) {
      piVar5 = (int *)(DAT_0002887c + 0x28704);
    }
    else if (iVar4 == 3) {
      piVar5 = (int *)(DAT_00028874 + 0x286f8);
    }
    else if (iVar4 == 1) {
      piVar5 = (int *)(DAT_00028870 + 0x286f2);
    }
    else {
      piVar5 = (int *)(DAT_00028878 + 0x286fe);
    }
    iVar4 = DAT_00028880 + 0x28708;
    break;
  case 6:
    extended_alog(param_1,param_2,param_3,param_4,DAT_00028884 + 0x28714,(char)*piVar5,
                  *(char *)((int)piVar5 + 1),*(char *)((int)piVar5 + 2),*(char *)((int)piVar5 + 3),
                  (char)piVar5[1],*(char *)((int)piVar5 + 5),*(char *)((int)piVar5 + 6),
                  *(char *)((int)piVar5 + 7),(char)piVar5[2],*(char *)((int)piVar5 + 9),
                  *(char *)((int)piVar5 + 10),*(char *)((int)piVar5 + 0xb),(char)piVar5[3],
                  *(char *)((int)piVar5 + 0xd),*(char *)((int)piVar5 + 0xe),
                  *(char *)((int)piVar5 + 0xf),(short)piVar5[4],(char *)((int)piVar5 + 0x12));
    goto switchD_000285fa_default;
  case 7:
    iVar4 = *piVar5;
    if (iVar4 == 1) {
      piVar5 = (int *)(DAT_00028894 + 0x2878a);
    }
    else if (iVar4 == 0) {
      piVar5 = (int *)(DAT_00028888 + 0x28778);
    }
    else if (iVar4 == 2) {
      piVar5 = (int *)(DAT_0002888c + 0x2877e);
    }
    else {
      piVar5 = (int *)(DAT_00028890 + 0x28784);
    }
    iVar4 = DAT_00028898 + 0x2878e;
    break;
  case 8:
    iVar4 = __aeabi_uidiv(uVar1,6);
    extended_alog(param_1,param_2,param_3,param_4,DAT_000288a0 + 0x287aa,iVar4);
    for (iVar7 = 0; iVar7 < iVar4; iVar7 = iVar7 + 1) {
      uVar2 = bt_bdaddr_toa(piVar5,auStack_40);
      piVar5 = (int *)((int)piVar5 + 6);
      extended_alog(param_1,param_2,param_3,param_4,iVar6 + 0x287b8,iVar7,uVar2);
    }
    goto switchD_000285fa_default;
  case 9:
    iVar4 = DAT_000288a4 + 0x287e6;
LAB_000287e4:
    piVar5 = (int *)*piVar5;
    break;
  case 10:
    iVar4 = DAT_000288a8 + 0x287f0;
    break;
  case 0xb:
    iVar4 = DAT_000288ac + 0x287fa;
    piVar5 = (int *)(int)(char)*piVar5;
    break;
  case 0xc:
    iVar7 = *piVar5;
    iVar6 = piVar5[1];
    iVar4 = piVar5[2];
    uVar2 = manufacturer_toa(iVar4);
    extended_alog(param_1,param_2,param_3,param_4,DAT_000288b0 + 0x28830,iVar7,iVar6,iVar4,uVar2);
  default:
    goto switchD_000285fa_default;
  }
LAB_00028806:
  extended_alog(param_1,param_2,param_3,param_4,iVar4,piVar5);
switchD_000285fa_default:
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== cback_get_adapter_interface @ 00028b38 size=16 ==== */

int cback_get_adapter_interface(undefined4 param_1)

{
  *(undefined4 *)(cback_get_adapter_interface + DAT_00028b48 + 6) = param_1;
  return (int)&DAT_00029754 + DAT_00028b4c;
}


/* ==== FUN_00028b50 @ 00028b50 size=306 ==== */

void FUN_00028b50(undefined4 param_1,int param_2,undefined1 *param_3,undefined4 param_4,
                 undefined4 *param_5,undefined4 param_6,undefined4 param_7)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 auStack_40 [20];
  int local_2c;
  
  piVar3 = *(int **)(DAT_00028c84 + 0x28b68 + DAT_00028c88);
  local_2c = *piVar3;
  if (param_2 == 2) {
    iVar4 = DAT_00028c98 + 0x28b98;
  }
  else if (param_2 == 3) {
    iVar4 = DAT_00028c90 + 0x28b8c;
  }
  else if (param_2 == 1) {
    iVar4 = DAT_00028c8c + 0x28b86;
  }
  else {
    iVar4 = DAT_00028c94 + 0x28b92;
  }
  iVar7 = DAT_00028ca0 + 0x28bac;
  iVar5 = DAT_00028ca4 + 0x28bb8;
  iVar6 = DAT_00028ca8 + 0x28bc4;
  extended_alog(iVar5,0xffffffff,3,iVar6,DAT_00028c9c + 0x28ba6,iVar7,iVar4,*param_3,param_3[1],
                param_3[2],param_3[3],param_3[4],param_3[5],param_3[6],param_3[7],param_3[8],
                param_3[9],param_3[10],param_3[0xb],param_3[0xc],param_3[0xd],param_3[0xe],
                param_3[0xf],param_4,param_6);
  uVar1 = bt_bdaddr_toa(param_1,auStack_40);
  extended_alog(iVar5,0xffffffff,2,iVar6,DAT_00028cac + 0x28c24,uVar1);
  uVar1 = (**(code **)(*(int *)(DAT_00028cb0 + 0x28c36) + 8))
                    (param_1,param_2,param_3,param_4,param_5,param_6,param_7);
  uVar2 = bt_status_toa();
  extended_alog(iVar5,0xffffffff,3,iVar6,DAT_00028cb4 + 0x28c5e,iVar7,uVar2,*param_5);
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== cback_sock_get_interface @ 00028de0 size=12 ==== */

int cback_sock_get_interface(undefined4 param_1)

{
  *(undefined4 *)(cback_sock_get_interface + DAT_00028dec + 6) = param_1;
  return (int)&DAT_00028dec + DAT_00028df0;
}


/* ==== FUN_00028df4 @ 00028df4 size=56 ==== */

int FUN_00028df4(undefined4 param_1)

{
  switch(param_1) {
  case 0:
    return DAT_00028e34 + 0x28e0a;
  case 1:
    return (int)&DAT_00028e34 + DAT_00028e50;
  case 2:
    return DAT_00028e38 + 0x28e10;
  case 3:
    return DAT_00028e3c + 0x28e16;
  case 4:
    return DAT_00028e40 + 0x28e1c;
  case 5:
    return DAT_00028e44 + 0x28e22;
  case 6:
    return DAT_00028e48 + 0x28e28;
  default:
    return DAT_00028e4c + 0x28e2e;
  }
}


/* ==== FUN_00028e54 @ 00028e54 size=152 ==== */

void FUN_00028e54(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar4 = *(int **)(DAT_00028ef4 + 0x28e6a + DAT_00028ef8);
  local_24 = *piVar4;
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar5 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar1 = bt_bdaddr_toa(puVar2[1],auStack_38);
  extended_alog(param_1,param_2,2,param_4,DAT_00028efc + 0x28e94,uVar1);
  switch(uVar5) {
  case 0:
    iVar3 = DAT_00028f00 + 0x28eb0;
    break;
  case 1:
    iVar3 = DAT_00028f14 + 0x28ece;
    break;
  case 2:
    iVar3 = DAT_00028f04 + 0x28eb6;
    break;
  case 3:
    iVar3 = DAT_00028f08 + 0x28ebc;
    break;
  case 4:
    iVar3 = DAT_00028f0c + 0x28ec2;
    break;
  default:
    iVar3 = DAT_00028f10 + 0x28ec8;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_00028f18 + 0x28ed6,iVar3);
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_00028f1c @ 00028f1c size=146 ==== */

void FUN_00028f1c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar4 = *(int **)(DAT_00028fb4 + 0x28f32 + DAT_00028fb8);
  local_24 = *piVar4;
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar5 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar1 = bt_bdaddr_toa(puVar2[1],auStack_38);
  extended_alog(param_1,param_2,2,param_4,DAT_00028fbc + 0x28f5c,uVar1);
  switch(uVar5) {
  case 0:
    iVar3 = DAT_00028fc0 + 0x28f76;
    break;
  case 1:
    iVar3 = DAT_00028fd0 + 0x28f8e;
    break;
  case 2:
    iVar3 = DAT_00028fc4 + 0x28f7c;
    break;
  case 3:
    iVar3 = DAT_00028fc8 + 0x28f82;
    break;
  default:
    iVar3 = DAT_00028fcc + 0x28f88;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_00028fd4 + 0x28f96,iVar3);
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_00029018 @ 00029018 size=118 ==== */

void FUN_00029018(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = FUN_00028df4(param_3);
  if (param_5 == 0x81) {
    iVar2 = DAT_00029090 + 0x2903e;
  }
  else if (param_5 == 0x91) {
    iVar2 = DAT_00029098 + 0x2904a;
  }
  else {
    iVar2 = DAT_00029094 + 0x29044;
  }
  extended_alog(DAT_000290a0 + 0x29060,0xffffffff,3,DAT_000290a8 + 0x2906a,DAT_0002909c + 0x29056,
                DAT_000290a4 + 0x2906c,param_1,param_2,uVar1,param_4,iVar2);
  (**(code **)(*(int *)(DAT_000290ac + 0x29080) + 0x3c))(param_1,param_2,param_3,param_4,param_5);
  return;
}


/* ==== FUN_000290b0 @ 000290b0 size=234 ==== */

void FUN_000290b0(undefined4 param_1,int param_2,undefined4 param_3,int param_4,int param_5,
                 undefined4 param_6,int param_7)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  if (param_2 == 0) {
    iVar5 = DAT_0002919c + 0x290d6;
  }
  else if (param_2 == 1) {
    iVar5 = DAT_000291a4 + 0x290e6;
  }
  else {
    iVar5 = DAT_000291a0 + 0x290de;
  }
  uVar1 = FUN_00028df4(param_3);
  if (param_4 == 1) {
    iVar4 = DAT_000291b4 + 0x2910e;
  }
  else if (param_4 == 0) {
    iVar4 = DAT_000291a8 + 0x290fc;
  }
  else if (param_4 == 2) {
    iVar4 = DAT_000291ac + 0x29102;
  }
  else {
    iVar4 = DAT_000291b0 + 0x29108;
  }
  if (param_5 == 0) {
    iVar2 = DAT_000291b8 + 0x2911a;
  }
  else if (param_5 == 1) {
    iVar2 = DAT_000291c0 + 0x29126;
  }
  else {
    iVar2 = DAT_000291bc + 0x29120;
  }
  if (param_7 == 0x81) {
    iVar3 = DAT_000291c4 + 0x29134;
  }
  else if (param_7 == 0x91) {
    iVar3 = DAT_000291cc + 0x29140;
  }
  else {
    iVar3 = DAT_000291c8 + 0x2913a;
  }
  extended_alog(DAT_000291d4 + 0x29158,0xffffffff,3,DAT_000291dc + 0x2916a,DAT_000291d0 + 0x2914a,
                DAT_000291d8 + 0x29180,param_1,iVar5,uVar1,iVar4,iVar2,param_6,iVar3);
  (**(code **)(*(int *)(DAT_000291e0 + 0x29188) + 0x38))
            (param_1,param_2,param_3,param_4,param_5,param_6,param_7);
  return;
}


/* ==== FUN_000291e4 @ 000291e4 size=86 ==== */

void FUN_000291e4(int param_1,undefined4 param_2)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = DAT_0002923c + 0x291fa;
  }
  else if (param_1 == 1) {
    iVar1 = DAT_00029244 + 0x29206;
  }
  else {
    iVar1 = DAT_00029240 + 0x29200;
  }
  extended_alog(DAT_0002924c + 0x2921a,0xffffffff,3,DAT_00029250 + 0x2921c,DAT_00029248 + 0x29212,
                (int)&DAT_00029250 + DAT_00029254,iVar1,param_2);
  (**(code **)(*(int *)(DAT_00029258 + 0x29232) + 0x34))(param_1,param_2);
  return;
}


/* ==== FUN_000292a8 @ 000292a8 size=104 ==== */

void FUN_000292a8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00028df4(param_4);
  extended_alog(DAT_00029318 + 0x292e0,0xffffffff,3,DAT_0002931c + 0x292ea,DAT_00029310 + 0x292ce,
                DAT_00029314 + 0x29332,param_1,param_2,param_3,uVar1,param_5,param_6,param_7);
  (**(code **)(*(int *)(DAT_00029320 + 0x29300) + 0x2c))
            (param_1,param_2,param_3,param_4,param_5,param_6,param_7);
  return;
}


/* ==== FUN_00029370 @ 00029370 size=128 ==== */

void FUN_00029370(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  
  if (param_1 == 0) {
    iVar1 = DAT_000293f0 + 0x2938c;
  }
  else if (param_1 == 1) {
    iVar1 = DAT_000293f8 + 0x29398;
  }
  else {
    iVar1 = DAT_000293f4 + 0x29392;
  }
  if (param_2 == 0) {
    iVar2 = DAT_000293fc + 0x293a4;
  }
  else if (param_2 == 1) {
    iVar2 = DAT_00029404 + 0x293b0;
  }
  else {
    iVar2 = DAT_00029400 + 0x293aa;
  }
  extended_alog(DAT_0002940c + 0x293c0,0xffffffff,3,DAT_00029410 + 0x293c4,DAT_00029408 + 0x293b8,
                DAT_00029414 + 0x29442,iVar1,iVar2,param_3,param_4);
  (**(code **)(*(int *)(DAT_00029418 + 0x293e4) + 0x24))(param_1,param_2,param_3,param_4);
  return;
}


/* ==== FUN_0002941c @ 0002941c size=86 ==== */

void FUN_0002941c(int param_1,undefined4 param_2)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = DAT_00029474 + 0x29432;
  }
  else if (param_1 == 1) {
    iVar1 = DAT_0002947c + 0x2943e;
  }
  else {
    iVar1 = DAT_00029478 + 0x29438;
  }
  extended_alog(DAT_00029484 + 0x29452,0xffffffff,3,DAT_00029488 + 0x29454,DAT_00029480 + 0x2944a,
                DAT_0002948c + 0x294f0,iVar1,param_2);
  (**(code **)(*(int *)(DAT_00029490 + 0x2946a) + 0x20))(param_1,param_2);
  return;
}


/* ==== cback_hf_get_interface @ 00029844 size=12 ==== */

int cback_hf_get_interface(undefined4 param_1)

{
  *(undefined4 *)(cback_hf_get_interface + DAT_00029850 + 6) = param_1;
  return (int)&DAT_00029850 + DAT_00029854;
}


/* ==== FUN_00029858 @ 00029858 size=120 ==== */

void FUN_00029858(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar3 = *(int **)(DAT_000298d0 + 0x2986e + DAT_000298d4);
  local_24 = *piVar3;
  puVar2 = (undefined4 *)*param_7;
  *param_7 = puVar2 + 1;
  uVar1 = *puVar2;
  *param_7 = puVar2 + 2;
  uVar4 = puVar2[1];
  *param_7 = puVar2 + 3;
  uVar5 = puVar2[2];
  uVar1 = bt_bdaddr_toa(uVar1,auStack_38);
  extended_alog(param_1,param_2,2,param_4,DAT_000298d8 + 0x298a4,uVar1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_000298dc + 0x298b6,uVar4,uVar5);
  if (local_24 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_000298e0 @ 000298e0 size=108 ==== */

void FUN_000298e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar3 = *(int **)(DAT_0002994c + 0x298f6 + DAT_00029950);
  local_24 = *piVar3;
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar4 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar1 = bt_bdaddr_toa(puVar2[1],auStack_38);
  extended_alog(param_1,param_2,2,param_4,DAT_00029954 + 0x29920,uVar1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_00029958 + 0x29932,uVar4);
  if (local_24 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002995c @ 0002995c size=146 ==== */

void FUN_0002995c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar4 = *(int **)(DAT_000299f4 + 0x29972 + DAT_000299f8);
  local_24 = *piVar4;
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar5 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar1 = bt_bdaddr_toa(puVar2[1],auStack_38);
  extended_alog(param_1,param_2,2,param_4,DAT_000299fc + 0x2999c,uVar1);
  switch(uVar5) {
  case 0:
    iVar3 = DAT_00029a00 + 0x299b6;
    break;
  case 1:
    iVar3 = DAT_00029a10 + 0x299ce;
    break;
  case 2:
    iVar3 = DAT_00029a04 + 0x299bc;
    break;
  case 3:
    iVar3 = DAT_00029a08 + 0x299c2;
    break;
  default:
    iVar3 = DAT_00029a0c + 0x299c8;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_00029a14 + 0x299d6,iVar3);
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_00029a18 @ 00029a18 size=74 ==== */

void FUN_00029a18(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int *piVar3;
  undefined1 auStack_30 [20];
  int local_1c;
  
  piVar3 = *(int **)(DAT_00029a64 + 0x29a2a + DAT_00029a68);
  local_1c = *piVar3;
  puVar2 = (undefined4 *)*param_7;
  *param_7 = puVar2 + 1;
  uVar1 = bt_bdaddr_toa(*puVar2,auStack_30);
  extended_alog(param_1,param_2,2,param_4,DAT_00029a6c + 0x29a4c,uVar1);
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_00029a70 @ 00029a70 size=142 ==== */

void FUN_00029a70(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar4 = *(int **)(DAT_00029b00 + 0x29a86 + DAT_00029b04);
  local_24 = *piVar4;
  piVar2 = (int *)*param_7;
  *param_7 = (int)(piVar2 + 1);
  iVar3 = *piVar2;
  *param_7 = (int)(piVar2 + 2);
  uVar1 = bt_bdaddr_toa(piVar2[1],auStack_38);
  extended_alog(param_1,param_2,2,param_4,DAT_00029b08 + 0x29ab0,uVar1);
  if (iVar3 == 1) {
    iVar3 = DAT_00029b18 + 0x29ada;
  }
  else if (iVar3 == 0) {
    iVar3 = DAT_00029b0c + 0x29ac8;
  }
  else if (iVar3 == 2) {
    iVar3 = DAT_00029b10 + 0x29ace;
  }
  else {
    iVar3 = DAT_00029b14 + 0x29ad4;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_00029b1c + 0x29ae2,iVar3);
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== cback_av_src_get_interface @ 00029cc8 size=12 ==== */

int cback_av_src_get_interface(undefined4 param_1)

{
  *(undefined4 *)(cback_av_src_get_interface + DAT_00029cd4 + 6) = param_1;
  return (int)&DAT_00029cd4 + DAT_00029cd8;
}


/* ==== FUN_00029cdc @ 00029cdc size=452 ==== */

int FUN_00029cdc(int param_1)

{
  if (param_1 == 0x81) {
    return DAT_00029ee8 + 0x29e1c;
  }
  if (param_1 < 0x82) {
    if (param_1 == 9) {
      return DAT_00029ec0 + 0x29de0;
    }
    if (param_1 < 10) {
      if (param_1 == 4) {
        return DAT_00029eac + 0x29dc2;
      }
      if (param_1 < 5) {
        if (param_1 == 1) {
          return (int)&DAT_00029ea0 + DAT_00029f40;
        }
        if (param_1 < 2) {
          if (param_1 == 0) {
            return DAT_00029ea0 + 0x29db0;
          }
        }
        else {
          if (param_1 == 2) {
            return DAT_00029ea4 + 0x29db6;
          }
          if (param_1 == 3) {
            return DAT_00029ea8 + 0x29dbc;
          }
        }
      }
      else {
        if (param_1 == 6) {
          return DAT_00029eb4 + 0x29dce;
        }
        if (param_1 < 6) {
          return DAT_00029eb0 + 0x29dc8;
        }
        if (param_1 == 7) {
          return DAT_00029eb8 + 0x29dd4;
        }
        if (param_1 == 8) {
          return DAT_00029ebc + 0x29dda;
        }
      }
    }
    else {
      if (param_1 == 0xe) {
        return DAT_00029ed4 + 0x29dfe;
      }
      if (param_1 < 0xf) {
        if (param_1 == 0xb) {
          return DAT_00029ec8 + 0x29dec;
        }
        if (param_1 < 0xb) {
          return DAT_00029ec4 + 0x29de6;
        }
        if (param_1 == 0xc) {
          return DAT_00029ecc + 0x29df2;
        }
        if (param_1 == 0xd) {
          return DAT_00029ed0 + 0x29df8;
        }
      }
      else {
        if (param_1 == 0x10) {
          return DAT_00029edc + 0x29e0a;
        }
        if (param_1 < 0x10) {
          return DAT_00029ed8 + 0x29e04;
        }
        if (param_1 == 0x11) {
          return DAT_00029ee0 + 0x29e10;
        }
        if (param_1 == 0x80) {
          return DAT_00029ee4 + 0x29e16;
        }
      }
    }
  }
  else {
    if (param_1 == 0x8b) {
      return DAT_00029f10 + 0x29e58;
    }
    if (param_1 < 0x8c) {
      if (param_1 == 0x86) {
        return DAT_00029efc + 0x29e3a;
      }
      if (param_1 < 0x87) {
        if (param_1 == 0x83) {
          return DAT_00029ef0 + 0x29e28;
        }
        if (param_1 < 0x83) {
          return DAT_00029eec + 0x29e22;
        }
        if (param_1 == 0x84) {
          return DAT_00029ef4 + 0x29e2e;
        }
        if (param_1 == 0x85) {
          return DAT_00029ef8 + 0x29e34;
        }
      }
      else {
        if (param_1 == 0x88) {
          return DAT_00029f04 + 0x29e46;
        }
        if (param_1 < 0x88) {
          return DAT_00029f00 + 0x29e40;
        }
        if (param_1 == 0x89) {
          return DAT_00029f08 + 0x29e4c;
        }
        if (param_1 == 0x8a) {
          return DAT_00029f0c + 0x29e52;
        }
      }
    }
    else {
      if (param_1 == 0x90) {
        return DAT_00029f24 + 0x29e76;
      }
      if (param_1 < 0x91) {
        if (param_1 == 0x8d) {
          return DAT_00029f18 + 0x29e64;
        }
        if (param_1 < 0x8d) {
          return DAT_00029f14 + 0x29e5e;
        }
        if (param_1 == 0x8e) {
          return DAT_00029f1c + 0x29e6a;
        }
        if (param_1 == 0x8f) {
          return DAT_00029f20 + 0x29e70;
        }
      }
      else {
        if (param_1 == 0xfd) {
          return DAT_00029f30 + 0x29e88;
        }
        if (param_1 < 0xfe) {
          if (param_1 == 0x91) {
            return DAT_00029f28 + 0x29e7c;
          }
          if (param_1 == 0x92) {
            return DAT_00029f2c + 0x29e82;
          }
        }
        else {
          if (param_1 == 0xfe) {
            return DAT_00029f34 + 0x29e8e;
          }
          if (param_1 == 0xff) {
            return DAT_00029f38 + 0x29e94;
          }
        }
      }
    }
  }
  return DAT_00029f3c + 0x29e9a;
}


/* ==== FUN_00029f44 @ 00029f44 size=72 ==== */

void FUN_00029f44(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar4 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar3 = puVar2[1];
  uVar1 = FUN_00029cdc(uVar3);
  extended_alog(param_1,param_2,param_3,param_4,DAT_00029f8c + 0x29f7e,uVar3,uVar1,uVar4);
  return;
}


/* ==== FUN_00029f90 @ 00029f90 size=86 ==== */

void FUN_00029f90(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar5 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar4 = puVar2[1];
  *param_7 = (int)(puVar2 + 3);
  uVar3 = puVar2[2];
  uVar1 = FUN_00029cdc(uVar3);
  extended_alog(param_1,param_2,param_3,param_4,DAT_00029fe8 + 0x29fd4,uVar5,uVar4,uVar3,uVar1);
  return;
}


/* ==== FUN_00029fec @ 00029fec size=102 ==== */

void FUN_00029fec(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar5 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar4 = puVar2[1];
  *param_7 = (int)(puVar2 + 3);
  uVar3 = puVar2[2];
  *param_7 = (int)(puVar2 + 4);
  uVar1 = FUN_00029cdc(uVar3);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a054 + 0x2a03a,uVar5,uVar4,uVar3,uVar1,
                puVar2[3]);
  return;
}


/* ==== FUN_0002a058 @ 0002a058 size=120 ==== */

void FUN_0002a058(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  puVar3 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar3 + 1);
  uVar2 = *puVar3;
  *param_7 = (int)(puVar3 + 2);
  uVar6 = puVar3[1];
  *param_7 = (int)(puVar3 + 3);
  uVar5 = puVar3[2];
  *param_7 = (int)(puVar3 + 4);
  uVar4 = puVar3[3];
  *param_7 = (int)(puVar3 + 5);
  uVar1 = FUN_00029cdc(uVar4);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a0d0 + 0x2a0ae,uVar2,uVar6,uVar4,uVar1,uVar5
                ,puVar3[4]);
  return;
}


/* ==== FUN_0002a0d4 @ 0002a0d4 size=72 ==== */

void FUN_0002a0d4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar4 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar3 = puVar2[1];
  uVar1 = FUN_00029cdc(uVar3);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a11c + 0x2a10e,uVar4,uVar3,uVar1);
  return;
}


/* ==== FUN_0002a120 @ 0002a120 size=72 ==== */

void FUN_0002a120(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar4 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar3 = puVar2[1];
  uVar1 = FUN_00029cdc(uVar3);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a168 + 0x2a15a,uVar4,uVar3,uVar1);
  return;
}


/* ==== FUN_0002a16c @ 0002a16c size=72 ==== */

void FUN_0002a16c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar4 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar3 = puVar2[1];
  uVar1 = FUN_00029cdc(uVar3);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a1b4 + 0x2a1a6,uVar4,uVar3,uVar1);
  return;
}


/* ==== FUN_0002a1b8 @ 0002a1b8 size=72 ==== */

void FUN_0002a1b8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar4 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar3 = puVar2[1];
  uVar1 = FUN_00029cdc(uVar3);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a200 + 0x2a1f2,uVar4,uVar3,uVar1);
  return;
}


/* ==== FUN_0002a204 @ 0002a204 size=74 ==== */

void FUN_0002a204(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar3 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar1 = FUN_00029cdc(uVar3);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a250 + 0x2a23a,uVar3,uVar1,puVar2[1]);
  return;
}


/* ==== FUN_0002a254 @ 0002a254 size=72 ==== */

void FUN_0002a254(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar4 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar3 = puVar2[1];
  uVar1 = FUN_00029cdc(uVar3);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a29c + 0x2a28e,uVar4,uVar3,uVar1);
  return;
}


/* ==== FUN_0002a2e0 @ 0002a2e0 size=88 ==== */

void FUN_0002a2e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar4 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar3 = puVar2[1];
  *param_7 = (int)(puVar2 + 3);
  uVar1 = FUN_00029cdc(uVar3);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a338 + 0x2a324,uVar4,uVar3,uVar1,puVar2[2]);
  return;
}


/* ==== FUN_0002a35c @ 0002a35c size=86 ==== */

void FUN_0002a35c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar5 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar4 = puVar2[1];
  *param_7 = (int)(puVar2 + 3);
  uVar3 = puVar2[2];
  uVar1 = FUN_00029cdc(uVar3);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a3b4 + 0x2a3a0,uVar5,uVar4,uVar3,uVar1);
  return;
}


/* ==== FUN_0002a3b8 @ 0002a3b8 size=72 ==== */

void FUN_0002a3b8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar4 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar3 = puVar2[1];
  uVar1 = FUN_00029cdc(uVar3);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a400 + 0x2a3f2,uVar4,uVar3,uVar1);
  return;
}


/* ==== FUN_0002a51c @ 0002a51c size=74 ==== */

void FUN_0002a51c(undefined4 param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0) {
    iVar1 = DAT_0002a56c + 0x2a532;
  }
  else {
    iVar1 = DAT_0002a568 + 0x2a52c;
  }
  extended_alog(DAT_0002a574 + 0x2a546,0xffffffff,3,DAT_0002a578 + 0x2a548,DAT_0002a570 + 0x2a53e,
                (int)&DAT_0002a56c + DAT_0002a57c,param_1,iVar1);
  (**(code **)(*(int *)(DAT_0002a580 + 0x2a562) + 8))(param_1,param_2);
  return;
}


/* ==== FUN_0002a5d0 @ 0002a5d0 size=224 ==== */

void FUN_0002a5d0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined1 uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  undefined4 uVar7;
  undefined1 auStack_54 [40];
  int local_2c;
  
  piVar6 = *(int **)(DAT_0002a6b0 + 0x2a5e6 + DAT_0002a6b4);
  local_2c = *piVar6;
  puVar3 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar3 + 1);
  uVar7 = *puVar3;
  *param_7 = (int)(puVar3 + 3);
  iVar5 = puVar3[2];
  uVar1 = *(undefined1 *)(iVar5 + 0x33);
  uVar2 = FUN_00029cdc(uVar1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a6b8 + 0x2a61c,uVar7,uVar2,uVar1);
  uVar2 = bt_uuid_toa(iVar5,auStack_54,1);
  if (*(char *)(iVar5 + 0x11) == '\0') {
    iVar4 = DAT_0002a6c0 + 0x2a640;
  }
  else {
    iVar4 = DAT_0002a6bc + 0x2a63a;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a6c4 + 0x2a64c,uVar2,
                *(undefined1 *)(iVar5 + 0x10),iVar4);
  uVar2 = bt_uuid_toa(iVar5 + 0x12,auStack_54,1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a6c8 + 0x2a670,uVar2,
                *(undefined1 *)(iVar5 + 0x22));
  uVar2 = bt_uuid_toa(iVar5 + 0x23,auStack_54,1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a6cc + 0x2a696,uVar2);
  if (local_2c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002a6d0 @ 0002a6d0 size=192 ==== */

void FUN_0002a6d0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined1 uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  undefined4 uVar7;
  undefined1 auStack_54 [40];
  int local_2c;
  
  piVar6 = *(int **)(DAT_0002a790 + 0x2a6e6 + DAT_0002a794);
  local_2c = *piVar6;
  puVar3 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar3 + 1);
  uVar7 = *puVar3;
  *param_7 = (int)(puVar3 + 3);
  iVar5 = puVar3[2];
  uVar1 = *(undefined1 *)(iVar5 + 0x33);
  uVar2 = FUN_00029cdc(uVar1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a798 + 0x2a71c,uVar7,uVar2,uVar1);
  uVar2 = bt_uuid_toa(iVar5,auStack_54,1);
  if (*(char *)(iVar5 + 0x11) == '\0') {
    iVar4 = DAT_0002a7a0 + 0x2a740;
  }
  else {
    iVar4 = DAT_0002a79c + 0x2a73a;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a7a4 + 0x2a74c,uVar2,
                *(undefined1 *)(iVar5 + 0x10),iVar4);
  uVar2 = bt_uuid_toa(iVar5 + 0x12,auStack_54,1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a7a8 + 0x2a770,uVar2,
                *(undefined1 *)(iVar5 + 0x22));
  if (local_2c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002a7ac @ 0002a7ac size=114 ==== */

void FUN_0002a7ac(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  undefined4 uVar6;
  undefined1 auStack_4c [40];
  int local_24;
  
  piVar4 = *(int **)(DAT_0002a820 + 0x2a7c2 + DAT_0002a824);
  local_24 = *piVar4;
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar6 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  iVar5 = puVar2[1];
  uVar1 = bt_uuid_toa(iVar5,auStack_4c,1);
  if (*(char *)(iVar5 + 0x11) == '\0') {
    iVar3 = DAT_0002a82c + 0x2a7f4;
  }
  else {
    iVar3 = DAT_0002a828 + 0x2a7ee;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a830 + 0x2a800,uVar6,uVar1,
                *(undefined1 *)(iVar5 + 0x10),iVar3);
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002a834 @ 0002a834 size=226 ==== */

void FUN_0002a834(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  undefined4 uVar9;
  undefined1 auStack_54 [40];
  int local_2c;
  
  piVar7 = *(int **)(DAT_0002a918 + 0x2a84a + DAT_0002a91c);
  puVar2 = (undefined4 *)*param_7;
  local_2c = *piVar7;
  *param_7 = (int)(puVar2 + 1);
  uVar3 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar4 = puVar2[1];
  *param_7 = (int)(puVar2 + 3);
  uVar9 = puVar2[2];
  *param_7 = (int)(puVar2 + 4);
  iVar6 = puVar2[3];
  *param_7 = (int)(puVar2 + 5);
  iVar8 = puVar2[4];
  uVar1 = FUN_00029cdc(uVar9);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a920 + 0x2a896,uVar3,uVar4,uVar9,uVar1);
  uVar3 = bt_uuid_toa(iVar6,auStack_54,1);
  if (*(char *)(iVar6 + 0x11) == '\0') {
    iVar5 = DAT_0002a928 + 0x2a8c8;
  }
  else {
    iVar5 = DAT_0002a924 + 0x2a8c2;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a92c + 0x2a8d4,uVar3,
                *(undefined1 *)(iVar6 + 0x10),iVar5,uVar1);
  uVar1 = bt_uuid_toa(iVar8,auStack_54,1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a930 + 0x2a8f6,uVar1,
                *(undefined1 *)(iVar8 + 0x10));
  if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002a934 @ 0002a934 size=118 ==== */

void FUN_0002a934(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 auStack_54 [40];
  int local_2c;
  
  piVar4 = *(int **)(DAT_0002a9ac + 0x2a94a + DAT_0002a9b0);
  local_2c = *piVar4;
  puVar3 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar3 + 1);
  uVar5 = *puVar3;
  *param_7 = (int)(puVar3 + 2);
  uVar6 = puVar3[1];
  *param_7 = (int)(puVar3 + 3);
  uVar1 = FUN_00029cdc(uVar5);
  uVar2 = bt_uuid_toa(puVar3[2],auStack_54,1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002a9b4 + 0x2a990,uVar5,uVar1,uVar6,uVar2);
  if (local_2c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002a9b8 @ 0002a9b8 size=222 ==== */

void FUN_0002a9b8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  undefined4 uVar8;
  undefined1 auStack_54 [40];
  int local_2c;
  
  piVar7 = *(int **)(DAT_0002aa98 + 0x2a9ce + DAT_0002aa9c);
  puVar2 = (undefined4 *)*param_7;
  local_2c = *piVar7;
  *param_7 = (int)(puVar2 + 1);
  uVar3 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar8 = puVar2[1];
  *param_7 = (int)(puVar2 + 3);
  iVar6 = puVar2[2];
  *param_7 = (int)(puVar2 + 4);
  iVar5 = puVar2[3];
  uVar1 = FUN_00029cdc(uVar8);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002aaa0 + 0x2aa10,uVar3,uVar8,uVar1);
  uVar1 = bt_uuid_toa(iVar6,auStack_54,1);
  if (*(char *)(iVar6 + 0x11) == '\0') {
    iVar4 = DAT_0002aaa8 + 0x2aa3a;
  }
  else {
    iVar4 = DAT_0002aaa4 + 0x2aa34;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002aaac + 0x2aa46,uVar1,
                *(undefined1 *)(iVar6 + 0x10),iVar4);
  uVar1 = bt_uuid_toa(iVar5,auStack_54,1);
  if (*(char *)(iVar5 + 0x11) == '\0') {
    iVar6 = DAT_0002aab4 + 0x2aa6c;
  }
  else {
    iVar6 = DAT_0002aab0 + 0x2aa66;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002aab8 + 0x2aa78,uVar1,
                *(undefined1 *)(iVar5 + 0x10),iVar6);
  if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002aabc @ 0002aabc size=262 ==== */

void FUN_0002aabc(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  undefined4 uVar9;
  undefined1 auStack_54 [40];
  int local_2c;
  
  piVar7 = *(int **)(DAT_0002abc4 + 0x2aad2 + DAT_0002abc8);
  puVar2 = (undefined4 *)*param_7;
  local_2c = *piVar7;
  *param_7 = (int)(puVar2 + 1);
  uVar3 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar4 = puVar2[1];
  *param_7 = (int)(puVar2 + 3);
  iVar6 = puVar2[2];
  *param_7 = (int)(puVar2 + 4);
  iVar8 = puVar2[3];
  *param_7 = (int)(puVar2 + 5);
  uVar9 = puVar2[4];
  uVar1 = FUN_00029cdc(uVar4);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002abcc + 0x2ab24,uVar3,uVar4,uVar1);
  uVar1 = bt_uuid_toa(iVar6,auStack_54,1);
  if (*(char *)(iVar6 + 0x11) == '\0') {
    iVar5 = DAT_0002abd4 + 0x2ab56;
  }
  else {
    iVar5 = DAT_0002abd0 + 0x2ab50;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002abd8 + 0x2ab62,uVar1,
                *(undefined1 *)(iVar6 + 0x10),iVar5);
  uVar1 = bt_uuid_toa(iVar8,auStack_54,1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002abdc + 0x2ab84,uVar1,
                *(undefined1 *)(iVar8 + 0x10));
  uVar1 = bt_uuid_toa(uVar9,auStack_54,1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002abe0 + 0x2aba8,uVar1);
  if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002abe4 @ 0002abe4 size=230 ==== */

void FUN_0002abe4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  undefined4 *puVar9;
  undefined1 auStack_54 [40];
  int local_2c;
  
  piVar7 = *(int **)(DAT_0002accc + 0x2abfa + DAT_0002acd0);
  puVar9 = (undefined4 *)*param_7;
  local_2c = *piVar7;
  *param_7 = (int)(puVar9 + 1);
  uVar2 = *puVar9;
  *param_7 = (int)(puVar9 + 2);
  uVar3 = puVar9[1];
  *param_7 = (int)(puVar9 + 3);
  iVar6 = puVar9[2];
  *param_7 = (int)(puVar9 + 4);
  iVar8 = puVar9[3];
  *param_7 = (int)(puVar9 + 5);
  uVar1 = FUN_00029cdc(uVar3);
  uVar4 = puVar9[4];
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002acd4 + 0x2ac48,uVar2,uVar3,uVar1,uVar4);
  uVar1 = bt_uuid_toa(iVar6,auStack_54,1);
  if (*(char *)(iVar6 + 0x11) == '\0') {
    iVar5 = DAT_0002acdc + 0x2ac7c;
  }
  else {
    iVar5 = DAT_0002acd8 + 0x2ac76;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002ace0 + 0x2ac88,uVar1,
                *(undefined1 *)(iVar6 + 0x10),iVar5,uVar4);
  uVar1 = bt_uuid_toa(iVar8,auStack_54,1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002ace4 + 0x2acaa,uVar1,
                *(undefined1 *)(iVar8 + 0x10));
  if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002ae10 @ 0002ae10 size=200 ==== */

void FUN_0002ae10(undefined4 param_1,int param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined1 auStack_4c [40];
  int local_24;
  
  piVar3 = *(int **)(DAT_0002aed8 + 0x2ae26 + DAT_0002aedc);
  local_24 = *piVar3;
  extended_alog(DAT_0002aee0 + 0x2ae3c,0xffffffff,3,DAT_0002aeec + 0x2ae50,DAT_0002aee4 + 0x2ae42,
                DAT_0002aee8 + 0x2ae98,param_1,param_4);
  uVar1 = bt_uuid_toa(param_2,auStack_4c,1);
  if (*(char *)(param_2 + 0x11) == '\0') {
    iVar2 = DAT_0002aef4 + 0x2ae6e;
  }
  else {
    iVar2 = DAT_0002aef0 + 0x2ae68;
  }
  iVar5 = DAT_0002aef8 + 0x2ae76;
  iVar4 = DAT_0002aefc + 0x2ae7a;
  extended_alog(iVar5,0xffffffff,3,iVar4,DAT_0002af00 + 0x2ae7e,uVar1,
                *(undefined1 *)(param_2 + 0x10),iVar2);
  uVar1 = bt_uuid_toa(param_3,auStack_4c,1);
  extended_alog(iVar5,0xffffffff,3,iVar4,DAT_0002af04 + 0x2aea8,uVar1,
                *(undefined1 *)(param_3 + 0x10));
  (**(code **)(*(int *)(DAT_0002af08 + 0x2aec2) + 0x28))(param_1,param_2,param_3,param_4);
  if (local_24 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002af0c @ 0002af0c size=234 ==== */

void FUN_0002af0c(undefined4 param_1,int param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined1 auStack_4c [40];
  int local_24;
  
  piVar4 = *(int **)(DAT_0002aff8 + 0x2af22 + DAT_0002affc);
  local_24 = *piVar4;
  extended_alog(DAT_0002b000 + 0x2af38,0xffffffff,3,DAT_0002b00c + 0x2af48,DAT_0002b004 + 0x2af3a,
                DAT_0002b008 + 0x2afa8,param_1);
  uVar1 = bt_uuid_toa(param_2,auStack_4c,1);
  if (*(char *)(param_2 + 0x11) == '\0') {
    iVar2 = DAT_0002b014 + 0x2af66;
  }
  else {
    iVar2 = DAT_0002b010 + 0x2af60;
  }
  iVar6 = DAT_0002b018 + 0x2af6e;
  iVar5 = DAT_0002b01c + 0x2af72;
  extended_alog(iVar6,0xffffffff,3,iVar5,DAT_0002b020 + 0x2af76,uVar1,
                *(undefined1 *)(param_2 + 0x10),iVar2);
  uVar1 = bt_uuid_toa(param_3,auStack_4c,1);
  uVar3 = (uint)*(byte *)(param_3 + 0x10);
  extended_alog(iVar6,0xffffffff,3,iVar5,DAT_0002b024 + 0x2afa0,uVar1,uVar3);
  if (param_4 != 0) {
    uVar1 = bt_uuid_toa(param_4,auStack_4c,1);
    extended_alog(iVar6,0xffffffff,3,iVar5,DAT_0002b028 + 0x2afca,uVar1,uVar3,iVar2);
  }
  (**(code **)(*(int *)(DAT_0002b02c + 0x2afe0) + 0x24))(param_1,param_2,param_3,param_4);
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002b030 @ 0002b030 size=194 ==== */

void FUN_0002b030(undefined4 param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined1 auStack_4c [40];
  int local_24;
  
  piVar3 = *(int **)(DAT_0002b0f4 + 0x2b040 + DAT_0002b0f8);
  local_24 = *piVar3;
  extended_alog(DAT_0002b0fc + 0x2b05a,0xffffffff,3,DAT_0002b108 + 0x2b06a,DAT_0002b100 + 0x2b05c,
                DAT_0002b104 + 0x2b0da,param_1);
  uVar1 = bt_uuid_toa(param_2,auStack_4c,1);
  if (*(char *)(param_2 + 0x11) == '\0') {
    iVar2 = DAT_0002b110 + 0x2b088;
  }
  else {
    iVar2 = DAT_0002b10c + 0x2b082;
  }
  iVar5 = DAT_0002b114 + 0x2b090;
  iVar4 = DAT_0002b118 + 0x2b094;
  extended_alog(iVar5,0xffffffff,3,iVar4,DAT_0002b11c + 0x2b098,uVar1,
                *(undefined1 *)(param_2 + 0x10),iVar2);
  if (param_3 != 0) {
    uVar1 = bt_uuid_toa(param_3,auStack_4c,1);
    extended_alog(iVar5,0xffffffff,3,iVar4,DAT_0002b120 + 0x2b0c4,uVar1,
                  *(undefined1 *)(param_3 + 0x10),iVar2);
  }
  (**(code **)(*(int *)(DAT_0002b124 + 0x2b0de) + 0x20))(param_1,param_2,param_3);
  if (local_24 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002b334 @ 0002b334 size=140 ==== */

void FUN_0002b334(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined1 auStack_40 [20];
  int local_2c;
  
  piVar3 = *(int **)(DAT_0002b3c0 + 0x2b34a + DAT_0002b3c4);
  local_2c = *piVar3;
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar7 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar6 = puVar2[1];
  *param_7 = (int)(puVar2 + 3);
  uVar5 = puVar2[2];
  *param_7 = (int)(puVar2 + 4);
  uVar1 = puVar2[3];
  *param_7 = (int)(puVar2 + 5);
  uVar4 = puVar2[4];
  uVar1 = bt_bdaddr_toa(uVar1,auStack_40);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002b3c8 + 0x2b398,uVar7,uVar6,uVar5,uVar1,uVar4
               );
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002b3cc @ 0002b3cc size=132 ==== */

void FUN_0002b3cc(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined1 auStack_40 [20];
  int local_2c;
  
  piVar4 = *(int **)(DAT_0002b450 + 0x2b3e2 + DAT_0002b454);
  local_2c = *piVar4;
  puVar3 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar3 + 1);
  uVar7 = *puVar3;
  *param_7 = (int)(puVar3 + 2);
  uVar1 = puVar3[1];
  *param_7 = (int)(puVar3 + 3);
  uVar6 = puVar3[2];
  *param_7 = (int)(puVar3 + 4);
  uVar5 = puVar3[3];
  uVar1 = bt_bdaddr_toa(uVar1,auStack_40);
  uVar2 = FUN_00029cdc(uVar5);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002b458 + 0x2b42a,uVar7,uVar1,uVar6,uVar5,uVar2
               );
  if (local_2c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002b45c @ 0002b45c size=148 ==== */

void FUN_0002b45c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined1 auStack_40 [20];
  int local_2c;
  
  piVar4 = *(int **)(DAT_0002b4f0 + 0x2b472 + DAT_0002b4f4);
  puVar2 = (undefined4 *)*param_7;
  local_2c = *piVar4;
  *param_7 = (int)(puVar2 + 1);
  uVar7 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar6 = puVar2[1];
  *param_7 = (int)(puVar2 + 3);
  uVar3 = puVar2[2];
  *param_7 = (int)(puVar2 + 4);
  uVar5 = puVar2[3];
  uVar1 = FUN_00029cdc(uVar6);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002b4f8 + 0x2b4b2,uVar6,uVar1,uVar3,uVar7);
  uVar1 = bt_bdaddr_toa(uVar5,auStack_40);
  extended_alog(param_1,param_2,2,param_4,DAT_0002b4fc + 0x2b4d8,uVar1);
  if (local_2c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002b500 @ 0002b500 size=148 ==== */

void FUN_0002b500(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined1 auStack_40 [20];
  int local_2c;
  
  piVar4 = *(int **)(DAT_0002b594 + 0x2b516 + DAT_0002b598);
  puVar2 = (undefined4 *)*param_7;
  local_2c = *piVar4;
  *param_7 = (int)(puVar2 + 1);
  uVar7 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar6 = puVar2[1];
  *param_7 = (int)(puVar2 + 3);
  uVar3 = puVar2[2];
  *param_7 = (int)(puVar2 + 4);
  uVar5 = puVar2[3];
  uVar1 = FUN_00029cdc(uVar6);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002b59c + 0x2b556,uVar6,uVar1,uVar3,uVar7);
  uVar1 = bt_bdaddr_toa(uVar5,auStack_40);
  extended_alog(param_1,param_2,2,param_4,DAT_0002b5a0 + 0x2b57c,uVar1);
  if (local_2c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002b6d4 @ 0002b6d4 size=232 ==== */

void FUN_0002b6d4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined1 auStack_60 [40];
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar5 = *(int **)(DAT_0002b7bc + 0x2b6ec + DAT_0002b7c0);
  iVar3 = DAT_0002b7c4 + 0x2b6fa;
  iVar2 = DAT_0002b7c8 + 0x2b6fc;
  local_24 = *piVar5;
  extended_alog(iVar3,0xffffffff,3,iVar2,DAT_0002b7cc + 0x2b70a,DAT_0002b7d0 + 0x2b800,param_1);
  uVar1 = bt_bdaddr_toa(param_2,auStack_38);
  extended_alog(iVar3,0xffffffff,2,iVar2,DAT_0002b7d4 + 0x2b730,uVar1);
  uVar1 = bt_uuid_toa(param_3,auStack_60,1);
  if (*(char *)(param_3 + 0x11) == '\0') {
    iVar2 = DAT_0002b7dc + 0x2b752;
  }
  else {
    iVar2 = DAT_0002b7d8 + 0x2b74c;
  }
  iVar4 = DAT_0002b7e0 + 0x2b75a;
  iVar3 = DAT_0002b7e4 + 0x2b75e;
  extended_alog(iVar4,0xffffffff,3,iVar3,DAT_0002b7e8 + 0x2b762,uVar1,
                *(undefined1 *)(param_3 + 0x10),iVar2);
  uVar1 = bt_uuid_toa(param_4,auStack_60,1);
  extended_alog(iVar4,0xffffffff,3,iVar3,DAT_0002b7ec + 0x2b78c,uVar1,
                *(undefined1 *)(param_4 + 0x10));
  (**(code **)(*(int *)(DAT_0002b7f0 + 0x2b7a6) + 0x40))(param_1,param_2,param_3,param_4);
  if (local_24 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002b7f4 @ 0002b7f4 size=234 ==== */

void FUN_0002b7f4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined1 auStack_60 [40];
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar5 = *(int **)(DAT_0002b8e0 + 0x2b80c + DAT_0002b8e4);
  iVar3 = DAT_0002b8e8 + 0x2b81a;
  iVar2 = DAT_0002b8ec + 0x2b81c;
  local_24 = *piVar5;
  extended_alog(iVar3,0xffffffff,3,iVar2,DAT_0002b8f0 + 0x2b82a,DAT_0002b8f4 + 0x2b940,param_1);
  uVar1 = bt_bdaddr_toa(param_2,auStack_38);
  extended_alog(iVar3,0xffffffff,2,iVar2,DAT_0002b8f8 + 0x2b852,uVar1);
  uVar1 = bt_uuid_toa(param_3,auStack_60,1);
  if (*(char *)(param_3 + 0x11) == '\0') {
    iVar2 = DAT_0002b900 + 0x2b874;
  }
  else {
    iVar2 = DAT_0002b8fc + 0x2b86e;
  }
  iVar4 = DAT_0002b904 + 0x2b87c;
  iVar3 = DAT_0002b908 + 0x2b880;
  extended_alog(iVar4,0xffffffff,3,iVar3,DAT_0002b90c + 0x2b884,uVar1,
                *(undefined1 *)(param_3 + 0x10),iVar2);
  uVar1 = bt_uuid_toa(param_4,auStack_60,1);
  extended_alog(iVar4,0xffffffff,3,iVar3,DAT_0002b910 + 0x2b8ae,uVar1,
                *(undefined1 *)(param_4 + 0x10));
  (**(code **)(*(int *)(DAT_0002b914 + 0x2b8c8) + 0x3c))(param_1,param_2,param_3,param_4);
  if (local_24 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002b9bc @ 0002b9bc size=138 ==== */

void FUN_0002b9bc(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar4 = *(int **)(DAT_0002ba48 + 0x2b9cc + DAT_0002ba4c);
  iVar3 = DAT_0002ba50 + 0x2b9e0;
  local_24 = *piVar4;
  iVar2 = DAT_0002ba54 + 0x2b9e6;
  extended_alog(iVar3,0xffffffff,3,iVar2,DAT_0002ba58 + 0x2b9f4,DAT_0002ba5c + 0x2bb32,param_1,
                param_3);
  uVar1 = bt_bdaddr_toa(param_2,auStack_38);
  extended_alog(iVar3,0xffffffff,2,iVar2,DAT_0002ba60 + 0x2ba1c,uVar1);
  (**(code **)(*(int *)(DAT_0002ba64 + 0x2ba32) + 0x10))(param_1,param_2,param_3);
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002ba68 @ 0002ba68 size=158 ==== */

void FUN_0002ba68(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar2 = *(int **)(DAT_0002bb08 + 0x2ba7e + DAT_0002bb0c);
  local_24 = *piVar2;
  if (param_3 == 0) {
    iVar3 = DAT_0002bb14 + 0x2ba96;
  }
  else {
    iVar3 = DAT_0002bb10 + 0x2ba90;
  }
  iVar5 = DAT_0002bb1c + 0x2baa8;
  iVar4 = DAT_0002bb20 + 0x2baac;
  extended_alog(iVar5,0xffffffff,3,iVar4,DAT_0002bb18 + 0x2baa2,DAT_0002bb24 + 0x2bbfc,param_1,iVar3
                ,param_4);
  uVar1 = bt_bdaddr_toa(param_2,auStack_38);
  extended_alog(iVar5,0xffffffff,2,iVar4,DAT_0002bb28 + 0x2bada,uVar1);
  (**(code **)(*(int *)(DAT_0002bb2c + 0x2baf0) + 0xc))(param_1,param_2,param_3,param_4);
  if (local_24 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002bb30 @ 0002bb30 size=254 ==== */

void FUN_0002bb30(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  undefined4 uVar7;
  undefined1 auStack_4c [40];
  int local_24;
  
  piVar6 = *(int **)(DAT_0002bc30 + 0x2bb46 + DAT_0002bc34);
  local_24 = *piVar6;
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar7 = *puVar2;
  *param_7 = (int)(puVar2 + 3);
  iVar5 = puVar2[2];
  uVar1 = FUN_00029cdc(*(undefined1 *)(iVar5 + 0x290));
  uVar3 = (uint)*(ushort *)(iVar5 + 0x28c);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002bc38 + 0x2bb72,uVar7,
                *(undefined2 *)(iVar5 + 0x28e),uVar1,uVar3);
  uVar1 = bt_uuid_toa(iVar5,auStack_4c,1);
  if (*(char *)(iVar5 + 0x11) == '\0') {
    iVar4 = DAT_0002bc40 + 0x2bba6;
  }
  else {
    iVar4 = DAT_0002bc3c + 0x2bba0;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002bc44 + 0x2bbb2,uVar1,
                *(undefined1 *)(iVar5 + 0x10),iVar4,uVar3);
  uVar1 = bt_uuid_toa(iVar5 + 0x12,auStack_4c,1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002bc48 + 0x2bbd6,uVar1,
                *(undefined1 *)(iVar5 + 0x22));
  uVar1 = bt_uuid_toa(iVar5 + 0x23,auStack_4c,1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002bc4c + 0x2bbfc,uVar1);
  extended_hexdump(param_1,param_2,param_3,param_4,iVar5 + 0x34,*(undefined2 *)(iVar5 + 0x28c));
  if (local_24 != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002bc50 @ 0002bc50 size=222 ==== */

void FUN_0002bc50(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  undefined4 uVar7;
  undefined1 auStack_4c [40];
  int local_24;
  
  piVar6 = *(int **)(DAT_0002bd30 + 0x2bc66 + DAT_0002bd34);
  local_24 = *piVar6;
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar7 = *puVar2;
  *param_7 = (int)(puVar2 + 3);
  iVar5 = puVar2[2];
  uVar1 = FUN_00029cdc(*(undefined1 *)(iVar5 + 0x290));
  uVar3 = (uint)*(ushort *)(iVar5 + 0x28c);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002bd38 + 0x2bc92,uVar7,
                *(undefined2 *)(iVar5 + 0x28e),uVar1,uVar3);
  uVar1 = bt_uuid_toa(iVar5,auStack_4c,1);
  if (*(char *)(iVar5 + 0x11) == '\0') {
    iVar4 = DAT_0002bd40 + 0x2bcc6;
  }
  else {
    iVar4 = DAT_0002bd3c + 0x2bcc0;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002bd44 + 0x2bcd2,uVar1,
                *(undefined1 *)(iVar5 + 0x10),iVar4,uVar3);
  uVar1 = bt_uuid_toa(iVar5 + 0x12,auStack_4c,1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002bd48 + 0x2bcf6,uVar1,
                *(undefined1 *)(iVar5 + 0x22));
  extended_hexdump(param_1,param_2,2,param_4,iVar5 + 0x34,*(undefined2 *)(iVar5 + 0x28c));
  if (local_24 != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002bd4c @ 0002bd4c size=240 ==== */

void FUN_0002bd4c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int *piVar6;
  undefined4 uVar7;
  undefined1 auStack_60 [40];
  undefined1 auStack_38 [20];
  int local_24;
  
  piVar6 = *(int **)(DAT_0002be3c + 0x2bd62 + DAT_0002be40);
  local_24 = *piVar6;
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar7 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  iVar5 = puVar2[1];
  uVar1 = bt_bdaddr_toa(iVar5 + 600,auStack_38);
  if (*(char *)(iVar5 + 0x284) == '\0') {
    iVar3 = DAT_0002be48 + 0x2bd98;
  }
  else {
    iVar3 = DAT_0002be44 + 0x2bd92;
  }
  uVar4 = (uint)*(ushort *)(iVar5 + 0x282);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002be4c + 0x2bda4,uVar7,uVar1,iVar3,uVar4);
  uVar1 = bt_uuid_toa(iVar5 + 0x25e,auStack_60,1);
  if (*(char *)(iVar5 + 0x26f) == '\0') {
    iVar3 = DAT_0002be54 + 0x2bdd8;
  }
  else {
    iVar3 = DAT_0002be50 + 0x2bdd2;
  }
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002be58 + 0x2bde4,uVar1,
                *(undefined1 *)(iVar5 + 0x26e),iVar3,uVar4);
  uVar1 = bt_uuid_toa(iVar5 + 0x270,auStack_60,1);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002be5c + 0x2be08,uVar1,
                *(undefined1 *)(iVar5 + 0x280));
  extended_hexdump(param_1,param_2,2,param_4,iVar5,*(undefined2 *)(iVar5 + 0x282));
  if (local_24 != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002be60 @ 0002be60 size=116 ==== */

void FUN_0002be60(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,int *param_7)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  puVar2 = (undefined4 *)*param_7;
  *param_7 = (int)(puVar2 + 1);
  uVar4 = *puVar2;
  *param_7 = (int)(puVar2 + 2);
  uVar3 = puVar2[1];
  *param_7 = (int)(puVar2 + 5);
  *param_7 = (int)(puVar2 + 6);
  uVar1 = FUN_00029cdc(uVar3);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002bed4 + 0x2beae,uVar4,uVar3,uVar1);
  (*(code *)PTR_extended_hexdump_00037248)(param_1,param_2,param_3,param_4);
  return;
}


/* ==== FUN_0002c02c @ 0002c02c size=250 ==== */

void FUN_0002c02c(undefined4 param_1,int param_2,int param_3,undefined4 param_4,uint param_5,
                 undefined4 param_6,undefined4 param_7)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined1 auStack_54 [40];
  int local_2c;
  
  piVar4 = *(int **)(DAT_0002c128 + 0x2c04e + DAT_0002c12c);
  local_2c = *piVar4;
  uVar2 = param_6;
  extended_alog(DAT_0002c130 + 0x2c05e,0xffffffff,3,DAT_0002c13c + 0x2c078,DAT_0002c134 + 0x2c064,
                DAT_0002c138 + 0x2c1d2,param_1,param_4,param_6);
  uVar1 = bt_uuid_toa(param_2,auStack_54,1);
  if (*(char *)(param_2 + 0x11) == '\0') {
    iVar3 = DAT_0002c144 + 0x2c098;
  }
  else {
    iVar3 = DAT_0002c140 + 0x2c092;
  }
  iVar6 = DAT_0002c148 + 0x2c0a0;
  iVar5 = DAT_0002c14c + 0x2c0a4;
  extended_alog(iVar6,0xffffffff,3,iVar5,DAT_0002c150 + 0x2c0a8,uVar1,
                *(undefined1 *)(param_2 + 0x10),iVar3,uVar2);
  uVar2 = bt_uuid_toa(param_3,auStack_54,1);
  extended_alog(iVar6,0xffffffff,3,iVar5,DAT_0002c154 + 0x2c0d6,uVar2,
                *(undefined1 *)(param_3 + 0x10));
  extended_hexdump(iVar6,0xffffffff,2,iVar5,param_7,param_5 & 0xffff);
  (**(code **)(*(int *)(DAT_0002c158 + 0x2c108) + 0x2c))
            (param_1,param_2,param_3,param_4,param_5,param_6,param_7);
  if (local_2c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002c15c @ 0002c15c size=82 ==== */

void FUN_0002c15c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5,byte param_6)

{
  undefined2 uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = DAT_0002c1b0 + 0x2c17c;
  for (iVar3 = 0; 1 < (int)((uint)param_6 - iVar3); iVar3 = iVar3 + 2) {
    uVar1 = *(undefined2 *)(param_5 + iVar3);
    uVar2 = bt_service_toa(uVar1);
    extended_alog(param_1,param_2,param_3,param_4,iVar4,uVar1,uVar2);
  }
  return;
}


/* ==== FUN_0002c1b4 @ 0002c1b4 size=148 ==== */

void FUN_0002c1b4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int *param_5,byte param_6)

{
  int iVar1;
  int *__src;
  uint uVar2;
  uint __n;
  int *piVar3;
  int aiStack_40 [3];
  undefined4 local_34;
  int local_2c;
  
  piVar3 = *(int **)(DAT_0002c248 + 0x2c1c8 + DAT_0002c24c);
  __n = (uint)param_6;
  local_2c = *piVar3;
  local_34 = param_5;
  uVar2 = __stackavail();
  __src = local_34;
  if ((__n + 8 & 0xfffffff8) + 0x80 < uVar2) {
    iVar1 = -(__n + 0xf & 0x1f8);
    uVar2 = (uint)((int)aiStack_40 + iVar1 + 0xf) >> 3;
    if (uVar2 != 0) {
      local_34 = piVar3;
      memcpy((void *)(uVar2 << 3),__src,__n);
      *(undefined1 *)(__n + uVar2 * 8) = 0;
      *(int *)((int)aiStack_40 + iVar1) = DAT_0002c250 + 0x2c224;
      *(void **)((int)aiStack_40 + iVar1 + 4) = (void *)(uVar2 << 3);
      extended_alog(param_1,param_2,param_3,param_4);
      piVar3 = local_34;
    }
  }
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002c254 @ 0002c254 size=148 ==== */

void FUN_0002c254(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int *param_5,byte param_6)

{
  int iVar1;
  int *__src;
  uint uVar2;
  uint __n;
  int *piVar3;
  int aiStack_40 [3];
  undefined4 local_34;
  int local_2c;
  
  piVar3 = *(int **)(DAT_0002c2e8 + 0x2c268 + DAT_0002c2ec);
  __n = (uint)param_6;
  local_2c = *piVar3;
  local_34 = param_5;
  uVar2 = __stackavail();
  __src = local_34;
  if ((__n + 8 & 0xfffffff8) + 0x80 < uVar2) {
    iVar1 = -(__n + 0xf & 0x1f8);
    uVar2 = (uint)((int)aiStack_40 + iVar1 + 0xf) >> 3;
    if (uVar2 != 0) {
      local_34 = piVar3;
      memcpy((void *)(uVar2 << 3),__src,__n);
      *(undefined1 *)(__n + uVar2 * 8) = 0;
      *(int *)((int)aiStack_40 + iVar1) = DAT_0002c2f0 + 0x2c2c4;
      *(void **)((int)aiStack_40 + iVar1 + 4) = (void *)(uVar2 << 3);
      extended_alog(param_1,param_2,param_3,param_4);
      piVar3 = local_34;
    }
  }
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002c2f4 @ 0002c2f4 size=1594 ==== */

void FUN_0002c2f4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 *param_7)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  uint uVar11;
  uint uVar12;
  int *piVar13;
  uint uVar14;
  uint uVar15;
  int iVar16;
  int iVar17;
  undefined1 auStack_68 [40];
  undefined1 auStack_40 [20];
  int local_2c;
  
  piVar13 = *(int **)(DAT_0002c930 + 0x2c30e + DAT_0002c934);
  local_2c = *piVar13;
  puVar7 = (undefined4 *)*param_7;
  *param_7 = puVar7 + 1;
  uVar2 = *puVar7;
  *param_7 = puVar7 + 2;
  uVar10 = puVar7[1];
  *param_7 = puVar7 + 3;
  iVar9 = puVar7[2];
  uVar2 = bt_bdaddr_toa(uVar2,auStack_40);
  extended_alog(param_1,param_2,2,param_4,DAT_0002c938 + 0x2c348,uVar2);
  extended_alog(param_1,param_2,param_3,param_4,DAT_0002c93c + 0x2c35c,uVar10);
  uVar11 = 0;
  iVar3 = DAT_0002c940 + 0x2c378;
  iVar5 = DAT_0002c944 + 0x2c380;
  iVar8 = DAT_0002c948 + 0x2c386;
  iVar4 = DAT_0002c94c + 0x2c38c;
  do {
    uVar14 = (uint)*(byte *)(iVar9 + uVar11);
    uVar12 = uVar11 + 1;
    uVar15 = 1 - uVar14;
    if (1 < uVar14) {
      uVar15 = 0;
    }
    if (0x3e < uVar14) {
      uVar15 = uVar15 | 1;
    }
    if (uVar15 != 0) break;
    bVar1 = *(byte *)(iVar9 + uVar12);
    if (bVar1 == 7) {
      iVar17 = uVar11 + 2 + iVar9;
      iVar6 = iVar17 + (uVar14 - 1 & 0xff);
      iVar16 = DAT_0002c96c + 0x2c5a4;
      for (; 0xf < iVar6 - iVar17; iVar17 = iVar17 + 0x10) {
        uVar2 = bt_uuid_toa(iVar17,auStack_68,1);
        extended_alog(param_1,param_2,param_3,param_4,iVar16,uVar2);
      }
    }
    else if (bVar1 < 8) {
      if (bVar1 == 3) {
LAB_0002c4b2:
        FUN_0002c15c(param_1,param_2,param_3,param_4,iVar9 + uVar11 + 2,uVar14 - 1 & 0xff);
      }
      else if (bVar1 < 4) {
        if (bVar1 == 1) {
          iVar16 = uVar11 + 2;
          uVar15 = (uint)*(byte *)(iVar9 + iVar16);
          extended_alog(param_1,param_2,param_3,param_4,DAT_0002c950 + 0x2c422,uVar15);
          if ((int)((uint)*(byte *)(iVar9 + iVar16) << 0x1f) < 0) {
            extended_alog(param_1,param_2,param_3,param_4,DAT_0002c954 + 0x2c444,uVar15);
          }
          if ((int)((uint)*(byte *)(iVar9 + iVar16) << 0x1e) < 0) {
            extended_alog(param_1,param_2,param_3,param_4,DAT_0002c958 + 0x2c460,uVar15);
          }
          if ((int)((uint)*(byte *)(iVar9 + iVar16) << 0x1d) < 0) {
            extended_alog(param_1,param_2,param_3,param_4,DAT_0002c95c + 0x2c47c,uVar15);
          }
          if ((int)((uint)*(byte *)(iVar9 + iVar16) << 0x1c) < 0) {
            extended_alog(param_1,param_2,param_3,param_4,DAT_0002c960 + 0x2c498,uVar15);
          }
          if ((int)((uint)*(byte *)(iVar9 + iVar16) << 0x1b) < 0) {
            iVar16 = DAT_0002c964 + 0x2c4b0;
            goto LAB_0002c5ea;
          }
        }
        else if (bVar1 == 2) goto LAB_0002c4b2;
      }
      else {
        iVar16 = uVar11 + 2;
        uVar11 = uVar14 - 1;
        if (bVar1 == 5) {
          iVar6 = DAT_0002c968 + 0x2c51a;
          for (iVar17 = 0; 3 < (int)((uVar11 & 0xff) - iVar17); iVar17 = iVar17 + 4) {
            extended_alog(param_1,param_2,param_3,param_4,iVar6,
                          *(undefined4 *)(iVar16 + iVar9 + iVar17));
          }
        }
        else if (bVar1 < 6) {
          for (iVar17 = 0; 3 < (int)((uVar11 & 0xff) - iVar17); iVar17 = iVar17 + 4) {
            extended_alog(param_1,param_2,param_3,param_4,iVar4,
                          *(undefined4 *)(iVar16 + iVar9 + iVar17));
          }
        }
        else {
          iVar16 = iVar9 + iVar16;
          iVar17 = iVar16 + (uVar11 & 0xff);
          for (; 0xf < iVar17 - iVar16; iVar16 = iVar16 + 0x10) {
            uVar2 = bt_uuid_toa(iVar16,auStack_68,1);
            extended_alog(param_1,param_2,param_3,param_4,iVar8,uVar2);
          }
        }
      }
    }
    else if (bVar1 == 0x12) {
      if (uVar14 == 5) {
        iVar17 = iVar9 + uVar11 + 2;
        iVar16 = DAT_0002ca1c + 0x2c8dc;
        uVar15 = (uint)CONCAT11(*(undefined1 *)(iVar17 + 1),*(undefined1 *)(iVar9 + uVar11 + 2));
        uVar11 = (uint)*(ushort *)(iVar17 + 2);
LAB_0002c8ee:
LAB_0002c8f0:
        extended_alog(param_1,param_2,param_3,param_4,iVar16,uVar15,uVar11);
      }
    }
    else if (bVar1 < 0x13) {
      if (bVar1 == 9) {
        FUN_0002c254(param_1,param_2,param_3,param_4,iVar9 + uVar11 + 2,uVar14 - 1 & 0xff);
      }
      else if (bVar1 < 9) {
        FUN_0002c1b4(param_1,param_2,param_3,param_4,iVar9 + uVar11 + 2,uVar14 - 1 & 0xff);
      }
      else if (bVar1 == 10) {
        iVar16 = DAT_0002c970 + 0x2c5e0;
        uVar15 = (uint)*(char *)(iVar9 + uVar12 + 1);
        goto LAB_0002c5ea;
      }
    }
    else if (bVar1 == 0x1a) {
      if (1 < (uVar14 - 1 & 0xff)) {
        iVar16 = DAT_0002c974 + 0x2c610;
        uVar15 = (uint)CONCAT11(*(undefined1 *)(iVar9 + uVar11 + 2 + 1),
                                *(undefined1 *)(iVar9 + uVar11 + 2));
        goto LAB_0002c5ea;
      }
    }
    else if (bVar1 == 0xff) {
      uVar15 = uVar14 - 1 & 0xff;
      if (2 < uVar15) {
        uVar11 = manufacturer_toa(*(undefined2 *)(iVar9 + uVar12 + 1));
        iVar16 = iVar3;
        goto LAB_0002c8f0;
      }
      iVar16 = DAT_0002c978 + 0x2c644;
LAB_0002c5ea:
      extended_alog(param_1,param_2,param_3,param_4,iVar16,uVar15);
    }
    else if ((bVar1 == 0x19) && (uVar14 == 3)) {
      uVar15 = (uint)CONCAT11(*(undefined1 *)(iVar9 + uVar11 + 2 + 1),
                              *(undefined1 *)(iVar9 + uVar11 + 2));
      if (uVar15 == 0x3c0) {
        uVar11 = DAT_0002c9c4 + 0x2c80a;
      }
      else if (uVar15 < 0x3c1) {
        if (uVar15 == 0x240) {
          uVar11 = DAT_0002c99c + 0x2c7ce;
        }
        else if (uVar15 < 0x241) {
          if (uVar15 == 0x100) {
            uVar11 = DAT_0002c988 + 0x2c7b0;
          }
          else if (uVar15 < 0x101) {
            if (uVar15 == 0x80) {
              uVar11 = DAT_0002ca18 + 0x2c888;
            }
            else if (uVar15 < 0x81) {
              if (uVar15 != 0x40) goto LAB_0002c87c;
              uVar11 = DAT_0002c97c + 0x2c79e;
            }
            else if (uVar15 == 0xc0) {
              uVar11 = DAT_0002c980 + 0x2c7a4;
            }
            else {
              if (uVar15 != 0xc1) goto LAB_0002c87c;
              uVar11 = DAT_0002c984 + 0x2c7aa;
            }
          }
          else if (uVar15 == 0x180) {
            uVar11 = DAT_0002c990 + 0x2c7bc;
          }
          else if (uVar15 < 0x181) {
            if (uVar15 != 0x140) goto LAB_0002c87c;
            uVar11 = DAT_0002c98c + 0x2c7b6;
          }
          else if (uVar15 == 0x1c0) {
            uVar11 = DAT_0002c994 + 0x2c7c2;
          }
          else {
            if (uVar15 != 0x200) goto LAB_0002c87c;
            uVar11 = DAT_0002c998 + 0x2c7c8;
          }
        }
        else if (uVar15 == 0x340) {
          uVar11 = DAT_0002c9b0 + 0x2c7ec;
        }
        else if (uVar15 < 0x341) {
          if (uVar15 == 0x2c0) {
            uVar11 = DAT_0002c9a4 + 0x2c7da;
          }
          else if (uVar15 < 0x2c1) {
            if (uVar15 != 0x280) goto LAB_0002c87c;
            uVar11 = DAT_0002c9a0 + 0x2c7d4;
          }
          else if (uVar15 == 0x300) {
            uVar11 = DAT_0002c9a8 + 0x2c7e0;
          }
          else {
            if (uVar15 != 0x301) goto LAB_0002c87c;
            uVar11 = DAT_0002c9ac + 0x2c7e6;
          }
        }
        else if (uVar15 == 0x380) {
          uVar11 = DAT_0002c9b8 + 0x2c7f8;
        }
        else if (uVar15 < 0x381) {
          if (uVar15 == 0x341) {
            uVar11 = DAT_0002c9b4 + 0x2c7f2;
          }
          else {
LAB_0002c87c:
            uVar11 = DAT_0002ca14 + 0x2c882;
          }
        }
        else if (uVar15 == 0x381) {
          uVar11 = DAT_0002c9bc + 0x2c7fe;
        }
        else {
          if (uVar15 != 0x382) goto LAB_0002c87c;
          uVar11 = DAT_0002c9c0 + 0x2c804;
        }
      }
      else if (uVar15 == 0x440) {
        uVar11 = DAT_0002c9ec + 0x2c846;
      }
      else if (uVar15 < 0x441) {
        if (uVar15 == 0x3c5) {
          uVar11 = DAT_0002c9d8 + 0x2c828;
        }
        else if (uVar15 < 0x3c6) {
          if (uVar15 == 0x3c2) {
            uVar11 = DAT_0002c9cc + 0x2c816;
          }
          else if (uVar15 < 0x3c2) {
            uVar11 = DAT_0002c9c8 + 0x2c810;
          }
          else if (uVar15 == 0x3c3) {
            uVar11 = DAT_0002c9d0 + 0x2c81c;
          }
          else {
            if (uVar15 != 0x3c4) goto LAB_0002c87c;
            uVar11 = DAT_0002c9d4 + 0x2c822;
          }
        }
        else if (uVar15 == 0x3c7) {
          uVar11 = DAT_0002c9e0 + 0x2c834;
        }
        else if (uVar15 < 0x3c7) {
          uVar11 = DAT_0002c9dc + 0x2c82e;
        }
        else if (uVar15 == 0x3c8) {
          uVar11 = DAT_0002c9e4 + 0x2c83a;
        }
        else {
          if (uVar15 != 0x400) goto LAB_0002c87c;
          uVar11 = DAT_0002c9e8 + 0x2c840;
        }
      }
      else if (uVar15 == 0x481) {
        uVar11 = DAT_0002ca00 + 0x2c864;
      }
      else if (uVar15 < 0x482) {
        if (uVar15 == 0x442) {
          uVar11 = DAT_0002c9f4 + 0x2c852;
        }
        else if (uVar15 < 0x442) {
          uVar11 = DAT_0002c9f0 + 0x2c84c;
        }
        else if (uVar15 == 0x443) {
          uVar11 = DAT_0002c9f8 + 0x2c858;
        }
        else {
          if (uVar15 != 0x480) goto LAB_0002c87c;
          uVar11 = DAT_0002c9fc + 0x2c85e;
        }
      }
      else if (uVar15 == 0x483) {
        uVar11 = DAT_0002ca08 + 0x2c870;
      }
      else if (uVar15 < 0x483) {
        uVar11 = DAT_0002ca04 + 0x2c86a;
      }
      else if (uVar15 == 0x484) {
        uVar11 = DAT_0002ca0c + 0x2c876;
      }
      else {
        if (uVar15 != 0x485) goto LAB_0002c87c;
        uVar11 = DAT_0002ca10 + 0x2c87c;
      }
      iVar16 = iVar5;
      goto LAB_0002c8ee;
    }
    uVar11 = uVar12 + uVar14;
    uVar12 = uVar11;
  } while ((int)uVar11 < 0x40);
  extended_hexdump(param_1,param_2,2,param_4,iVar9,uVar12 & 0xffff);
  if (local_2c != *piVar13) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== cback_gatt_get_interface @ 0002ca20 size=28 ==== */

int cback_gatt_get_interface(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar2 = DAT_0002ca40;
  iVar1 = DAT_0002ca3c;
  iVar4 = DAT_0002ca3c + 0x2ca2a;
  *(undefined4 *)(DAT_0002ca3c + 0x2ca3a) = *(undefined4 *)(param_1 + 0x10);
  uVar3 = *(undefined4 *)(param_1 + 0xc);
  *(int *)(iVar2 + 0x2ca30) = param_1;
  *(undefined4 *)(iVar2 + 0x2ca34) = uVar3;
  *(int *)(iVar1 + 0x2ca36) = DAT_0002ca44 + 0x2ca3a;
  return iVar4;
}


/* ==== node_init @ 0002ca48 size=10 ==== */

void node_init(undefined8 *param_1)

{
  *param_1 = 0;
  return;
}


/* ==== link_add @ 0002ca52 size=14 ==== */

void link_add(int *param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = *param_1;
  param_2[1] = (int)param_1;
  *param_2 = iVar1;
  *(int **)(*param_1 + 4) = param_2;
  *param_1 = (int)param_2;
  return;
}


/* ==== link_empty @ 0002ca60 size=12 ==== */

bool link_empty(int param_1)

{
  return *(int *)(param_1 + 4) == param_1;
}


/* ==== link_init @ 0002ca6c size=6 ==== */

void link_init(int param_1)

{
  *(int *)param_1 = param_1;
  *(int *)(param_1 + 4) = param_1;
  return;
}


/* ==== link_remove @ 0002ca72 size=20 ==== */

void link_remove(int *param_1)

{
  *(int *)(*param_1 + 4) = param_1[1];
  *(int *)param_1[1] = *param_1;
  *param_1 = 0;
  param_1[1] = 0;
  return;
}


/* ==== extended_logd @ 0002ca88 size=288 ==== */

void extended_logd(char *param_1,undefined4 param_2,undefined4 param_3,char *param_4,char *param_5)

{
  int iVar1;
  void *__ptr;
  char *pcVar2;
  undefined4 uVar3;
  int *piVar4;
  timezone tStack_34;
  int local_2c;
  
  piVar4 = *(int **)(DAT_0002cba8 + 0x2ca9e + DAT_0002cbac);
  local_2c = *piVar4;
  if (*(char *)(DAT_0002cbb0 + 0x2cac3) != '\0') {
    __ptr = calloc(1,0x38);
    if (__ptr == (void *)0x0) {
      __android_log_print(6,DAT_0002cbb4 + 0x2cacc,DAT_0002cbb8 + 0x2cace);
    }
    else {
      node_init();
      pcVar2 = strdup(param_5);
      *(char **)((int)__ptr + 0x10) = pcVar2;
      if (pcVar2 == (char *)0x0) {
        __android_log_print(6,DAT_0002cbbc + 0x2caea,DAT_0002cbc0 + 0x2caec);
        if (local_2c == *piVar4) {
          (*(code *)PTR_free_0003748c)(__ptr);
          return;
        }
        goto LAB_0002cb9c;
      }
      if (param_1 != (char *)0x0) {
        pcVar2 = strrchr(param_1,0x2f);
        if (pcVar2 != (char *)0x0) {
          param_1 = pcVar2 + 1;
        }
        pcVar2 = strdup(param_1);
        *(char **)((int)__ptr + 0x14) = pcVar2;
      }
      *(undefined4 *)((int)__ptr + 0x18) = param_2;
      *(undefined4 *)((int)__ptr + 0x1c) = param_3;
      gettimeofday((timeval *)((int)__ptr + 8),&tStack_34);
      uVar3 = gettid();
      *(undefined4 *)((int)__ptr + 0x24) = uVar3;
      prctl(0x10,(int)__ptr + 0x28,0,0,0);
      if (param_4 != (char *)0x0) {
        pcVar2 = strdup(param_4);
        *(char **)((int)__ptr + 0x20) = pcVar2;
      }
      iVar1 = DAT_0002cbc4;
      pthread_mutex_lock((pthread_mutex_t *)(DAT_0002cbc4 + 0x2cb52));
      if (*(char *)(iVar1 + 0x2cb63) == '\0') {
        if (*(void **)((int)__ptr + 0x14) != (void *)0x0) {
          free(*(void **)((int)__ptr + 0x14));
        }
        if (*(void **)((int)__ptr + 0x20) != (void *)0x0) {
          free(*(void **)((int)__ptr + 0x20));
        }
        free(*(void **)((int)__ptr + 0x10));
        free(__ptr);
      }
      else {
        link_add(iVar1 + 0x2cb66,__ptr);
        pthread_cond_signal((pthread_cond_t *)(iVar1 + 0x2cb5a));
      }
      pthread_mutex_unlock((pthread_mutex_t *)(DAT_0002cbc8 + 0x2cb90));
    }
  }
  if (local_2c == *piVar4) {
    return;
  }
LAB_0002cb9c:
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
}


/* ==== extended_alog @ 0002cbcc size=144 ==== */

void extended_alog(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,
                  char *param_5,undefined1 param_6)

{
  undefined4 uVar1;
  int *piVar2;
  char acStack_81c [2048];
  int local_1c;
  
  piVar2 = *(int **)(DAT_0002cc5c + 0x2cbe4 + DAT_0002cc60);
  local_1c = *piVar2;
  if ((*(int *)(DAT_0002cc64 + 0x2cd16) <= param_3) || (*(char *)(DAT_0002cc64 + 0x2cc07) != '\0'))
  {
    vsnprintf(acStack_81c,0x800,param_5,&param_6);
    if (*(int *)(DAT_0002cc68 + 0x2cd38) <= param_3) {
      uVar1 = gettid();
      __android_log_print(param_3,param_4,DAT_0002cc6c + 0x2cc32,uVar1,acStack_81c);
    }
    extended_logd(param_1,param_2,param_3,param_4,acStack_81c);
  }
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0002cc70 @ 0002cc70 size=362 ==== */

void FUN_0002cc70(void)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  ssize_t sVar4;
  int iVar5;
  int *piVar6;
  int __errnum;
  char *__file;
  int *piVar7;
  int local_c18;
  char *pcStack_c14;
  int local_c10;
  char *local_c0c;
  undefined1 auStack_c01 [2033];
  int local_410;
  char *pcStack_40c;
  int local_408;
  char *local_404;
  char *local_400 [2];
  undefined1 auStack_3f8 [980];
  int local_24;
  
  piVar7 = &local_410;
  iVar5 = 0;
  piVar6 = *(int **)(DAT_0002cddc + 0x2cc80 + DAT_0002cde0);
  local_400[0] = (char *)0x0;
  local_24 = *piVar6;
  __file = (char *)(DAT_0002cde4 + 0x2cc94);
  iVar1 = open64(__file,0);
  if (iVar1 == -1) {
    piVar2 = (int *)__get_errno_ptr();
    iVar1 = *piVar2;
    local_404 = strerror(iVar1);
    local_410 = DAT_0002cde8 + 0x2ccbe;
    pcStack_40c = __file;
    local_408 = iVar1;
    extended_alog(DAT_0002cdec + 0x2ccc8,0x223,6,DAT_0002cdf0 + 0x2ccca);
  }
  else {
    uVar3 = __stackavail();
    if (0x880 < uVar3) {
      piVar7 = &local_c18;
      uVar3 = (uint)auStack_c01 >> 3;
      if (uVar3 != 0) {
        sVar4 = read(iVar1,(void *)(uVar3 << 3),0x7ff);
        if (sVar4 < 0) {
          piVar2 = (int *)__get_errno_ptr();
          __errnum = *piVar2;
          local_c0c = strerror(__errnum);
          local_c18 = DAT_0002ce00 + 0x2cd32;
          pcStack_c14 = __file;
          local_c10 = __errnum;
          extended_alog(DAT_0002ce04 + 0x2cd3c,0x232,6,DAT_0002ce08 + 0x2cd3e);
          close(iVar1);
        }
        else {
          *(undefined1 *)(sVar4 + uVar3 * 8) = 0;
          pps_decoder_initialize(auStack_3f8,0);
          iVar5 = pps_decoder_parse_pps_str(auStack_3f8,(void *)(uVar3 << 3));
          if ((iVar5 == 0) && (iVar5 = pps_decoder_length(auStack_3f8), iVar5 != 0)) {
            pps_decoder_push(auStack_3f8,0);
            iVar1 = pps_decoder_get_string(auStack_3f8,DAT_0002ce18 + 0x2cda0,local_400);
            iVar5 = 0;
            if (iVar1 == 0) {
              uVar3 = strcasecmp(local_400[0],(char *)(DAT_0002ce1c + 0x2cdac));
              iVar5 = 1 - uVar3;
              if (1 < uVar3) {
                iVar5 = 0;
              }
            }
          }
          else {
            iVar5 = 0;
            local_c18 = DAT_0002ce0c + 0x2cd7e;
            extended_alog(DAT_0002ce10 + 0x2cd82,0x23f,6,DAT_0002ce14 + 0x2cd86);
          }
          pps_decoder_cleanup(auStack_3f8);
        }
        goto LAB_0002cdbe;
      }
    }
    iVar5 = 0;
    *piVar7 = DAT_0002cdf4 + 0x2ccfa;
    extended_alog(DAT_0002cdf8 + 0x2ccfe,0x22a,6,DAT_0002cdfc + 0x2cd02);
  }
LAB_0002cdbe:
  if (local_24 != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar5);
  }
  return;
}


/* ==== extended_hal_cback @ 0002ce20 size=292 ==== */

void extended_hal_cback(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,
                       char *param_5,char *param_6,undefined1 param_7)

{
  int iVar1;
  int iVar2;
  char *__s1;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 *local_30;
  int local_2c;
  
  piVar3 = *(int **)(DAT_0002cf44 + 0x2ce38 + DAT_0002cf48);
  local_2c = *piVar3;
  if ((*(int *)(extended_hexdump + DAT_0002cf4c + 6) <= param_3) ||
     (*(char *)(DAT_0002cf4c + 0x2ce57) != '\0')) {
    iVar7 = 0;
    iVar6 = 0;
    iVar5 = *(int *)(DAT_0002cf44 + 0x2ce38 + DAT_0002cf50);
    do {
      iVar1 = strcmp(*(char **)(iVar7 + iVar5),param_5);
      if (iVar1 == 0) {
        iVar1 = 0;
        while( true ) {
          iVar4 = *(int *)(iVar7 + iVar5 + 4);
          __s1 = *(char **)(iVar4 + iVar1);
          if (__s1 == (char *)0x0) break;
          iVar2 = strcmp(__s1,param_6);
          if (iVar2 == 0) {
            if (*(int *)(iVar4 + iVar1 + 4) == 0) {
              iVar5 = DAT_0002cf58 + 0x2ceea;
              goto LAB_0002cf1e;
            }
            extended_alog(param_1,param_2,param_3,param_4,DAT_0002cf54 + 0x2ceb4,param_5,param_6);
            local_30 = &param_7;
            (**(code **)(*(int *)(iVar5 + iVar6 * 8 + 4) + iVar1 + 4))
                      (param_1,param_2,param_3,param_4,param_5,param_6,&local_30);
            goto LAB_0002cf30;
          }
          iVar1 = iVar1 + 8;
        }
      }
      iVar7 = iVar7 + 8;
      iVar6 = iVar6 + 1;
    } while (iVar7 != 0x20);
    iVar5 = DAT_0002cf5c + 0x2cf20;
LAB_0002cf1e:
    extended_alog(param_1,param_2,param_3,param_4,iVar5,param_5,param_6);
  }
LAB_0002cf30:
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== extended_hexdump @ 0002cf60 size=278 ==== */

void extended_hexdump(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                     uint param_5,ushort param_6)

{
  int iVar1;
  char *__src;
  char *__src_00;
  uint uVar2;
  int *piVar3;
  char *param1;
  char *__src_01;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  uint uVar9;
  char *__src_02;
  char *__format;
  char acStack_94 [104];
  int local_2c;
  
  iVar5 = DAT_0002d078 + 0x2cf70;
  piVar3 = *(int **)(iVar5 + DAT_0002d07c);
  local_2c = *piVar3;
  __src = (char *)(DAT_0002d080 + 0x2cf88);
  param1 = (char *)(DAT_0002d084 + 0x2cf92);
  __src_00 = (char *)(DAT_0002d088 + 0x2cf9a);
  __src_01 = (char *)(DAT_0002d08c + 0x2cf9e);
  for (uVar4 = param_5; uVar9 = param_5 + param_6, uVar4 < uVar9; uVar4 = uVar4 + 0x10) {
    iVar8 = 0;
    pcVar6 = acStack_94;
    do {
      while( true ) {
        if (uVar4 + iVar8 < uVar9) {
          iVar1 = sprintf(pcVar6,param1,(uint)*(byte *)(uVar4 + iVar8));
          pcVar6 = pcVar6 + iVar1;
        }
        else {
          strcpy(pcVar6,__src);
          pcVar6 = pcVar6 + 3;
        }
        iVar8 = iVar8 + 1;
        if (iVar8 != 8) break;
        strcpy(pcVar6,__src_01);
        pcVar6 = pcVar6 + 3;
      }
    } while (iVar8 != 0x10);
    iVar8 = 0;
    __src_02 = (char *)(DAT_0002d090 + 0x2cffa);
    __format = (char *)(DAT_0002d094 + 0x2cffc);
    strcpy(pcVar6,__src_00);
    pcVar6 = pcVar6 + 3;
    do {
      if (uVar4 + iVar8 < uVar9) {
        uVar2 = (uint)*(byte *)(uVar4 + iVar8);
        if ((*(ushort *)(**(int **)(iVar5 + DAT_0002d098) + uVar2 * 2) & 0x23e) == 0) {
          uVar2 = 0x2e;
        }
        iVar1 = sprintf(pcVar6,__format,uVar2);
        pcVar7 = pcVar6 + iVar1;
      }
      else {
        pcVar7 = pcVar6 + 1;
        strcpy(pcVar6,__src_02);
      }
      iVar8 = iVar8 + 1;
      pcVar6 = pcVar7;
    } while (iVar8 != 0x10);
    extended_alog(param_1,param_2,param_3,param_4,DAT_0002d09c + 0x2d04a,1,acStack_94);
  }
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== extended_thread_prio @ 0002d0a0 size=316 ==== */

void extended_thread_prio
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  id_t __who;
  sched_param sVar3;
  pthread_t __target_thread;
  int iVar4;
  int *piVar5;
  int local_58 [2];
  undefined4 local_50;
  sched_param local_4c [10];
  int local_24;
  
  piVar5 = *(int **)(DAT_0002d1dc + 0x2d0b6 + DAT_0002d1e0);
  local_24 = *piVar5;
  iVar1 = access((char *)(DAT_0002d1e4 + 0x2d0be),0);
  if (iVar1 == 0) {
    local_50 = 0xffffffff;
    uVar2 = gettid();
    get_sched_policy(uVar2,&local_50);
    __who = gettid();
    sVar3.__sched_priority = getpriority(PRIO_PROCESS,__who);
    iVar1 = get_sched_policy_name(local_50);
    iVar4 = DAT_0002d210 + 0x2d17c;
    local_4c[0].__sched_priority = sVar3.__sched_priority;
  }
  else {
    __target_thread = pthread_self();
    iVar1 = pthread_getschedparam(__target_thread,local_58,local_4c);
    if (iVar1 != 0) goto LAB_0002d1ca;
    if (local_58[0] == 1) {
      iVar1 = DAT_0002d218 + 0x2d1a8;
    }
    else if (local_58[0] == 2) {
      iVar1 = DAT_0002d21c + 0x2d1ae;
    }
    else if (local_58[0] == 3) {
      iVar1 = DAT_0002d214 + 0x2d1a2;
    }
    else {
      iVar1 = DAT_0002d220 + 0x2d1b4;
    }
    iVar4 = DAT_0002d224 + 0x2d1b8;
  }
  extended_alog(param_1,param_2,param_3,param_4,iVar4,iVar1,local_4c[0].__sched_priority);
LAB_0002d1ca:
  if (local_24 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== extended_set_prio @ 0002d228 size=78 ==== */

void extended_set_prio(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                      int param_5)

{
  id_t __who;
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  uVar3 = param_2;
  __who = gettid();
  iVar1 = setpriority(PRIO_PROCESS,__who,param_5);
  if (iVar1 < 0) {
    uVar2 = gettid();
    __android_log_print(5,DAT_0002d274 + 0x2d25e,DAT_0002d278 + 0x2d260,uVar2,param_5,uVar3);
  }
                    /* WARNING: Could not recover jumptable at 0x00017310. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_extended_thread_prio_00037314)(param_1,param_2,param_3,param_4);
  return;
}


/* ==== FUN_0002d27c @ 0002d27c size=768 ==== */

void FUN_0002d27c(pthread_mutex_t *param_1)

{
  int iVar1;
  int iVar2;
  size_t sVar3;
  char *pcVar4;
  tm *ptVar5;
  int *piVar6;
  ssize_t sVar7;
  int *piVar8;
  int iVar9;
  int iVar10;
  size_t __n;
  char *pcVar11;
  int iVar12;
  char *pcVar13;
  int iVar14;
  _union_13 *p_Var15;
  __pthread_internal_slist local_c38;
  int *local_c34;
  time_t local_c30;
  char acStack_c2c [3072];
  undefined4 local_2c;
  
  iVar14 = DAT_0002d584 + 0x2d292;
  local_2c = **(undefined4 **)(iVar14 + DAT_0002d588);
  if (param_1 == (pthread_mutex_t *)0x0) goto LAB_0002d580;
  pcVar13 = (char *)((int)param_1 + 0x20);
  prctl(0xf,DAT_0002d58c + 0x2d2b0,0,0,0);
  extended_set_prio(DAT_0002d590 + 0x2d2c6,0xd1,3,DAT_0002d594 + 0x2d2ca,10);
  iVar2 = strcmp(pcVar13,(char *)(DAT_0002d598 + 0x2d2d4));
  if (iVar2 == 0) {
    iVar2 = fileno(*(FILE **)(iVar14 + DAT_0002d5ac));
    memcpy(acStack_c2c,(void *)(DAT_0002d5b0 + 0x2d39e),6);
LAB_0002d3a0:
    iVar12 = DAT_0002d5b4;
    pthread_mutex_lock(param_1);
    iVar1 = DAT_0002d5c0;
    __android_log_print(4,DAT_0002d5b8 + 0x2d3bc,DAT_0002d5bc + 0x2d3be,acStack_c2c);
    iVar10 = DAT_0002d5c4 + 0x2d3ca;
    pcVar13 = (char *)(DAT_0002d5c8 + 0x2d3cc);
    while ((param_1->__size[0x10] != '\0' ||
           (iVar9 = link_empty(&(param_1->__data).field5_0x14), iVar9 == 0))) {
      if ((param_1->__size[0x10] != '\0') &&
         (iVar9 = link_empty(&(param_1->__data).field5_0x14), iVar9 != 0)) {
        pthread_cond_wait((pthread_cond_t *)&(param_1->__data).__owner,param_1);
      }
      p_Var15 = &(param_1->__data).field5_0x14;
      iVar9 = link_empty(p_Var15);
      if (iVar9 == 0) {
        local_c38.__next = (p_Var15->__list).__next;
        local_c34 = (int *)param_1[1].__data.__lock;
        link_init(p_Var15);
        pthread_mutex_unlock(param_1);
        *local_c34 = (int)&local_c38;
        local_c38.__next[1].__next = &local_c38;
        while (iVar9 = link_empty(&local_c38), piVar6 = local_c34, iVar9 == 0) {
          if (local_c34 == (int *)0x0) {
            __android_log_print(6,DAT_0002d5cc + 0x2d42e,DAT_0002d5d0 + 0x2d430,
                                DAT_0002d5d4 + 0x2d432,0x117);
            goto LAB_0002d434;
          }
          link_remove(local_c34);
          if (piVar6[4] != 0) {
            switch(piVar6[7]) {
            case 1:
              pcVar4 = pcVar13;
              break;
            case 2:
              pcVar4 = (char *)(DAT_0002d5dc + 0x2d46c);
              break;
            case 3:
              pcVar4 = (char *)(DAT_0002d5e0 + 0x2d474);
              break;
            case 4:
              pcVar4 = (char *)(DAT_0002d5e4 + 0x2d47c);
              break;
            case 5:
              pcVar4 = (char *)(DAT_0002d5e8 + 0x2d484);
              break;
            case 6:
              pcVar4 = (char *)(DAT_0002d5ec + 0x2d48c);
              break;
            case 7:
              pcVar4 = (char *)(DAT_0002d5f0 + 0x2d494);
              break;
            case 8:
              pcVar4 = (char *)(DAT_0002d5f4 + 0x2d49c);
              break;
            default:
              pcVar4 = (char *)(DAT_0002d5d8 + 0x2d464);
            }
            ptVar5 = localtime(piVar6 + 2);
            snprintf(acStack_c2c,0xc00,(char *)(iVar12 + 0x2d3ba),(char *)piVar6[8],pcVar4,piVar6[9]
                     ,(char *)(piVar6 + 10),ptVar5->tm_hour,ptVar5->tm_min,ptVar5->tm_sec,piVar6[3],
                     (char *)piVar6[5],piVar6[6],(char *)piVar6[4]);
            sVar3 = strlen(acStack_c2c);
            sVar7 = write(iVar2,acStack_c2c,sVar3);
            if (sVar7 == -1) {
              piVar8 = (int *)__get_errno_ptr();
              iVar9 = *piVar8;
              pcVar4 = strerror(iVar9);
              __android_log_print(6,iVar1 + 0x2d3c6,iVar10,iVar9,pcVar4);
            }
            if ((void *)piVar6[5] != (void *)0x0) {
              free((void *)piVar6[5]);
            }
            if ((void *)piVar6[8] != (void *)0x0) {
              free((void *)piVar6[8]);
            }
            if ((void *)piVar6[4] != (void *)0x0) {
              free((void *)piVar6[4]);
            }
          }
          free(piVar6);
        }
        pthread_mutex_lock(param_1);
      }
    }
  }
  else {
    sVar3 = strlen(pcVar13);
    __n = 0xbff;
    pcVar4 = acStack_c2c;
    if (sVar3 + 0x10 < 0xc00) {
      local_c30 = 0;
      pcVar4 = strrchr(pcVar13,0x2f);
      pcVar11 = pcVar4 + 1;
      if (pcVar4 == (char *)0x0) {
        pcVar11 = pcVar13;
      }
      strncpy(acStack_c2c,pcVar13,(int)pcVar11 - (int)pcVar13);
      time(&local_c30);
      ptVar5 = localtime(&local_c30);
      if (ptVar5 != (tm *)0x0) {
        sVar3 = strlen(acStack_c2c);
        strftime(acStack_c2c + sVar3,0xbff - sVar3,(char *)(DAT_0002d59c + 0x2d332),ptVar5);
      }
      sVar3 = strlen(acStack_c2c);
      __n = 0xbff - sVar3;
      pcVar4 = acStack_c2c + sVar3;
      pcVar13 = pcVar11;
    }
    strncpy(pcVar4,pcVar13,__n);
    iVar2 = open64(acStack_c2c,0x301,0x1b6);
    if (iVar2 != -1) goto LAB_0002d3a0;
    piVar6 = (int *)__get_errno_ptr();
    iVar12 = *piVar6;
    pcVar13 = strerror(iVar12);
    extended_alog(DAT_0002d5a4 + 0x2d382,0xef,6,DAT_0002d5a8 + 0x2d384,DAT_0002d5a0 + 0x2d378,
                  acStack_c2c,iVar12,pcVar13);
LAB_0002d434:
    pthread_mutex_lock(param_1);
  }
  param_1->__size[0x11] = '\0';
  pthread_mutex_unlock(param_1);
  if ((iVar2 != -1) && (iVar14 = fileno(*(FILE **)(iVar14 + DAT_0002d5ac)), iVar2 != iVar14)) {
    fsync(iVar2);
    close(iVar2);
  }
LAB_0002d580:
                    /* WARNING: Subroutine does not return */
  pthread_exit((void *)0x0);
}


/* ==== extended_logging_setlevel @ 0002d5f8 size=10 ==== */

void extended_logging_setlevel(undefined4 param_1)

{
  *(undefined4 *)(DAT_0002d604 + 0x2d71e) = param_1;
  return;
}


/* ==== extended_logging_deinit @ 0002d608 size=102 ==== */

void extended_logging_deinit(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  pthread_mutex_t *__mutex;
  
  iVar1 = DAT_0002d67c;
  iVar3 = DAT_0002d670 + 0x2d61c;
  iVar2 = DAT_0002d674 + 0x2d622;
  __mutex = (pthread_mutex_t *)(DAT_0002d67c + 0x2d626);
  extended_alog(iVar3,0x280,3,iVar2,DAT_0002d678 + 0x2d624,param_2,param_3);
  pthread_mutex_lock(__mutex);
  *(undefined1 *)(iVar1 + 0x2d636) = 0;
  pthread_cond_signal((pthread_cond_t *)(iVar1 + 0x2d62e));
  pthread_mutex_unlock(__mutex);
  pthread_join(*(pthread_t *)(iVar1 + 0x2d642),(void **)0x0);
  memset((void *)(iVar1 + 0x2d646),0,0x100);
  extended_alog(iVar3,0x28d,3,iVar2,DAT_0002d680 + 0x2d666);
  return;
}


/* ==== extended_logging_init @ 0002d684 size=208 ==== */

void extended_logging_init(char *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  char *__dest;
  int iVar2;
  int iVar3;
  int iVar4;
  pthread_mutex_t *ppVar5;
  
  iVar4 = DAT_0002d750 + 0x2d698;
  iVar3 = DAT_0002d754 + 0x2d69e;
  __android_log_print(6,iVar4,DAT_0002d758 + 0x2d6a0,iVar3,599,param_2,param_3);
  iVar1 = FUN_0002cc70();
  iVar2 = DAT_0002d764;
  if (iVar1 == 0) {
    extended_alog(iVar3,0x25a,3,DAT_0002d760 + 0x2d6be,DAT_0002d75c + 0x2d6b8);
  }
  else {
    ppVar5 = (pthread_mutex_t *)(DAT_0002d764 + 0x2d6c8);
    pthread_mutex_lock(ppVar5);
    if (*(char *)(iVar2 + 0x2d6d8) == '\0') {
      *(undefined1 *)(iVar2 + 0x2d6d8) = 1;
      link_init(iVar2 + 0x2d6dc);
      iVar1 = DAT_0002d774;
      if ((param_1 == (char *)0x0) || (__dest = (char *)(iVar2 + 0x2d6e8), *param_1 == '\0')) {
        __dest = (char *)(DAT_0002d76c + 0x2d72e);
        param_1 = (char *)(DAT_0002d770 + 0x2d712);
      }
      strncpy(__dest,param_1,0xff);
      ppVar5 = (pthread_mutex_t *)(iVar1 + 0x2d720);
      iVar2 = pthread_create((pthread_t *)(iVar1 + 0x2d73c),(pthread_attr_t *)0x0,
                             (__start_routine *)(DAT_0002d778 + 0x2d728),ppVar5);
      if (iVar2 == 0) {
        *(undefined1 *)(iVar1 + 0x2d731) = 1;
        (*(code *)PTR_pthread_mutex_unlock_00037410)(ppVar5);
        return;
      }
      pthread_mutex_unlock(ppVar5);
                    /* WARNING: Could not recover jumptable at 0x000173a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)PTR_extended_logging_deinit_00037344)();
      return;
    }
    pthread_mutex_unlock(ppVar5);
    __android_log_print(6,iVar4,DAT_0002d768 + 0x2d6e8,iVar3,0x262,param_2,param_3);
  }
  return;
}


/* ==== _fini @ 0002d77c size=8 ==== */

void _fini(void)

{
  return;
}


