/* decompiled from libframebuffer_screen.so */
/* ==== _init @ 000111e8 size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== entry @ 00011510 size=80 ==== */

void processEntry entry(void)

{
  int iVar1;
  undefined4 in_r3;
  int iVar2;
  pthread_mutex_t *__mutex;
  undefined4 uVar3;
  pthread_cond_t *__cond;
  
  __mutex = (pthread_mutex_t *)(DAT_00011560 + 0x1151c);
  __cond = (pthread_cond_t *)(DAT_00011560 + 0x11524);
  iVar2 = DAT_00011564 + 0x11524;
  pthread_cond_init(__cond,(pthread_condattr_t *)0x0);
  uVar3 = *(undefined4 *)(iVar2 + DAT_0001156c);
  __aeabi_atexit(__cond,*(undefined4 *)(iVar2 + DAT_00011568),uVar3);
  iVar1 = pthread_mutex_init(__mutex,(pthread_mutexattr_t *)0x0);
  if (iVar1 != 0) {
    android::Mutex::report_error(__mutex->__size,DAT_00011570 + 0x1154a);
  }
  (*(code *)PTR___aeabi_atexit_00015094)
            (DAT_00011578 + 71000,*(undefined4 *)(iVar2 + DAT_00011574),uVar3,in_r3);
  return;
}


/* ==== _FINI_0 @ 0001157c size=56 ==== */

void _FINI_0(void)

{
  int iVar1;
  
  iVar1 = DAT_000115b8 + 0x1158a;
  if (*(char *)(DAT_000115b4 + 0x11588) == '\0') {
    if (*(int *)(iVar1 + DAT_000115bc) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_000115c0 + 0x11598));
    }
    if (*(int *)(iVar1 + DAT_000115c4) != 0) {
      __deregister_frame_info(DAT_000115c8 + 0x115a8);
    }
    *(undefined1 *)(DAT_000115cc + 0x115b2) = 1;
  }
  return;
}


/* ==== _INIT_0 @ 000115d0 size=44 ==== */

void _INIT_0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_000115fc + 0x115dc;
  iVar1 = *(int *)(iVar3 + DAT_00011600);
  if (iVar1 != 0) {
    __register_frame_info(DAT_00011604 + 0x115e6,DAT_00011608 + 0x115e8,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_0001160c + 0x115f0) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_00011610), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== FUN_00011674 @ 00011674 size=88 ==== */

void FUN_00011674(Mutex *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  Mutex *local_28;
  int local_24;
  undefined4 uStack_20;
  
  iVar1 = DAT_000116d4;
  iVar3 = *(int *)(param_1 + 8);
  piVar2 = *(int **)(DAT_000116cc + 0x11684 + DAT_000116d0);
  local_24 = *piVar2;
  local_28 = param_1;
  uStack_20 = param_3;
  if ((param_2 != 0) && (*(int *)(iVar3 + 0x17c) == 0)) {
    local_28 = (Mutex *)(DAT_000116d4 + 0x1169c);
    android::Mutex::lock(local_28);
    *(int *)(iVar3 + 0x17c) = param_2;
    *(undefined4 *)(iVar3 + 0x180) = param_3;
    pthread_cond_signal((pthread_cond_t *)(iVar1 + 0x116a4));
    android::Mutex::Autolock::~Autolock((Autolock *)&local_28);
  }
  if (local_24 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== fb_device_post @ 00011738 size=276 ==== */

void fb_device_post(int param_1,undefined4 param_2,int param_3,uint param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int *piVar6;
  int iVar7;
  code *pcVar8;
  undefined1 auStack_28 [4];
  int local_24;
  
  iVar7 = *(int *)(param_1 + 8);
  piVar6 = *(int **)(DAT_0001184c + 0x1174e + DAT_00011850);
  local_24 = *piVar6;
  if (param_3 < *(int *)(iVar7 + 0xb4)) {
    if (*(int *)(iVar7 + 0xc4) != 0) {
      (**(code **)(iVar7 + 0x8c))(iVar7);
      *(undefined4 *)(iVar7 + 0xc4) = 0;
    }
    if ((*(uint *)(iVar7 + 0x174) & 1) == 0) {
      uVar1 = *(undefined4 *)(iVar7 + 0x138);
      uVar4 = *(undefined4 *)(iVar7 + 0x13c);
      uVar5 = 0x400;
      pcVar8 = *(code **)(iVar7 + 0x88);
    }
    else {
      uVar1 = *(undefined4 *)(iVar7 + 0x138);
      uVar4 = *(undefined4 *)(iVar7 + 0x13c);
      uVar5 = 3;
      pcVar8 = *(code **)(iVar7 + 0x88);
    }
    (*pcVar8)(iVar7,param_2,uVar5,0,0,uVar1,uVar4,auStack_28);
    iVar2 = screen_post_window(*(undefined4 *)(iVar7 + 0xe0),
                               *(undefined4 *)(iVar7 + (param_3 + 0x3a) * 4),1,param_1 + 0xb8,0);
    if (iVar2 != 0) {
      puVar3 = (undefined4 *)__get_errno_ptr();
      __android_log_print(6,DAT_0001185c + 0x117fa,DAT_00011860 + 0x11800,param_3,*puVar3);
    }
    if ((param_4 & 1) == 0) {
      *(undefined4 *)(iVar7 + 0xc4) = param_2;
    }
    else {
      (**(code **)(iVar7 + 0x8c))(iVar7,param_2);
    }
    uVar1 = 0;
    *(undefined8 *)(param_1 + 200) = *(undefined8 *)(param_1 + 0xb8);
    *(undefined8 *)(param_1 + 0xd0) = *(undefined8 *)(param_1 + 0xc0);
  }
  else {
    __android_log_print(6,DAT_00011854 + 0x11768,DAT_00011858 + 0x1176a);
    uVar1 = 0xffffffea;
  }
  if (local_24 != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== fb_lock @ 00011864 size=10 ==== */

void fb_lock(void)

{
  pthread_mutex_lock((pthread_mutex_t *)(fb_lock + DAT_0001186c + 6));
  return;
}


/* ==== fb_unlock @ 00011870 size=10 ==== */

void fb_unlock(void)

{
  pthread_mutex_unlock((pthread_mutex_t *)(fb_unlock + DAT_00011878 + 6));
  return;
}


/* ==== FUN_00011a64 @ 00011a64 size=1348 ==== */

void FUN_00011a64(int param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  int *piVar9;
  int local_138 [2];
  uint local_130 [2];
  int local_128;
  char acStack_124 [256];
  int local_24;
  
  iVar8 = DAT_00011fa8 + 0x11a7a;
  piVar9 = *(int **)(iVar8 + DAT_00011fac);
  local_24 = *piVar9;
  local_130[0] = 0x1c;
  fb_lock();
  iVar5 = DAT_00011fb0;
  if ((param_2 == 0) && (*(int *)(param_1 + 0x174) << 0x1d < 0)) {
    local_130[0] = local_130[0] | 1;
  }
  if (*(int *)(DAT_00011fb0 + 0x11ac2) != 0) {
    screen_destroy_context();
    *(undefined4 *)(iVar5 + 0x11ac2) = 0;
  }
  iVar5 = DAT_00011fb4;
  iVar1 = DAT_00011fb4 + 0x11ad6;
  *(int *)(DAT_00011fb4 + 0x11ada) = *(int *)(DAT_00011fb4 + 0x11ada) + 1;
  iVar1 = screen_create_context(iVar1,0);
  if (iVar1 == 0) {
    uVar4 = *(undefined4 *)(iVar5 + 0x11ad6);
    *(undefined4 *)(param_1 + 0xd0) = uVar4;
    iVar1 = screen_create_session_type(iVar5 + 0x11ade,uVar4,100);
    if (iVar1 == 0) {
      uVar4 = *(undefined4 *)(iVar5 + 0x11ade);
      local_138[0] = -1;
      *(undefined4 *)(param_1 + 0xd4) = uVar4;
      iVar5 = screen_set_session_property_iv(uVar4,0x36,local_138);
      if (iVar5 != 0) {
        puVar2 = (undefined4 *)__get_errno_ptr();
        iVar5 = DAT_00011fc8 + 0x11b32;
        iVar8 = DAT_00011fcc + 0x11b34;
        goto LAB_00011ea2;
      }
    }
    else {
      puVar2 = (undefined4 *)__get_errno_ptr();
      __android_log_print(3,DAT_00011fc0 + 0x11b02,DAT_00011fc4 + 0x11b04,*puVar2);
    }
    iVar5 = DAT_00011fd0;
    iVar3 = screen_create_window_type(DAT_00011fd0 + 0x11b5a,*(undefined4 *)(param_1 + 0xd0),1);
    iVar1 = DAT_00011fdc;
    if (iVar3 == 0) {
      uVar4 = *(undefined4 *)(iVar5 + 0x11b5a);
      *(undefined4 *)(param_1 + 0xe0) = uVar4;
      iVar5 = screen_create_window_group(uVar4,iVar1 + 0x11b6e);
      if (iVar5 != 0) {
        __android_log_print(6,DAT_00011fe0 + 0x11b82,DAT_00011fe4 + 0x11b84,iVar5);
      }
      local_138[0] = 9;
      iVar5 = screen_set_window_property_iv(*(undefined4 *)(param_1 + 0xe0),0xe,local_138);
      if (iVar5 == 0) {
        local_138[0] = 1;
        iVar5 = screen_set_window_property_iv(*(undefined4 *)(param_1 + 0xe0),0x39,local_138);
        if (iVar5 == 0) {
          iVar5 = screen_set_window_property_iv(*(undefined4 *)(param_1 + 0xe0),0x30,local_130);
          if (iVar5 == 0) {
            iVar1 = screen_set_window_property_cv
                              (*(undefined4 *)(param_1 + 0xe0),0x14,0x13,DAT_00012000 + 0x11c0a);
            iVar5 = DAT_0001200c;
            if (iVar1 == 0) {
              iVar1 = screen_get_window_property_pv
                                (*(undefined4 *)(param_1 + 0xe0),0xb,DAT_0001200c + 0x11c3e);
              if (iVar1 == 0) {
                *(undefined4 *)(param_1 + 0xdc) = *(undefined4 *)(iVar5 + 0x11c3e);
                android_atomic_or(1,iVar5 + 0x11c42);
                uVar4 = *(undefined4 *)(param_1 + 0xdc);
                iVar5 = screen_get_display_property_iv(uVar4,0x28,param_1 + 300);
                if (iVar5 == 0) {
                  iVar5 = screen_get_display_property_iv(uVar4,0x26,&local_128);
                  if (iVar5 == 0) {
                    if (local_128 == 0x10e || local_128 == 0x5a) {
                      uVar6 = *(undefined4 *)(param_1 + 0x130);
                      *(undefined4 *)(param_1 + 0x130) = *(undefined4 *)(param_1 + 300);
                      *(undefined4 *)(param_1 + 300) = uVar6;
                    }
                    iVar5 = screen_get_display_property_pv(uVar4,0x5a,param_1 + 0xf4);
                    if (iVar5 == 0) {
                      if (*(int *)(param_1 + 0xfc) == 0) {
                        *(undefined4 *)(param_1 + 0xfc) = 0x3c;
                      }
                      *(int *)(param_1 + 0xfc) = *(int *)(param_1 + 0xfc) * 1000;
                      *(undefined4 *)(param_1 + 0x138) = *(undefined4 *)(param_1 + 300);
                      *(undefined4 *)(param_1 + 0x13c) = *(undefined4 *)(param_1 + 0x130);
                      *(undefined4 *)(param_1 + 0x144) = 0;
                      *(undefined4 *)(param_1 + 0x148) = 0;
                      *(undefined4 *)(param_1 + 0x15c) = 0;
                      *(undefined4 *)(param_1 + 0x150) = 0;
                      *(undefined4 *)(param_1 + 0x160) = 0;
                      *(undefined4 *)(param_1 + 0x154) = 0;
                      *(undefined4 *)(param_1 + 0x164) = 0;
                      *(undefined4 *)(param_1 + 0x158) = 0;
                      local_138[0] = 0;
                      iVar5 = screen_set_window_property_iv
                                        (*(undefined4 *)(param_1 + 0xe0),0x26,local_138);
                      if (iVar5 == 0) {
                        iVar5 = screen_set_window_property_iv
                                          (*(undefined4 *)(param_1 + 0xe0),5,param_1 + 0x138);
                        if (iVar5 == 0) {
                          iVar5 = screen_create_window_buffers
                                            (*(undefined4 *)(param_1 + 0xe0),
                                             *(undefined4 *)(param_1 + 0x178));
                          if (iVar5 == 0) {
                            iVar5 = screen_get_window_property_pv
                                              (*(undefined4 *)(param_1 + 0xe0),0x25,param_1 + 0xe8);
                            if (iVar5 == 0) {
                              local_138[0] = *(int *)(param_1 + 0x178);
                              iVar5 = screen_get_window_property_iv
                                                (*(undefined4 *)(param_1 + 0xe0),0x35,local_138);
                              if (iVar5 != 0) {
                                puVar2 = (undefined4 *)__get_errno_ptr();
                                __android_log_print(6,DAT_00012058 + 0x11df4,DAT_0001205c + 0x11df6,
                                                    *puVar2);
                              }
                              if ((local_138[0] < *(int *)(param_1 + 0x178)) &&
                                 (iVar5 = screen_get_window_property_pv
                                                    (*(undefined4 *)(param_1 + 0xe0),0xf,
                                                     param_1 + (local_138[0] + 0x3a) * 4),
                                 iVar5 != 0)) {
                                puVar2 = (undefined4 *)__get_errno_ptr();
                                iVar5 = DAT_00012060 + 0x11e24;
                                iVar8 = DAT_00012064 + 0x11e26;
                              }
                              else {
                                iVar5 = screen_get_buffer_property_iv
                                                  (*(undefined4 *)(param_1 + 0xe8),0xe,
                                                   param_1 + 0xe4);
                                if (iVar5 == 0) {
                                  iVar5 = *(int *)(param_1 + 0xe4);
                                  **(int **)(iVar8 + DAT_00012070) = iVar5;
                                  uVar7 = iVar5 - 1;
                                  iVar5 = 0;
                                  if (uVar7 < 9) {
                                    iVar5 = (int)*(char *)(DAT_00012074 + 0x11e5e + uVar7);
                                  }
                                  *(int *)(param_1 + 0x14c) = iVar5;
                                  iVar5 = screen_get_buffer_property_iv
                                                    (*(undefined4 *)(param_1 + 0xe8),0x2c,
                                                     param_1 + 0x140);
                                  if (iVar5 == 0) {
                                    iVar8 = screen_flush_context(*(undefined4 *)(param_1 + 0xd0),0);
                                    iVar5 = DAT_00012090;
                                    if (iVar8 == 0) {
                                      sprintf(acStack_124,(char *)(DAT_0001208c + 0x11ec4),
                                              *(int *)(param_1 + 0x138),*(int *)(param_1 + 0x13c));
                                      setenv((char *)(DAT_00012094 + 0x11ed4),acStack_124,1);
                                      fb_unlock();
                                      iVar8 = screen_create_session_type
                                                        (iVar5 + 0x11efe,
                                                         *(undefined4 *)(iVar5 + 0x11ef2),0xf);
                                      if (iVar8 == 0) {
                                        uVar4 = *(undefined4 *)(iVar5 + 0x11efe);
                                        *(undefined4 *)(param_1 + 0xd8) = uVar4;
                                        screen_set_session_property_pv(uVar4,0x34,iVar5 + 0x11eea);
                                        uVar4 = 0;
                                      }
                                      else {
                                        puVar2 = (undefined4 *)__get_errno_ptr();
                                        __android_log_print(3,DAT_00012098 + 0x11efc,
                                                            DAT_0001209c + 0x11efe,*puVar2);
                                        uVar4 = 0;
                                      }
                                      goto LAB_00011f94;
                                    }
                                    puVar2 = (undefined4 *)__get_errno_ptr();
                                    iVar5 = DAT_00012080 + 0x11ea2;
                                    iVar8 = DAT_00012084 + 0x11ea4;
                                  }
                                  else {
                                    puVar2 = (undefined4 *)__get_errno_ptr();
                                    iVar5 = DAT_00012078 + 0x11e84;
                                    iVar8 = DAT_0001207c + 0x11e86;
                                  }
                                }
                                else {
                                  puVar2 = (undefined4 *)__get_errno_ptr();
                                  iVar5 = DAT_00012068 + 0x11e46;
                                  iVar8 = DAT_0001206c + 0x11e48;
                                }
                              }
                            }
                            else {
                              puVar2 = (undefined4 *)__get_errno_ptr();
                              iVar5 = DAT_00012050 + 0x11dcc;
                              iVar8 = DAT_00012054 + 0x11dce;
                            }
                          }
                          else {
                            puVar2 = (undefined4 *)__get_errno_ptr();
                            iVar5 = DAT_00012048 + 0x11daa;
                            iVar8 = DAT_0001204c + 0x11dac;
                          }
                        }
                        else {
                          puVar2 = (undefined4 *)__get_errno_ptr();
                          iVar5 = DAT_00012040 + 0x11d8a;
                          iVar8 = DAT_00012044 + 0x11d8c;
                        }
                      }
                      else {
                        puVar2 = (undefined4 *)__get_errno_ptr();
                        iVar5 = DAT_00012038 + 0x11d68;
                        iVar8 = DAT_0001203c + 0x11d6a;
                      }
                      goto LAB_00011ea2;
                    }
                    puVar2 = (undefined4 *)__get_errno_ptr();
                    iVar5 = DAT_00012028 + 0x11ce4;
                    iVar8 = DAT_0001202c + 0x11ce6;
                  }
                  else {
                    puVar2 = (undefined4 *)__get_errno_ptr();
                    iVar5 = DAT_00012020 + 0x11c9a;
                    iVar8 = DAT_00012024 + 0x11c9c;
                  }
                }
                else {
                  puVar2 = (undefined4 *)__get_errno_ptr();
                  iVar5 = DAT_00012018 + 0x11c7c;
                  iVar8 = DAT_0001201c + 0x11c7e;
                }
                __android_log_print(6,iVar5,iVar8,*puVar2);
                puVar2 = (undefined4 *)__get_errno_ptr();
                iVar5 = DAT_00012030 + 0x11cfa;
                iVar8 = DAT_00012034 + 0x11cfc;
              }
              else {
                puVar2 = (undefined4 *)__get_errno_ptr();
                iVar5 = DAT_00012010 + 0x11c46;
                iVar8 = DAT_00012014 + 0x11c48;
              }
            }
            else {
              puVar2 = (undefined4 *)__get_errno_ptr();
              iVar5 = DAT_00012004 + 0x11c1e;
              iVar8 = DAT_00012008 + 0x11c20;
            }
          }
          else {
            puVar2 = (undefined4 *)__get_errno_ptr();
            iVar5 = DAT_00011ff8 + 0x11bf8;
            iVar8 = DAT_00011ffc + 0x11bfa;
          }
        }
        else {
          puVar2 = (undefined4 *)__get_errno_ptr();
          iVar5 = DAT_00011ff0 + 0x11bd4;
          iVar8 = DAT_00011ff4 + 0x11bd6;
        }
      }
      else {
        puVar2 = (undefined4 *)__get_errno_ptr();
        iVar5 = DAT_00011fe8 + 0x11bac;
        iVar8 = DAT_00011fec + 0x11bae;
      }
    }
    else {
      puVar2 = (undefined4 *)__get_errno_ptr();
      iVar5 = DAT_00011fd4 + 0x11b5e;
      iVar8 = DAT_00011fd8 + 0x11b60;
    }
  }
  else {
    puVar2 = (undefined4 *)__get_errno_ptr();
    iVar5 = DAT_00011fb8 + 0x11ad8;
    iVar8 = DAT_00011fbc + 0x11ada;
  }
LAB_00011ea2:
  iVar1 = DAT_00012088;
  __android_log_print(6,iVar5,iVar8,*puVar2);
  if (*(int *)(iVar1 + 0x11ed6) != 0) {
    screen_destroy_session();
    *(undefined4 *)(iVar1 + 0x11ed6) = 0;
    *(undefined4 *)(param_1 + 0xd4) = 0;
  }
  iVar5 = DAT_000120a0;
  if (*(int *)(DAT_000120a0 + 0x11f56) != 0) {
    screen_destroy_session();
    *(undefined4 *)(iVar5 + 0x11f56) = 0;
    *(undefined4 *)(param_1 + 0xd8) = 0;
  }
  iVar5 = DAT_000120a4;
  if (*(int *)(DAT_000120a4 + 0x11f56) != 0) {
    screen_destroy_window_buffers();
    screen_destroy_window(*(undefined4 *)(iVar5 + 0x11f56));
    *(undefined4 *)(iVar5 + 0x11f56) = 0;
    *(undefined4 *)(param_1 + 0xe0) = 0;
  }
  iVar5 = DAT_000120a8;
  if (*(int *)(DAT_000120a8 + 0x11f78) != 0) {
    screen_destroy_context();
    *(undefined4 *)(iVar5 + 0x11f78) = 0;
    *(undefined4 *)(param_1 + 0xd0) = 0;
  }
  if (*(int *)(DAT_000120ac + 0x11f7c) != 0) {
    *(undefined4 *)(DAT_000120ac + 0x11f7c) = 0;
    *(undefined4 *)(param_1 + 0xdc) = 0;
  }
  fb_unlock();
  uVar4 = 0xffffffff;
  if (param_2 != 0) {
    __android_log_print(6,DAT_000120b0 + 0x11f8a,DAT_000120b4 + 0x11f8c);
                    /* WARNING: Subroutine does not return */
    exit(1);
  }
LAB_00011f94:
  if (local_24 != *piVar9) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== mapFrameBufferLocked @ 000120b8 size=276 ==== */

void mapFrameBufferLocked(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  uint in_fpscr;
  float fVar7;
  undefined4 uVar8;
  undefined4 local_28;
  undefined4 local_24;
  int local_1c;
  
  piVar6 = *(int **)(DAT_000121d0 + 0x120c4 + DAT_000121d4);
  local_1c = *piVar6;
  if (*(int *)(param_1 + 0xb4) < 1) {
    iVar2 = FUN_00011a64(param_1,0);
    if (iVar2 != 0) {
      __android_log_print(3,DAT_000121d8 + 0x120e4,DAT_000121dc + 0x120e6);
      iVar2 = FUN_00011a64(param_1,1);
      if (iVar2 != 0) {
        iVar2 = -0x16;
        goto LAB_000121bc;
      }
    }
    iVar2 = screen_get_display_property_iv(*(undefined4 *)(param_1 + 0xdc),0x73,&local_28);
    if (iVar2 != 0) {
      piVar3 = (int *)__get_errno_ptr();
      iVar2 = DAT_000121e0 + 0x12112;
      iVar5 = DAT_000121e4 + 0x12114;
LAB_0001219e:
      __android_log_print(6,iVar2,iVar5,*piVar3);
      iVar2 = -*piVar3;
      goto LAB_000121bc;
    }
    *(undefined4 *)(param_1 + 0xb8) = 0;
    uVar8 = VectorSignedToFloat(local_28,(byte)(in_fpscr >> 0x16) & 3);
    *(undefined4 *)(param_1 + 0xb4) = *(undefined4 *)(param_1 + 0x178);
    *(undefined4 *)(param_1 + 0x168) = uVar8;
    uVar8 = VectorSignedToFloat(local_24,(byte)(in_fpscr >> 0x16) & 3);
    *(undefined4 *)(param_1 + 0x16c) = uVar8;
    fVar7 = (float)VectorUnsignedToFloat
                             (*(undefined4 *)(param_1 + 0xfc),(byte)(in_fpscr >> 0x16) & 3);
    *(float *)(param_1 + 0x170) = fVar7 / DAT_000121cc;
    iVar5 = param_1;
    for (iVar2 = 0; iVar2 < *(int *)(param_1 + 0x178); iVar2 = iVar2 + 1) {
      iVar4 = screen_get_buffer_property_pv
                        (*(undefined4 *)(iVar5 + 0xe8),0x22,param_1 + iVar2 * 4 + 0x15c);
      if (iVar4 != 0) {
        piVar3 = (int *)__get_errno_ptr();
        iVar2 = DAT_000121e8 + 0x12176;
        iVar5 = DAT_000121ec + 0x12178;
        goto LAB_0001219e;
      }
      puVar1 = (undefined4 *)(iVar5 + 0xe8);
      iVar5 = iVar5 + 4;
      iVar4 = screen_get_buffer_property_pv(*puVar1,0xc,param_1 + (iVar2 + 0x54) * 4);
      if (iVar4 != 0) {
        piVar3 = (int *)__get_errno_ptr();
        iVar2 = DAT_000121f0 + 0x1219e;
        iVar5 = DAT_000121f4 + 0x121a0;
        goto LAB_0001219e;
      }
    }
  }
  iVar2 = 0;
LAB_000121bc:
  if (local_1c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar2);
  }
  return;
}


/* ==== fb_device_open @ 000121f8 size=418 ==== */

int fb_device_open(void *param_1,char *param_2,int *param_3,undefined4 *param_4)

{
  int iVar1;
  int iVar2;
  undefined4 *__ptr;
  char *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined4 uVar7;
  int iVar8;
  
  iVar1 = DAT_000123a4;
  iVar8 = -0x16;
  iVar2 = strcmp(param_2,(char *)(DAT_000123a0 + 0x12212));
  if (iVar2 == 0) {
    fb_lock();
    if (*(int *)(DAT_000123a8 + 0x12244) == 0) {
      __ptr = calloc(1,0xdc);
      if ((*(undefined4 **)((int)param_1 + 0x14) == (undefined4 *)0x0) ||
         (iVar8 = (*(code *)**(undefined4 **)((int)param_1 + 0x14))
                            (param_1,DAT_000123ac + 0x12250,__ptr + 0x36), -1 < iVar8)) {
        uVar5 = DAT_0001239c;
        __ptr[2] = param_1;
        *__ptr = uVar5;
        __ptr[1] = 0;
        __ptr[0xf] = DAT_000123b0 + 0x1226a;
        __ptr[0x22] = DAT_000123b4 + 0x12270;
        uVar5 = *param_4;
        __ptr[0x23] = 0;
        __ptr[0x24] = uVar5;
        __ptr[0x25] = param_4[1];
        *(undefined4 *)((int)param_1 + 0x174) = param_4[2];
        uVar6 = param_4[3];
        if (uVar6 < 4) {
          if (uVar6 == 0) {
            uVar6 = 2;
          }
          *(uint *)((int)param_1 + 0x178) = uVar6;
          pthread_mutex_lock((pthread_mutex_t *)((int)param_1 + 0xbc));
          iVar8 = mapFrameBufferLocked(param_1);
          pthread_mutex_unlock((pthread_mutex_t *)((int)param_1 + 0xbc));
          if (-1 < iVar8) {
            uVar5 = *(undefined4 *)((int)param_1 + 0x138);
            uVar7 = *(undefined4 *)((int)param_1 + 0x13c);
            __ptr[0x13] = *(undefined4 *)((int)param_1 + 0x140);
            iVar8 = DAT_000123c0;
            __ptr[0x10] = 0;
            __ptr[0x11] = uVar5;
            __ptr[0x12] = uVar7;
            uVar6 = **(int **)(iVar1 + 0x12218 + iVar8) - 6;
            if (uVar6 < 4) {
              iVar8 = (int)*(char *)(DAT_000123c4 + uVar6 + 0x1230a);
            }
            else {
              iVar8 = -1;
            }
            __ptr[0x14] = iVar8;
            __ptr[0x15] = *(undefined4 *)((int)param_1 + 0x168);
            __ptr[0x16] = *(undefined4 *)((int)param_1 + 0x16c);
            uVar4 = *(undefined4 *)((int)param_1 + 0x170);
            __ptr[0x31] = uVar7;
            __ptr[0x35] = uVar7;
            iVar8 = DAT_000123c8;
            __ptr[0x17] = uVar4;
            __ptr[0x19] = 0xff;
            __ptr[0x30] = uVar5;
            __ptr[0x34] = uVar5;
            __ptr[0x18] = 0;
            *(int *)((int)param_1 + 0x18c) = iVar8 + 0x1232a;
            iVar1 = DAT_000123d0;
            iVar8 = DAT_000123cc;
            *(undefined4 *)((int)param_1 + 0x17c) = 0;
            *(undefined4 *)((int)param_1 + 0x180) = 0;
            *(int *)((int)param_1 + 0x188) = iVar8 + 0x12342;
            *(undefined4 *)((int)param_1 + 0x184) = 0;
            iVar8 = pthread_create((pthread_t *)((int)param_1 + 0x134),(pthread_attr_t *)0x0,
                                   (__start_routine *)(iVar1 + 0x1234c),param_1);
            iVar1 = DAT_000123dc;
            if (iVar8 == 0) {
              *param_3 = (int)__ptr;
              *(undefined4 **)(iVar1 + 0x12398) = __ptr;
              fb_unlock();
              return 0;
            }
            pcVar3 = strerror(iVar8);
            iVar8 = -iVar8;
            __android_log_print(6,DAT_000123d4 + 0x1236c,DAT_000123d8 + 0x1236e,pcVar3);
          }
        }
        else {
          iVar8 = -1;
          __android_log_print(6,DAT_000123b8 + 0x1229c,DAT_000123bc + 0x1229e);
        }
      }
      free(__ptr);
      *(undefined4 *)((int)&DAT_000123ac + DAT_000123e0) = 0;
      fb_unlock();
    }
    else {
      *param_3 = *(int *)(DAT_000123a8 + 0x12244);
      fb_unlock();
      iVar8 = 0;
    }
  }
  return iVar8;
}


/* ==== fb_get_context @ 000123e4 size=18 ==== */

undefined4 fb_get_context(undefined4 *param_1)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = *(undefined4 *)(fb_get_display + DAT_000123f8 + 4);
  }
  return *(undefined4 *)((int)&DAT_00012414 + DAT_000123fc);
}


/* ==== fb_get_window @ 00012400 size=8 ==== */

undefined4 fb_get_window(void)

{
  return *(undefined4 *)(fb_notify_fcc + DAT_00012408 + 6);
}


/* ==== fb_get_display @ 0001240c size=8 ==== */

undefined4 fb_get_display(void)

{
  return *(undefined4 *)(DAT_00012414 + 0x12422);
}


/* ==== fb_notify_fcc @ 00012418 size=56 ==== */

void fb_notify_fcc(int param_1)

{
  int *piVar1;
  undefined4 local_10;
  int local_c;
  
  if (param_1 == 0) {
    local_10 = 1;
  }
  else {
    local_10 = 3;
  }
  piVar1 = *(int **)(DAT_00012450 + 0x1242a + DAT_00012454);
  local_c = *piVar1;
  screen_set_window_property_iv
            (*(undefined4 *)((int)&DAT_00012454 + DAT_00012458 + 2),0x5a,&local_10);
  if (local_c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== fb_notify_screen_pointer_mode @ 0001245c size=118 ==== */

void fb_notify_screen_pointer_mode(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int *piVar4;
  int *piVar5;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  
  iVar1 = DAT_000124dc;
  piVar4 = &local_38;
  piVar5 = *(int **)(DAT_000124d4 + 0x12470 + DAT_000124d8);
  local_24 = *piVar5;
  if (param_1 == 0) {
    uVar3 = 0x5a;
    local_38 = 2;
    uVar2 = *(undefined4 *)(android::Mutex::~Mutex + DAT_000124e0 + 2);
  }
  else {
    local_38 = 5;
    screen_set_session_property_iv(*(undefined4 *)(DAT_000124dc + 0x124b6),0x5a,&local_38);
    local_34 = param_4 - param_3;
    local_30 = param_2 - param_5;
    screen_set_session_property_iv(*(undefined4 *)(iVar1 + 0x124b6),0x28,&local_34);
    uVar3 = 0x23;
    local_28 = param_5;
    piVar4 = &local_2c;
    uVar2 = *(undefined4 *)(iVar1 + 0x124b6);
    local_2c = param_3;
  }
  screen_set_session_property_iv(uVar2,uVar3,piVar4);
  if (local_24 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== ~Mutex @ 000124e4 size=26 ==== */

/* android::Mutex::~Mutex() */

Mutex * __thiscall android::Mutex::~Mutex(Mutex *this)

{
  int iVar1;
  
  iVar1 = pthread_mutex_destroy((pthread_mutex_t *)this);
  if (iVar1 != 0) {
    android::Mutex::report_error((char *)this,DAT_00012500 + 75000);
  }
  return this;
}


/* ==== ~Condition @ 00012504 size=12 ==== */

/* android::Condition::~Condition() */

Condition * __thiscall android::Condition::~Condition(Condition *this)

{
  pthread_cond_destroy((pthread_cond_t *)this);
  return this;
}


/* ==== ~Autolock @ 00012510 size=30 ==== */

/* android::Mutex::Autolock::~Autolock() */

Autolock * __thiscall android::Mutex::Autolock::~Autolock(Autolock *this)

{
  int iVar1;
  pthread_mutex_t *__mutex;
  
  __mutex = *(pthread_mutex_t **)this;
  iVar1 = pthread_mutex_unlock(__mutex);
  if (iVar1 != 0) {
    android::Mutex::report_error(__mutex->__size,DAT_00012530 + 0x12528);
  }
  return this;
}


/* ==== lock @ 00012534 size=28 ==== */

/* android::Mutex::lock() */

int __thiscall android::Mutex::lock(Mutex *this)

{
  int iVar1;
  
  iVar1 = pthread_mutex_lock((pthread_mutex_t *)this);
  if (-iVar1 != 0) {
    android::Mutex::report_error((char *)this,DAT_00012550 + 0x1254a);
  }
  return -iVar1;
}


/* ==== FUN_00012554 @ 00012554 size=418 ==== */

void FUN_00012554(int param_1,char *param_2)

{
  char *param2;
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  char *param4;
  int *piVar5;
  undefined4 uVar6;
  undefined1 auStack_260 [4];
  undefined1 auStack_25c [4];
  undefined4 local_258;
  undefined4 local_254;
  undefined4 local_250;
  undefined4 local_244;
  int local_238 [2];
  undefined4 local_230;
  undefined1 auStack_22c [8];
  undefined4 local_224;
  undefined4 local_220;
  undefined4 local_21c;
  undefined4 local_218;
  char acStack_214 [512];
  int local_14;
  
  piVar5 = *(int **)(DAT_000126fc + 0x12560 + DAT_00012700);
  local_14 = *piVar5;
  param2 = getenv((char *)(DAT_00012704 + 0x1256c));
  if (param2 == (char *)0x0) goto LAB_000126e4;
  if (*(int *)(param_1 + 0x138) < *(int *)(param_1 + 0x13c)) {
    param4 = (char *)(DAT_00012708 + 0x1258c);
  }
  else {
    param4 = (char *)(DAT_0001270c + 0x12592);
  }
  sprintf(acStack_214,(char *)(DAT_00012714 + 0x125a0),param2,param_2,param4,
          (char *)(DAT_00012710 + 0x1259c));
  memset(auStack_22c,0,0x10);
  local_224 = *(undefined4 *)(param_1 + 0x138);
  uVar6 = *(undefined4 *)(param_1 + 0xe8);
  local_220 = *(undefined4 *)(param_1 + 0x13c);
  memset(auStack_260,0,0x28);
  local_244 = 0x1e;
  iVar1 = img_lib_attach(&local_230);
  if (iVar1 == 0) {
    iVar1 = screen_get_buffer_property_iv(uVar6,0xe,local_238);
    if (iVar1 == 0) {
      if (local_238[0] == 8) {
        local_250 = 0x1520;
      }
      else if (local_238[0] == 9) {
        local_250 = 0x1120;
      }
      else if (local_238[0] == 6) {
        local_250 = DAT_000126f8;
      }
      iVar1 = screen_get_buffer_property_pv(uVar6,0x22,auStack_260);
      if (iVar1 == 0) {
        iVar1 = screen_get_buffer_property_iv(uVar6,0x2c,auStack_25c);
        if (iVar1 == 0) {
          iVar1 = screen_get_buffer_property_iv(uVar6,5,&local_21c);
          if (iVar1 == 0) {
            local_258 = local_21c;
            local_254 = local_218;
            iVar1 = img_load_resize_file(local_230,acStack_214,0,auStack_260);
            img_lib_detach(local_230);
            if (iVar1 == 0) {
              iVar1 = screen_post_window(*(undefined4 *)(param_1 + 0xe0),
                                         *(undefined4 *)(param_1 + 0xe8),1,auStack_22c,0);
              if (iVar1 != 0) {
                puVar2 = (undefined4 *)__get_errno_ptr();
                __android_log_print(6,DAT_00012748 + 0x126ca,DAT_0001274c + 0x126cc,*puVar2);
              }
              goto LAB_000126e4;
            }
            iVar3 = DAT_00012740 + 0x126b0;
            iVar4 = DAT_00012744 + 0x126b2;
            goto LAB_000126b0;
          }
          puVar2 = (undefined4 *)__get_errno_ptr();
          iVar1 = DAT_00012738 + 0x12686;
          iVar3 = DAT_0001273c + 0x12688;
        }
        else {
          puVar2 = (undefined4 *)__get_errno_ptr();
          iVar1 = DAT_00012730 + 0x12666;
          iVar3 = DAT_00012734 + 0x12668;
        }
      }
      else {
        puVar2 = (undefined4 *)__get_errno_ptr();
        iVar1 = DAT_00012728 + 0x1263c;
        iVar3 = DAT_0001272c + 0x1263e;
      }
    }
    else {
      puVar2 = (undefined4 *)__get_errno_ptr();
      iVar1 = DAT_00012720 + 0x125fe;
      iVar3 = DAT_00012724 + 0x12600;
    }
    __android_log_print(3,iVar1,iVar3,*puVar2);
    img_lib_detach(local_230);
  }
  else {
    iVar3 = DAT_00012718 + 0x125e0;
    iVar4 = DAT_0001271c + 0x125e2;
LAB_000126b0:
    __android_log_print(3,iVar3,iVar4,acStack_214,iVar1);
  }
LAB_000126e4:
  if (local_14 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== fb_create_main_window_and_show_splash @ 00012750 size=136 ==== */

void fb_create_main_window_and_show_splash(void)

{
  long *param0;
  int iVar1;
  char *param2;
  undefined4 uVar2;
  int *piVar3;
  stat64 asStack_e8 [2];
  int local_14;
  
  piVar3 = *(int **)(DAT_000127d8 + 0x1275c + DAT_000127dc);
  local_14 = *piVar3;
  iVar1 = hw_get_module(DAT_000127e0 + 0x12764,&asStack_e8[0].st_atim.tv_nsec);
  if ((iVar1 == 0) &&
     (iVar1 = (*(code *)**(undefined4 **)(asStack_e8[0].st_atim.tv_nsec + 0x14))
                        (asStack_e8[0].st_atim.tv_nsec,DAT_000127e4 + 0x1277a,&asStack_e8[0].st_mtim
                        ), iVar1 == 0)) {
    uVar2 = *(undefined4 *)(asStack_e8[0].st_mtim.tv_sec + 8);
    param2 = getenv((char *)(DAT_000127e8 + 0x12786));
    param0 = &asStack_e8[0].st_mtim.tv_nsec;
    if (param2 == (char *)0x0) {
      sprintf((char *)param0,(char *)(DAT_000127f4 + 0x127a6),(char *)(DAT_000127f8 + 0x127a8));
    }
    else {
      sprintf((char *)param0,(char *)(DAT_000127ec + 0x12798),param2,
              (char *)(DAT_000127f0 + 0x1279a));
    }
    iVar1 = stat64((char *)&asStack_e8[0].st_mtim.tv_nsec,asStack_e8);
    if (iVar1 != 0) {
      FUN_00012554(uVar2,DAT_000127fc + 0x127bc);
    }
    FUN_00012554(uVar2,DAT_00012800 + 0x127c6);
  }
  if (local_14 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== _fini @ 00012804 size=8 ==== */

void _fini(void)

{
  return;
}


