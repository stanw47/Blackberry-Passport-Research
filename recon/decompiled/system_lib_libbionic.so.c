/* decompiled from libbionic.so */
/* ==== _init @ 00014a78 size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== __do_system_properties_init @ 00015594 size=4 ==== */

/* WARNING: Control flow encountered bad instruction data */

void __do_system_properties_init(void)

{
  undefined4 unaff_r4;
  char in_NG;
  char in_OV;
  undefined4 in_cr15;
  
  if (in_NG != in_OV) {
    coprocessor_loadlong(7,in_cr15,unaff_r4);
    func_0x015d35a4();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* ==== _INIT_3 @ 00015598 size=16 ==== */

/* WARNING: Control flow encountered bad instruction data */

void _INIT_3(void)

{
  char in_NG;
  char in_OV;
  
  if (in_NG != in_OV) {
    func_0x015d35a4();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* ==== lmk_register @ 000155a8 size=1 ==== */

/* WARNING: Control flow encountered bad instruction data */

void lmk_register(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* ==== _INIT_0 @ 00015618 size=44 ==== */

void _INIT_0(void)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 in_r3;
  
  iVar1 = pthread_key_create(*(pthread_key_t **)(DAT_00015644 + 0x15624 + DAT_00015648),
                             (__destr_function *)0x0);
  if (iVar1 != 0) {
    _Var2 = getpid();
    slogf(0x2777,2,DAT_0001564c + 0x1563c,_Var2,in_r3);
                    /* WARNING: Subroutine does not return */
    abort();
  }
  return;
}


/* ==== _FINI_0 @ 00015650 size=56 ==== */

void _FINI_0(void)

{
  int iVar1;
  
  iVar1 = DAT_0001568c + 0x1565e;
  if (*(char *)(DAT_00015688 + 0x1565c) == '\0') {
    if (*(int *)(iVar1 + DAT_00015690) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_00015694 + 0x1566c));
    }
    if (*(int *)(iVar1 + DAT_00015698) != 0) {
      __deregister_frame_info(DAT_0001569c + 0x1567c);
    }
    *(undefined1 *)(DAT_000156a0 + 0x15686) = 1;
  }
  return;
}


/* ==== _INIT_1 @ 000156a4 size=44 ==== */

void _INIT_1(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_000156d0 + 0x156b0;
  iVar1 = *(int *)(iVar3 + DAT_000156d4);
  if (iVar1 != 0) {
    __register_frame_info(DAT_000156d8 + 0x156ba,DAT_000156dc + 0x156bc,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_000156e0 + 0x156c4) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_000156e4), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== FUN_000156e8 @ 000156e8 size=82 ==== */

void FUN_000156e8(void)

{
  int iVar1;
  
  iVar1 = DAT_00015740;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_0001573c + 0x156f2));
  if (*(int *)(iVar1 + 0x156f8) != 0) {
    *(int *)(iVar1 + 0x156f8) = 0;
    slog2_reset();
    *(int *)(iVar1 + 0x15700) = DAT_00015744 + 0x15710;
    *(undefined1 *)(iVar1 + 0x15704) = 6;
    *(undefined4 *)(iVar1 + 0x156fc) = 1;
    *(int *)(iVar1 + 0x15708) = DAT_00015748 + 0x1571e;
    *(undefined4 *)(iVar1 + 0x1570c) = 8;
    slog2_register(iVar1 + 0x156fc,iVar1 + 0x15728,0);
    slog2_set_verbosity(*(undefined4 *)(iVar1 + 0x15728),*(undefined1 *)(iVar1 + 0x15704));
  }
  (*(code *)PTR_pthread_mutex_unlock_00025280)(DAT_0001574c + 0x15734);
  return;
}


/* ==== qnx_log_init @ 00015750 size=34 ==== */

void qnx_log_init(void)

{
  int iVar1;
  char *pcVar2;
  
  iVar1 = DAT_00015778;
  pcVar2 = getenv((char *)(DAT_00015774 + 0x1575a));
  **(uint **)(iVar1 + 0x15762 + DAT_0001577c) = (uint)(pcVar2 != (char *)0x0);
  *(uint *)(DAT_00015780 + 0x15770) = (uint)(pcVar2 != (char *)0x0);
  return;
}


/* ==== qnx_log @ 00015784 size=100 ==== */

void qnx_log(int param_1,int param_2,int param_3,undefined4 param_4)

{
  undefined1 uVar1;
  char cVar2;
  uint uVar3;
  
  if (**(int **)(DAT_000157e8 + 0x15794 + DAT_000157ec) != 0) {
    if (*(int *)(DAT_000157f0 + 0x1579e) != 0) {
      FUN_000156e8();
    }
    uVar3 = param_1 - 3;
    uVar1 = 7;
    if (uVar3 < 4) {
      uVar1 = *(undefined1 *)(DAT_000157f8 + 0x157b8 + uVar3);
    }
    cVar2 = 'V';
    if (uVar3 < 4) {
      cVar2 = *(char *)(DAT_000157fc + uVar3 + 0x157ce);
    }
    if (param_2 == 0) {
      param_2 = DAT_00015800 + 0x157d2;
    }
    if (param_3 == 0) {
      param_3 = DAT_00015804 + 0x157d8;
    }
    slog2f(*(undefined4 *)(DAT_000157f4 + 0x157e0),0,uVar1,DAT_00015808 + 0x157e2,(int)cVar2,param_2
           ,param_3,param_4);
  }
  return;
}


/* ==== qnx_log2 @ 0001580c size=104 ==== */

void qnx_log2(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  piVar4 = *(int **)(DAT_00015874 + 0x15816 + DAT_00015878);
  iVar2 = *piVar4;
  iVar3 = **(int **)(DAT_00015874 + 0x15816 + DAT_0001587c);
  uStack_8 = param_3;
  uStack_4 = param_4;
  if (iVar3 != 0) {
    if (*(int *)(DAT_00015880 + 0x15832) != 0) {
      FUN_000156e8(iVar3);
    }
    uVar1 = 7;
    if (param_1 - 3U < 4) {
      uVar1 = *(undefined1 *)(DAT_00015888 + 0x15850 + (param_1 - 3U));
    }
    vslog2f(*(undefined4 *)((int)&DAT_00015878 + DAT_00015884),0,uVar1,param_2,&uStack_8);
  }
  if (iVar2 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== memcmp @ 0001588c size=652 ==== */

int memcmp(void *__s1,void *__s2,size_t __n)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  uint *puVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  uint *puVar8;
  uint *puVar9;
  uint uVar10;
  bool bVar11;
  bool bVar12;
  
  HintPreloadData(__s1);
  HintPreloadData((int)__s1 + 0x40);
  if (__s1 == __s2) {
    return 0;
  }
  HintPreloadData(__s2);
  HintPreloadData((int)__s2 + 0x40);
  if ((int)(__n - 0xc) < 0) {
    if (__n == 0) {
      return 0;
    }
    do {
      if ((uint)*(byte *)__s1 - (uint)*(byte *)__s2 != 0) {
        return (uint)*(byte *)__s1 - (uint)*(byte *)__s2;
      }
      __n = __n - 1;
      __s2 = (byte *)((int)__s2 + 1);
      __s1 = (byte *)((int)__s1 + 1);
    } while (__n != 0);
    return 0;
  }
  uVar6 = -(int)__s1 & 3;
  if (uVar6 != 0) {
    __n = __n - uVar6;
    puVar3 = __s2;
    puVar8 = __s1;
    do {
      __s1 = (void *)((int)puVar8 + 1);
      __s2 = (void *)((int)puVar3 + 1);
      iVar2 = (uint)(byte)*puVar8 - (uint)(byte)*puVar3;
      if (iVar2 != 0) {
        return iVar2;
      }
      uVar6 = uVar6 - 1;
      puVar3 = __s2;
      puVar8 = __s1;
    } while (uVar6 != 0);
  }
  if ((((uint)__s1 ^ (uint)__s2) & 3) == 0) {
    uVar6 = *(uint *)__s2;
    uVar5 = __n - 0x24;
    if (-1 < (int)uVar5) {
      do {
        HintPreloadData((uint *)((int)__s1 + 0x80));
        HintPreloadData((uint *)((int)__s2 + 0x80));
        puVar3 = (uint *)((int)__s2 + 4);
        uVar10 = *puVar3;
        bVar11 = false;
        puVar8 = (uint *)((int)__s1 + 4);
        if (*(uint *)__s1 == uVar6) {
          puVar8 = (uint *)((int)__s1 + 8);
          puVar3 = (uint *)((int)__s2 + 8);
          uVar6 = *puVar3;
          bVar11 = *(uint *)((int)__s1 + 4) == uVar10;
        }
        bVar12 = false;
        puVar7 = puVar8;
        if (bVar11) {
          puVar7 = puVar8 + 1;
          puVar3 = puVar3 + 1;
          uVar10 = *puVar3;
          bVar12 = *puVar8 == uVar6;
        }
        bVar11 = false;
        puVar8 = puVar7;
        if (bVar12) {
          puVar8 = puVar7 + 1;
          puVar3 = puVar3 + 1;
          uVar6 = *puVar3;
          bVar11 = *puVar7 == uVar10;
        }
        bVar12 = false;
        puVar7 = puVar8;
        if (bVar11) {
          puVar7 = puVar8 + 1;
          puVar3 = puVar3 + 1;
          uVar10 = *puVar3;
          bVar12 = *puVar8 == uVar6;
        }
        bVar11 = false;
        puVar8 = puVar7;
        if (bVar12) {
          puVar8 = puVar7 + 1;
          puVar3 = puVar3 + 1;
          uVar6 = *puVar3;
          bVar11 = *puVar7 == uVar10;
        }
        bVar12 = false;
        puVar7 = puVar8;
        if (bVar11) {
          puVar7 = puVar8 + 1;
          puVar3 = puVar3 + 1;
          uVar10 = *puVar3;
          bVar12 = *puVar8 == uVar6;
        }
        bVar11 = false;
        __s2 = puVar3;
        __s1 = puVar7;
        if (bVar12) {
          __s1 = puVar7 + 1;
          __s2 = puVar3 + 1;
          uVar6 = *(uint *)__s2;
          bVar11 = *puVar7 == uVar10;
        }
        if (!bVar11) goto LAB_0001599c;
        bVar11 = 0x1f < uVar5;
        uVar5 = uVar5 - 0x20;
      } while (bVar11);
    }
    uVar5 = uVar5 + 0x20;
    puVar3 = __s2;
    puVar8 = __s1;
    if (-1 < (int)uVar5) {
      do {
        __s1 = puVar8 + 1;
        __s2 = puVar3 + 1;
        if (*puVar8 != *puVar3) goto LAB_0001599c;
        bVar11 = 3 < uVar5;
        uVar5 = uVar5 - 4;
        puVar3 = __s2;
        puVar8 = __s1;
      } while (bVar11);
    }
    __n = uVar5 + 4;
    if (__n == 0) {
      return 0;
    }
  }
  else {
    uVar6 = (uint)__s2 & 3;
    if (uVar6 == 2) {
      if (-1 < (int)(__n - 0x10)) {
        puVar3 = (uint *)((uint)__s2 & 0xfffffffc) + 1;
        uVar6 = *(uint *)((uint)__s2 & 0xfffffffc);
        uVar5 = __n - 0x10;
        do {
          __n = uVar5;
          HintPreloadData(puVar3 + 0x20);
          HintPreloadData((uint *)((int)__s1 + 0x80));
          uVar5 = uVar6 >> 0x10;
          uVar6 = *puVar3;
          bVar11 = false;
          puVar8 = (uint *)((int)__s1 + 4);
          puVar7 = puVar3 + 1;
          if (*(uint *)__s1 == (uVar5 | uVar6 << 0x10)) {
            uVar5 = uVar6 >> 0x10;
            puVar7 = puVar3 + 2;
            uVar6 = puVar3[1];
            puVar8 = (uint *)((int)__s1 + 8);
            bVar11 = *(uint *)((int)__s1 + 4) == (uVar5 | uVar6 << 0x10);
          }
          bVar12 = false;
          puVar9 = puVar8;
          puVar4 = puVar7;
          if (bVar11) {
            uVar5 = uVar6 >> 0x10;
            puVar4 = puVar7 + 1;
            uVar6 = *puVar7;
            puVar9 = puVar8 + 1;
            bVar12 = *puVar8 == (uVar5 | uVar6 << 0x10);
          }
          bVar11 = false;
          __s1 = puVar9;
          puVar3 = puVar4;
          if (bVar12) {
            uVar5 = uVar6 >> 0x10;
            puVar3 = puVar4 + 1;
            uVar6 = *puVar4;
            __s1 = puVar9 + 1;
            bVar11 = *puVar9 == (uVar5 | uVar6 << 0x10);
          }
          if (!bVar11) {
            __s2 = (void *)((int)puVar3 + -6);
            __s1 = (void *)((int)__s1 + -4);
            __n = 4;
            goto LAB_000159a8;
          }
          uVar5 = __n - 0x10;
        } while (0xf < __n);
        __s2 = (void *)((int)puVar3 + -2);
        if (__n == 0) {
          return 0;
        }
      }
    }
    else {
      uVar10 = uVar6 * -8 + 0x20;
      puVar3 = (uint *)((uint)__s2 & 0xfffffffc) + 1;
      uVar5 = *(uint *)((uint)__s2 & 0xfffffffc);
      do {
        __n = __n - 8;
        uVar1 = uVar5 >> uVar6 * 8;
        uVar5 = *puVar3;
        bVar11 = false;
        puVar8 = (uint *)((int)__s1 + 4);
        puVar7 = puVar3 + 1;
        if (*(uint *)__s1 == (uVar1 | uVar5 << (uVar10 & 0xff))) {
          uVar1 = uVar5 >> uVar6 * 8;
          uVar5 = puVar3[1];
          bVar11 = *(uint *)((int)__s1 + 4) == (uVar1 | uVar5 << (uVar10 & 0xff));
          puVar8 = (uint *)((int)__s1 + 8);
          puVar7 = puVar3 + 2;
        }
        puVar3 = puVar7;
        __s1 = puVar8;
        if (!bVar11) {
          __s2 = (void *)((int)puVar3 + (-4 - (uVar10 >> 3)));
          __s1 = (void *)((int)__s1 + -4);
          __n = 4;
          goto LAB_000159a8;
        }
      } while (7 < __n);
      __s2 = (void *)((int)puVar3 - (uVar10 >> 3));
      if (__n == 0) {
        return 0;
      }
    }
  }
LAB_000159a8:
  do {
    iVar2 = (uint)(byte)*(uint *)__s1 - (uint)(byte)*(uint *)__s2;
    if (iVar2 != 0) {
      return iVar2;
    }
    __n = __n - 1;
    __s2 = (uint *)((int)__s2 + 1);
    __s1 = (uint *)((int)__s1 + 1);
  } while (__n != 0);
  return 0;
LAB_0001599c:
  __s1 = (void *)((int)__s1 + -4);
  __s2 = (void *)((int)__s2 + -4);
  __n = 4;
  goto LAB_000159a8;
}


/* ==== __memcmp16 @ 00015b18 size=504 ==== */

int __memcmp16(uint *param_1,uint *param_2,uint param_3)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  uint *puVar5;
  uint *puVar6;
  uint *puVar7;
  uint uVar8;
  uint uVar9;
  bool bVar10;
  bool bVar11;
  
  HintPreloadData(param_1);
  HintPreloadData(param_2);
  if (param_1 == param_2 || param_3 == 0) {
    return 0;
  }
  if ((int)(param_3 - 0xc) < 0) {
    HintPreloadData(param_1 + 8);
    HintPreloadData(param_2 + 8);
    do {
      iVar1 = (uint)(ushort)*param_1 - (uint)(ushort)*param_2;
      if (iVar1 != 0) {
        return iVar1;
      }
      param_3 = param_3 - 1;
      param_2 = (uint *)((int)param_2 + 2);
      param_1 = (uint *)((int)param_1 + 2);
    } while (param_3 != 0);
    return 0;
  }
  puVar2 = param_2;
  puVar5 = param_1;
  if (((uint)param_1 & 2) != 0) {
    puVar5 = (uint *)((int)param_1 + 2);
    puVar2 = (uint *)((int)param_2 + 2);
    param_3 = param_3 - 1;
    iVar1 = (uint)(ushort)*param_1 - (uint)(ushort)*param_2;
    if (iVar1 != 0) {
      return iVar1;
    }
  }
  if ((((uint)puVar5 ^ (uint)puVar2) & 2) == 0) {
    uVar8 = *puVar2;
    param_3 = param_3 - 0x12;
    if (-1 < (int)param_3) {
      do {
        HintPreloadData(puVar5 + 0x10);
        HintPreloadData(puVar2 + 0x10);
        puVar3 = puVar2 + 1;
        uVar9 = *puVar3;
        bVar10 = false;
        puVar6 = puVar5 + 1;
        if (*puVar5 == uVar8) {
          puVar6 = puVar5 + 2;
          puVar3 = puVar2 + 2;
          uVar8 = *puVar3;
          bVar10 = puVar5[1] == uVar9;
        }
        bVar11 = false;
        puVar5 = puVar6;
        if (bVar10) {
          puVar5 = puVar6 + 1;
          puVar3 = puVar3 + 1;
          uVar9 = *puVar3;
          bVar11 = *puVar6 == uVar8;
        }
        bVar10 = false;
        puVar2 = puVar5;
        if (bVar11) {
          puVar2 = puVar5 + 1;
          puVar3 = puVar3 + 1;
          uVar8 = *puVar3;
          bVar10 = *puVar5 == uVar9;
        }
        bVar11 = false;
        puVar5 = puVar2;
        if (bVar10) {
          puVar5 = puVar2 + 1;
          puVar3 = puVar3 + 1;
          uVar9 = *puVar3;
          bVar11 = *puVar2 == uVar8;
        }
        bVar10 = false;
        puVar2 = puVar5;
        if (bVar11) {
          puVar2 = puVar5 + 1;
          puVar3 = puVar3 + 1;
          uVar8 = *puVar3;
          bVar10 = *puVar5 == uVar9;
        }
        bVar11 = false;
        puVar6 = puVar2;
        if (bVar10) {
          puVar6 = puVar2 + 1;
          puVar3 = puVar3 + 1;
          uVar9 = *puVar3;
          bVar11 = *puVar2 == uVar8;
        }
        bVar10 = false;
        puVar2 = puVar3;
        puVar5 = puVar6;
        if (bVar11) {
          puVar5 = puVar6 + 1;
          puVar2 = puVar3 + 1;
          uVar8 = *puVar2;
          bVar10 = *puVar6 == uVar9;
        }
        if (!bVar10) goto LAB_00015c44;
        bVar10 = 0xf < param_3;
        param_3 = param_3 - 0x10;
      } while (bVar10);
    }
    param_3 = param_3 + 0x10;
    puVar3 = puVar2;
    puVar6 = puVar5;
    if (-1 < (int)param_3) {
      do {
        puVar5 = puVar6 + 1;
        puVar2 = puVar3 + 1;
        if (*puVar6 != *puVar3) {
LAB_00015c44:
          iVar1 = (uint)(ushort)puVar5[-1] - (uint)(ushort)puVar2[-1];
          if (iVar1 == 0) {
            iVar1 = (uint)*(ushort *)((int)puVar5 + -2) - (uint)*(ushort *)((int)puVar2 + -2);
          }
          return iVar1;
        }
        bVar10 = 1 < param_3;
        param_3 = param_3 - 2;
        puVar3 = puVar2;
        puVar6 = puVar5;
      } while (bVar10);
    }
    param_3 = param_3 + 2;
    if (param_3 == 0) {
      return 0;
    }
  }
  else {
    puVar3 = (uint *)((uint)puVar2 & 0xfffffffc) + 1;
    uVar8 = *(uint *)((uint)puVar2 & 0xfffffffc);
    do {
      param_3 = param_3 - 8;
      HintPreloadData(puVar5 + 0x10);
      HintPreloadData(puVar3 + 0x10);
      uVar9 = uVar8 >> 0x10;
      uVar8 = *puVar3;
      bVar10 = false;
      puVar2 = puVar5 + 1;
      puVar6 = puVar3 + 1;
      if (*puVar5 == (uVar9 | uVar8 << 0x10)) {
        uVar9 = uVar8 >> 0x10;
        puVar6 = puVar3 + 2;
        uVar8 = puVar3[1];
        puVar2 = puVar5 + 2;
        bVar10 = puVar5[1] == (uVar9 | uVar8 << 0x10);
      }
      bVar11 = false;
      puVar7 = puVar2;
      puVar4 = puVar6;
      if (bVar10) {
        uVar9 = uVar8 >> 0x10;
        puVar4 = puVar6 + 1;
        uVar8 = *puVar6;
        puVar7 = puVar2 + 1;
        bVar11 = *puVar2 == (uVar9 | uVar8 << 0x10);
      }
      bVar10 = false;
      puVar5 = puVar7;
      puVar3 = puVar4;
      if (bVar11) {
        uVar9 = uVar8 >> 0x10;
        puVar3 = puVar4 + 1;
        uVar8 = *puVar4;
        puVar5 = puVar7 + 1;
        bVar10 = *puVar7 == (uVar9 | uVar8 << 0x10);
      }
      if (!bVar10) {
        puVar2 = (uint *)((int)puVar3 + -2);
        goto LAB_00015c44;
      }
    } while (7 < param_3);
    puVar2 = (uint *)((int)puVar3 + -2);
    if (param_3 == 0) {
      return 0;
    }
  }
  do {
    iVar1 = (uint)(ushort)*puVar5 - (uint)(ushort)*puVar2;
    if (iVar1 != 0) {
      return iVar1;
    }
    param_3 = param_3 - 1;
    puVar2 = (uint *)((int)puVar2 + 2);
    puVar5 = (uint *)((int)puVar5 + 2);
  } while (param_3 != 0);
  return 0;
}


/* ==== FUN_00015d10 @ 00015d10 size=38 ==== */

int FUN_00015d10(int param_1,int *param_2)

{
  int iVar1;
  char *pcVar2;
  
  iVar1 = 0;
  pcVar2 = (char *)(param_1 + *param_2);
  while( true ) {
    if (9 < (int)*pcVar2 - 0x30U) break;
    iVar1 = iVar1 * 10 + ((int)*pcVar2 - 0x30U);
    pcVar2 = pcVar2 + 1;
  }
  *param_2 = (int)pcVar2 - param_1;
  return iVar1;
}


/* ==== FUN_00015d36 @ 00015d36 size=242 ==== */

void FUN_00015d36(char *param_1,int param_2,int param_3,uint param_4,char param_5)

{
  int iVar1;
  char cVar2;
  uint extraout_r2;
  undefined4 uVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  uint uVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  longlong lVar12;
  
  if (param_5 == 'i' || param_5 == 'd') {
    uVar4 = 1;
  }
  else {
    uVar4 = (uint)(param_5 == 'o');
  }
  if (param_5 == 'x' || param_5 == 'X') {
    uVar3 = 0x10;
  }
  else if (param_5 == 'o') {
    uVar3 = 8;
  }
  else {
    uVar3 = 10;
  }
  iVar1 = param_2;
  pcVar5 = param_1;
  iVar9 = param_3;
  if ((uVar4 & param_4 >> 0x1f) != 0) {
    iVar1 = param_2 + -1;
    iVar9 = -param_3;
    param_4 = -param_4 - (uint)(param_3 != 0);
    pcVar5 = param_1 + 1;
    *param_1 = '-';
  }
  lVar12 = CONCAT44(param_4,iVar9);
  pcVar6 = pcVar5;
  while( true ) {
    uVar11 = (undefined4)((ulonglong)lVar12 >> 0x20);
    uVar10 = (undefined4)lVar12;
    if (lVar12 == 0) break;
    lVar12 = __aeabi_uldivmod(uVar10,uVar11,uVar3,0,param_1,param_2,param_3);
    pcVar7 = pcVar6;
    if (pcVar6 != pcVar5 + iVar1 + -1) {
      __aeabi_uldivmod(uVar10,uVar11,uVar3,0,lVar12,param_3);
      param_1 = (char *)lVar12;
      if (extraout_r2 < 10) {
        cVar2 = (char)extraout_r2 + '0';
      }
      else {
        if (param_5 == 'X') {
          cVar2 = 'A';
        }
        else {
          cVar2 = 'a';
        }
        cVar2 = cVar2 + (char)extraout_r2 + -10;
      }
      pcVar7 = pcVar6 + 1;
      *pcVar6 = cVar2;
    }
    param_2 = (int)((ulonglong)lVar12 >> 0x20);
    pcVar6 = pcVar7;
  }
  pcVar7 = pcVar6;
  if ((pcVar6 == pcVar5) && (pcVar6 != pcVar5 + iVar1 + -1)) {
    pcVar7 = pcVar6 + 1;
    *pcVar6 = '0';
  }
  *pcVar7 = '\0';
  uVar8 = (int)pcVar7 - (int)pcVar5;
  for (uVar4 = 0; uVar8 = uVar8 - 1, uVar4 < uVar8; uVar4 = uVar4 + 1) {
    cVar2 = pcVar5[uVar4];
    pcVar5[uVar4] = pcVar5[uVar8];
    pcVar5[uVar8] = cVar2;
  }
  return;
}


/* ==== FUN_00015e28 @ 00015e28 size=180 ==== */

void FUN_00015e28(undefined4 param_1,char *param_2,char *param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  pthread_mutex_t *__mutex;
  size_t sVar4;
  ssize_t sVar5;
  int *piVar6;
  undefined4 local_3c;
  iovec local_38;
  char *local_30;
  int local_2c;
  char *local_28;
  int local_24;
  int local_1c;
  
  iVar1 = DAT_00015ee8;
  piVar6 = *(int **)(DAT_00015edc + 0x15e38 + DAT_00015ee0);
  local_1c = *piVar6;
  local_3c = param_1;
  if (*(int *)(DAT_00015ee4 + 0x15e44) == -1) {
    pthread_mutex_lock((pthread_mutex_t *)(DAT_00015ee4 + 0x15e48));
    do {
      iVar2 = open((char *)(iVar1 + 0x15e56),0x2001);
      if (iVar2 != -1) break;
      piVar3 = (int *)__get_errno_ptr();
    } while (*piVar3 == 4);
    __mutex = (pthread_mutex_t *)(DAT_00015eec + 0x15e7e);
    *(int *)(DAT_00015eec + 0x15e7a) = iVar2;
    if (iVar2 == -1) {
      pthread_mutex_unlock(__mutex);
      sVar5 = -1;
      goto LAB_00015ec8;
    }
    pthread_mutex_unlock(__mutex);
  }
  iVar1 = DAT_00015ef0;
  local_38.iov_base = &local_3c;
  local_38.iov_len = 1;
  local_30 = param_2;
  sVar4 = strlen(param_2);
  local_2c = sVar4 + 1;
  local_28 = param_3;
  sVar4 = strlen(param_3);
  local_24 = sVar4 + 1;
  do {
    sVar5 = writev(*(int *)(iVar1 + 0x15ea0),&local_38,3);
    if (sVar5 != -1) break;
    piVar3 = (int *)__get_errno_ptr();
  } while (*piVar3 == 4);
LAB_00015ec8:
  if (local_1c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(sVar5);
  }
  return;
}


/* ==== FUN_00015ef4 @ 00015ef4 size=70 ==== */

void FUN_00015ef4(BufferOutputStream *param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  char acStack_24 [8];
  int local_1c;
  
  piVar1 = *(int **)(DAT_00015f3c + 0x15f02 + DAT_00015f40);
  local_1c = *piVar1;
  memset(acStack_24,param_2,8);
  for (; 0 < param_3; param_3 = param_3 - iVar2) {
    iVar2 = param_3;
    if (7 < param_3) {
      iVar2 = 8;
    }
    BufferOutputStream::Send(param_1,acStack_24,iVar2);
  }
  if (local_1c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_00015f44 @ 00015f44 size=722 ==== */

void FUN_00015f44(BufferOutputStream *param_1,int param_2,uint *param_3)

{
  bool bVar1;
  byte bVar2;
  size_t sVar3;
  undefined1 uVar4;
  byte *pbVar5;
  uint uVar6;
  int *piVar7;
  uint uVar8;
  uint *puVar9;
  int iVar10;
  int iVar11;
  byte *__s;
  byte bVar12;
  bool bVar13;
  undefined8 uVar14;
  int local_60 [2];
  byte local_58 [8];
  byte local_50 [36];
  int local_2c;
  
  piVar7 = *(int **)(DAT_00016220 + 0x15f54 + DAT_00016224);
  local_60[0] = 0;
  local_2c = *piVar7;
  pbVar5 = (byte *)(DAT_00016228 + 0x15f6e);
  while( true ) {
    iVar10 = local_60[0];
    while( true ) {
      local_58[0] = *(byte *)(param_2 + iVar10);
      uVar8 = (uint)local_58[0];
      uVar6 = 1 - uVar8;
      if (1 < uVar8) {
        uVar6 = 0;
      }
      if (uVar8 == 0x25) {
        uVar6 = uVar6 | 1;
      }
      if (uVar6 != 0) break;
      iVar10 = iVar10 + 1;
    }
    if (local_60[0] < iVar10) {
      BufferOutputStream::Send(param_1,(char *)(param_2 + local_60[0]),iVar10 - local_60[0]);
      local_60[0] = iVar10;
    }
    if (local_58[0] == 0) break;
    bVar12 = 0;
    bVar1 = false;
    iVar10 = local_60[0] + 1;
    do {
      while( true ) {
        while( true ) {
          local_60[0] = iVar10;
          local_58[0] = *(byte *)(param_2 + local_60[0]);
          iVar10 = local_60[0] + 1;
          if (local_58[0] == 0) {
            local_58[0] = 0x25;
            local_60[0] = iVar10;
            BufferOutputStream::Send(param_1,(char *)local_58,1);
            goto switchD_0001613c_caseD_3;
          }
          if (local_58[0] != 0x30) break;
          bVar1 = true;
        }
        if (local_58[0] != 0x2d) break;
        bVar12 = 1;
      }
    } while (local_58[0] == 0x2b || local_58[0] == 0x20);
    if ((byte)(local_58[0] - 0x30) < 10) {
      iVar11 = FUN_00015d10(param_2,local_60);
      local_58[0] = *(byte *)(param_2 + local_60[0]);
      local_60[0] = local_60[0] + 1;
    }
    else {
      iVar11 = -1;
      local_60[0] = iVar10;
    }
    if (local_58[0] == 0x2e) {
      FUN_00015d10(param_2,local_60);
      local_58[0] = *(byte *)(param_2 + local_60[0]);
      local_60[0] = local_60[0] + 1;
    }
    if (local_58[0] == 0x6c) {
      if (*(char *)(param_2 + local_60[0]) == 'l') {
        iVar10 = 8;
        local_60[0] = local_60[0] + 1;
      }
      else {
        iVar10 = 4;
      }
LAB_00016090:
      local_58[0] = *(byte *)(param_2 + local_60[0]);
      local_60[0] = local_60[0] + 1;
    }
    else {
      if ((char)local_58[0] < 'm') {
        if (local_58[0] == 0x68) {
          if (*(char *)(param_2 + local_60[0]) == 'h') {
            local_60[0] = local_60[0] + 1;
            iVar10 = 1;
          }
          else {
            iVar10 = 2;
          }
          goto LAB_00016090;
        }
      }
      else if ((local_58[0] == 0x74) || (local_58[0] == 0x7a)) {
        local_58[0] = *(byte *)(param_2 + local_60[0]);
        local_60[0] = local_60[0] + 1;
      }
      iVar10 = 4;
    }
    bVar2 = local_58[0];
    if (local_58[0] == 0x73) {
      __s = (byte *)*param_3;
      param_3 = param_3 + 1;
      if (__s == (byte *)0x0) {
        __s = pbVar5;
      }
    }
    else {
      if (local_58[0] == 99) {
        local_50[0] = (byte)*param_3;
        local_50[1] = 0;
        param_3 = param_3 + 1;
      }
      else {
        if (local_58[0] == 0x70) {
          local_50[0] = 0x30;
          local_50[1] = 0x78;
          FUN_00015d36(local_50 + 2,0x1e,*param_3,0,0x78);
          param_3 = param_3 + 1;
          goto LAB_00016102;
        }
        bVar13 = true;
        if (local_58[0] != 0x69 && local_58[0] != 100) {
          if (((local_58[0] != 0x6f) && (local_58[0] != 0x78)) && (local_58[0] != 0x58)) {
            if (local_58[0] == 0x25) {
              local_50[0] = local_58[0];
              local_50[1] = 0;
            }
            goto LAB_00016102;
          }
          bVar13 = local_58[0] == 0x6f;
        }
        switch(iVar10) {
        case 1:
          uVar6 = (uint)(byte)*param_3;
          break;
        case 2:
          uVar6 = (uint)(ushort)*param_3;
          break;
        default:
          goto switchD_0001613c_caseD_3;
        case 4:
          uVar6 = *param_3;
          break;
        case 8:
          puVar9 = (uint *)((uint)((int)param_3 + 7) & 0xfffffff8);
          param_3 = puVar9 + 2;
          uVar6 = *puVar9;
          uVar8 = puVar9[1];
          goto LAB_00016166;
        }
        uVar8 = 0;
        param_3 = param_3 + 1;
LAB_00016166:
        uVar14 = CONCAT44(uVar8,uVar6);
        if (bVar13) {
          iVar10 = iVar10 * -8 + 0x40;
          uVar14 = __aeabi_llsl(uVar6,uVar8,iVar10);
          uVar14 = __aeabi_lasr((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),iVar10);
        }
        FUN_00015d36(local_50,0x20,(int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)(char)bVar2);
      }
LAB_00016102:
      __s = local_50;
    }
    sVar3 = strlen((char *)__s);
    if ((bool)((int)sVar3 < iVar11 & (bVar12 ^ 1))) {
      if (bVar1) {
        uVar4 = 0x30;
      }
      else {
        uVar4 = 0x20;
      }
      FUN_00015ef4(param_1,uVar4,iVar11 - sVar3);
    }
    BufferOutputStream::Send(param_1,(char *)__s,sVar3);
    if ((bool)((int)sVar3 < iVar11 & bVar12)) {
      FUN_00015ef4(param_1,0,iVar11 - sVar3);
    }
  }
switchD_0001613c_caseD_3:
  if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0001622c @ 0001622c size=70 ==== */

void FUN_0001622c(FdOutputStream *param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  char acStack_24 [8];
  int local_1c;
  
  piVar1 = *(int **)(DAT_00016274 + 0x1623a + DAT_00016278);
  local_1c = *piVar1;
  memset(acStack_24,param_2,8);
  for (; 0 < param_3; param_3 = param_3 - iVar2) {
    iVar2 = param_3;
    if (7 < param_3) {
      iVar2 = 8;
    }
    FdOutputStream::Send(param_1,acStack_24,iVar2);
  }
  if (local_1c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== __libc_format_buffer @ 0001627c size=74 ==== */

void __libc_format_buffer(undefined1 *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined4 *local_20;
  int local_1c;
  undefined4 uStack_4;
  
  local_24 = param_1 + param_2 + -1;
  local_20 = &uStack_4;
  piVar1 = *(int **)(DAT_000162c8 + 0x16294 + DAT_000162cc);
  local_1c = *piVar1;
  *param_1 = 0;
  local_30 = 0;
  local_2c = param_1;
  local_28 = param_1;
  uStack_4 = param_4;
  FUN_00015f44(&local_30,param_3);
  if (local_1c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(local_30);
  }
  return;
}


/* ==== __libc_format_fd @ 000162d0 size=732 ==== */

void __libc_format_fd(undefined4 param_1,int param_2,uint param_3,undefined4 param_4)

{
  bool bVar1;
  byte bVar2;
  size_t sVar3;
  undefined1 uVar4;
  byte *pbVar5;
  uint uVar6;
  int *piVar7;
  uint uVar8;
  uint *puVar9;
  uint *puVar10;
  byte bVar11;
  int iVar12;
  int iVar13;
  byte *__s;
  bool bVar14;
  undefined8 uVar15;
  undefined4 local_70;
  undefined4 local_6c;
  int local_68;
  uint *local_64;
  byte local_60 [8];
  byte local_58 [36];
  int local_34;
  uint local_8;
  undefined4 uStack_4;
  
  uStack_4 = param_4;
  local_8 = param_3;
  piVar7 = *(int **)(DAT_000165b4 + 0x162da + DAT_000165b8);
  puVar10 = &local_8;
  pbVar5 = (byte *)(DAT_000165bc + 0x162ec);
  local_34 = *piVar7;
  local_70 = 0;
  local_68 = 0;
  local_6c = param_1;
  local_64 = puVar10;
  while( true ) {
    iVar12 = local_68;
    while( true ) {
      local_60[0] = *(byte *)(param_2 + iVar12);
      uVar8 = (uint)local_60[0];
      uVar6 = 1 - uVar8;
      if (1 < uVar8) {
        uVar6 = 0;
      }
      if (uVar8 == 0x25) {
        uVar6 = uVar6 | 1;
      }
      if (uVar6 != 0) break;
      iVar12 = iVar12 + 1;
    }
    if (local_68 < iVar12) {
      FdOutputStream::Send
                ((FdOutputStream *)&local_70,(char *)(param_2 + local_68),iVar12 - local_68);
      local_68 = iVar12;
    }
    if (local_60[0] == 0) break;
    bVar11 = 0;
    bVar1 = false;
    iVar12 = local_68 + 1;
    do {
      while( true ) {
        while( true ) {
          local_68 = iVar12;
          local_60[0] = *(byte *)(param_2 + local_68);
          iVar12 = local_68 + 1;
          if (local_60[0] == 0) {
            local_60[0] = 0x25;
            local_68 = iVar12;
            FdOutputStream::Send((FdOutputStream *)&local_70,(char *)local_60,1);
            goto switchD_000164c8_caseD_3;
          }
          if (local_60[0] != 0x30) break;
          bVar1 = true;
        }
        if (local_60[0] != 0x2d) break;
        bVar11 = 1;
      }
    } while (local_60[0] == 0x2b || local_60[0] == 0x20);
    if ((byte)(local_60[0] - 0x30) < 10) {
      iVar13 = FUN_00015d10(param_2,&local_68);
      local_60[0] = *(byte *)(param_2 + local_68);
      local_68 = local_68 + 1;
    }
    else {
      iVar13 = -1;
      local_68 = iVar12;
    }
    if (local_60[0] == 0x2e) {
      FUN_00015d10(param_2,&local_68);
      local_60[0] = *(byte *)(param_2 + local_68);
      local_68 = local_68 + 1;
    }
    if (local_60[0] == 0x6c) {
      if (*(char *)(param_2 + local_68) == 'l') {
        iVar12 = 8;
        local_68 = local_68 + 1;
      }
      else {
        iVar12 = 4;
      }
LAB_00016420:
      local_60[0] = *(byte *)(param_2 + local_68);
      local_68 = local_68 + 1;
    }
    else {
      if ((char)local_60[0] < 'm') {
        if (local_60[0] == 0x68) {
          if (*(char *)(param_2 + local_68) == 'h') {
            local_68 = local_68 + 1;
            iVar12 = 1;
          }
          else {
            iVar12 = 2;
          }
          goto LAB_00016420;
        }
      }
      else if ((local_60[0] == 0x74) || (local_60[0] == 0x7a)) {
        local_60[0] = *(byte *)(param_2 + local_68);
        local_68 = local_68 + 1;
      }
      iVar12 = 4;
    }
    bVar2 = local_60[0];
    if (local_60[0] == 0x73) {
      __s = (byte *)*puVar10;
      puVar10 = puVar10 + 1;
      if (__s == (byte *)0x0) {
        __s = pbVar5;
      }
    }
    else {
      if (local_60[0] == 99) {
        uVar6 = *puVar10;
        puVar10 = puVar10 + 1;
        local_58[0] = (byte)uVar6;
        local_58[1] = 0;
      }
      else {
        if (local_60[0] == 0x70) {
          uVar6 = *puVar10;
          local_58[0] = 0x30;
          local_58[1] = 0x78;
          puVar10 = puVar10 + 1;
          FUN_00015d36(local_58 + 2,0x1e,uVar6,0,0x78);
          goto LAB_0001651e;
        }
        bVar14 = true;
        if (local_60[0] != 0x69 && local_60[0] != 100) {
          if (((local_60[0] != 0x6f) && (local_60[0] != 0x78)) && (local_60[0] != 0x58)) {
            if (local_60[0] == 0x25) {
              local_58[0] = local_60[0];
              local_58[1] = 0;
            }
            goto LAB_0001651e;
          }
          bVar14 = local_60[0] == 0x6f;
        }
        switch(iVar12) {
        case 1:
          uVar6 = (uint)(byte)*puVar10;
          break;
        case 2:
          uVar6 = (uint)(ushort)*puVar10;
          break;
        default:
          goto switchD_000164c8_caseD_3;
        case 4:
          uVar6 = *puVar10;
          break;
        case 8:
          puVar9 = (uint *)((uint)((int)puVar10 + 7) & 0xfffffff8);
          puVar10 = puVar9 + 2;
          uVar6 = *puVar9;
          uVar8 = puVar9[1];
          goto LAB_000164f2;
        }
        uVar8 = 0;
        puVar10 = puVar10 + 1;
LAB_000164f2:
        uVar15 = CONCAT44(uVar8,uVar6);
        if (bVar14) {
          iVar12 = iVar12 * -8 + 0x40;
          uVar15 = __aeabi_llsl(uVar6,uVar8,iVar12);
          uVar15 = __aeabi_lasr((int)uVar15,(int)((ulonglong)uVar15 >> 0x20),iVar12);
        }
        FUN_00015d36(local_58,0x20,(int)uVar15,(int)((ulonglong)uVar15 >> 0x20),(int)(char)bVar2);
      }
LAB_0001651e:
      __s = local_58;
    }
    sVar3 = strlen((char *)__s);
    if ((bool)((int)sVar3 < iVar13 & (bVar11 ^ 1))) {
      if (bVar1) {
        uVar4 = 0x30;
      }
      else {
        uVar4 = 0x20;
      }
      FUN_0001622c(&local_70,uVar4,iVar13 - sVar3);
    }
    FdOutputStream::Send((FdOutputStream *)&local_70,(char *)__s,sVar3);
    if ((bool)((int)sVar3 < iVar13 & bVar11)) {
      FUN_0001622c(&local_70,0,iVar13 - sVar3);
    }
  }
switchD_000164c8_caseD_3:
  if (local_34 != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(local_70);
  }
  return;
}


/* ==== __libc_format_log_va_list @ 000165c0 size=90 ==== */

void __libc_format_log_va_list
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  undefined4 local_430;
  undefined1 *local_42c;
  undefined1 *local_428;
  undefined1 *local_424;
  undefined1 local_420 [1023];
  undefined1 auStack_21 [5];
  int local_1c;
  
  piVar1 = *(int **)(DAT_0001661c + 0x165d4 + DAT_00016620);
  local_424 = auStack_21;
  local_1c = *piVar1;
  local_430 = 0;
  local_420[0] = 0;
  local_42c = local_420;
  local_428 = local_420;
  FUN_00015f44(&local_430,param_3,param_4);
  FUN_00015e28(param_1,param_2,local_420);
  if (local_1c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== __libc_format_log @ 00016624 size=48 ==== */

void __libc_format_log(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  int iVar2;
  undefined4 uStack_4;
  
  piVar1 = *(int **)(DAT_00016654 + 0x16636 + DAT_00016658);
  iVar2 = *piVar1;
  uStack_4 = param_4;
  __libc_format_log_va_list(param_1,param_2,param_3,&uStack_4,&uStack_4,iVar2,param_3);
  if (iVar2 != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== __libc_android_log_event_int @ 0001665c size=152 ==== */

void __libc_android_log_event_int(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  ssize_t sVar4;
  int *piVar5;
  undefined4 local_44;
  undefined4 local_40 [2];
  undefined1 local_38 [8];
  iovec local_30;
  undefined1 *local_28;
  undefined4 local_24;
  undefined4 *local_20;
  undefined4 local_1c;
  int local_14;
  
  iVar1 = DAT_00016700;
  piVar5 = *(int **)(DAT_000166f4 + 0x16668 + DAT_000166f8);
  local_28 = local_38;
  local_14 = *piVar5;
  local_24 = 1;
  local_38[0] = 0;
  local_30.iov_base = local_40;
  local_20 = &local_44;
  local_30.iov_len = 4;
  local_1c = 4;
  local_44 = param_2;
  local_40[0] = param_1;
  iVar2 = DAT_00016708;
  if (*(int *)(DAT_000166fc + 0x16686) == -1) {
    pthread_mutex_lock((pthread_mutex_t *)(DAT_000166fc + 0x1667e));
    do {
      iVar2 = open((char *)(iVar1 + 0x166a4),0x2001);
      if (iVar2 != -1) break;
      piVar3 = (int *)__get_errno_ptr();
    } while (*piVar3 == 4);
    iVar1 = DAT_00016704;
    *(int *)(DAT_00016704 + 0x166ce) = iVar2;
    pthread_mutex_unlock((pthread_mutex_t *)(iVar1 + 0x166c6));
    iVar2 = DAT_00016708;
  }
  do {
    sVar4 = writev(*(int *)(iVar2 + 0x166da),&local_30,3);
    if (sVar4 != -1) break;
    piVar3 = (int *)__get_errno_ptr();
  } while (*piVar3 == 4);
  if (local_14 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== __libc_android_log_event_uid @ 0001670c size=22 ==== */

void __libc_android_log_event_uid(undefined4 param_1)

{
  __uid_t _Var1;
  
  _Var1 = getuid();
                    /* WARNING: Could not recover jumptable at 0x00015104. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR___libc_android_log_event_int_00025210)(param_1,_Var1);
  return;
}


/* ==== __libc_set_abort_message @ 00016720 size=108 ==== */

void __libc_set_abort_message(char *param_1)

{
  int iVar1;
  size_t sVar2;
  size_t *psVar3;
  size_t *__addr;
  int *piVar4;
  
  sVar2 = strlen(param_1);
  iVar1 = DAT_00016790;
  psVar3 = mmap((void *)0x0,sVar2 + 5,0x300,DAT_0001678c,-1,0);
  if ((psVar3 == (size_t *)0xffffffff) ||
     (piVar4 = *(int **)(iVar1 + 0x16748 + DAT_00016794), *piVar4 == 0)) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)(DAT_00016798 + 0x16768));
  __addr = *(size_t **)*piVar4;
  if (__addr != (size_t *)0x0) {
    munmap(__addr,*__addr);
  }
  *psVar3 = sVar2 + 5;
  strcpy((char *)(psVar3 + 1),param_1);
  iVar1 = DAT_0001679c;
  *(size_t **)*piVar4 = psVar3;
  (*(code *)PTR_pthread_mutex_unlock_00025280)((int)&DAT_0001678c + iVar1);
  return;
}


/* ==== __libc_fatal @ 000167a0 size=82 ==== */

void __libc_fatal(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_438;
  undefined1 *local_434;
  undefined1 *local_430;
  undefined1 *local_42c;
  undefined4 *local_424;
  undefined1 local_420 [1023];
  undefined1 auStack_21 [5];
  undefined4 local_1c;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  local_424 = &uStack_c;
  local_42c = auStack_21;
  local_1c = **(undefined4 **)(DAT_000167f4 + 0x167aa + DAT_000167f8);
  local_438 = 0;
  local_420[0] = 0;
  local_434 = local_420;
  local_430 = local_420;
  uStack_c = param_2;
  uStack_8 = param_3;
  uStack_4 = param_4;
  FUN_00015f44(&local_438,param_1);
  FUN_00015e28(7,DAT_000167fc + 0x167e6,local_420);
  __libc_set_abort_message(local_420);
                    /* WARNING: Subroutine does not return */
  abort();
}


/* ==== __fortify_chk_fail @ 00016800 size=28 ==== */

void __fortify_chk_fail(undefined4 param_1,int param_2)

{
  if (param_2 != 0) {
    __libc_android_log_event_uid(param_2);
  }
                    /* WARNING: Could not recover jumptable at 0x00014f8c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR___libc_fatal_0002519c)(DAT_0001681c + 0x16814,param_1);
  return;
}


/* ==== Send @ 00016820 size=78 ==== */

/* BufferOutputStream::Send(char const*, int) */

void __thiscall BufferOutputStream::Send(BufferOutputStream *this,char *param_1,int param_2)

{
  int iVar1;
  size_t __n;
  
  if (param_2 < 0) {
    param_2 = strlen(param_1);
  }
  while( true ) {
    if (param_2 < 1) {
      return;
    }
    __n = *(int *)(this + 0xc) - (int)*(void **)(this + 8);
    if (__n == 0) break;
    if (param_2 < (int)__n) {
      __n = param_2;
    }
    param_2 = param_2 - __n;
    memcpy(*(void **)(this + 8),param_1,__n);
    iVar1 = *(int *)(this + 8);
    *(size_t *)(this + 8) = iVar1 + __n;
    *(undefined1 *)(iVar1 + __n) = 0;
    *(size_t *)this = *(int *)this + __n;
  }
  return;
}


/* ==== Send @ 0001686e size=64 ==== */

/* FdOutputStream::Send(char const*, int) */

void __thiscall FdOutputStream::Send(FdOutputStream *this,char *param_1,int param_2)

{
  ssize_t sVar1;
  int *piVar2;
  
  if (param_2 < 0) {
    param_2 = strlen(param_1);
  }
  do {
    if (param_2 < 1) {
      return;
    }
    while (sVar1 = write(*(int *)(this + 4),param_1,param_2), sVar1 == -1) {
      piVar2 = (int *)__get_errno_ptr();
      if (*piVar2 != 4) {
        return;
      }
    }
    param_1 = param_1 + sVar1;
    param_2 = param_2 - sVar1;
    *(int *)this = *(int *)this + sVar1;
  } while( true );
}


/* ==== FUN_000168b0 @ 000168b0 size=42 ==== */

void FUN_000168b0(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_000168e4;
  iVar2 = DAT_000168dc + 0x168c0;
  __libc_format_log(5,DAT_000168e0 + 0x168c6,iVar2,param_1);
  (*(code *)PTR_fprintf_000251dc)(*(undefined4 *)(iVar1 + 0x168ce + DAT_000168e8),iVar2,param_1);
  return;
}


/* ==== FUN_00016904 @ 00016904 size=90 ==== */

void * FUN_00016904(void)

{
  void *pvVar1;
  void *__pointer;
  int iVar2;
  undefined4 *puVar3;
  pthread_key_t *ppVar4;
  
  ppVar4 = (pthread_key_t *)(DAT_00016968 + 0x16914);
  pthread_once((pthread_once_t *)(DAT_00016960 + 0x16910),(__init_routine *)(DAT_00016964 + 0x16912)
              );
  pvVar1 = pthread_getspecific(*ppVar4);
  __pointer = pvVar1;
  if (pvVar1 == (void *)0x0) {
    __pointer = calloc(1,0xbc);
    if (__pointer == (void *)0x0) {
      puVar3 = (undefined4 *)__get_errno_ptr();
      *puVar3 = 0xc;
    }
    else {
      *(int *)((int)__pointer + 0x30) = (int)__pointer + 0x34;
      iVar2 = pthread_setspecific(*ppVar4,__pointer);
      if (iVar2 != 0) {
        free(__pointer);
        puVar3 = (undefined4 *)__get_errno_ptr();
        *puVar3 = 0xc;
        __pointer = pvVar1;
      }
    }
  }
  return __pointer;
}


/* ==== FUN_0001696c @ 0001696c size=272 ==== */

void FUN_0001696c(char *param_1)

{
  char cVar1;
  ushort uVar2;
  char *pcVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  size_t sVar7;
  undefined4 *puVar8;
  int *piVar9;
  uint uVar10;
  int *piVar11;
  uint uVar12;
  char *__s1;
  char *local_28;
  int local_24;
  
  piVar11 = *(int **)(DAT_00016a84 + 0x16978 + DAT_00016a88);
  local_24 = *piVar11;
  local_28 = param_1;
  if (*param_1 == 'u') {
    piVar9 = *(int **)(DAT_00016a84 + 0x16978 + DAT_00016a8c);
    if ((int)((uint)*(ushort *)(*piVar9 + param_1[1] * 2) << 0x1a) < 0) {
      uVar4 = _Stoul(param_1 + 1,&local_28,10);
      if (*local_28 == '_') {
        cVar1 = local_28[1];
        if (cVar1 != '\0') {
          if (cVar1 == 'a') {
            uVar2 = *(ushort *)(*piVar9 + local_28[2] * 2);
            uVar10 = uVar2 & 0x20;
            if ((uVar2 & 0x20) == 0) goto LAB_00016a04;
            iVar5 = _Stoul(local_28 + 2,&local_28,10);
            uVar12 = iVar5 + 10000;
          }
          else {
            if (cVar1 == 'i') {
              uVar2 = *(ushort *)(*piVar9 + local_28[2] * 2);
              uVar10 = uVar2 & 0x20;
              if ((uVar2 & 0x20) != 0) {
                iVar5 = _Stoul(local_28 + 2,&local_28,10);
                uVar12 = iVar5 + 99000;
                goto LAB_00016a3a;
              }
            }
            else {
              uVar10 = 0;
            }
LAB_00016a04:
            iVar5 = DAT_00016a90 + 0x16a0e;
            uVar12 = uVar10;
            do {
              pcVar3 = local_28;
              __s1 = *(char **)(uVar10 + iVar5);
              iVar6 = strcmp(__s1,local_28 + 1);
              if (iVar6 == 0) {
                uVar12 = *(uint *)(iVar5 + uVar10 + 4);
                sVar7 = strlen(__s1);
                local_28 = pcVar3 + sVar7 + 1;
              }
              uVar10 = uVar10 + 8;
            } while (uVar10 != 0x178);
          }
LAB_00016a3a:
          if (*local_28 == '\0') {
            if ((uVar4 < 0x3e9) && (uVar12 <= DAT_00016a7c)) {
              iVar5 = DAT_00016a80 * uVar4 + uVar12;
            }
            else {
              puVar8 = (undefined4 *)__get_errno_ptr();
              *puVar8 = 2;
              iVar5 = 0;
            }
            goto LAB_00016a6a;
          }
        }
      }
    }
  }
  puVar8 = (undefined4 *)__get_errno_ptr();
  iVar5 = 0;
  *puVar8 = 2;
LAB_00016a6a:
  if (local_24 != *piVar11) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar5);
  }
  return;
}


/* ==== FUN_00016a94 @ 00016a94 size=148 ==== */

void FUN_00016a94(int param_1,int param_2,char *param_3)

{
  int iVar1;
  char *__format;
  
  if (DAT_00016b28 < param_1) {
    param_1 = param_1 + -99000;
    __format = (char *)(DAT_00016b2c + 0x16ab4);
  }
  else {
    if (param_2 == 0 && 49999 < param_1) {
      (*(code *)PTR_snprintf_0002506c)
                (param_3,0x20,(char *)(DAT_00016b30 + 0x16adc),param_1 - 50000);
      return;
    }
    if (param_1 < 10000) {
      iVar1 = 0;
      while (*(int *)(DAT_00016b34 + 0x16af2 + iVar1 * 8 + 4) != param_1) {
        iVar1 = iVar1 + 1;
        if (iVar1 == 0x2f) {
          return;
        }
      }
      param_1 = *(int *)(DAT_00016b34 + 0x16af2 + iVar1 * 8);
      __format = (char *)(DAT_00016b38 + 0x16b08);
    }
    else {
      param_1 = param_1 + -10000;
      __format = (char *)(DAT_00016b3c + 0x16b20);
    }
  }
  snprintf(param_3,0x20,__format,param_2,param_1,param_2,param_3);
  return;
}


/* ==== getpwuid @ 00016c18 size=218 ==== */

passwd * getpwuid(__uid_t __uid)

{
  undefined4 uVar1;
  passwd *ppVar2;
  int extraout_r1;
  char *__format;
  undefined4 in_r3;
  int iVar3;
  __gid_t _Var4;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  undefined4 *puVar5;
  undefined4 unaff_r6;
  undefined4 unaff_r7;
  
  ppVar2 = (passwd *)FUN_00016904();
  if (ppVar2 != (passwd *)0x0) {
    iVar3 = 0;
    while (puVar5 = (undefined4 *)(DAT_00016c7c + 0x16c2e + iVar3 * 8), puVar5[1] != __uid) {
      iVar3 = iVar3 + 1;
      if (iVar3 == 0x2f) {
        if ((int)__uid < 10000) {
          puVar5 = (undefined4 *)__get_errno_ptr();
          ppVar2 = (passwd *)0x0;
          *puVar5 = 2;
        }
        else {
          __aeabi_idivmod(__uid,DAT_00016bb8,DAT_00016c7c + 0x16c2e,in_r3,unaff_r4,unaff_r5,unaff_r6
                          ,unaff_r7);
          uVar1 = __aeabi_idiv(__uid,DAT_00016bb8);
          FUN_00016a94(extraout_r1,uVar1,&ppVar2[2].pw_passwd);
          if (extraout_r1 < 10000) {
            __format = (char *)(DAT_00016bbc + 0x16b8a);
          }
          else {
            __format = (char *)(DAT_00016bc0 + 0x16b90);
          }
          snprintf((char *)&ppVar2[4].pw_gid,0x20,__format);
          snprintf((char *)&ppVar2[5].pw_gecos,0x20,(char *)(DAT_00016bc4 + 0x16ba0));
          ppVar2->pw_name = (char *)&ppVar2[2].pw_passwd;
          ppVar2[1].pw_passwd = (char *)&ppVar2[5].pw_gecos;
          ppVar2[1].pw_name = (char *)&ppVar2[4].pw_gid;
          ppVar2->pw_uid = __uid;
          ppVar2->pw_gid = __uid;
        }
        return ppVar2;
      }
    }
    snprintf((char *)&ppVar2[4].pw_gid,0x20,(char *)(DAT_00016c80 + 0x16c48));
    snprintf((char *)&ppVar2[5].pw_gecos,0x20,(char *)(DAT_00016c84 + 0x16c54));
    ppVar2->pw_name = (char *)*puVar5;
    ppVar2->pw_uid = puVar5[1];
    _Var4 = puVar5[1];
    ppVar2[1].pw_name = (char *)&ppVar2[4].pw_gid;
    ppVar2[1].pw_passwd = (char *)&ppVar2[5].pw_gecos;
    ppVar2->pw_gid = _Var4;
  }
  return ppVar2;
}


/* ==== getpwnam @ 00016c88 size=124 ==== */

passwd * getpwnam(char *__name)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  passwd *ppVar3;
  int iVar4;
  __uid_t _Var5;
  int extraout_r1;
  char *__format;
  __gid_t _Var6;
  int iVar7;
  int iVar8;
  
  ppVar3 = (passwd *)FUN_00016904();
  if (ppVar3 != (passwd *)0x0) {
    iVar8 = 0;
    iVar7 = DAT_00016d04 + 0x16ca0;
    while( true ) {
      iVar4 = strcmp(*(char **)(iVar7 + iVar8 * 8),__name);
      if (iVar4 == 0) break;
      iVar8 = iVar8 + 1;
      if (iVar8 == 0x2f) {
        _Var5 = FUN_0001696c(__name);
        if ((int)_Var5 < 10000) {
          puVar1 = (undefined4 *)__get_errno_ptr();
          ppVar3 = (passwd *)0x0;
          *puVar1 = 2;
        }
        else {
          __aeabi_idivmod(_Var5,DAT_00016bb8);
          uVar2 = __aeabi_idiv(_Var5,DAT_00016bb8);
          FUN_00016a94(extraout_r1,uVar2,&ppVar3[2].pw_passwd);
          if (extraout_r1 < 10000) {
            __format = (char *)(DAT_00016bbc + 0x16b8a);
          }
          else {
            __format = (char *)(DAT_00016bc0 + 0x16b90);
          }
          snprintf((char *)&ppVar3[4].pw_gid,0x20,__format);
          snprintf((char *)&ppVar3[5].pw_gecos,0x20,(char *)(DAT_00016bc4 + 0x16ba0));
          ppVar3->pw_name = (char *)&ppVar3[2].pw_passwd;
          ppVar3[1].pw_passwd = (char *)&ppVar3[5].pw_gecos;
          ppVar3[1].pw_name = (char *)&ppVar3[4].pw_gid;
          ppVar3->pw_uid = _Var5;
          ppVar3->pw_gid = _Var5;
        }
        return ppVar3;
      }
    }
    iVar4 = iVar7 + iVar8 * 8;
    snprintf((char *)&ppVar3[4].pw_gid,0x20,(char *)(DAT_00016d08 + 0x16cc4));
    snprintf((char *)&ppVar3[5].pw_gecos,0x20,(char *)(DAT_00016d0c + 0x16cd0));
    ppVar3->pw_name = *(char **)(iVar7 + iVar8 * 8);
    ppVar3->pw_uid = *(__uid_t *)(iVar4 + 4);
    _Var6 = *(__gid_t *)(iVar4 + 4);
    ppVar3[1].pw_name = (char *)&ppVar3[4].pw_gid;
    ppVar3[1].pw_passwd = (char *)&ppVar3[5].pw_gecos;
    ppVar3->pw_gid = _Var6;
  }
  return ppVar3;
}


/* ==== FUN_00016d10 @ 00016d10 size=182 ==== */

int FUN_00016d10(int param_1,char *param_2,__uid_t param_3,undefined4 *param_4,char *param_5,
                uint param_6,int *param_7)

{
  int *piVar1;
  passwd *ppVar2;
  int iVar3;
  size_t sVar4;
  size_t sVar5;
  int iVar6;
  int iVar7;
  char *__s;
  
  piVar1 = (int *)__get_errno_ptr();
  iVar6 = *piVar1;
  *param_7 = 0;
  if (param_1 == 0) {
    ppVar2 = getpwuid(param_3);
  }
  else {
    ppVar2 = getpwnam(param_2);
  }
  if (ppVar2 == (passwd *)0x0) {
    iVar3 = *piVar1;
    if (iVar3 == 2) {
      iVar3 = 0;
    }
  }
  else {
    *param_4 = param_5;
    sVar4 = strlen(ppVar2->pw_name);
    param_4[7] = param_5 + sVar4 + 1;
    sVar5 = strlen(ppVar2[1].pw_name);
    iVar7 = sVar5 + 1 + sVar4 + 1;
    param_4[8] = param_5 + iVar7;
    __s = ppVar2[1].pw_passwd;
    sVar4 = strlen(__s);
    iVar3 = 0x22;
    if (sVar4 + 1 + iVar7 <= param_6) {
      snprintf(param_5,param_6,(char *)(DAT_00016dc8 + 0x16da2),ppVar2->pw_name,'\0',
               ppVar2[1].pw_name,'\0',__s);
      param_4[1] = 0;
      iVar3 = 0;
      param_4[3] = ppVar2->pw_gid;
      param_4[2] = ppVar2->pw_uid;
      *param_7 = (int)param_4;
    }
  }
  *piVar1 = iVar6;
  return iVar3;
}


/* ==== getpwuid_r @ 00016dcc size=32 ==== */

int getpwuid_r(__uid_t __uid,passwd *__resultbuf,char *__buffer,size_t __buflen,passwd **__result)

{
  int iVar1;
  
  iVar1 = FUN_00016d10(0,0,__uid,__resultbuf,__buffer,__buflen,__result);
  return iVar1;
}


/* ==== getpwnam_r @ 00016dec size=34 ==== */

int getpwnam_r(char *__name,passwd *__resultbuf,char *__buffer,size_t __buflen,passwd **__result)

{
  int iVar1;
  
  iVar1 = FUN_00016d10(1,__name,0xffffffff,__resultbuf,__buffer,__buflen,__result);
  return iVar1;
}


/* ==== getgrouplist @ 00016e0e size=22 ==== */

int getgrouplist(char *__user,__gid_t __group,__gid_t *__groups,int *__ngroups)

{
  int iVar1;
  
  iVar1 = 1;
  if (*__ngroups < 1) {
    *__ngroups = 1;
    iVar1 = -1;
  }
  else {
    *__groups = __group;
    *__ngroups = 1;
  }
  return iVar1;
}


/* ==== getlogin @ 00016e24 size=16 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

char * getlogin(void)

{
  __uid_t __uid;
  passwd *ppVar1;
  char *pcVar2;
  
  __uid = getuid();
  ppVar1 = getpwuid(__uid);
  pcVar2 = (char *)0x0;
  if (ppVar1 != (passwd *)0x0) {
    pcVar2 = ppVar1->pw_name;
  }
  return pcVar2;
}


/* ==== getgrgid @ 00016e34 size=146 ==== */

group * getgrgid(__gid_t __gid)

{
  int iVar1;
  undefined4 extraout_r1;
  undefined4 *puVar2;
  undefined4 in_r3;
  int iVar3;
  undefined4 uVar4;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  
  iVar1 = FUN_00016904();
  if (iVar1 == 0) {
    return (group *)0x0;
  }
  iVar3 = 0;
  do {
    puVar2 = (undefined4 *)(DAT_00016e7c + 0x16e4a + iVar3 * 8);
    if (puVar2[1] == __gid) {
      uVar4 = *puVar2;
      *(undefined4 *)(iVar1 + 0x24) = uVar4;
      *(undefined4 *)(iVar1 + 0x2c) = puVar2[1];
      **(undefined4 **)(iVar1 + 0x30) = uVar4;
      *(undefined4 *)(*(int *)(iVar1 + 0x30) + 4) = 0;
      return (group *)(iVar1 + 0x24);
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 != 0x2f);
  if ((int)__gid < 10000) {
    puVar2 = (undefined4 *)__get_errno_ptr();
    *puVar2 = 2;
    return (group *)0x0;
  }
  iVar3 = iVar1 + 0x5c;
  __aeabi_idivmod(__gid,DAT_00016c14,puVar2,9999,in_r3,unaff_r4,unaff_r5);
  uVar4 = __aeabi_idiv(__gid,DAT_00016c14);
  FUN_00016a94(extraout_r1,uVar4,iVar3);
  *(int *)(iVar1 + 0x24) = iVar3;
  *(__gid_t *)(iVar1 + 0x2c) = __gid;
  **(int **)(iVar1 + 0x30) = iVar3;
  *(undefined4 *)(*(int *)(iVar1 + 0x30) + 4) = 0;
  return (group *)(iVar1 + 0x24);
}


/* ==== getgrnam @ 00016e80 size=94 ==== */

group * getgrnam(char *__name)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 extraout_r1;
  undefined4 uVar4;
  group *pgVar5;
  int iVar6;
  int iVar7;
  
  iVar2 = FUN_00016904();
  if (iVar2 == 0) {
    pgVar5 = (group *)0x0;
  }
  else {
    iVar6 = 0;
    iVar7 = DAT_00016ee0 + 0x16e98;
    while( true ) {
      iVar3 = strcmp(*(char **)(iVar7 + iVar6 * 8),__name);
      if (iVar3 == 0) break;
      iVar6 = iVar6 + 1;
      if (iVar6 == 0x2f) {
        iVar6 = FUN_0001696c(__name);
        if (iVar6 < 10000) {
          puVar1 = (undefined4 *)__get_errno_ptr();
          *puVar1 = 2;
          return (group *)0x0;
        }
        iVar7 = iVar2 + 0x5c;
        __aeabi_idivmod(iVar6,DAT_00016c14);
        uVar4 = __aeabi_idiv(iVar6,DAT_00016c14);
        FUN_00016a94(extraout_r1,uVar4,iVar7);
        *(int *)(iVar2 + 0x24) = iVar7;
        *(int *)(iVar2 + 0x2c) = iVar6;
        **(int **)(iVar2 + 0x30) = iVar7;
        *(undefined4 *)(*(int *)(iVar2 + 0x30) + 4) = 0;
        return (group *)(iVar2 + 0x24);
      }
    }
    uVar4 = *(undefined4 *)(iVar7 + iVar6 * 8);
    pgVar5 = (group *)(iVar2 + 0x24);
    *(undefined4 *)(iVar2 + 0x24) = uVar4;
    *(undefined4 *)(iVar2 + 0x2c) = *(undefined4 *)(iVar7 + iVar6 * 8 + 4);
    **(undefined4 **)(iVar2 + 0x30) = uVar4;
    *(undefined4 *)(*(int *)(iVar2 + 0x30) + 4) = 0;
  }
  return pgVar5;
}


/* ==== getnetbyname @ 00016ee4 size=4 ==== */

netent * getnetbyname(char *__name)

{
  return (netent *)0x0;
}


/* ==== getnetbyaddr @ 00016ee8 size=4 ==== */

netent * getnetbyaddr(uint32_t __net,int __type)

{
  return (netent *)0x0;
}


/* ==== getprotobyname @ 00016eec size=4 ==== */

protoent * getprotobyname(char *__name)

{
  return (protoent *)0x0;
}


/* ==== getprotobynumber @ 00016ef0 size=4 ==== */

protoent * getprotobynumber(int __proto)

{
  return (protoent *)0x0;
}


/* ==== endpwent @ 00016ef4 size=6 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void endpwent(void)

{
  FUN_000168b0(&UNK_00016efa + DAT_00016efc);
  return;
}


/* ==== getmntent @ 00016f00 size=16 ==== */

undefined4 getmntent(void)

{
  FUN_000168b0(DAT_00016f10 + 0x16f18);
  return 0;
}


/* ==== ttyname @ 00016f14 size=16 ==== */

char * ttyname(int __fd)

{
  FUN_000168b0(DAT_00016f24 + 0x16f4c);
  return (char *)0x0;
}


/* ==== ttyname_r @ 00016f28 size=18 ==== */

int ttyname_r(int __fd,char *__buf,size_t __buflen)

{
  FUN_000168b0(DAT_00016f3c + 0x16f78);
  return -0x22;
}


/* ==== getusershell @ 00016f40 size=16 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* getusershell() */

undefined4 getusershell(void)

{
  FUN_000168b0(DAT_00016f50 + 0x16fb8);
  return 0;
}


/* ==== setusershell @ 00016f54 size=8 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* setusershell() */

void setusershell(void)

{
  FUN_000168b0(DAT_00016f5c + 0x16fe2);
  return;
}


/* ==== endusershell @ 00016f60 size=8 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* endusershell() */

void endusershell(void)

{
  FUN_000168b0(DAT_00016f68 + 0x17006);
  return;
}


/* ==== memmem @ 00016f6c size=152 ==== */

void * memmem(void *__haystack,size_t __haystacklen,void *__needle,size_t __needlelen)

{
  char cVar1;
  char cVar2;
  void *pvVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  uint uVar7;
  int iVar8;
  
  if (__needlelen != 0 && __needlelen <= __haystacklen) {
    if (__haystacklen == 0) {
      return (void *)0x0;
    }
    if (__needlelen < 2) {
      pvVar3 = (void *)(*(code *)PTR_memchr_000252e8)
                                 (__haystack,*(undefined1 *)__needle,__haystacklen);
      return pvVar3;
    }
    cVar2 = *(char *)__needle;
    cVar1 = *(char *)((int)__needle + 1);
    if (cVar2 == cVar1) {
      iVar5 = 2;
      iVar8 = 1;
    }
    else {
      iVar5 = 1;
      iVar8 = 2;
    }
    uVar7 = 0;
    while (uVar7 <= __haystacklen - __needlelen) {
      pcVar6 = (char *)((int)__haystack + uVar7);
      if (pcVar6[1] == cVar1) {
        iVar4 = memcmp((void *)((int)__needle + 2),(void *)((int)__haystack + uVar7 + 2),
                       __needlelen - 2);
        if ((iVar4 == 0) && (*pcVar6 == cVar2)) {
          return pcVar6;
        }
        uVar7 = uVar7 + iVar8;
      }
      else {
        uVar7 = uVar7 + iVar5;
      }
    }
  }
  return (void *)0x0;
}


/* ==== __system_properties_init @ 00017004 size=288 ==== */

void __system_properties_init(void)

{
  bool bVar1;
  int __fd;
  int *piVar2;
  char *pcVar3;
  int iVar4;
  void *pvVar5;
  size_t __len;
  int *piVar6;
  int *piVar7;
  int iVar8;
  undefined4 uVar9;
  undefined1 auStack_70 [8];
  size_t local_68;
  __uid_t local_58;
  __gid_t local_54;
  uint local_44;
  int local_24;
  
  iVar8 = DAT_0001712c + 0x17012;
  piVar6 = *(int **)(iVar8 + DAT_00017130);
  local_24 = *piVar6;
  piVar7 = *(int **)(iVar8 + DAT_00017138);
  if (*piVar7 != DAT_00017134 + 0x17018) {
    uVar9 = 0;
    goto LAB_0001710e;
  }
  __fd = open((char *)(DAT_0001713c + 0x17032),0x1000);
  if (__fd < 0) {
    piVar2 = (int *)__get_errno_ptr();
    if (((*piVar2 != 2) ||
        (pcVar3 = getenv((char *)(DAT_00017140 + 0x1704a)), pcVar3 == (char *)0x0)) ||
       (__fd = atoi(pcVar3), __fd < 0)) {
      uVar9 = 0xffffffff;
      goto LAB_0001710e;
    }
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  iVar4 = fstat(__fd,(stat *)auStack_70);
  if (((iVar4 < 0) || (local_58 != 0)) || ((local_54 != 0 || ((local_44 & 0x12) != 0)))) {
LAB_000170f8:
    uVar9 = 0xffffffff;
  }
  else {
    pvVar5 = mmap((void *)0x0,local_68,0x100,1,__fd,0);
    if (pvVar5 != (void *)0xffffffff) {
      if ((*(int *)((int)pvVar5 + 8) == DAT_00017124) &&
         (*(int *)((int)pvVar5 + 0xc) == DAT_00017128)) {
        *piVar7 = (int)pvVar5;
        pcVar3 = getenv((char *)(DAT_00017144 + 0x170bc));
        if (pcVar3 != (char *)0x0) {
          __fd = atoi(pcVar3);
          pcVar3 = strchr(pcVar3,0x2c);
          if (pcVar3 != (char *)0x0) {
            __len = atoi(pcVar3 + 1);
            pvVar5 = mmap((void *)0x0,__len,0x300,1,__fd,0);
            if (pvVar5 != (void *)0xffffffff) {
              uVar9 = 0;
              **(undefined4 **)(iVar8 + DAT_00017148) = pvVar5;
              goto LAB_000170fc;
            }
          }
        }
      }
      else {
        munmap(pvVar5,local_68);
      }
      goto LAB_000170f8;
    }
    uVar9 = 0xffffffff;
  }
LAB_000170fc:
  if (bVar1) {
    close(__fd);
  }
LAB_0001710e:
  if (local_24 != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar9);
  }
  return;
}


/* ==== __system_property_find_nth @ 0001714c size=34 ==== */

int __system_property_find_nth(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)**(undefined4 **)(DAT_00017170 + 0x17154 + DAT_00017174);
  if (param_1 < *puVar1) {
    return (int)puVar1 + (puVar1[param_1 + 8] & 0xffffff);
  }
  return 0;
}


/* ==== __system_property_find @ 00017178 size=74 ==== */

void * __system_property_find(char *param_1)

{
  size_t __n;
  int iVar1;
  int iVar2;
  uint *puVar3;
  void *__s2;
  int *piVar4;
  
  piVar4 = (int *)**(undefined4 **)(DAT_000171c4 + 0x17186 + DAT_000171c8);
  __n = strlen(param_1);
  iVar2 = *piVar4;
  puVar3 = (uint *)(piVar4 + 8);
  do {
    if (iVar2 == 0) {
      return (void *)0x0;
    }
    if (__n == *puVar3 >> 0x18) {
      __s2 = (void *)((*puVar3 & 0xffffff) + (int)piVar4);
      iVar1 = memcmp(param_1,__s2,__n);
      if (iVar1 == 0) {
        return __s2;
      }
    }
    iVar2 = iVar2 + -1;
    puVar3 = puVar3 + 1;
  } while( true );
}


/* ==== __system_property_read @ 000171cc size=66 ==== */

uint __system_property_read(char *param_1,char *param_2,void *param_3)

{
  uint uVar1;
  pthread_mutex_t *__mutex;
  
  __mutex = (pthread_mutex_t *)**(undefined4 **)(DAT_00017210 + 0x171dc + DAT_00017214);
  pthread_mutex_lock(__mutex);
  uVar1 = *(uint *)(param_1 + 0x20);
  memcpy(param_3,param_1 + 0x24,(uVar1 >> 0x18) + 1);
  if (param_2 != (char *)0x0) {
    strcpy(param_2,param_1);
  }
  pthread_mutex_unlock(__mutex);
  return uVar1 >> 0x18;
}


/* ==== __system_property_get @ 00017218 size=28 ==== */

void __system_property_get(undefined4 param_1,undefined1 *param_2)

{
  int iVar1;
  
  iVar1 = __system_property_find();
  if (iVar1 == 0) {
    *param_2 = 0;
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x0001507c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR___system_property_read_000251e4)(iVar1,0,param_2);
  return;
}


/* ==== __system_property_set @ 00017232 size=282 ==== */

void __system_property_set(char *param_1,char *param_2)

{
  size_t sVar1;
  int __fd;
  int iVar2;
  int *piVar3;
  ssize_t sVar4;
  int *piVar5;
  undefined4 uVar6;
  undefined4 local_114;
  undefined1 auStack_110 [32];
  undefined1 auStack_f0 [92];
  sockaddr asStack_94 [6];
  pollfd local_28;
  int local_1c;
  
  piVar5 = *(int **)(DAT_0001734c + 0x1723e + DAT_00017350);
  local_1c = *piVar5;
  if (param_1 != (char *)0x0) {
    if (param_2 == (char *)0x0) {
      param_2 = (char *)(DAT_00017354 + 0x17252);
    }
    sVar1 = strlen(param_1);
    if ((sVar1 < 0x20) && (sVar1 = strlen(param_2), sVar1 < 0x5c)) {
      memset(&local_114,0,0x80);
      local_114 = 1;
      strlcpy(auStack_110,param_1,0x20);
      strlcpy(auStack_f0,param_2,0x5c);
      __fd = socket(1,1,0);
      if (-1 < __fd) {
        memset(asStack_94,0,0x6a);
        strlcpy(asStack_94[0].sa_data,DAT_00017358 + 0x172ac,0x68);
        asStack_94[0].sa_family._1_1_ = 1;
        do {
          iVar2 = connect(__fd,asStack_94,0x56);
          if (iVar2 != -1) {
            if (-1 < iVar2) goto LAB_000172d8;
            break;
          }
          piVar3 = (int *)__get_errno_ptr();
        } while (*piVar3 == 4);
        close(__fd);
      }
    }
  }
  uVar6 = 0xffffffff;
  goto LAB_0001733a;
  while (piVar3 = (int *)__get_errno_ptr(), *piVar3 == 4) {
LAB_000172d8:
    sVar4 = send(__fd,&local_114,0x80,0);
    if (sVar4 != -1) {
      if (sVar4 != 0x80) {
        iVar2 = -1;
        goto LAB_00017322;
      }
      local_28.events = 0;
      local_28.fd = __fd;
      goto LAB_00017308;
    }
  }
  iVar2 = -1;
  goto LAB_00017322;
  while (piVar3 = (int *)__get_errno_ptr(), *piVar3 == 4) {
LAB_00017308:
    iVar2 = poll(&local_28,1,0xfa);
    if (iVar2 != -1) break;
  }
  iVar2 = 0;
LAB_00017322:
  if (iVar2 == -1) {
    uVar6 = 0xffffffff;
  }
  else {
    uVar6 = 0;
  }
  close(__fd);
LAB_0001733a:
  if (local_1c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar6);
  }
  return;
}


/* ==== __system_property_wait @ 0001735c size=62 ==== */

undefined4 __system_property_wait(int param_1)

{
  pthread_mutex_t *__mutex;
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)(**(int **)(DAT_0001739c + 0x17366 + DAT_000173a0) + 4);
  __mutex = (pthread_mutex_t *)**(undefined4 **)(DAT_0001739c + 0x17366 + DAT_000173a4);
  if (param_1 != 0) {
    piVar1 = (int *)(param_1 + 0x20);
  }
  pthread_mutex_lock(__mutex);
  iVar2 = *piVar1;
  do {
    pthread_cond_wait((pthread_cond_t *)&(__mutex->__data).__owner,__mutex);
  } while (*piVar1 == iVar2);
  pthread_mutex_unlock(__mutex);
  return 0;
}


/* ==== __system_property_get_serial @ 000173a8 size=76 ==== */

uint __system_property_get_serial(int param_1,undefined4 *param_2,void *param_3)

{
  int iVar1;
  uint uVar2;
  pthread_mutex_t *__mutex;
  
  iVar1 = **(int **)(DAT_000173f4 + 0x173b8 + DAT_000173f8);
  __mutex = (pthread_mutex_t *)**(undefined4 **)(DAT_000173f4 + 0x173b8 + DAT_000173fc);
  pthread_mutex_lock(__mutex);
  if (param_1 == 0) {
    *param_2 = *(undefined4 *)(iVar1 + 4);
    uVar2 = 0;
  }
  else {
    uVar2 = *(uint *)(param_1 + 0x20) >> 0x18;
    *param_2 = *(undefined4 *)(param_1 + 0x20);
    memcpy(param_3,(void *)(param_1 + 0x24),uVar2 + 1);
  }
  pthread_mutex_unlock(__mutex);
  return uVar2;
}


/* ==== __system_property_wait_serial @ 00017400 size=64 ==== */

undefined4 __system_property_wait_serial(int param_1,int param_2)

{
  pthread_mutex_t *__mutex;
  int *piVar1;
  
  piVar1 = (int *)(**(int **)(DAT_00017440 + 0x1740c + DAT_00017444) + 4);
  __mutex = (pthread_mutex_t *)**(undefined4 **)(DAT_00017440 + 0x1740c + DAT_00017448);
  if (param_1 != 0) {
    piVar1 = (int *)(param_1 + 0x20);
  }
  pthread_mutex_lock(__mutex);
  while (*piVar1 == param_2) {
    pthread_cond_wait((pthread_cond_t *)&(__mutex->__data).__owner,__mutex);
  }
  pthread_mutex_unlock(__mutex);
  return 0;
}


/* ==== asctime_r @ 0001744c size=200 ==== */

char * asctime_r(tm *__tp,char *__buf)

{
  size_t sVar1;
  undefined4 *puVar2;
  char *__format;
  int *piVar3;
  int iVar4;
  int iVar5;
  char acStack_7c [72];
  char acStack_34 [16];
  int local_24;
  
  piVar3 = *(int **)(DAT_00017514 + 0x1745a + DAT_00017518);
  local_24 = *piVar3;
  if ((uint)__tp->tm_wday < 7) {
    iVar4 = __tp->tm_wday * 3 + DAT_0001751c + 0x17472;
  }
  else {
    iVar4 = DAT_00017520 + 0x1747c;
  }
  if ((uint)__tp->tm_mon < 0xc) {
    iVar5 = __tp->tm_mon * 3 + DAT_00017524 + 0x174a2;
  }
  else {
    iVar5 = DAT_00017528 + 0x1749a;
  }
  strftime(acStack_34,0xd,(char *)(DAT_0001752c + 0x174a6),__tp);
  sVar1 = strlen(acStack_34);
  if (sVar1 < 5) {
    __format = (char *)(DAT_00017530 + 0x174b8);
  }
  else {
    __format = (char *)(DAT_00017534 + 0x174be);
  }
  sprintf(acStack_7c,__format,iVar4,iVar5,__tp->tm_mday,__tp->tm_hour,__tp->tm_min,__tp->tm_sec,
          acStack_34);
  sVar1 = strlen(acStack_7c);
  if ((sVar1 < 0x1a) || (__buf == (char *)(DAT_00017538 + 0x174e8))) {
    strcpy(__buf,acStack_7c);
  }
  else {
    __buf = (char *)0x0;
    puVar2 = (undefined4 *)__get_errno_ptr();
    *puVar2 = 0x4f;
  }
  if (local_24 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return __buf;
}


/* ==== asctime @ 0001753c size=10 ==== */

char * asctime(tm *__tp)

{
  char *pcVar1;
  
  pcVar1 = asctime_r(__tp,(char *)(asctime + DAT_00017544 + 6));
  return pcVar1;
}


/* ==== difftime @ 00017548 size=26 ==== */

double difftime(time_t __time1,time_t __time0)

{
  uint in_fpscr;
  double in_d0;
  
  VectorUnsignedToFloat(__time1,(byte)(in_fpscr >> 0x16) & 3);
  VectorUnsignedToFloat(__time0,(byte)(in_fpscr >> 0x16) & 3);
  return in_d0;
}


/* ==== FUN_00017564 @ 00017564 size=32 ==== */

uint FUN_00017564(char *param_1)

{
  byte *pbVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = 0;
  if (*param_1 < '\0') {
    uVar2 = 0xffffffff;
  }
  else {
    uVar2 = 0;
  }
  do {
    pbVar1 = (byte *)(param_1 + iVar3);
    iVar3 = iVar3 + 1;
    uVar2 = (uint)*pbVar1 | uVar2 << 8;
  } while (iVar3 != 4);
  return uVar2;
}


/* ==== FUN_00017584 @ 00017584 size=62 ==== */

char * FUN_00017584(char *param_1)

{
  char *pcVar1;
  int iVar2;
  
  while( true ) {
    pcVar1 = param_1;
    if (*pcVar1 == '\0') {
      return pcVar1;
    }
    iVar2 = (int)*pcVar1;
    if (iVar2 - 0x30U < 10 || iVar2 == 0x2c) break;
    param_1 = pcVar1 + 1;
    if (iVar2 == 0x2b || iVar2 == 0x2d) {
      return pcVar1;
    }
  }
  return pcVar1;
}


/* ==== FUN_000175c2 @ 000175c2 size=58 ==== */

char * FUN_000175c2(char *param_1,int *param_2,int param_3,int param_4)

{
  int iVar1;
  char cVar2;
  
  if (param_1 != (char *)0x0) {
    cVar2 = *param_1;
    if (9 < (int)cVar2 - 0x30U) {
      return (char *)0x0;
    }
    iVar1 = 0;
    do {
      iVar1 = iVar1 * 10 + cVar2 + -0x30;
      if (param_4 < iVar1) {
        return (char *)0x0;
      }
      param_1 = param_1 + 1;
      cVar2 = *param_1;
    } while ((int)cVar2 - 0x30U < 10);
    if (param_3 <= iVar1) {
      *param_2 = iVar1;
      return param_1;
    }
  }
  return (char *)0x0;
}


/* ==== FUN_000175fc @ 000175fc size=114 ==== */

void FUN_000175fc(int param_1,int *param_2,undefined4 param_3)

{
  char *pcVar1;
  int iVar2;
  int *piVar3;
  int local_18;
  int local_14;
  undefined4 uStack_10;
  
  piVar3 = *(int **)(DAT_00017670 + 0x1760a + DAT_00017674);
  local_14 = *piVar3;
  local_18 = param_1;
  uStack_10 = param_3;
  pcVar1 = (char *)FUN_000175c2(param_1,&local_18,0,0xa7);
  if (((pcVar1 != (char *)0x0) && (*param_2 = local_18 * 0xe10, *pcVar1 == ':')) &&
     (pcVar1 = (char *)FUN_000175c2(pcVar1 + 1,&local_18,0,0x3b), pcVar1 != (char *)0x0)) {
    *param_2 = local_18 * 0x3c + *param_2;
    if ((*pcVar1 == ':') && (iVar2 = FUN_000175c2(pcVar1 + 1,&local_18,0), iVar2 != 0)) {
      *param_2 = *param_2 + local_18;
    }
  }
  if (local_14 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_00017678 @ 00017678 size=44 ==== */

void FUN_00017678(char *param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  bool bVar1;
  int iVar2;
  
  iVar2 = (int)*param_1;
  if (iVar2 == 0x2d) {
    param_1 = param_1 + 1;
    bVar1 = true;
  }
  else {
    if (iVar2 == 0x2b) {
      param_1 = param_1 + 1;
    }
    bVar1 = false;
  }
  iVar2 = FUN_000175fc(param_1,param_2,param_3,iVar2,param_4);
  if ((iVar2 != 0) && (bVar1)) {
    *param_2 = -*param_2;
  }
  return;
}


/* ==== FUN_000176a4 @ 000176a4 size=156 ==== */

char * FUN_000176a4(char *param_1,undefined4 *param_2)

{
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = (int)*param_1;
  if (iVar3 == 0x4a) {
    param_1 = param_1 + 1;
    *param_2 = 0;
    uVar2 = 1;
    uVar4 = 0x16d;
  }
  else if (iVar3 == 0x4d) {
    *param_2 = 2;
    pcVar1 = (char *)FUN_000175c2(param_1 + 1,param_2 + 3,1,0xc);
    if (pcVar1 == (char *)0x0) {
      return (char *)0x0;
    }
    if (*pcVar1 != '.') {
      return (char *)0x0;
    }
    param_1 = (char *)FUN_000175c2(pcVar1 + 1,param_2 + 2,1,5);
    if (param_1 == (char *)0x0) {
      return (char *)0x0;
    }
    if (*param_1 != '.') {
      return (char *)0x0;
    }
    param_1 = param_1 + 1;
    uVar2 = 0;
    uVar4 = 6;
  }
  else {
    if (9 < iVar3 - 0x30U) {
      return (char *)0x0;
    }
    uVar2 = 0;
    *param_2 = 1;
    uVar4 = 0x16d;
  }
  pcVar1 = (char *)FUN_000175c2(param_1,param_2 + 1,uVar2,uVar4);
  if (pcVar1 == (char *)0x0) {
    return (char *)0x0;
  }
  if (*pcVar1 == '/') {
    pcVar1 = (char *)FUN_000175fc(pcVar1 + 1,param_2 + 4);
    return pcVar1;
  }
  param_2[4] = 0x1c20;
  return pcVar1;
}


/* ==== FUN_00017740 @ 00017740 size=310 ==== */

code * FUN_00017740(int param_1,uint param_2,int *param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int extraout_r1;
  uint extraout_r1_00;
  int extraout_r1_01;
  uint extraout_r1_02;
  int extraout_r1_03;
  int iVar4;
  uint uVar5;
  code *pcVar6;
  int iVar7;
  int iVar8;
  
  iVar7 = 0;
  iVar2 = param_4;
  if ((param_2 & 3) == 0) {
    __aeabi_idivmod(param_2,100,param_3,0,param_4);
    iVar7 = 1;
    if (extraout_r1 == 0) {
      __aeabi_idivmod(param_2,400);
      iVar7 = 1 - extraout_r1_00;
      if (1 < extraout_r1_00) {
        iVar7 = 0;
      }
    }
  }
  iVar4 = *param_3;
  if (iVar4 == 1) {
    pcVar6 = (code *)(DAT_00017878 * param_3[1] + param_1);
  }
  else if (iVar4 == 2) {
    iVar8 = param_3[3];
    for (iVar4 = 0; iVar4 < iVar8 + -1; iVar4 = iVar4 + 1) {
      param_1 = DAT_00017878 * *(int *)(iVar7 * 0x30 + DAT_0001787c + 0x1778c + iVar4 * 4) + param_1
      ;
    }
    __aeabi_idivmod(iVar8 + 9,0xc,DAT_00017878,iVar4,iVar2);
    if (iVar8 < 3) {
      param_2 = param_2 - 1;
    }
    uVar1 = __aeabi_idiv(param_2,100);
    __aeabi_idivmod(param_2,100);
    iVar2 = __aeabi_idiv((extraout_r1_01 + 1) * 0x1a + -2,10);
    uVar5 = extraout_r1_02 & ~((int)extraout_r1_02 >> 0x20);
    if ((int)extraout_r1_02 < 0) {
      uVar5 = extraout_r1_02 + 3;
    }
    uVar3 = uVar1 + 3 & (int)uVar1 >> 0x20;
    if (-1 < (int)extraout_r1_02) {
      uVar3 = uVar1;
    }
    __aeabi_idivmod(iVar2 + 1 + extraout_r1_02 + ((int)uVar5 >> 2) + ((int)uVar3 >> 2) + uVar1 * -2,
                    7);
    iVar2 = extraout_r1_03;
    if (extraout_r1_03 < 0) {
      iVar2 = extraout_r1_03 + 7;
    }
    iVar2 = param_3[1] - iVar2;
    if (iVar2 < 0) {
      iVar2 = iVar2 + 7;
    }
    iVar4 = 1;
    while ((iVar4 < param_3[2] &&
           (iVar2 + 7 < *(int *)(DAT_00017880 + 0x1784a + (iVar7 * 0xc + iVar8 + -1) * 4)))) {
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + 7;
    }
    pcVar6 = (code *)(DAT_00017878 * iVar2 + param_1);
  }
  else if (iVar4 == 0) {
    pcVar6 = (code *)(DAT_00017878 * (param_3[1] + -1) + param_1);
    if ((iVar7 != 0) && (0x3b < param_3[1])) {
      pcVar6 = forensics_logworthy_async + (int)pcVar6;
    }
  }
  else {
    pcVar6 = (code *)0x0;
  }
  return pcVar6 + param_4 + param_3[4];
}


/* ==== FUN_00017884 @ 00017884 size=32 ==== */

bool FUN_00017884(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *param_1;
  iVar1 = param_2 + iVar2;
  *param_1 = iVar1;
  if (param_2 < 0) {
    return iVar2 < iVar1;
  }
  return iVar1 < iVar2;
}


/* ==== FUN_000178a4 @ 000178a4 size=32 ==== */

bool FUN_000178a4(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *param_1;
  iVar1 = param_2 + iVar2;
  *param_1 = iVar1;
  if (param_2 < 0) {
    return iVar2 < iVar1;
  }
  return iVar1 < iVar2;
}


/* ==== FUN_000178c4 @ 000178c4 size=50 ==== */

void FUN_000178c4(undefined4 param_1,uint *param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = *param_2;
  if ((int)uVar2 < 0) {
    uVar1 = __aeabi_idiv(~uVar2,param_3);
    uVar1 = ~uVar1;
  }
  else {
    uVar1 = __aeabi_idiv(uVar2,param_3);
  }
  *param_2 = uVar2 - param_3 * uVar1;
  FUN_00017884(param_1);
  return;
}


/* ==== FUN_000178f6 @ 000178f6 size=42 ==== */

uint FUN_000178f6(uint *param_1)

{
  uint *puVar1;
  uint *puVar2;
  int iVar3;
  
  iVar3 = *(int *)(DAT_00017920 + 0x178fe);
  puVar1 = (uint *)((int *)(DAT_00017920 + 0x178fe) + iVar3 * 2 + 0xaf0);
  do {
    puVar2 = puVar1;
    iVar3 = iVar3 + -1;
    if (iVar3 < 0) {
      return 0;
    }
    puVar1 = puVar2 + -2;
  } while (*param_1 < *puVar2);
  return puVar2[1];
}


/* ==== FUN_00017924 @ 00017924 size=584 ==== */

void FUN_00017924(char *param_1,char *param_2,uint *param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  ssize_t sVar4;
  char *pcVar5;
  FILE *__stream;
  int iVar6;
  __off_t _Var7;
  int iVar8;
  char *__format;
  int iVar9;
  int iVar10;
  undefined4 local_d0;
  undefined4 uStackY_cc;
  undefined4 uStackY_c8;
  undefined4 uStackY_c4;
  undefined4 local_c0;
  undefined4 uStackY_bc;
  undefined4 uStackY_b8;
  undefined4 uStackY_b4;
  undefined4 local_b0;
  undefined4 uStackY_ac;
  undefined4 local_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 local_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 local_80;
  undefined4 uStack_7c;
  byte local_78;
  byte local_77;
  byte local_76;
  byte local_75;
  byte local_74;
  byte local_73;
  byte local_72;
  byte local_71;
  undefined1 auStack_68 [8];
  int local_60;
  int local_5c;
  int *local_58;
  uint *local_54;
  char *local_50;
  undefined1 *local_4c;
  char acStack_48 [11];
  char local_3d;
  uint local_3c;
  uint local_38;
  int local_2c;
  
  iVar9 = DAT_00017b6c + 0x17938;
  local_58 = *(int **)(iVar9 + DAT_00017b70);
  local_2c = *local_58;
  local_54 = param_3;
  local_50 = param_2;
  do {
    iVar2 = open(param_1,0);
    if (iVar2 != -1) goto LAB_00017962;
    piVar3 = (int *)__get_errno_ptr();
  } while (*piVar3 == 4);
  iVar9 = -2;
  goto LAB_00017b08;
  while (piVar3 = (int *)__get_errno_ptr(), *piVar3 == 4) {
LAB_00017962:
    sVar4 = read(iVar2,acStack_48,0x18);
    if (sVar4 != -1) {
      if (sVar4 == 0x18) {
        iVar6 = strncmp(acStack_48,(char *)(DAT_00017b80 + 0x179ac),6);
        if ((iVar6 == 0) && (local_3d == '\0')) goto LAB_000179da;
        __stream = *(FILE **)(iVar9 + DAT_00017b74);
        iVar9 = DAT_00017b84 + 0x17a20;
        __format = (char *)(DAT_00017b88 + 0x179c8);
        pcVar5 = acStack_48;
        goto LAB_000179ca;
      }
      break;
    }
  }
  piVar3 = (int *)__get_errno_ptr();
  pcVar5 = strerror(*piVar3);
  __stream = *(FILE **)(iVar9 + DAT_00017b74);
  __format = (char *)(DAT_00017b78 + 0x1799c);
  iVar9 = DAT_00017b7c + 0x179fe;
LAB_000179ca:
  fprintf(__stream,__format,iVar9,pcVar5);
  iVar9 = -1;
  close(iVar2);
  goto LAB_00017b08;
  while( true ) {
    piVar3 = (int *)__get_errno_ptr();
    if (*piVar3 != 4) break;
LAB_000179da:
    _Var7 = lseek(iVar2,local_3c << 0x18 | (local_3c >> 8 & 0xff) << 0x10 |
                        (local_3c >> 0x10 & 0xff) << 8 | local_3c >> 0x18,0);
    if (_Var7 != -1) {
      iVar10 = 0;
      local_4c = auStack_68;
      iVar6 = __aeabi_uidiv((local_38 << 0x18 | (local_38 >> 8 & 0xff) << 0x10 |
                             (local_38 >> 0x10 & 0xff) << 8 | local_38 >> 0x18) -
                            (local_3c << 0x18 | (local_3c >> 8 & 0xff) << 0x10 |
                             (local_3c >> 0x10 & 0xff) << 8 | local_3c >> 0x18),0x34);
      local_5c = iVar9;
      goto LAB_00017ad4;
    }
  }
  pcVar5 = strerror(*piVar3);
  fprintf(*(FILE **)(iVar9 + DAT_00017b74),(char *)(DAT_00017b8c + 0x17b2a),
          (char *)((int)&DAT_00017b8c + DAT_00017b90),pcVar5);
  close(iVar2);
  iVar9 = -1;
  goto LAB_00017b08;
LAB_00017ad4:
  if (iVar10 == iVar6) goto LAB_00017ad8;
  while (local_60 = iVar2, sVar4 = read(iVar2,&local_a0,0x34), sVar4 == -1) {
    piVar3 = (int *)__get_errno_ptr();
    iVar2 = local_60;
    if (*piVar3 != 4) goto LAB_00017ad8;
  }
  iVar2 = local_60;
  if (sVar4 != 0x34) goto LAB_00017ad8;
  local_d0 = local_a0;
  uStackY_cc = uStack_9c;
  uStackY_c8 = uStack_98;
  uStackY_c4 = uStack_94;
  local_c0 = local_90;
  uStackY_bc = uStack_8c;
  uStackY_b8 = uStack_88;
  uStackY_b4 = uStack_84;
  local_b0 = local_80;
  uStackY_ac = uStack_7c;
  iVar8 = strcmp((char *)&local_d0,local_50);
  iVar1 = local_5c;
  iVar9 = local_60;
  iVar2 = local_60;
  if (iVar8 == 0) {
    iVar6 = (local_38 << 0x18 | (local_38 >> 8 & 0xff) << 0x10 | (local_38 >> 0x10 & 0xff) << 8 |
            local_38 >> 0x18) +
            ((uint)local_77 << 0x10 | (uint)local_78 << 0x18 | (uint)local_75 | (uint)local_76 << 8)
    ;
    *local_54 = (uint)local_73 << 0x10 | (uint)local_74 << 0x18 | (uint)local_71 |
                (uint)local_72 << 8;
    if (iVar6 == -1) goto LAB_00017ada;
    goto LAB_00017ae6;
  }
  iVar10 = iVar10 + 1;
  goto LAB_00017ad4;
LAB_00017ad8:
LAB_00017ada:
  iVar9 = -1;
  close(iVar2);
  goto LAB_00017b08;
  while( true ) {
    piVar3 = (int *)__get_errno_ptr();
    if (*piVar3 != 4) break;
LAB_00017ae6:
    _Var7 = lseek(iVar9,iVar6,0);
    if (_Var7 != -1) goto LAB_00017b08;
  }
  pcVar5 = strerror(*piVar3);
  fprintf(*(FILE **)(iVar1 + DAT_00017b74),(char *)(DAT_00017b98 + 0x17b4e),
          (char *)(DAT_00017b94 + 0x17baa),iVar6,pcVar5);
  close(iVar9);
  iVar9 = -1;
LAB_00017b08:
  if (local_2c != *local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar9);
  }
  return;
}


/* ==== FUN_00017d00 @ 00017d00 size=880 ==== */

void FUN_00017d00(char *param_1,undefined4 *param_2,int param_3)

{
  byte bVar1;
  char cVar2;
  size_t __n;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uVar7;
  int iVar8;
  int extraout_r1;
  uint extraout_r1_00;
  char *pcVar9;
  int *piVar10;
  int iVar11;
  size_t __n_00;
  uint uVar12;
  uint *puVar13;
  undefined4 *puVar14;
  int iVar15;
  uint uVar16;
  char *local_70;
  char *local_6c;
  undefined1 auStack_60 [20];
  undefined1 auStack_4c [20];
  int local_38 [2];
  int local_30;
  int local_2c;
  
  piVar10 = *(int **)(DAT_00018074 + 0x17d10 + DAT_00018078);
  local_2c = *piVar10;
  if (param_3 == 0) {
    local_70 = param_1 + 1;
    if (*param_1 == '<') {
      while( true ) {
        cVar2 = param_1[1];
        if ((cVar2 == '\0') || (cVar2 == '>')) break;
        param_1 = param_1 + 1;
      }
      if (cVar2 == '>') {
        __n = (int)(param_1 + 1) - (int)local_70;
        pcVar9 = param_1 + 2;
        goto LAB_00017d60;
      }
    }
    else {
      pcVar9 = (char *)FUN_00017584();
      __n = (int)pcVar9 - (int)param_1;
      local_70 = param_1;
LAB_00017d60:
      if ((*pcVar9 != '\0') &&
         (local_6c = (char *)FUN_00017678(pcVar9,local_38), local_6c != (char *)0x0))
      goto LAB_00017d78;
    }
    goto LAB_00018058;
  }
  __n = strlen(param_1);
  local_6c = param_1 + __n;
  if (0x3c < __n) {
    __n = 0x3d;
  }
  local_38[0] = 0;
  local_70 = param_1;
LAB_00017d78:
  iVar3 = FUN_00018088(DAT_0001807c + 0x17d82,param_2,0);
  if (iVar3 != 0) {
    *param_2 = 0;
  }
  param_2[1] = 0;
  if (*local_6c == '\0') {
    param_2[2] = 1;
    param_2[0x5e3] = 0;
    param_2[0x5e4] = 0;
    param_2[0x5e2] = -local_38[0];
    __n_00 = 0;
    local_6c = (char *)0x0;
LAB_00018012:
    param_2[3] = __n + 1;
    if (__n_00 != 0) {
      param_2[3] = __n + 2 + __n_00;
    }
    if ((uint)param_2[3] < 0x3f) {
      strncpy((char *)(param_2 + 0xae2),local_70,__n);
      *(undefined1 *)((int)param_2 + __n + 0x2b88) = 0;
      uVar7 = 0;
      if (__n_00 != 0) {
        pcVar9 = (char *)((int)param_2 + __n + 0x2b89);
        strncpy(pcVar9,local_6c,__n_00);
        pcVar9[__n_00] = '\0';
        uVar7 = 0;
      }
      goto LAB_0001805c;
    }
  }
  else {
    pcVar9 = local_6c + 1;
    if (*local_6c == '<') {
      while( true ) {
        cVar2 = local_6c[1];
        if ((cVar2 == '\0') || (cVar2 == '>')) break;
        local_6c = local_6c + 1;
      }
      if (cVar2 != '>') goto LAB_00018058;
      __n_00 = (int)(local_6c + 1) - (int)pcVar9;
      pcVar4 = local_6c + 2;
      local_6c = pcVar9;
    }
    else {
      pcVar4 = (char *)FUN_00017584(local_6c);
      __n_00 = (int)pcVar4 - (int)local_6c;
    }
    cVar2 = *pcVar4;
    if ((cVar2 == ',' || cVar2 == '\0') || (cVar2 == ';')) {
      local_30 = local_38[0] + -0xe10;
    }
    else {
      pcVar4 = (char *)FUN_00017678(pcVar4,&local_30);
      if (pcVar4 == (char *)0x0) goto LAB_00018058;
    }
    if (*pcVar4 == '\0' && iVar3 != 0) {
      pcVar4 = (char *)(DAT_00018080 + 0x17e10);
    }
    cVar2 = *pcVar4;
    if (cVar2 == ';' || cVar2 == ',') {
      pcVar9 = (char *)FUN_000176a4(pcVar4 + 1,auStack_60);
      if ((((pcVar9 != (char *)0x0) && (*pcVar9 == ',')) &&
          (pcVar9 = (char *)FUN_000176a4(pcVar9 + 1,auStack_4c), pcVar9 != (char *)0x0)) &&
         (*pcVar9 == '\0')) {
        param_2[2] = 2;
        puVar13 = param_2 + 6;
        puVar14 = param_2 + 0x4b6;
        uVar12 = 0x7b2;
        param_2[0x5e2] = -local_30;
        param_2[0x5e3] = 1;
        param_2[0x5e4] = __n + 1;
        param_2[0x5e7] = -local_38[0];
        param_2[0x5e8] = 0;
        param_2[0x5e9] = 0;
        iVar3 = DAT_00018084;
        uVar16 = 0;
        while ((int)param_2[1] < 0x4af) {
          uVar5 = FUN_00017740(uVar16,uVar12,auStack_60,local_38[0]);
          uVar6 = FUN_00017740(uVar16,uVar12,auStack_4c,local_30);
          if (uVar6 < uVar5) {
            *puVar13 = uVar6;
            *(undefined1 *)puVar14 = 1;
            puVar13[1] = uVar5;
            *(undefined1 *)((int)puVar14 + 1) = 0;
          }
          else {
            *puVar13 = uVar5;
            *(undefined1 *)puVar14 = 0;
            puVar13[1] = uVar6;
            *(undefined1 *)((int)puVar14 + 1) = 1;
          }
          iVar8 = 0;
          param_2[1] = param_2[1] + 2;
          if ((uVar12 & 3) == 0) {
            __aeabi_idivmod(uVar12,100);
            if (extraout_r1 == 0) {
              __aeabi_idivmod(uVar12,400);
              iVar8 = 1 - extraout_r1_00;
              if (1 < extraout_r1_00) {
                iVar8 = 0;
              }
            }
            else {
              iVar8 = 1;
            }
          }
          puVar13 = puVar13 + 2;
          puVar14 = (undefined4 *)((int)puVar14 + 2);
          uVar5 = DAT_00018070 * *(int *)(iVar3 + iVar8 * 4 + 0x17f1c) + uVar16;
          if (uVar5 <= uVar16) break;
          uVar12 = uVar12 + 1;
          uVar16 = uVar5;
        }
        goto LAB_00018012;
      }
    }
    else if (cVar2 == '\0') {
      iVar8 = param_2[1];
      for (iVar3 = 0; iVar3 < iVar8; iVar3 = iVar3 + 1) {
        bVar1 = *(byte *)((int)param_2 + iVar3 + 0x12d8);
        if (param_2[(uint)bVar1 * 5 + 0x5e3] == 0) {
          iVar3 = -param_2[(uint)bVar1 * 5 + 0x5e2];
          goto LAB_00017f70;
        }
      }
      iVar3 = 0;
LAB_00017f70:
      puVar14 = param_2;
      for (iVar11 = 0; iVar11 < iVar8; iVar11 = iVar11 + 1) {
        uVar16 = (uint)*(byte *)((int)param_2 + iVar11 + 0x12d8);
        iVar15 = param_2[uVar16 * 5 + 0x5e3];
        *(char *)((int)param_2 + iVar11 + 0x12d8) = (char)iVar15;
        if (param_2[uVar16 * 5 + 0x5e6] == 0) {
          puVar14[6] = (local_38[0] - iVar3) + puVar14[6];
        }
        if (iVar15 == 0) {
          iVar3 = -param_2[uVar16 * 5 + 0x5e2];
        }
        puVar14 = puVar14 + 1;
      }
      param_2[0x5e2] = -local_38[0];
      param_2[0x5e3] = 0;
      param_2[0x5e4] = 0;
      param_2[0x5e7] = -local_30;
      param_2[0x5e8] = 1;
      param_2[0x5e9] = __n + 1;
      param_2[2] = 2;
      goto LAB_00018012;
    }
  }
LAB_00018058:
  uVar7 = 0xffffffff;
LAB_0001805c:
  if (local_2c != *piVar10) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar7);
  }
  return;
}


/* ==== FUN_00018088 @ 00018088 size=1422 ==== */

void FUN_00018088(char *param_1,uint *param_2,int param_3)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  size_t sVar4;
  char *pcVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  undefined4 uVar13;
  uint *puVar14;
  int iVar15;
  int *piVar16;
  undefined1 *puVar17;
  int iVar18;
  char *pcVar19;
  byte *pbVar20;
  size_t local_9c58;
  char acStack_9c51 [5];
  char cStack_9c4c;
  undefined1 auStack_9c3c [4];
  undefined1 auStack_9c38 [4];
  undefined1 auStack_9c34 [4];
  undefined1 auStack_9c30 [4];
  undefined1 auStack_9c2c [4];
  undefined1 auStack_9c28 [4];
  byte abStack_9c24 [28060];
  undefined1 auStack_2e88 [4];
  int iStack_2e84;
  int iStack_2e80;
  int local_2e7c;
  uint uStack_2e74;
  uint local_2e70 [1200];
  char local_1bb0 [1200];
  uint local_1700;
  uint uStack_16fc;
  uint local_16f8;
  uint uStack_16f4;
  uint local_16f0;
  uint local_16ec;
  uint uStack_16e8;
  uint local_16e4;
  uint uStack_16e0;
  uint local_16dc;
  undefined1 uStack_301;
  undefined1 local_300 [468];
  char acStack_12c [256];
  int local_2c;
  
  iVar18 = DAT_00018618 + 0x180a6;
  piVar16 = *(int **)(iVar18 + DAT_0001861c);
  local_2c = *piVar16;
  local_9c58 = 0x6dc8;
  if (param_1 == (char *)0x0) {
    param_1 = (char *)(DAT_00018620 + 0x180c0);
  }
  pcVar19 = param_1 + 1;
  if (*param_1 != ':') {
    pcVar19 = param_1;
  }
  if (*pcVar19 == '/') {
LAB_00018124:
    iVar6 = access(pcVar19,4);
    if (iVar6 == 0) {
LAB_00018132:
      iVar6 = open(pcVar19,0);
      if ((iVar6 == -1) &&
         (iVar6 = FUN_00017924(DAT_0001862c + 0x1814c,param_1,&local_9c58), iVar6 < 0)) {
        iVar6 = FUN_00017924(DAT_00018630 + 0x18160,param_1,&local_9c58);
        if (iVar6 == -2) {
          fprintf(*(FILE **)(iVar18 + DAT_00018638),(char *)(DAT_0001863c + 0x1817e),
                  (char *)(DAT_00018634 + 0x18200),param_1);
        }
        else if (-1 < iVar6) goto LAB_0001818a;
      }
      else {
LAB_0001818a:
        pcVar19 = acStack_9c51 + 1;
        pcVar5 = (char *)read(iVar6,pcVar19,local_9c58);
        iVar18 = close(iVar6);
        if ((-1 < iVar18) && (0 < (int)pcVar5)) {
          uVar7 = FUN_00017564(auStack_9c38);
          uVar8 = FUN_00017564(auStack_9c3c);
          uVar9 = FUN_00017564(auStack_9c34);
          *param_2 = uVar9;
          uVar10 = FUN_00017564(auStack_9c30);
          param_2[1] = uVar10;
          uVar11 = FUN_00017564(auStack_9c2c);
          param_2[2] = uVar11;
          uVar12 = FUN_00017564(auStack_9c28);
          param_2[3] = uVar12;
          if (((uVar9 < 0x33) &&
              ((((0 < (int)uVar11 && ((int)uVar11 < 0x101)) && (-1 < (int)uVar10)) &&
               (((int)uVar10 < 0x4b1 && (-1 < (int)uVar12)))))) &&
             (((int)uVar12 < 0x33 &&
              (((uVar7 == 0 || uVar7 == uVar11 && (uVar8 == 0 || uVar8 == uVar11)) &&
               ((int)(uVar10 * 5 + uVar11 * 6 + uVar12 + uVar9 * 8 + uVar7 + uVar8) <=
                (int)(pcVar5 + -0x2c))))))) {
            puVar14 = param_2;
            pbVar20 = abStack_9c24;
            for (uVar9 = 0; uVar9 != uVar10; uVar9 = uVar9 + 1) {
              uVar12 = FUN_00017564(pbVar20);
              puVar14[6] = uVar12;
              puVar14 = puVar14 + 1;
              pbVar20 = pbVar20 + 4;
            }
            pbVar20 = abStack_9c24 + uVar10 * 4;
            for (uVar9 = 0; uVar9 != uVar10; uVar9 = uVar9 + 1) {
              bVar2 = *pbVar20;
              pbVar20 = pbVar20 + 1;
              *(byte *)((int)param_2 + uVar9 + 0x12d8) = bVar2;
              if ((int)uVar11 <= (int)(uint)bVar2) goto LAB_000185f4;
            }
            for (iVar18 = 0; iVar18 < (int)param_2[2]; iVar18 = iVar18 + 1) {
              uVar9 = FUN_00017564(pbVar20);
              bVar2 = pbVar20[4];
              param_2[iVar18 * 5 + 0x5e2] = uVar9;
              param_2[iVar18 * 5 + 0x5e3] = (uint)bVar2;
              if ((1 < bVar2) ||
                 (bVar2 = pbVar20[5], param_2[iVar18 * 5 + 0x5e4] = (uint)bVar2,
                 (int)param_2[3] < (int)(uint)bVar2)) goto LAB_000185f4;
              pbVar20 = pbVar20 + 6;
            }
            uVar9 = param_2[3];
            for (iVar18 = 0; iVar18 < (int)uVar9; iVar18 = iVar18 + 1) {
              *(byte *)((int)param_2 + iVar18 + 0x2b88) = pbVar20[iVar18];
            }
            uVar9 = uVar9 & ~((int)uVar9 >> 0x1f);
            pbVar20 = pbVar20 + uVar9;
            *(undefined1 *)((int)param_2 + uVar9 + 0x2b88) = 0;
            for (iVar18 = 0; iVar18 < (int)*param_2; iVar18 = iVar18 + 1) {
              uVar9 = FUN_00017564(pbVar20);
              param_2[(iVar18 + 0x579) * 2] = uVar9;
              uVar9 = FUN_00017564(pbVar20 + 4);
              param_2[(iVar18 + 0x579) * 2 + 1] = uVar9;
              pbVar20 = pbVar20 + 8;
            }
            for (iVar18 = 0; iVar18 < (int)param_2[2]; iVar18 = iVar18 + 1) {
              if (uVar7 == 0) {
                param_2[iVar18 * 5 + 0x5e5] = 0;
              }
              else {
                bVar2 = *pbVar20;
                param_2[iVar18 * 5 + 0x5e5] = (int)(char)bVar2;
                if (1 < (uint)(int)(char)bVar2) goto LAB_000185f4;
                pbVar20 = pbVar20 + 1;
              }
            }
            for (iVar18 = 0; iVar18 < (int)param_2[2]; iVar18 = iVar18 + 1) {
              if (uVar8 == 0) {
                param_2[iVar18 * 5 + 0x5e6] = 0;
              }
              else {
                bVar2 = *pbVar20;
                param_2[iVar18 * 5 + 0x5e6] = (int)(char)bVar2;
                if (1 < (uint)(int)(char)bVar2) goto LAB_000185f4;
                pbVar20 = pbVar20 + 1;
              }
            }
            uVar7 = param_2[1];
            puVar14 = param_2;
            for (iVar18 = 0; iVar18 < (int)uVar7; iVar18 = iVar18 + 1) {
              if (iVar18 < (int)(uVar7 - 1)) {
                if (puVar14[7] < puVar14[6]) {
LAB_000183c0:
                  uVar8 = 0;
                  param_2[iVar18 + 6] = 0;
                  if (0 < iVar18) {
                    puVar14 = param_2;
                    for (; (int)(uVar8 + iVar18) < (int)uVar7; uVar8 = uVar8 + 1) {
                      puVar14[6] = param_2[iVar18 + uVar8 + 6];
                      *(undefined1 *)((int)param_2 + uVar8 + 0x12d8) =
                           *(undefined1 *)((int)param_2 + uVar8 + iVar18 + 0x12d8);
                      puVar14 = puVar14 + 1;
                    }
                    param_2[1] = uVar8;
                  }
                  break;
                }
              }
              else if ((iVar18 == uVar7 - 1) && ((int)puVar14[6] < 0)) goto LAB_000183c0;
              puVar14 = puVar14 + 1;
            }
            if (cStack_9c4c != '\0') {
              pcVar5 = pcVar19 + ((int)pcVar5 - (int)pbVar20);
              for (iVar18 = 0; iVar18 < (int)pcVar5; iVar18 = iVar18 + 1) {
                acStack_9c51[iVar18 + 1] = pbVar20[iVar18];
              }
            }
            if ((((2 < (int)pcVar5 && param_3 != 0) && (acStack_9c51[1] == '\n')) &&
                (pcVar19[(int)(pcVar5 + -1)] == '\n')) && ((int)param_2[2] < 0xff)) {
              pcVar19[(int)(pcVar5 + -1)] = '\0';
              iVar18 = FUN_00017d00(acStack_9c51 + 2,auStack_2e88);
              if (((iVar18 == 0) && (iStack_2e80 == 2)) &&
                 (uVar7 = param_2[3], (int)(uVar7 + local_2e7c) < 0x33)) {
                local_16f8 = local_16f8 + uVar7;
                local_16e4 = local_16e4 + uVar7;
                puVar17 = &uStack_301;
                for (iVar18 = 0; iVar18 < local_2e7c; iVar18 = iVar18 + 1) {
                  uVar7 = param_2[3];
                  puVar17 = puVar17 + 1;
                  *(undefined1 *)((int)param_2 + uVar7 + 0x2b88) = *puVar17;
                  param_2[3] = uVar7 + 1;
                }
                puVar14 = &uStack_2e74;
                iVar18 = 0;
                while ((iVar18 < iStack_2e84 &&
                       (puVar14 = puVar14 + 1, *puVar14 <= param_2[param_2[1] + 5]))) {
                  iVar18 = iVar18 + 1;
                }
                iVar15 = 0;
                iVar6 = iVar18;
                while ((iVar6 < iStack_2e84 && (uVar7 = param_2[1], (int)uVar7 < 0x4b0))) {
                  iVar3 = iVar15 + iVar18 * 4;
                  cVar1 = local_1bb0[iVar6];
                  iVar15 = iVar15 + 4;
                  param_2[uVar7 + 6] = *(uint *)(auStack_2e88 + iVar3 + 0x18);
                  *(char *)((int)param_2 + param_2[1] + 0x12d8) = (char)param_2[2] + cVar1;
                  param_2[1] = uVar7 + 1;
                  iVar6 = iVar6 + 1;
                }
                uVar7 = param_2[2];
                param_2[uVar7 * 5 + 0x5e2] = local_1700;
                param_2[uVar7 * 5 + 0x5e3] = uStack_16fc;
                param_2[uVar7 * 5 + 0x5e4] = local_16f8;
                param_2[uVar7 * 5 + 0x5e5] = uStack_16f4;
                param_2[uVar7 * 5 + 0x5e6] = local_16f0;
                iVar18 = uVar7 + 1;
                param_2[iVar18 * 5 + 0x5e2] = local_16ec;
                param_2[iVar18 * 5 + 0x5e3] = uStack_16e8;
                param_2[iVar18 * 5 + 0x5e4] = local_16e4;
                param_2[iVar18 * 5 + 0x5e5] = uStack_16e0;
                param_2[iVar18 * 5 + 0x5e6] = local_16dc;
                param_2[2] = uVar7 + 2;
              }
            }
            uVar13 = 0;
            param_2[4] = 0;
            param_2[5] = 0;
            goto LAB_000185f8;
          }
        }
      }
    }
  }
  else {
    sVar4 = strlen(pcVar19);
    if (sVar4 + 0x1b < 0x100) {
      strcpy(acStack_12c,(char *)(DAT_00018624 + 0x180f0));
      strcat(acStack_12c,(char *)(DAT_00018628 + 0x18102));
      strcat(acStack_12c,pcVar19);
      pcVar5 = strchr(pcVar19,0x2e);
      pcVar19 = acStack_12c;
      if (pcVar5 != (char *)0x0) goto LAB_00018124;
      goto LAB_00018132;
    }
  }
LAB_000185f4:
  uVar13 = 0xffffffff;
LAB_000185f8:
  if (local_2c != *piVar16) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar13);
  }
  return;
}


/* ==== FUN_00018640 @ 00018640 size=44 ==== */

uint FUN_00018640(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  if ((int)param_1 < 0) {
    uVar3 = FUN_00018640(~param_1);
    return ~uVar3;
  }
  iVar1 = __aeabi_idiv(param_1,0xffffff9c,param_3,param_4,param_4);
  iVar2 = __aeabi_idiv(param_1,400);
  return ((int)param_1 >> 2) + iVar1 + iVar2;
}


/* ==== FUN_0001866c @ 0001866c size=838 ==== */

void FUN_0001866c(uint param_1,int param_2,int *param_3,int *param_4)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int extraout_r1;
  uint extraout_r1_00;
  int extraout_r1_01;
  uint extraout_r1_02;
  int extraout_r1_03;
  uint extraout_r1_04;
  int extraout_r1_05;
  uint extraout_r1_06;
  int extraout_r1_07;
  int extraout_r1_08;
  undefined4 extraout_r1_09;
  int extraout_r1_10;
  int extraout_r1_11;
  uint extraout_r1_12;
  int *piVar8;
  int *piVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  code *pcVar15;
  uint in_fpscr;
  double dVar16;
  uint local_38 [2];
  uint local_30;
  int local_2c;
  
  iVar7 = DAT_000189c8;
  piVar9 = *(int **)(DAT_000189c0 + 0x18680 + DAT_000189c4);
  local_2c = *piVar9;
  iVar14 = *param_3;
LAB_000186f4:
  iVar10 = iVar14 + -1;
  if (iVar10 < 0) {
    iVar12 = 0;
    iVar14 = 0;
  }
  else {
    iVar5 = iVar14 + 0x578;
    if (param_1 < (uint)param_3[iVar5 * 2]) goto LAB_000186f2;
    if ((param_1 == param_3[iVar5 * 2]) &&
       (((iVar10 == 0 && (0 < param_3[iVar5 * 2 + 1])) ||
        (param_3[(iVar14 + 0x570) * 2 + 0xf] < param_3[iVar5 * 2 + 1])))) {
      iVar12 = 1;
      piVar8 = param_3 + (iVar14 + 0x56f) * 2 + 0x13;
      while (((iVar10 != 0 && (iVar10 = iVar10 + -1, piVar8[-1] == piVar8[-3] + 1)) &&
             (*piVar8 == piVar8[-2] + 1))) {
        iVar12 = iVar12 + 1;
        piVar8 = piVar8 + -2;
      }
    }
    else {
      iVar12 = 0;
    }
    iVar14 = param_3[iVar5 * 2 + 1];
  }
  local_38[0] = 0x7b2;
  uVar4 = __aeabi_uidiv(param_1,DAT_000189b4);
  uVar13 = uVar4;
  while( true ) {
    uVar11 = local_38[0];
    iVar10 = 0;
    if ((local_38[0] & 3) == 0) {
      __aeabi_idivmod(local_38[0],100);
      if (extraout_r1 == 0) {
        __aeabi_idivmod(uVar11,400);
        iVar10 = 1 - extraout_r1_00;
        if (1 < extraout_r1_00) {
          iVar10 = 0;
        }
      }
      else {
        iVar10 = 1;
      }
    }
    iVar5 = DAT_000189b4;
    if (uVar13 < *(uint *)(iVar7 + iVar10 * 4 + 0x18794)) break;
    iVar10 = __aeabi_uidiv(uVar13,0x16e);
    if (iVar10 == 0) {
      iVar10 = 1;
    }
    local_30 = uVar11;
    iVar10 = FUN_00017884(&local_30,iVar10);
    uVar11 = local_30;
    if (iVar10 != 0) goto LAB_0001899c;
    iVar10 = FUN_00018640(local_30 - 1);
    uVar3 = local_38[0];
    iVar5 = FUN_00018640(local_38[0] - 1);
    local_38[0] = uVar11;
    uVar13 = (uVar13 + (uVar11 - uVar3) * -0x16d) - (iVar10 - iVar5);
  }
  iVar10 = DAT_000189b4 * uVar4;
  dVar16 = (double)VectorUnsignedToFloat(DAT_000189b4 * uVar13,(byte)(in_fpscr >> 0x16) & 3);
  iVar7 = (int)(longlong)(dVar16 + 0.5);
  iVar6 = __aeabi_idiv(iVar7,DAT_000189b4);
  iVar2 = DAT_000189cc;
  for (pcVar15 = (code *)((param_2 - iVar14) + ((iVar7 + (param_1 - iVar10)) - iVar5 * iVar6));
      (int)pcVar15 < 0; pcVar15 = forensics_logworthy_async + (int)pcVar15) {
    iVar6 = iVar6 + -1;
  }
  for (; DAT_000189b8 < (int)pcVar15; pcVar15 = pcVar15 + -0x15180) {
    iVar6 = iVar6 + 1;
  }
  for (; iVar14 = DAT_000189d4, iVar7 = DAT_000189d0, iVar6 < 0;
      iVar6 = iVar6 + *(int *)(iVar2 + iVar7 * 4 + 0x188c6)) {
    iVar7 = FUN_00017884(local_38,0xffffffff);
    uVar13 = local_38[0];
    if (iVar7 != 0) goto LAB_0001899c;
    iVar7 = 0;
    if ((local_38[0] & 3) == 0) {
      __aeabi_idivmod(local_38[0],100);
      iVar7 = 1;
      if (extraout_r1_01 == 0) {
        __aeabi_idivmod(uVar13,400);
        iVar7 = 1 - extraout_r1_02;
        if (1 < extraout_r1_02) {
          iVar7 = 0;
        }
      }
    }
  }
  do {
    uVar13 = local_38[0];
    iVar10 = 0;
    uVar4 = local_38[0] & 3;
    if (uVar4 == 0) {
      __aeabi_idivmod(local_38[0],100);
      if (extraout_r1_05 == 0) {
        __aeabi_idivmod(uVar13,400);
        iVar10 = 1 - extraout_r1_06;
        if (1 < extraout_r1_06) {
          iVar10 = 0;
        }
      }
      else {
        iVar10 = 1;
      }
    }
    uVar1 = DAT_000189bc;
    if (iVar6 < *(int *)(iVar7 + iVar10 * 4 + 0x18914)) {
      param_4[5] = uVar13;
      iVar7 = FUN_00017884(param_4 + 5,uVar1);
      uVar13 = local_38[0];
      if (iVar7 == 0) {
        param_4[7] = iVar6;
        iVar7 = FUN_00018640(local_38[0] - 1);
        __aeabi_idivmod(uVar13 - 0x7b2,7);
        iVar14 = FUN_00018640(0x7b1);
        __aeabi_idivmod(((iVar7 + extraout_r1_07 + 4) - iVar14) + iVar6,7);
        param_4[6] = extraout_r1_08;
        if (extraout_r1_08 < 0) {
          param_4[6] = extraout_r1_08 + 7;
        }
        iVar7 = __aeabi_idiv(pcVar15,0xe10);
        param_4[2] = iVar7;
        __aeabi_idivmod(pcVar15,0xe10);
        iVar7 = __aeabi_idiv(extraout_r1_09,0x3c);
        param_4[1] = iVar7;
        __aeabi_idivmod(extraout_r1_09,0x3c);
        *param_4 = extraout_r1_10 + iVar12;
        if ((uVar13 & 3) == 0) {
          __aeabi_idivmod(uVar13,100);
          if (extraout_r1_11 == 0) {
            __aeabi_idivmod(uVar13,400);
            iVar7 = 1 - extraout_r1_12;
            if (1 < extraout_r1_12) {
              iVar7 = 0;
            }
          }
          else {
            iVar7 = 1;
          }
        }
        else {
          iVar7 = 0;
        }
        iVar14 = DAT_000189d8 + 0x18974;
        param_4[4] = 0;
        while( true ) {
          iVar10 = *(int *)(iVar7 * 0x30 + iVar14 + param_4[4] * 4);
          if (iVar6 < iVar10) break;
          iVar6 = iVar6 - iVar10;
          param_4[4] = param_4[4] + 1;
        }
        param_4[8] = 0;
        param_4[3] = iVar6 + 1;
        param_4[9] = param_2;
        goto LAB_0001899e;
      }
      break;
    }
    iVar10 = 0;
    if (uVar4 == 0) {
      __aeabi_idivmod(uVar13,100);
      if (extraout_r1_03 == 0) {
        __aeabi_idivmod(uVar13,400);
        iVar10 = 1 - extraout_r1_04;
        if (1 < extraout_r1_04) {
          iVar10 = 0;
        }
      }
      else {
        iVar10 = 1;
      }
    }
    iVar6 = iVar6 - *(int *)(iVar14 + iVar10 * 4 + 0x18916);
    iVar10 = FUN_00017884(local_38,1);
  } while (iVar10 == 0);
LAB_0001899c:
  param_4 = (int *)0x0;
LAB_0001899e:
  if (local_2c != *piVar9) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(param_4);
  }
  return;
LAB_000186f2:
  iVar14 = iVar10;
  goto LAB_000186f4;
}


/* ==== FUN_000189dc @ 000189dc size=280 ==== */

void FUN_000189dc(uint *param_1,undefined4 param_2,int param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  uint *local_28;
  int local_24;
  int iStack_20;
  
  iVar8 = DAT_00018afc + 0x189ee;
  puVar6 = (uint *)*param_1;
  piVar3 = *(int **)(iVar8 + DAT_00018b00);
  local_24 = *piVar3;
  if (param_4 == 0) {
    param_4 = DAT_00018b04 + 0x18a00;
  }
  iStack_20 = param_3;
  if (((*(int *)(param_4 + 0x10) == 0) || (*(uint *)(param_4 + 0x18) <= puVar6)) &&
     ((*(int *)(param_4 + 0x14) == 0 ||
      (puVar6 <= *(uint *)(param_4 + (*(int *)(param_4 + 4) + 5) * 4))))) {
    if ((*(int *)(param_4 + 4) == 0) || (puVar6 < *(uint *)(param_4 + 0x18))) {
      uVar2 = 0;
      uVar5 = uVar2;
      do {
        if (*(int *)(param_4 + uVar2 + 0x178c) == 0) goto LAB_00018aac;
        uVar5 = uVar5 + 1;
        uVar2 = uVar2 + 0x14;
      } while ((int)uVar5 < *(int *)(param_4 + 8));
      uVar5 = 0;
    }
    else {
      iVar4 = 1;
      iVar1 = *(int *)(param_4 + 4);
      while (iVar7 = iVar1, iVar4 < iVar7) {
        iVar1 = iVar4 + iVar7 >> 1;
        if (*(uint *)(param_4 + (iVar1 + 6) * 4) <= puVar6) {
          iVar4 = iVar1 + 1;
          iVar1 = iVar7;
        }
      }
      uVar5 = (uint)*(byte *)(param_4 + iVar4 + 0x12d7);
    }
LAB_00018aac:
    iVar1 = uVar5 * 0x14 + 0x1788;
    iVar7 = param_4 + iVar1;
    local_28 = param_1;
    iVar1 = FUN_0001866c(puVar6,*(undefined4 *)(param_4 + iVar1),param_4,param_3);
    iVar4 = *(int *)(iVar7 + 4);
    *(int *)(param_3 + 0x20) = iVar4;
    param_4 = param_4 + *(int *)(iVar7 + 8) + 0x2b88;
    *(int *)(*(int *)(iVar8 + DAT_00018b08) + iVar4 * 4) = param_4;
    *(int *)(param_3 + 0x28) = param_4;
  }
  else {
    if (puVar6 < *(uint **)(param_4 + 0x18)) {
      iVar8 = DAT_00018af4;
    }
    else {
      iVar8 = DAT_00018af8;
    }
    local_28 = (uint *)((int)puVar6 + iVar8);
    if ((local_28 < *(uint **)(param_4 + 0x18)) ||
       (*(uint **)(param_4 + (*(int *)(param_4 + 4) + 5) * 4) < local_28)) {
      iVar1 = 0;
    }
    else {
      iVar1 = FUN_000189dc(&local_28,param_2,param_3,param_4);
      if (iVar1 == param_3) {
        if (puVar6 < *(uint *)(param_4 + 0x18)) {
          iVar8 = *(int *)(param_3 + 0x14) + -400;
        }
        else {
          iVar8 = *(int *)(param_3 + 0x14) + 400;
        }
        *(int *)(iVar1 + 0x14) = iVar8;
      }
    }
  }
  if (local_24 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== FUN_00018b0c @ 00018b0c size=26 ==== */

void FUN_00018b0c(void)

{
  if (**(int **)(DAT_00018b24 + 0x18b14 + DAT_00018b28) == 0) {
    return;
  }
  (*(code *)PTR_pthread_mutex_lock_000252a4)(DAT_00018b2c + 0x18b22);
  return;
}


/* ==== FUN_00018b30 @ 00018b30 size=24 ==== */

void FUN_00018b30(void)

{
  if (**(int **)(DAT_00018b48 + 0x18b38 + DAT_00018b4c) == 0) {
    return;
  }
  (*(code *)PTR_pthread_mutex_unlock_00025280)(DAT_00018b50 + 0x18b46);
  return;
}


/* ==== FUN_00018b54 @ 00018b54 size=38 ==== */

void FUN_00018b54(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_00018b7c + 0x18c02;
  iVar1 = FUN_00018088(iVar2,param_1,1);
  if (iVar1 == 0) {
    return;
  }
  FUN_00017d00(iVar2,param_1,1,param_4);
  return;
}


/* ==== FUN_00018b80 @ 00018b80 size=76 ==== */

void FUN_00018b80(undefined4 *param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = DAT_00018bd0;
  if (*(int *)(DAT_00018bcc + 0x19166) == 0) {
    *(undefined4 *)(DAT_00018bcc + 0x19166) = 1;
    FUN_00018b54(iVar1 + 0x19706);
  }
  iVar1 = DAT_00018bd4;
  FUN_0001866c(*param_1,param_2,DAT_00018bd4 + 0x1971a,param_3,param_4);
  iVar1 = iVar1 + 0x1c2a2;
  if (param_2 != 0) {
    iVar1 = DAT_00018bd8 + 0x18bca;
  }
  *(int *)(param_3 + 0x28) = iVar1;
  return;
}


/* ==== FUN_00018bdc @ 00018bdc size=540 ==== */

void FUN_00018bdc(void)

{
  int *piVar1;
  char *pcVar2;
  int iVar3;
  size_t sVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  undefined4 *puVar10;
  int iVar11;
  int iVar12;
  char *pcVar13;
  int iVar14;
  
  pcVar2 = getenv((char *)(DAT_00018cc8 + 0x18be4));
  iVar8 = DAT_00018ccc;
  if (pcVar2 == (char *)0x0) {
    pcVar2 = (char *)(DAT_00018ccc + 0x191d2);
    iVar3 = __system_property_get(DAT_00018cd0 + 0x18bf8,pcVar2);
    if (0 < iVar3) goto LAB_00018c02;
    if (*(int *)(iVar8 + 0x1922e) < 0) {
      return;
    }
    *(undefined4 *)(iVar8 + 0x1922e) = 0xffffffff;
    iVar8 = DAT_00018cd8 + 0x18c22;
    iVar3 = FUN_00018088(0,iVar8,1);
    if (iVar3 == 0) goto LAB_00017b9c;
  }
  else {
LAB_00018c02:
    if ((0 < *(int *)(DAT_00018cd4 + 0x19244)) &&
       (iVar8 = strcmp((char *)(DAT_00018cd4 + 0x19248),pcVar2), iVar8 == 0)) {
      return;
    }
    sVar4 = strlen(pcVar2);
    iVar8 = DAT_00018cdc;
    *(uint *)(DAT_00018cdc + 0x1928c) = (uint)(sVar4 < 0x100);
    if (sVar4 < 0x100 != 0) {
      strcpy((char *)(iVar8 + 0x19290),pcVar2);
    }
    iVar3 = DAT_00018ce4;
    iVar8 = DAT_00018ce0;
    if (*pcVar2 == '\0') {
      *(undefined4 *)(DAT_00018ce0 + 0x18c6c) = 0;
      *(undefined4 *)(iVar8 + 0x18c70) = 0;
      *(undefined4 *)(iVar8 + 0x18c74) = 0;
      *(undefined4 *)(iVar8 + 0x1a3f8) = 0;
      *(undefined4 *)(iVar8 + 0x1a3f4) = 0;
      *(undefined4 *)(iVar8 + 0x1a3fc) = 0;
      strcpy((char *)(iVar8 + 0x1b7f4),(char *)(iVar3 + 0x18d16));
      goto LAB_00017b9c;
    }
    iVar3 = DAT_00018ce8 + 0x18c94;
    iVar8 = FUN_00018088(pcVar2,iVar3,1);
    if ((iVar8 == 0) || ((*pcVar2 != ':' && (iVar8 = FUN_00017d00(pcVar2,iVar3,0), iVar8 == 0))))
    goto LAB_00017b9c;
    iVar8 = DAT_00018cec + 0x18cb4;
  }
  FUN_00018b54(iVar8);
LAB_00017b9c:
  iVar3 = DAT_00017cd4;
  iVar7 = DAT_00017ccc + 0x17bac;
  piVar5 = *(int **)(iVar7 + DAT_00017cd0);
  iVar8 = DAT_00017cd8 + 0x17bb6;
  *piVar5 = iVar8;
  piVar5[1] = iVar8;
  puVar10 = *(undefined4 **)(iVar7 + DAT_00017cdc);
  uVar9 = 0;
  iVar8 = 0;
  iVar6 = DAT_00017ce0 + 0x17bc6;
  *puVar10 = 0;
  iVar14 = DAT_00017ce4;
  piVar1 = *(int **)(iVar7 + iVar3);
  *piVar1 = 0;
  iVar14 = *(int *)(iVar14 + 0x17bda);
  for (iVar3 = 0; iVar3 < iVar14; iVar3 = iVar3 + 1) {
    iVar11 = iVar3 * 0x14 + 0x1788;
    iVar12 = iVar6 + iVar11;
    iVar7 = *(int *)(iVar12 + 4);
    if (iVar7 != 0) {
      uVar9 = 1;
    }
    piVar5[iVar7] = *(int *)(iVar12 + 8) + 0x2b88 + iVar6;
    if ((iVar3 == 0) || (iVar7 == 0)) {
      iVar8 = -*(int *)(iVar6 + iVar11);
    }
  }
  *puVar10 = uVar9;
  iVar14 = DAT_00017cec;
  iVar3 = DAT_00017ce8;
  *piVar1 = iVar8;
  iVar3 = *(int *)(iVar3 + 0x17c24);
  iVar14 = iVar14 + 0x17c24;
  for (iVar8 = 0; iVar6 = DAT_00017cf0, iVar8 < iVar3; iVar8 = iVar8 + 1) {
    iVar6 = iVar14 + (uint)*(byte *)(iVar14 + iVar8 + 0x12d8) * 0x14 + 0x1788;
    piVar5[*(int *)(iVar6 + 4)] = iVar14 + *(int *)(iVar6 + 8) + 0x2b88;
  }
  iVar3 = DAT_00017cf0 + 0x17c5c;
  pcVar2 = (char *)(DAT_00017cf4 + 0x17c5e);
  for (iVar8 = 0; iVar14 = DAT_00017cf8, iVar8 < *(int *)(iVar6 + 0x17c68); iVar8 = iVar8 + 1) {
    iVar14 = iVar3 + iVar8;
    pcVar13 = strchr(pcVar2,(int)*(char *)(iVar14 + 0x2b88));
    if (pcVar13 == (char *)0x0) {
      *(undefined1 *)(iVar14 + 0x2b88) = 0x5f;
    }
  }
  iVar3 = DAT_00017cf8 + 0x17c8c;
  pcVar2 = (char *)(DAT_00017cfc + 0x17c8e);
  for (iVar8 = 0; iVar8 < *(int *)(iVar14 + 0x17c94); iVar8 = iVar8 + 1) {
    iVar6 = *(int *)(iVar8 * 0x14 + iVar3 + 0x1790);
    pcVar13 = (char *)(iVar6 + 0x2b88 + iVar3);
    sVar4 = strlen(pcVar13);
    if ((0x10 < sVar4) && (iVar7 = strcmp(pcVar13,pcVar2), iVar7 != 0)) {
      *(undefined1 *)(iVar3 + iVar6 + 0x2b98) = 0;
    }
  }
  return;
}


/* ==== FUN_00018cf0 @ 00018cf0 size=100 ==== */

int FUN_00018cf0(char *param_1,void *param_2)

{
  int iVar1;
  int iVar2;
  void *__dest;
  char *pcVar3;
  
  iVar1 = DAT_00018d54;
  FUN_00018b0c();
  pcVar3 = *(char **)(iVar1 + 0x19440);
  if ((pcVar3 == (char *)0x0) || (iVar2 = strcmp(param_1,pcVar3), iVar2 != 0)) {
    iVar2 = FUN_00018088(param_1,param_2,1);
    iVar1 = DAT_00018d58;
    if (iVar2 != 0) goto LAB_00018d4c;
    free(*(void **)(timegm + DAT_00018d58 + 6));
    pcVar3 = strdup(param_1);
    *(char **)(timegm + iVar1 + 6) = pcVar3;
    __dest = (void *)(iVar1 + 0x19470);
  }
  else {
    iVar2 = 0;
    __dest = param_2;
    param_2 = (void *)(iVar1 + 0x19444);
  }
  memcpy(__dest,param_2,0x2d58);
LAB_00018d4c:
  FUN_00018b30();
  return iVar2;
}


/* ==== FUN_00018d5c @ 00018d5c size=888 ==== */

void FUN_00018d5c(uint *param_1,code *param_2,undefined4 *param_3,int param_4,int param_5)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int extraout_r1;
  uint extraout_r1_00;
  int extraout_r1_01;
  uint extraout_r1_02;
  int extraout_r1_03;
  uint extraout_r1_04;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  uint uVar11;
  int iVar12;
  uint local_a0;
  uint uStack_9c;
  uint uStack_98;
  uint local_94;
  uint local_90;
  uint local_8c;
  uint uStack_88;
  uint uStack_84;
  uint local_80;
  uint uStack_7c;
  uint uStack_78;
  undefined1 auStack_70 [32];
  uint local_50;
  uint local_40 [2];
  uint local_38 [2];
  uint local_30;
  int local_2c;
  
  piVar10 = *(int **)(DAT_000190d8 + 0x18d74 + DAT_000190dc);
  local_2c = *piVar10;
  *param_3 = 0;
  local_a0 = *param_1;
  uStack_9c = param_1[1];
  uStack_98 = param_1[2];
  local_94 = param_1[3];
  local_90 = param_1[4];
  local_8c = param_1[5];
  uStack_88 = param_1[6];
  uStack_84 = param_1[7];
  local_80 = param_1[8];
  uStack_7c = param_1[9];
  uStack_78 = param_1[10];
  if ((param_4 == 0) || (iVar1 = FUN_000178c4(&uStack_9c,&local_a0,0x3c), iVar1 == 0)) {
    iVar1 = FUN_000178c4(&uStack_98,&uStack_9c,0x3c);
    if ((iVar1 == 0) &&
       (iVar1 = FUN_000178c4(&local_94,&uStack_98,0x18), uVar11 = local_90, iVar1 == 0)) {
      local_40[0] = local_8c;
      if ((int)local_90 < 0) {
        uVar2 = __aeabi_idiv(~local_90,0xc);
        uVar2 = ~uVar2;
      }
      else {
        uVar2 = __aeabi_idiv(local_90,0xc);
      }
      local_90 = uVar11 + uVar2 * -0xc;
      iVar1 = FUN_000178a4(local_40);
      if ((iVar1 == 0) && (iVar3 = FUN_000178a4(local_40,0x76c), iVar1 = DAT_000190e0, iVar3 == 0))
      {
        while (iVar3 = DAT_000190e4, (int)local_94 < 1) {
          iVar3 = FUN_000178a4(local_40,0xffffffff);
          uVar11 = local_94;
          if (iVar3 != 0) goto LAB_000190bc;
          uVar2 = local_40[0];
          if (1 < (int)local_90) {
            uVar2 = local_40[0] + 1;
          }
          iVar3 = 0;
          if ((uVar2 & 3) == 0) {
            __aeabi_idivmod(uVar2,100);
            iVar3 = 1;
            if (extraout_r1 == 0) {
              __aeabi_idivmod(uVar2,400);
              iVar3 = 1 - extraout_r1_00;
              if (1 < extraout_r1_00) {
                iVar3 = 0;
              }
            }
          }
          local_94 = uVar11 + *(int *)(iVar1 + iVar3 * 4 + 0x18ee8);
        }
LAB_00018ebc:
        uVar11 = local_94;
        if (0x16e < (int)local_94) goto LAB_00018e6e;
        iVar1 = DAT_000190e8 + 0x18ed0;
        do {
          uVar11 = local_40[0];
          uVar2 = local_40[0] & 3;
          __aeabi_idivmod(local_40[0],100);
          __aeabi_idivmod(uVar11,400);
          do {
            iVar3 = 0;
            if (((uVar2 == 0) && (iVar3 = 1, extraout_r1_03 == 0)) &&
               (iVar3 = 1 - extraout_r1_04, 1 < extraout_r1_04)) {
              iVar3 = 0;
            }
            iVar3 = *(int *)(iVar1 + (iVar3 * 0xc + local_90) * 4);
            if ((int)local_94 <= iVar3) {
              iVar1 = FUN_000178a4(local_40,DAT_000190d4);
              if (iVar1 != 0) goto LAB_000190bc;
              local_8c = local_40[0];
              if (local_a0 < 0x3c) {
                uVar11 = 0;
              }
              else if ((int)local_40[0] < 0x46) {
                iVar1 = FUN_00017884(&local_a0,0xffffffc5);
                uVar11 = local_a0;
                if (iVar1 != 0) goto LAB_000190bc;
                local_a0 = 0x3b;
              }
              else {
                uVar11 = local_a0;
                local_a0 = 0;
              }
              uVar2 = 0;
              uVar6 = 0xffffffff;
              goto LAB_00018f6e;
            }
            local_90 = local_90 + 1;
            local_94 = local_94 - iVar3;
          } while ((int)local_90 < 0xc);
          local_90 = 0;
          iVar3 = FUN_000178a4(local_40,1);
        } while (iVar3 == 0);
      }
    }
  }
  goto LAB_000190bc;
LAB_00018e6e:
  iVar1 = 0;
  uVar2 = local_40[0];
  if (1 < (int)local_90) {
    uVar2 = local_40[0] + 1;
  }
  if ((uVar2 & 3) == 0) {
    __aeabi_idivmod(uVar2,100);
    if (extraout_r1_01 == 0) {
      __aeabi_idivmod(uVar2,400);
      iVar1 = 1 - extraout_r1_02;
      if (1 < extraout_r1_02) {
        iVar1 = 0;
      }
    }
    else {
      iVar1 = 1;
    }
  }
  local_94 = uVar11 - *(int *)(iVar3 + iVar1 * 4 + 0x18f3e);
  iVar1 = FUN_000178a4(local_40,1);
  if (iVar1 != 0) goto LAB_000190bc;
  goto LAB_00018ebc;
code_r0x00018fca:
  uVar6 = local_30;
  if (iVar1 < 1) {
    uVar2 = local_30;
    uVar6 = uVar7;
  }
LAB_00018f6e:
  local_30 = (uVar2 >> 1) + (uVar6 >> 1);
  if (local_30 < uVar2) {
    local_30 = uVar2;
  }
  else if (uVar6 < local_30) {
    local_30 = uVar6;
  }
  iVar1 = (*param_2)(&local_30,0,auStack_70,param_5);
  if (iVar1 == 0) {
    uVar7 = uVar6;
    if (local_30 == 0) {
      iVar1 = -1;
    }
    else {
      iVar1 = 1;
    }
LAB_00018fa8:
    if (local_30 == uVar2) {
      if (uVar2 == 0xffffffff) {
        uVar11 = 0xffffffff;
        goto LAB_000190c0;
      }
      uVar2 = uVar2 + 1;
      local_30 = uVar2;
    }
    else if (local_30 == uVar7) {
      if (uVar7 == 0) goto LAB_000190bc;
      uVar7 = uVar7 - 1;
      local_30 = uVar7;
    }
    if (uVar2 <= uVar7) goto code_r0x00018fca;
    goto LAB_000190bc;
  }
  iVar1 = entry(auStack_70);
  uVar7 = uVar6;
  if (iVar1 != 0) goto LAB_00018fa8;
  if ((-1 < (int)local_80) && (local_50 != local_80)) {
    if (param_5 == 0) {
      if (param_2 == (code *)(DAT_000190ec + 0x18fec)) {
        param_5 = DAT_000190f0 + 0x18ff4;
      }
      else {
        param_5 = DAT_000190f4 + 0x19b62;
      }
    }
    iVar1 = *(int *)(param_5 + 8);
    iVar12 = 0x14;
    iVar3 = param_5 + iVar1 * 0x14 + 0x1788;
    while (iVar1 = iVar1 + -1, -1 < iVar1) {
      if (*(uint *)(iVar3 + -0x10) == local_80) {
        iVar8 = *(int *)(param_5 + 8);
        iVar9 = param_5 + iVar12 * iVar8 + 0x1788;
        while (iVar8 = iVar8 + -1, -1 < iVar8) {
          if (*(uint *)(iVar9 + -0x10) != local_80) {
            local_38[0] = (local_30 - *(int *)(iVar3 + -0x14)) + *(int *)(iVar9 + -0x14);
            iVar4 = (*param_2)(local_38,0,auStack_70,param_5);
            if (((iVar4 != 0) && (iVar4 = entry(auStack_70), iVar4 == 0)) && (local_50 == local_80))
            {
              local_30 = local_38[0];
              goto LAB_0001908a;
            }
          }
          iVar9 = iVar9 + -0x14;
        }
      }
      iVar3 = iVar3 + -0x14;
    }
    goto LAB_000190bc;
  }
LAB_0001908a:
  local_38[0] = uVar11 + local_30;
  uVar11 = uVar11 >> 0x1f;
  if (local_38[0] < local_30) {
    uVar11 = uVar11 ^ 1;
  }
  if (uVar11 == 0) {
    local_30 = local_38[0];
    iVar1 = (*param_2)(&local_30);
    uVar5 = 1;
    if (iVar1 == 0) {
      uVar5 = *param_3;
    }
    *param_3 = uVar5;
    uVar11 = local_30;
    goto LAB_000190c0;
  }
LAB_000190bc:
  uVar11 = 0xffffffff;
LAB_000190c0:
  if (local_2c != *piVar10) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar11);
  }
  return;
}


/* ==== FUN_000190f8 @ 000190f8 size=430 ==== */

void FUN_000190f8(int *param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  int *local_848;
  int local_838;
  undefined4 uStack_834;
  int local_830 [256];
  int iStack_430;
  uint local_42c [256];
  int local_2c;
  
  piVar7 = *(int **)(DAT_000192a8 + 0x1910a + DAT_000192ac);
  local_2c = *piVar7;
  if (1 < param_1[8]) {
    param_1[8] = 1;
  }
  uVar1 = FUN_00018d5c(param_1,param_2,&local_838,0,param_3);
  if (local_838 == 0) {
    uVar1 = FUN_00018d5c(param_1,param_2,&local_838,1,param_3);
  }
  if ((local_838 == 0) && (-1 < param_1[8])) {
    if (param_3 == 0) {
      if (param_2 == DAT_000192b0 + 0x1915a) {
        param_3 = DAT_000192b4 + 0x19162;
      }
      else {
        param_3 = DAT_000192b8 + 0x19cd0;
      }
    }
    iVar2 = *(int *)(param_3 + 8);
    puVar5 = &uStack_834;
    for (iVar8 = 0; iVar8 < iVar2; iVar8 = iVar8 + 1) {
      puVar5 = puVar5 + 1;
      *puVar5 = 0;
    }
    iVar2 = *(int *)(param_3 + 4);
    iVar8 = 0;
    while (iVar2 = iVar2 + -1, -1 < iVar2) {
      uVar10 = (uint)*(byte *)(param_3 + iVar2 + 0x12d8);
      if (local_830[uVar10] == 0) {
        local_830[uVar10] = 1;
        local_42c[iVar8] = uVar10;
        iVar8 = iVar8 + 1;
      }
    }
    for (iVar2 = 0; iVar2 < iVar8; iVar2 = iVar2 + 1) {
      iVar9 = local_42c[iVar2] * 0x14 + param_3;
      if (*(int *)(iVar9 + 0x178c) == param_1[8]) {
        iVar12 = 0;
        local_848 = &iStack_430;
        do {
          uVar10 = param_1[8];
          local_848 = local_848 + 1;
          iVar3 = *local_848;
          iVar6 = iVar3 * 0x14 + param_3;
          if (*(uint *)(iVar6 + 0x178c) != uVar10) {
            iVar11 = 1 - uVar10;
            iVar6 = *(int *)(iVar6 + 0x1788);
            if (1 < uVar10) {
              iVar11 = 0;
            }
            iVar4 = *(int *)(iVar9 + 0x1788);
            param_1[8] = iVar11;
            *param_1 = *param_1 + (iVar6 - iVar4);
            uVar1 = FUN_00018d5c(param_1,param_2,&local_838,0,param_3);
            if (local_838 == 0) {
              uVar1 = FUN_00018d5c(param_1,param_2,&local_838,1,param_3);
            }
            if (local_838 != 0) goto LAB_00019288;
            *param_1 = *param_1 +
                       (*(int *)(iVar9 + 0x1788) - *(int *)(iVar3 * 0x14 + param_3 + 0x1788));
            iVar3 = 1 - param_1[8];
            if (1 < (uint)param_1[8]) {
              iVar3 = 0;
            }
            param_1[8] = iVar3;
          }
          iVar12 = iVar12 + 1;
        } while (iVar12 < iVar8);
      }
    }
    uVar1 = 0xffffffff;
  }
LAB_00019288:
  if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== tzset @ 000192bc size=16 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void tzset(void)

{
  FUN_00018b0c();
  FUN_00018bdc();
  FUN_00018b30();
  return;
}


/* ==== localtime_r @ 000192cc size=36 ==== */

tm * localtime_r(time_t *__timer,tm *__tp)

{
  tm *ptVar1;
  
  FUN_00018b0c();
  FUN_00018bdc();
  ptVar1 = (tm *)FUN_000189dc(__timer,0,__tp,0);
  FUN_00018b30();
  return ptVar1;
}


/* ==== localtime @ 000192f0 size=14 ==== */

tm * localtime(time_t *__timer)

{
  tm *ptVar1;
  
  ptVar1 = localtime_r(__timer,(tm *)(DAT_000192fc + 0x194aa));
  return ptVar1;
}


/* ==== gmtime_r @ 00019300 size=32 ==== */

tm * gmtime_r(time_t *__timer,tm *__tp)

{
  tm *ptVar1;
  
  FUN_00018b0c();
  ptVar1 = (tm *)FUN_00018b80(__timer,0,__tp,0);
  FUN_00018b30();
  return ptVar1;
}


/* ==== gmtime @ 00019320 size=14 ==== */

tm * gmtime(time_t *__timer)

{
  tm *ptVar1;
  
  ptVar1 = (tm *)(*(code *)&LAB_00015450)(__timer,DAT_0001932c + 0x194da);
  return ptVar1;
}


/* ==== ctime @ 00019330 size=16 ==== */

char * ctime(time_t *__timer)

{
  char *pcVar1;
  
  localtime(__timer);
                    /* WARNING: Could not recover jumptable at 0x00014bf4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pcVar1 = (char *)(*(code *)PTR_asctime_00025078)();
  return pcVar1;
}


/* ==== ctime_r @ 0001933e size=46 ==== */

char * ctime_r(time_t *__timer,char *__buf)

{
  tm *__tp;
  char *pcVar1;
  int *piVar2;
  tm tStack_40;
  int local_14;
  
  piVar2 = *(int **)(DAT_0001936c + 0x1934a + DAT_00019370);
  local_14 = *piVar2;
  __tp = localtime_r(__timer,&tStack_40);
  pcVar1 = asctime_r(__tp,__buf);
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return pcVar1;
}


/* ==== mktime @ 00019374 size=34 ==== */

time_t mktime(tm *__tp)

{
  time_t tVar1;
  
  FUN_00018b0c();
  FUN_00018bdc();
  tVar1 = FUN_000190f8(__tp,DAT_00019398 + 0x1938a,0);
  FUN_00018b30();
  return tVar1;
}


/* ==== mktime_tz @ 0001939c size=82 ==== */

void mktime_tz(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  undefined1 auStack_2d6c [11608];
  int local_14;
  
  piVar2 = *(int **)(DAT_000193f0 + 0x193aa + DAT_000193f4);
  local_14 = *piVar2;
  iVar1 = FUN_00018cf0(param_2,auStack_2d6c);
  if (iVar1 != 0) {
    FUN_00018b54(auStack_2d6c);
  }
  FUN_000190f8(param_1,DAT_000193f8 + 0x193d2,auStack_2d6c);
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== localtime_tz @ 000193fc size=86 ==== */

void localtime_tz(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  undefined1 auStack_2d6c [11608];
  int local_14;
  
  piVar2 = *(int **)(DAT_00019454 + 0x1940c + DAT_00019458);
  local_14 = *piVar2;
  iVar1 = FUN_00018cf0(param_3,auStack_2d6c);
  if (iVar1 != 0) {
    FUN_00018b54(auStack_2d6c);
  }
  FUN_000189dc(param_1,0,param_2,auStack_2d6c);
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== timelocal @ 0001945c size=12 ==== */

time_t timelocal(tm *__tp)

{
  time_t tVar1;
  
  __tp->tm_isdst = -1;
  tVar1 = (*(code *)PTR_mktime_000252ec)();
  return tVar1;
}


/* ==== timegm @ 00019466 size=34 ==== */

time_t timegm(tm *__tp)

{
  time_t tVar1;
  
  __tp->tm_isdst = 0;
  FUN_00018b0c();
  tVar1 = FUN_000190f8(__tp,DAT_00019488 + 0x1947c,0);
  FUN_00018b30();
  return tVar1;
}


/* ==== time2posix @ 0001948c size=22 ==== */

int time2posix(int param_1)

{
  int iVar1;
  int iVar2;
  int local_c;
  
  local_c = param_1;
  tzset();
  iVar1 = local_c;
  iVar2 = FUN_000178f6(&local_c);
  return iVar1 - iVar2;
}


/* ==== posix2time @ 000194a2 size=122 ==== */

void posix2time(uint param_1,undefined4 param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  uint local_24;
  int local_20;
  int local_1c;
  
  piVar4 = *(int **)(DAT_0001951c + 0x194b0 + DAT_00019520);
  local_1c = *piVar4;
  local_24 = param_1;
  local_20 = param_3;
  tzset();
  uVar1 = local_24;
  iVar2 = FUN_000178f6(&local_24);
  local_20 = iVar2 + uVar1;
  iVar3 = FUN_000178f6(&local_20);
  uVar5 = (iVar2 + uVar1) - iVar3;
  if (uVar5 < uVar1) {
    do {
      iVar2 = local_20;
      iVar6 = local_20 + 1;
      local_20 = iVar6;
      iVar3 = FUN_000178f6(&local_20);
      uVar5 = iVar6 - iVar3;
    } while (uVar5 < uVar1);
LAB_00019500:
    if (uVar1 != uVar5) goto LAB_00019506;
  }
  else if (uVar5 != uVar1) {
    do {
      iVar2 = local_20;
      iVar6 = local_20 + -1;
      local_20 = iVar6;
      iVar3 = FUN_000178f6(&local_20);
      uVar5 = iVar6 - iVar3;
    } while (uVar1 < uVar5);
    goto LAB_00019500;
  }
  iVar2 = local_20;
LAB_00019506:
  if (local_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar2);
  }
  return;
}


/* ==== FUN_00019524 @ 00019524 size=128 ==== */

undefined4 FUN_00019524(undefined4 *param_1,int *param_2,int param_3,int param_4)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  
  if (9 < (byte)(*(char *)*param_1 - 0x30U)) {
    return 0;
  }
  iVar3 = 0;
  iVar2 = param_4;
  do {
    pbVar4 = (byte *)*param_1;
    bVar1 = *pbVar4;
    *param_1 = pbVar4 + 1;
    iVar3 = iVar3 * 10 + (bVar1 - 0x30);
    iVar2 = __aeabi_idiv(iVar2,10);
    if ((param_4 < iVar3 * 10 || iVar2 == 0) || (pbVar4[1] < 0x30)) break;
  } while (pbVar4[1] < 0x3a);
  if (param_4 < iVar3 || iVar3 < param_3) {
    return 0;
  }
  *param_2 = iVar3;
  return 1;
}


/* ==== FUN_000195a4 @ 000195a4 size=980 ==== */

void FUN_000195a4(byte *param_1,byte *param_2,byte **param_3,int *param_4)

{
  byte bVar1;
  ushort uVar2;
  byte *pbVar3;
  byte **ppbVar4;
  int iVar5;
  undefined4 uVar6;
  int *piVar7;
  char *pcVar8;
  byte *pbVar9;
  undefined4 uVar10;
  uint uVar11;
  byte *pbVar12;
  byte *pbVar13;
  size_t __n;
  char *__s1;
  int iVar14;
  int iVar15;
  int iVar16;
  char *__s1_00;
  byte *local_38 [2];
  byte *local_30;
  int local_2c;
  
  __n = 0;
  iVar15 = DAT_00019a24 + 0x195c0;
  piVar7 = *(int **)(iVar15 + DAT_00019a28);
  __s1 = (char *)(DAT_00019a2c + 0x195ca);
  __s1_00 = (char *)(DAT_00019a30 + 0x195d4);
  local_2c = *piVar7;
  iVar16 = DAT_00019a34 + 0x195dc;
  iVar14 = DAT_00019a38 + 0x195e0;
  local_38[0] = param_1;
LAB_000199d4:
  pbVar12 = local_38[0];
  uVar11 = (uint)*param_2;
  if (uVar11 == 0) {
    pbVar12 = (byte *)param_4[1];
    if (pbVar12 != (byte *)0xffffffff) {
      if (*param_4 == 0x76c) {
        if ((int)pbVar12 < 0x45) {
          pbVar12 = pbVar12 + 100;
        }
      }
      else {
        pbVar12 = pbVar12 + *param_4 + -0x76c;
      }
      param_3[5] = pbVar12;
    }
    pbVar13 = local_38[0];
LAB_00019a08:
    if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
      __stack_chk_fail(pbVar13);
    }
    return;
  }
  iVar5 = **(int **)(iVar15 + DAT_00019a3c);
  uVar2 = *(ushort *)(iVar5 + uVar11 * 2);
  pbVar13 = (byte *)(uVar2 & 0x144);
  if ((uVar2 & 0x144) != 0) {
    while ((*(ushort *)(iVar5 + (uint)*local_38[0] * 2) & 0x144) != 0) {
      local_38[0] = local_38[0] + 1;
    }
    param_2 = param_2 + 1;
    goto LAB_000199d4;
  }
  pbVar9 = param_2 + 1;
  if (uVar11 != 0x25) {
switchD_00019640_caseD_25:
    param_2 = pbVar9;
    pbVar12 = local_38[0] + 1;
    bVar1 = *local_38[0];
    local_38[0] = pbVar12;
    if (uVar11 != bVar1) goto switchD_00019640_caseD_26;
    goto LAB_000199d4;
  }
LAB_0001962a:
  uVar11 = (uint)param_2[1];
  pbVar3 = param_2 + 1;
  param_2 = param_2 + 2;
  pbVar9 = param_2;
  switch(uVar11) {
  case 0x25:
    goto switchD_00019640_caseD_25;
  default:
    goto switchD_00019640_caseD_26;
  case 0x41:
  case 0x61:
    if (pbVar13 != (byte *)0x0) goto switchD_00019640_caseD_26;
    goto LAB_000197e0;
  case 0x42:
  case 0x62:
  case 0x68:
    if (pbVar13 != (byte *)0x0) goto switchD_00019640_caseD_26;
    goto LAB_0001983c;
  case 0x43:
    if (((uint)pbVar13 & 0xfffffffe) != 0) goto switchD_00019640_caseD_26;
    iVar5 = FUN_00019524(local_38,&local_30,0,99);
    if (iVar5 == 0) goto LAB_00019a02;
    *param_4 = (int)local_30 * 100;
    goto LAB_000199d4;
  case 0x44:
    if (pbVar13 == (byte *)0x0) {
      iVar5 = DAT_00019a44 + 0x19730;
      goto LAB_00019758;
    }
    goto switchD_00019640_caseD_26;
  case 0x45:
    if (pbVar13 == (byte *)0x0) {
      pbVar13 = (byte *)0x1;
      goto LAB_00019628;
    }
    goto switchD_00019640_caseD_26;
  case 0x48:
    goto switchD_00019640_caseD_48;
  case 0x49:
    goto switchD_00019640_caseD_49;
  case 0x4d:
    if (((uint)pbVar13 & 0xfffffffd) != 0) goto switchD_00019640_caseD_26;
    ppbVar4 = param_3 + 1;
    uVar10 = 0x3b;
    uVar6 = 0;
    break;
  case 0x4f:
    if (pbVar13 != (byte *)0x0) goto switchD_00019640_caseD_26;
    pbVar13 = (byte *)0x2;
LAB_00019628:
    param_2 = pbVar3;
    goto LAB_0001962a;
  case 0x52:
    if (pbVar13 == (byte *)0x0) {
      iVar5 = DAT_00019a48 + 0x1973e;
      goto LAB_00019758;
    }
    goto switchD_00019640_caseD_26;
  case 0x53:
    if (((uint)pbVar13 & 0xfffffffd) != 0) goto switchD_00019640_caseD_26;
    uVar10 = 0x3d;
    uVar6 = 0;
    ppbVar4 = param_3;
    break;
  case 0x54:
    if (pbVar13 == (byte *)0x0) {
      iVar5 = DAT_00019a50 + 0x1975a;
      goto LAB_00019758;
    }
    goto switchD_00019640_caseD_26;
  case 0x55:
  case 0x57:
    if (((uint)pbVar13 & 0xfffffffd) != 0) goto switchD_00019640_caseD_26;
    uVar10 = 0x35;
    uVar6 = 0;
    ppbVar4 = &local_30;
    break;
  case 0x58:
    if (((uint)pbVar13 & 0x146) == 0) {
      iVar5 = DAT_00019a54 + 0x1977a;
      goto LAB_00019778;
    }
    goto switchD_00019640_caseD_26;
  case 0x59:
    if (((uint)pbVar13 & 0xfffffffe) != 0) goto switchD_00019640_caseD_26;
    iVar5 = FUN_00019524(local_38,&local_30,0,9999);
    if (iVar5 == 0) goto LAB_00019a02;
    param_4[1] = -1;
    param_3[5] = local_30 + -0x76c;
    goto LAB_000199d4;
  case 99:
    if (((uint)pbVar13 & 0x146) == 0) {
      iVar5 = DAT_00019a40 + 0x19722;
      goto LAB_00019778;
    }
    goto switchD_00019640_caseD_26;
  case 100:
  case 0x65:
    if (((uint)pbVar13 & 0xfffffffd) != 0) goto switchD_00019640_caseD_26;
    uVar6 = 1;
    uVar10 = 0x1f;
    ppbVar4 = param_3 + 3;
    break;
  case 0x6a:
    if (pbVar13 != (byte *)0x0) goto switchD_00019640_caseD_26;
    iVar5 = FUN_00019524(local_38,param_3 + 7,1,0x16e);
    if (iVar5 == 0) goto LAB_00019a08;
    param_3[7] = param_3[7] + -1;
    goto LAB_000199d4;
  case 0x6b:
    if (pbVar13 != (byte *)0x0) goto switchD_00019640_caseD_26;
switchD_00019640_caseD_48:
    if (((uint)pbVar13 & 0xfffffffd) != 0) goto switchD_00019640_caseD_26;
    uVar10 = 0x17;
    uVar6 = 0;
    ppbVar4 = param_3 + 2;
    break;
  case 0x6c:
    if (pbVar13 != (byte *)0x0) goto switchD_00019640_caseD_26;
switchD_00019640_caseD_49:
    if (((uint)pbVar13 & 0xfffffffd) != 0) goto switchD_00019640_caseD_26;
    uVar6 = 1;
    uVar10 = 0xc;
    ppbVar4 = param_3 + 2;
    break;
  case 0x6d:
    if (((uint)pbVar13 & 0xfffffffd) != 0) goto switchD_00019640_caseD_26;
    iVar5 = FUN_00019524(local_38,param_3 + 4,1,0xc);
    if (iVar5 == 0) goto LAB_00019a02;
    param_3[4] = param_3[4] + -1;
    goto LAB_000199d4;
  case 0x6e:
  case 0x74:
    if (pbVar13 != (byte *)0x0) goto switchD_00019640_caseD_26;
    while ((*(ushort *)(iVar5 + (uint)*local_38[0] * 2) & 0x144) != 0) {
      local_38[0] = local_38[0] + 1;
    }
    goto LAB_000199d4;
  case 0x70:
    if (pbVar13 != (byte *)0x0) goto switchD_00019640_caseD_26;
    iVar5 = strncasecmp(__s1,(char *)local_38[0],2);
    if (iVar5 == 0) {
      if (0xc < (int)param_3[2]) goto LAB_00019a08;
      if (param_3[2] == (byte *)0xc) {
        param_3[2] = (byte *)0x0;
      }
    }
    else {
      iVar5 = strncasecmp(__s1_00,(char *)pbVar12,2);
      if (iVar5 != 0) goto LAB_00019a08;
      pbVar9 = param_3[2];
      if (0xc < (int)pbVar9) goto LAB_00019a08;
      if (pbVar9 != (byte *)0xc) {
        param_3[2] = pbVar9 + 0xc;
      }
    }
    local_38[0] = pbVar12 + 2;
    __n = 2;
    goto LAB_000199d4;
  case 0x72:
    if (pbVar13 != (byte *)0x0) goto switchD_00019640_caseD_26;
    iVar5 = DAT_00019a4c + 0x1974c;
LAB_00019758:
    local_38[0] = (byte *)FUN_000195a4(local_38[0],iVar5,param_3,param_4);
    if (local_38[0] == (byte *)0x0) goto LAB_00019a08;
    goto LAB_000199d4;
  case 0x77:
    if (((uint)pbVar13 & 0xfffffffd) != 0) goto switchD_00019640_caseD_26;
    uVar10 = 6;
    uVar6 = 0;
    ppbVar4 = param_3 + 6;
    break;
  case 0x78:
    if (((uint)pbVar13 & 0x146) == 0) {
      iVar5 = DAT_00019a58 + 0x19794;
LAB_00019778:
      pbVar12 = (byte *)FUN_000195a4(local_38[0],iVar5,param_3,param_4);
      local_38[0] = pbVar12;
      goto LAB_000199b8;
    }
    goto switchD_00019640_caseD_26;
  case 0x79:
    uVar6 = 0;
    uVar10 = 99;
    ppbVar4 = (byte **)(param_4 + 1);
  }
  pbVar12 = (byte *)FUN_00019524(local_38,ppbVar4,uVar6,uVar10);
LAB_000199b8:
  if (pbVar12 != (byte *)0x0) goto LAB_000199d4;
LAB_00019a02:
  pbVar13 = (byte *)0x0;
  goto LAB_00019a08;
LAB_0001983c:
  local_30 = pbVar13;
  if (0xb < (int)pbVar13) goto code_r0x00019844;
  pcVar8 = *(char **)(iVar16 + (int)(pbVar13 + 0x1a) * 4);
  __n = strlen(pcVar8);
  pbVar12 = local_38[0];
  iVar5 = strncasecmp(pcVar8,(char *)local_38[0],__n);
  if (iVar5 == 0) goto LAB_0001984a;
  pcVar8 = *(char **)(iVar16 + (int)(pbVar13 + 0xe) * 4);
  __n = strlen(pcVar8);
  iVar5 = strncasecmp(pcVar8,(char *)pbVar12,__n);
  if (iVar5 == 0) goto LAB_0001984a;
  pbVar13 = pbVar13 + 1;
  goto LAB_0001983c;
code_r0x00019844:
  if (pbVar13 != (byte *)0xc) {
LAB_0001984a:
    param_3[4] = pbVar13;
    goto LAB_0001984c;
  }
  goto switchD_00019640_caseD_26;
LAB_000197e0:
  local_30 = pbVar13;
  if (6 < (int)pbVar13) goto code_r0x000197e8;
  pcVar8 = *(char **)(iVar14 + (int)pbVar13 * 4 + 0x1c);
  __n = strlen(pcVar8);
  pbVar12 = local_38[0];
  iVar5 = strncasecmp(pcVar8,(char *)local_38[0],__n);
  if (iVar5 == 0) goto LAB_000197ee;
  pcVar8 = *(char **)(iVar14 + (int)pbVar13 * 4);
  __n = strlen(pcVar8);
  iVar5 = strncasecmp(pcVar8,(char *)pbVar12,__n);
  if (iVar5 == 0) goto LAB_000197ee;
  pbVar13 = pbVar13 + 1;
  goto LAB_000197e0;
code_r0x000197e8:
  if (pbVar13 != (byte *)0x7) {
LAB_000197ee:
    param_3[6] = pbVar13;
LAB_0001984c:
    local_38[0] = local_38[0] + __n;
    goto LAB_000199d4;
  }
switchD_00019640_caseD_26:
  pbVar13 = (byte *)0x0;
  goto LAB_00019a08;
}


/* ==== strptime @ 00019a5c size=48 ==== */

char * strptime(char *__s,char *__fmt,tm *__tp)

{
  char *pcVar1;
  int iVar2;
  int *piVar3;
  
  piVar3 = *(int **)(_FUN_00019a8c + 0x19a66 + FUN_00019a8c);
  iVar2 = *piVar3;
  pcVar1 = (char *)FUN_000195a4();
  if (iVar2 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return pcVar1;
}


/* ==== FUN_00019a8c @ 00019a8c size=8 ==== */

char * FUN_00019a8c(undefined4 param_1,char *param_2,char *param_3,int param_4)

{
  ushort uVar1;
  char *pcVar2;
  char *pcVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  
  pcVar3 = (char *)(param_4 << 0xe);
  iVar6 = DAT_00019b48 + 0x19a9e;
  if (param_4 == 0x5e) {
    pcVar3 = (char *)0x178000;
    pcVar2 = param_2;
    do {
      param_2 = pcVar2;
      if (param_3 <= param_2) {
        return param_2;
      }
      cVar4 = *(char *)(**(int **)(iVar6 + DAT_00019b50) + *pcVar3 * 2);
      *param_2 = cVar4;
      pcVar3 = pcVar3 + 1;
      pcVar2 = param_2 + 1;
    } while (cVar4 != '\0');
  }
  else if (param_4 == 0x100) {
    pcVar3 = (char *)0x400000;
    pcVar2 = param_2;
    do {
      param_2 = pcVar2;
      if (param_3 <= param_2) {
        return param_2;
      }
      cVar4 = *(char *)(**(int **)(iVar6 + DAT_00019b4c) + *pcVar3 * 2);
      *param_2 = cVar4;
      pcVar3 = pcVar3 + 1;
      pcVar2 = param_2 + 1;
    } while (cVar4 != '\0');
  }
  else {
    pcVar2 = param_2;
    if (param_4 == 0x23) {
      pcVar3 = (char *)0x8c000;
      for (; param_2 < param_3; param_2 = param_2 + 1) {
        cVar4 = *pcVar3;
        iVar5 = (int)cVar4;
        if (iVar5 == 0) {
          return param_2;
        }
        uVar1 = *(ushort *)(**(int **)(iVar6 + DAT_00019b54) + iVar5 * 2);
        if ((uVar1 & 2) == 0) {
          if ((uVar1 & 0x10) != 0) {
            cVar4 = (char)*(undefined2 *)(**(int **)(iVar6 + DAT_00019b50) + iVar5 * 2);
          }
        }
        else {
          cVar4 = (char)*(undefined2 *)(**(int **)(iVar6 + DAT_00019b4c) + iVar5 * 2);
        }
        *param_2 = cVar4;
        pcVar3 = pcVar3 + 1;
      }
    }
    else {
      do {
        param_2 = pcVar2;
        if (param_3 <= param_2) {
          return param_2;
        }
        cVar4 = *pcVar3;
        *param_2 = cVar4;
        pcVar3 = pcVar3 + 1;
        pcVar2 = param_2 + 1;
      } while (cVar4 != '\0');
    }
  }
  return param_2;
}


/* ==== FUN_00019a94 @ 00019a94 size=178 ==== */

char * FUN_00019a94(char *param_1,char *param_2,char *param_3,int param_4)

{
  ushort uVar1;
  char *pcVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = DAT_00019b48 + 0x19a9e;
  if (param_4 == 0x5e) {
    pcVar2 = param_2;
    do {
      param_2 = pcVar2;
      if (param_3 <= param_2) {
        return param_2;
      }
      cVar3 = *(char *)(**(int **)(iVar5 + DAT_00019b50) + *param_1 * 2);
      *param_2 = cVar3;
      param_1 = param_1 + 1;
      pcVar2 = param_2 + 1;
    } while (cVar3 != '\0');
  }
  else if (param_4 == 0x100) {
    pcVar2 = param_2;
    do {
      param_2 = pcVar2;
      if (param_3 <= param_2) {
        return param_2;
      }
      cVar3 = *(char *)(**(int **)(iVar5 + DAT_00019b4c) + *param_1 * 2);
      *param_2 = cVar3;
      param_1 = param_1 + 1;
      pcVar2 = param_2 + 1;
    } while (cVar3 != '\0');
  }
  else {
    pcVar2 = param_2;
    if (param_4 == 0x23) {
      for (; param_2 < param_3; param_2 = param_2 + 1) {
        cVar3 = *param_1;
        iVar4 = (int)cVar3;
        if (iVar4 == 0) {
          return param_2;
        }
        uVar1 = *(ushort *)(**(int **)(iVar5 + DAT_00019b54) + iVar4 * 2);
        if ((uVar1 & 2) == 0) {
          if ((uVar1 & 0x10) != 0) {
            cVar3 = (char)*(undefined2 *)(**(int **)(iVar5 + DAT_00019b50) + iVar4 * 2);
          }
        }
        else {
          cVar3 = (char)*(undefined2 *)(**(int **)(iVar5 + DAT_00019b4c) + iVar4 * 2);
        }
        *param_2 = cVar3;
        param_1 = param_1 + 1;
      }
    }
    else {
      do {
        param_2 = pcVar2;
        if (param_3 <= param_2) {
          return param_2;
        }
        cVar3 = *param_1;
        *param_2 = cVar3;
        param_1 = param_1 + 1;
        pcVar2 = param_2 + 1;
      } while (cVar3 != '\0');
    }
  }
  return param_2;
}


/* ==== FUN_00019b58 @ 00019b58 size=64 ==== */

void FUN_00019b58(undefined4 param_1,char *param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  char acStack_28 [12];
  int local_1c;
  
  piVar1 = *(int **)(_FUN_00019b98 + 0x19b6c + FUN_00019b98);
  local_1c = *piVar1;
  snprintf(acStack_28,0xc,param_2,param_1);
  FUN_00019a94(acStack_28,param_3,param_4,0);
  if (local_1c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_00019b98 @ 00019b98 size=8 ==== */

int FUN_00019b98(undefined4 param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  iVar1 = param_4 * 0x4000;
  if (((iVar1 != 0x30) && (param_4 = param_3, iVar1 != 0x5f)) && (param_4 = param_2, iVar1 == 0x2d))
  {
    param_4 = DAT_00019bbc + 0x19bba;
  }
  return param_4;
}


/* ==== FUN_00019ba0 @ 00019ba0 size=28 ==== */

int FUN_00019ba0(int param_1,int param_2,int param_3,int param_4)

{
  if (((param_1 != 0x30) && (param_4 = param_3, param_1 != 0x5f)) &&
     (param_4 = param_2, param_1 == 0x2d)) {
    param_4 = DAT_00019bbc + 0x19bba;
  }
  return param_4;
}


/* ==== FUN_00019bc0 @ 00019bc0 size=234 ==== */

undefined4
FUN_00019bc0(undefined4 param_1,undefined4 param_2,int param_3,int param_4,undefined4 param_5,
            undefined4 param_6,undefined4 param_7)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int extraout_r1;
  int extraout_r1_00;
  uint extraout_r1_01;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  __aeabi_idivmod(param_1,100,param_3,param_4,param_1,param_4,param_3);
  __aeabi_idivmod(param_2,100);
  iVar1 = __aeabi_idiv(param_1,100);
  iVar2 = __aeabi_idiv(param_2,100);
  iVar3 = __aeabi_idiv(extraout_r1 + extraout_r1_00,100);
  uVar7 = iVar1 + iVar2 + iVar3;
  __aeabi_idivmod(extraout_r1 + extraout_r1_00,100);
  uVar5 = extraout_r1_01 >> 0x1f;
  if ((int)uVar7 < 1) {
    uVar5 = 0;
  }
  if (uVar5 == 0) {
    uVar5 = extraout_r1_01;
    if (((uint)(0 < (int)extraout_r1_01) & uVar7 >> 0x1f) != 0) {
      uVar5 = extraout_r1_01 - 100;
      uVar7 = uVar7 + 1;
    }
  }
  else {
    uVar5 = extraout_r1_01 + 100;
    uVar7 = uVar7 - 1;
  }
  if (param_3 != 0) {
    uVar6 = 1 - uVar7;
    if (1 < uVar7) {
      uVar6 = 0;
    }
    if ((uVar6 & uVar5 >> 0x1f) == 0) {
      uVar4 = FUN_00019ba0(param_7,DAT_00019cb0 + 0x19c64,DAT_00019cb4 + 0x19c68,
                           DAT_00019cb0 + 0x19c64);
      param_5 = FUN_00019b58(uVar7,uVar4,param_5,param_6);
    }
    else {
      param_5 = FUN_00019a94(DAT_00019cac + 0x19c56,param_5,param_6,param_7);
    }
  }
  if (param_4 == 0) {
    return param_5;
  }
  uVar4 = FUN_00019ba0(param_7,DAT_00019cb8 + 0x19c86,DAT_00019cbc + 0x19c8a,DAT_00019cb8 + 0x19c86)
  ;
  uVar4 = FUN_00019b58((uVar5 ^ (int)uVar5 >> 0x1f) - ((int)uVar5 >> 0x1f),uVar4,param_5,param_6);
  return uVar4;
}


/* ==== FUN_00019cc0 @ 00019cc0 size=1578 ==== */

void FUN_00019cc0(char *param_1,int *param_2,char *param_3,char *param_4,int *param_5,int param_6)

{
  char cVar1;
  time_t tVar2;
  char *pcVar3;
  int iVar4;
  undefined4 uVar5;
  int extraout_r1;
  int extraout_r1_00;
  int iVar6;
  int extraout_r1_01;
  int extraout_r1_02;
  int extraout_r1_03;
  int extraout_r1_04;
  int extraout_r1_05;
  int extraout_r1_06;
  int iVar7;
  int extraout_r1_07;
  int extraout_r1_08;
  int extraout_r1_09;
  int iVar8;
  int extraout_r1_10;
  int *piVar9;
  uint uVar10;
  undefined4 uVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  char *local_98;
  int local_94;
  tm local_6c;
  int local_40 [2];
  char acStack_38 [12];
  int local_2c;
  
  iVar13 = DAT_0001a4d8 + 0x19cd8;
  piVar9 = *(int **)(iVar13 + DAT_0001a4dc);
  iVar16 = DAT_0001a4e0 + 0x19ce6;
  local_2c = *piVar9;
LAB_0001a4b6:
  if (*param_1 != '\0') {
    if (*param_1 == '%') {
      iVar12 = 0;
LAB_00019d06:
      cVar1 = param_1[1];
      local_98 = param_1 + 1;
      switch(cVar1) {
      case '\0':
        goto switchD_00019d1c_caseD_0;
      default:
        param_1 = local_98;
        goto switchD_00019d1c_caseD_0;
      case '#':
      case '-':
      case '0':
      case '^':
      case '_':
        iVar12 = (int)cVar1;
        goto switchD_00019d1c_caseD_45;
      case '+':
        iVar12 = *(int *)(param_6 + 0xdc);
        goto LAB_0001a492;
      case 'A':
        if ((uint)param_2[6] < 7) {
          pcVar3 = *(char **)(param_6 + param_2[6] * 4 + 0xac);
        }
        else {
          pcVar3 = (char *)(DAT_0001a4e4 + 0x19f28);
        }
        break;
      case 'B':
        uVar10 = param_2[4];
        if (iVar12 == 0x2d) {
          if (uVar10 < 0xc) {
            pcVar3 = *(char **)(param_6 + (uVar10 + 0x18) * 4);
          }
          else {
            pcVar3 = (char *)(DAT_0001a4ec + 0x19f58);
          }
          iVar12 = 0x2d;
        }
        else {
          if (uVar10 < 0xc) {
            uVar10 = uVar10 + 0xc;
            goto LAB_00019f7c;
          }
          pcVar3 = (char *)(DAT_0001a4f0 + 0x19f74);
        }
        break;
      case 'C':
        iVar8 = 0x76c;
        uVar5 = 1;
        iVar4 = param_2[5];
        uVar11 = 0;
        goto LAB_0001a332;
      case 'D':
        iVar12 = DAT_0001a4f8 + 0x19fd6;
        goto LAB_0001a492;
      case 'E':
      case 'O':
        goto switchD_00019d1c_caseD_45;
      case 'F':
        iVar12 = DAT_0001a50c + 0x1a01c;
        goto LAB_0001a492;
      case 'G':
      case 'V':
      case 'g':
        iVar8 = 0x76c;
        iVar4 = param_2[5];
        local_94 = param_2[7];
        iVar14 = param_2[6];
        __aeabi_idivmod(iVar4,400);
        goto LAB_0001a21a;
      case 'H':
        iVar8 = DAT_0001a510 + 0x1a02c;
        iVar14 = DAT_0001a514 + 0x1a030;
        iVar4 = iVar8;
        goto LAB_0001a084;
      case 'I':
        __aeabi_idivmod(param_2[2],0xc);
        iVar14 = extraout_r1;
        if (extraout_r1 == 0) {
          iVar14 = 0xc;
        }
        iVar4 = DAT_0001a518 + 0x1a052;
        iVar6 = DAT_0001a51c + 0x1a054;
        iVar8 = iVar6;
        goto LAB_0001a0b2;
      case 'M':
        iVar12 = FUN_00019ba0(iVar12,DAT_0001a538 + 0x1a0cc,DAT_0001a53c + 0x1a0d0,
                              DAT_0001a538 + 0x1a0cc);
        iVar14 = param_2[1];
        goto LAB_0001a1f0;
      case 'P':
        iVar12 = 0x100;
        if (param_2[2] < 0xc) {
          pcVar3 = *(char **)(param_6 + 0xd4);
        }
        else {
          pcVar3 = *(char **)(param_6 + 0xd8);
        }
        break;
      case 'R':
        iVar12 = DAT_0001a54c + 0x1a144;
        goto LAB_0001a492;
      case 'S':
        iVar12 = FUN_00019ba0(iVar12,DAT_0001a554 + 0x1a162,DAT_0001a558 + 0x1a166,
                              DAT_0001a554 + 0x1a162);
        iVar14 = *param_2;
        goto LAB_0001a1f0;
      case 'T':
        iVar12 = DAT_0001a560 + 0x1a1ba;
        goto LAB_0001a492;
      case 'U':
        iVar12 = FUN_00019ba0(iVar12,DAT_0001a568 + 0x1a1ce,DAT_0001a56c + 0x1a1d2,
                              DAT_0001a568 + 0x1a1ce);
        iVar14 = (param_2[7] + 7) - param_2[6];
        goto LAB_0001a37c;
      case 'W':
        iVar4 = param_2[7];
        iVar14 = param_2[6] + -1;
        if (param_2[6] == 0) {
          iVar14 = 6;
        }
        iVar12 = FUN_00019ba0(iVar12,DAT_0001a580 + 0x1a370,DAT_0001a584 + 0x1a372,
                              DAT_0001a580 + 0x1a370);
        iVar14 = (iVar4 + 7) - iVar14;
LAB_0001a37c:
        iVar14 = __aeabi_idiv(iVar14,7);
        goto LAB_0001a1f0;
      case 'X':
        iVar12 = *(int *)(param_6 + 200);
        goto LAB_0001a492;
      case 'Y':
        iVar4 = param_2[5];
        iVar8 = 0x76c;
        goto LAB_0001a3f8;
      case 'Z':
        pcVar3 = (char *)param_2[10];
        if (pcVar3 == (char *)0x0) {
          if (param_2[8] < 0) goto LAB_0001a4ae;
          pcVar3 = *(char **)(*(int *)(iVar13 + DAT_0001a58c) + (uint)(param_2[8] != 0) * 4);
        }
        break;
      case 'a':
        if ((uint)param_2[6] < 7) {
          uVar10 = param_2[6] + 0x24;
LAB_00019f7c:
          pcVar3 = *(char **)(param_6 + uVar10 * 4);
        }
        else {
          pcVar3 = (char *)(DAT_0001a4e8 + 0x19f3c);
        }
        break;
      case 'b':
      case 'h':
        uVar10 = param_2[4];
        if (uVar10 < 0xc) goto LAB_00019f7c;
        pcVar3 = (char *)(DAT_0001a4f4 + 0x19f8a);
        break;
      case 'c':
        param_3 = (char *)FUN_00019cc0(*(undefined4 *)(param_6 + 0xd0),param_2,param_3,param_4,
                                       param_5,param_6);
        if (*param_5 < 1) {
          iVar12 = 1;
          goto LAB_0001a3d2;
        }
        goto LAB_0001a4ae;
      case 'd':
        iVar8 = DAT_0001a4fc + 0x19fe6;
        iVar14 = DAT_0001a500 + 0x19fea;
        iVar4 = iVar8;
        goto LAB_0001a000;
      case 'e':
        iVar8 = DAT_0001a504 + 0x19ffe;
        iVar14 = iVar8;
        iVar4 = DAT_0001a508 + 0x1a002;
LAB_0001a000:
        iVar12 = FUN_00019ba0(iVar12,iVar8,iVar14,iVar4);
        iVar14 = param_2[3];
        goto LAB_0001a1f0;
      case 'j':
        iVar12 = FUN_00019ba0(iVar12,DAT_0001a520 + 0x1a066,DAT_0001a524 + 0x1a06a,
                              DAT_0001a520 + 0x1a066);
        iVar14 = param_2[7];
        goto LAB_0001a0f2;
      case 'k':
        iVar8 = DAT_0001a528 + 0x1a082;
        iVar14 = iVar8;
        iVar4 = DAT_0001a52c + 0x1a086;
LAB_0001a084:
        iVar12 = FUN_00019ba0(iVar12,iVar8,iVar14,iVar4);
        iVar14 = param_2[2];
        goto LAB_0001a1f0;
      case 'l':
        __aeabi_idivmod(param_2[2],0xc);
        iVar14 = extraout_r1_00;
        if (extraout_r1_00 == 0) {
          iVar14 = 0xc;
        }
        iVar6 = DAT_0001a534 + 0x1a0b2;
        iVar4 = iVar6;
        iVar8 = DAT_0001a530 + 0x1a0b0;
LAB_0001a0b2:
        iVar12 = FUN_00019ba0(iVar12,iVar6,iVar4,iVar8);
        goto LAB_0001a1f0;
      case 'm':
        iVar12 = FUN_00019ba0(iVar12,DAT_0001a540 + 0x1a0e8,DAT_0001a544 + 0x1a0ec,
                              DAT_0001a540 + 0x1a0e8);
        iVar14 = param_2[4];
LAB_0001a0f2:
        iVar14 = iVar14 + 1;
        goto LAB_0001a1f0;
      case 'n':
        pcVar3 = (char *)(DAT_0001a548 + 0x1a100);
        break;
      case 'p':
        if (param_2[2] < 0xc) {
          pcVar3 = *(char **)(param_6 + 0xd4);
        }
        else {
          pcVar3 = *(char **)(param_6 + 0xd8);
        }
        break;
      case 'r':
        iVar12 = DAT_0001a550 + 0x1a156;
        goto LAB_0001a492;
      case 's':
        local_6c.tm_sec = *param_2;
        local_6c.tm_min = param_2[1];
        local_6c.tm_hour = param_2[2];
        local_6c.tm_mday = param_2[3];
        local_6c.tm_mon = param_2[4];
        local_6c.tm_year = param_2[5];
        local_6c.tm_wday = param_2[6];
        local_6c.tm_yday = param_2[7];
        local_6c.tm_isdst = param_2[8];
        local_6c.tm_gmtoff = param_2[9];
        local_6c.tm_zone = (char *)param_2[10];
        tVar2 = mktime(&local_6c);
        snprintf(acStack_38,0xb,(char *)(DAT_0001a55c + 0x1a1a4),0,tVar2,0);
        pcVar3 = acStack_38;
        break;
      case 't':
        pcVar3 = (char *)(DAT_0001a564 + 0x1a1c2);
        break;
      case 'u':
        iVar14 = param_2[6];
        if (iVar14 == 0) {
          iVar14 = 7;
        }
        iVar12 = DAT_0001a570 + 0x1a1f0;
        goto LAB_0001a1f0;
      case 'v':
        iVar12 = DAT_0001a57c + 0x1a352;
LAB_0001a492:
        param_3 = (char *)FUN_00019cc0(iVar12,param_2,param_3,param_4,param_5,param_6);
        goto LAB_0001a4ae;
      case 'w':
        iVar14 = param_2[6];
        iVar12 = DAT_0001a588 + 0x1a390;
        goto LAB_0001a1f0;
      case 'x':
        local_40[0] = 1;
        param_3 = (char *)FUN_00019cc0(*(undefined4 *)(param_6 + 0xcc),param_2,param_3,param_4,
                                       local_40,param_6);
        if (local_40[0] == 3) {
          local_40[0] = 2;
        }
        iVar12 = local_40[0];
        if (*param_5 < local_40[0]) {
LAB_0001a3d2:
          *param_5 = iVar12;
        }
        goto LAB_0001a4ae;
      case 'y':
        *param_5 = 3;
        iVar8 = 0x76c;
        iVar4 = param_2[5];
        goto LAB_0001a32e;
      case 'z':
        if (param_2[8] < 0) goto LAB_0001a4ae;
        iVar14 = param_2[9];
        if (iVar14 < 0) {
          iVar14 = -iVar14;
          iVar4 = DAT_0001a590 + 0x1a440;
        }
        else {
          iVar4 = DAT_0001a594 + 0x1a446;
        }
        param_3 = (char *)FUN_00019a94(iVar4,param_3,param_4,iVar12);
        uVar5 = __aeabi_idiv(iVar14,0x3c);
        iVar14 = __aeabi_idiv(uVar5,0x3c);
        __aeabi_idivmod(uVar5,0x3c);
        iVar14 = iVar14 * 100 + extraout_r1_10;
        iVar12 = FUN_00019ba0(iVar12,iVar16,DAT_0001a598 + 0x1a478,iVar16);
        goto LAB_0001a1f0;
      }
      param_3 = (char *)FUN_00019a94(pcVar3,param_3,param_4,iVar12);
      goto LAB_0001a4ae;
    }
switchD_00019d1c_caseD_0:
    if (param_3 != param_4) {
      *param_3 = *param_1;
      param_3 = param_3 + 1;
      local_98 = param_1;
      goto LAB_0001a4ae;
    }
  }
  if (local_2c != *piVar9) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(param_3);
  }
  return;
LAB_0001a21a:
  __aeabi_idivmod(iVar8,400);
  uVar10 = extraout_r1_01 + extraout_r1_02;
  if ((uVar10 & 3) == 0) {
    __aeabi_idivmod(uVar10,100);
    if (extraout_r1_03 == 0) {
      iVar6 = 0x16d;
      __aeabi_idivmod(uVar10,400);
      if (extraout_r1_04 == 0) {
        iVar6 = 0x16e;
      }
    }
    else {
      iVar6 = 0x16e;
    }
  }
  else {
    iVar6 = 0x16d;
  }
  __aeabi_idivmod((local_94 + 0xb) - iVar14,7);
  iVar15 = extraout_r1_05 + -3;
  __aeabi_idivmod(iVar6,7);
  iVar7 = iVar15 - extraout_r1_06;
  if (iVar7 < -3) {
    iVar7 = iVar7 + 7;
  }
  if (iVar7 + iVar6 <= local_94) {
    iVar8 = iVar8 + 1;
    iVar14 = 1;
    goto LAB_0001a2fe;
  }
  if (iVar15 <= local_94) goto code_r0x0001a29c;
  iVar8 = iVar8 + -1;
  __aeabi_idivmod(iVar8,400);
  uVar10 = extraout_r1_01 + extraout_r1_07;
  if ((uVar10 & 3) == 0) {
    __aeabi_idivmod(uVar10,100);
    if (extraout_r1_08 == 0) {
      __aeabi_idivmod(uVar10,400);
      iVar6 = 0x16d;
      if (extraout_r1_09 == 0) {
        iVar6 = 0x16e;
      }
    }
    else {
      iVar6 = 0x16e;
    }
  }
  else {
    iVar6 = 0x16d;
  }
  local_94 = local_94 + iVar6;
  goto LAB_0001a21a;
code_r0x0001a29c:
  iVar14 = __aeabi_idiv(local_94 - iVar15,7);
  iVar14 = iVar14 + 1;
LAB_0001a2fe:
  if (cVar1 == 'V') {
    iVar12 = FUN_00019ba0(iVar12,DAT_0001a574 + 0x1a310,DAT_0001a578 + 0x1a314,
                          DAT_0001a574 + 0x1a310);
LAB_0001a1f0:
    param_3 = (char *)FUN_00019b58(iVar14,iVar12,param_3,param_4);
  }
  else {
    if (cVar1 == 'g') {
      *param_5 = 3;
LAB_0001a32e:
      uVar5 = 0;
      uVar11 = 1;
    }
    else {
LAB_0001a3f8:
      uVar5 = 1;
      uVar11 = 1;
    }
LAB_0001a332:
    param_3 = (char *)FUN_00019bc0(iVar4,iVar8,uVar5,uVar11,param_3,param_4,iVar12);
  }
LAB_0001a4ae:
  param_1 = local_98 + 1;
  goto LAB_0001a4b6;
switchD_00019d1c_caseD_45:
  param_1 = local_98;
  goto LAB_00019d06;
}


/* ==== strftime_tz @ 0001a59c size=100 ==== */

void strftime_tz(int param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5)

{
  undefined1 *puVar1;
  int *piVar2;
  undefined4 local_28;
  int local_24;
  
  piVar2 = *(int **)(DAT_0001a600 + 0x1a5b2 + DAT_0001a604);
  local_24 = *piVar2;
  tzset();
  local_28 = 0;
  if (param_3 == 0) {
    param_3 = DAT_0001a608 + 0x1a5cc;
  }
  puVar1 = (undefined1 *)
           FUN_00019cc0(param_3,param_4,param_1,(undefined1 *)(param_1 + param_2),&local_28,param_5)
  ;
  if (puVar1 == (undefined1 *)(param_1 + param_2)) {
    param_1 = 0;
  }
  else {
    *puVar1 = 0;
    param_1 = (int)puVar1 - param_1;
  }
  if (local_24 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(param_1);
  }
  return;
}


/* ==== strftime @ 0001a60c size=14 ==== */

size_t strftime(char *__s,size_t __maxsize,char *__format,tm *__tp)

{
  size_t sVar1;
  
  sVar1 = strftime_tz();
  return sVar1;
}


/* ==== SHA1Transform @ 0001a620 size=4278 ==== */

void SHA1Transform(uint *param_1,void *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int *piVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  uint uVar25;
  uint uVar26;
  uint uVar27;
  uint uVar28;
  uint uVar29;
  uint uVar30;
  uint local_6c;
  uint local_68;
  uint local_64;
  uint local_60;
  uint local_5c;
  uint local_58;
  uint local_54;
  uint local_50;
  uint local_4c;
  uint local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  int local_2c;
  
  piVar7 = *(int **)(DAT_0001a9e4 + 0x1a62e + DAT_0001a9e8);
  local_2c = *piVar7;
  if (param_2 == (void *)0x0) {
    __assert2(DAT_0001a9ec + 0x1a646,0xa3,DAT_0001a9f0 + 0x1a648,DAT_0001a9f4 + 0x1a64a);
  }
  if (param_1 == (uint *)0x0) {
    __assert2(DAT_0001a9f8 + 0x1a65c,0xa4,DAT_0001a9fc + 0x1a65e,DAT_0001aa00 + 0x1a660);
  }
  memcpy(&local_6c,param_2,0x40);
  uVar1 = param_1[2];
  uVar3 = param_1[3];
  uVar17 = param_1[1];
  uVar25 = local_6c << 0x18 | (local_6c >> 8 & 0xff) << 0x10 | (local_6c >> 0x10 & 0xff) << 8 |
           local_6c >> 0x18;
  uVar14 = *param_1;
  uVar24 = uVar17 >> 2 | uVar17 << 0x1e;
  uVar9 = uVar14 >> 2 | uVar14 << 0x1e;
  uVar20 = ((uVar3 ^ uVar1) & uVar17 ^ uVar3) +
           param_1[4] + DAT_0001a9e0 + (uVar14 >> 0x1b | uVar14 << 5) + uVar25;
  uVar12 = local_64 << 0x18 | (local_64 >> 8 & 0xff) << 0x10 | (local_64 >> 0x10 & 0xff) << 8 |
           local_64 >> 0x18;
  uVar8 = local_68 << 0x18 | (local_68 >> 8 & 0xff) << 0x10 | (local_68 >> 0x10 & 0xff) << 8 |
          local_68 >> 0x18;
  uVar4 = uVar3 + DAT_0001a9e0 + ((uVar24 ^ uVar1) & uVar14 ^ uVar1) + uVar8 +
          (uVar20 >> 0x1b | uVar20 * 0x20);
  uVar13 = uVar20 >> 2 | uVar20 * 0x40000000;
  uVar15 = uVar1 + DAT_0001a9e0 + uVar12 + (uVar20 & (uVar9 ^ uVar24) ^ uVar24) +
           (uVar4 >> 0x1b | uVar4 * 0x20);
  uVar11 = local_60 << 0x18 | (local_60 >> 8 & 0xff) << 0x10 | (local_60 >> 0x10 & 0xff) << 8 |
           local_60 >> 0x18;
  uVar20 = uVar4 >> 2 | uVar4 * 0x40000000;
  uVar29 = uVar24 + DAT_0001a9e0 + uVar11 + ((uVar13 ^ uVar9) & uVar4 ^ uVar9) +
           (uVar15 >> 0x1b | uVar15 * 0x20);
  uVar2 = local_5c << 0x18 | (local_5c >> 8 & 0xff) << 0x10 | (local_5c >> 0x10 & 0xff) << 8 |
          local_5c >> 0x18;
  uVar24 = uVar15 >> 2 | uVar15 * 0x40000000;
  uVar4 = DAT_0001a9e0 + uVar9 + uVar2 + ((uVar20 ^ uVar13) & uVar15 ^ uVar13) +
          (uVar29 >> 0x1b | uVar29 * 0x20);
  uVar9 = uVar29 >> 2 | uVar29 * 0x40000000;
  uVar18 = local_58 << 0x18 | (local_58 >> 8 & 0xff) << 0x10 | (local_58 >> 0x10 & 0xff) << 8 |
           local_58 >> 0x18;
  uVar26 = uVar13 + DAT_0001a9e0 + uVar18 + ((uVar24 ^ uVar20) & uVar29 ^ uVar20) +
           (uVar4 >> 0x1b | uVar4 * 0x20);
  uVar19 = local_54 << 0x18 | (local_54 >> 8 & 0xff) << 0x10 | (local_54 >> 0x10 & 0xff) << 8 |
           local_54 >> 0x18;
  uVar13 = uVar4 >> 2 | uVar4 * 0x40000000;
  uVar15 = DAT_0001a9e0 + uVar19 + uVar20 + ((uVar9 ^ uVar24) & uVar4 ^ uVar24) +
           (uVar26 >> 0x1b | uVar26 * 0x20);
  uVar29 = local_50 << 0x18 | (local_50 >> 8 & 0xff) << 0x10 | (local_50 >> 0x10 & 0xff) << 8 |
           local_50 >> 0x18;
  uVar20 = uVar26 >> 2 | uVar26 * 0x40000000;
  uVar5 = local_4c << 0x18 | (local_4c >> 8 & 0xff) << 0x10 | (local_4c >> 0x10 & 0xff) << 8 |
          local_4c >> 0x18;
  uVar4 = DAT_0001a9e0 + uVar29 + uVar24 + ((uVar13 ^ uVar9) & uVar26 ^ uVar9) +
          (uVar15 >> 0x1b | uVar15 * 0x20);
  uVar24 = uVar15 >> 2 | uVar15 * 0x40000000;
  uVar15 = uVar9 + DAT_0001a9e0 + uVar5 + ((uVar20 ^ uVar13) & uVar15 ^ uVar13) +
           (uVar4 >> 0x1b | uVar4 * 0x20);
  uVar26 = local_48 << 0x18 | (local_48 >> 8 & 0xff) << 0x10 | (local_48 >> 0x10 & 0xff) << 8 |
           local_48 >> 0x18;
  uVar9 = uVar4 >> 2 | uVar4 * 0x40000000;
  uVar6 = local_44 << 0x18 | (local_44 >> 8 & 0xff) << 0x10 | (local_44 >> 0x10 & 0xff) << 8 |
          local_44 >> 0x18;
  uVar4 = DAT_0001a9e0 + uVar26 + uVar13 + ((uVar24 ^ uVar20) & uVar4 ^ uVar20) +
          (uVar15 >> 0x1b | uVar15 * 0x20);
  uVar13 = uVar15 >> 2 | uVar15 * 0x40000000;
  uVar15 = DAT_0001a9e0 + uVar6 + uVar20 + ((uVar9 ^ uVar24) & uVar15 ^ uVar24) +
           (uVar4 >> 0x1b | uVar4 * 0x20);
  uVar21 = local_40 << 0x18 | (local_40 >> 8 & 0xff) << 0x10 | (local_40 >> 0x10 & 0xff) << 8 |
           local_40 >> 0x18;
  uVar20 = uVar4 >> 2 | uVar4 * 0x40000000;
  uVar22 = local_3c << 0x18 | (local_3c >> 8 & 0xff) << 0x10 | (local_3c >> 0x10 & 0xff) << 8 |
           local_3c >> 0x18;
  uVar4 = uVar24 + DAT_0001a9e0 + uVar21 + ((uVar13 ^ uVar9) & uVar4 ^ uVar9) +
          (uVar15 >> 0x1b | uVar15 * 0x20);
  uVar24 = uVar15 >> 2 | uVar15 * 0x40000000;
  uVar15 = DAT_0001a9e0 + uVar22 + uVar9 + ((uVar20 ^ uVar13) & uVar15 ^ uVar13) +
           (uVar4 >> 0x1b | uVar4 * 0x20);
  uVar16 = local_38 << 0x18 | (local_38 >> 8 & 0xff) << 0x10 | (local_38 >> 0x10 & 0xff) << 8 |
           local_38 >> 0x18;
  uVar9 = uVar4 >> 2 | uVar4 * 0x40000000;
  uVar27 = local_34 << 0x18 | (local_34 >> 8 & 0xff) << 0x10 | (local_34 >> 0x10 & 0xff) << 8 |
           local_34 >> 0x18;
  uVar30 = uVar13 + DAT_0001a9e0 + uVar16 + ((uVar24 ^ uVar20) & uVar4 ^ uVar20) +
           (uVar15 >> 0x1b | uVar15 * 0x20);
  uVar13 = uVar15 >> 2 | uVar15 * 0x40000000;
  uVar28 = local_30 << 0x18 | (local_30 >> 8 & 0xff) << 0x10 | (local_30 >> 0x10 & 0xff) << 8 |
           local_30 >> 0x18;
  uVar15 = uVar20 + DAT_0001a9e0 + uVar27 + ((uVar9 ^ uVar24) & uVar15 ^ uVar24) +
           (uVar30 >> 0x1b | uVar30 * 0x20);
  uVar20 = uVar30 >> 2 | uVar30 * 0x40000000;
  uVar4 = uVar12 ^ uVar25 ^ uVar5 ^ uVar16;
  uVar4 = uVar4 >> 0x1f | uVar4 << 1;
  uVar25 = uVar24 + DAT_0001a9e0 + uVar28 + ((uVar13 ^ uVar9) & uVar30 ^ uVar9) +
           (uVar15 >> 0x1b | uVar15 * 0x20);
  uVar24 = uVar15 >> 2 | uVar15 * 0x40000000;
  uVar30 = uVar9 + DAT_0001a9e0 + uVar4 + ((uVar20 ^ uVar13) & uVar15 ^ uVar13) +
           (uVar25 >> 0x1b | uVar25 * 0x20);
  uVar9 = uVar8 ^ uVar11 ^ uVar26 ^ uVar27;
  uVar9 = uVar9 >> 0x1f | uVar9 << 1;
  uVar15 = uVar25 >> 2 | uVar25 * 0x40000000;
  uVar23 = uVar13 + DAT_0001a9e0 + uVar9 + ((uVar24 ^ uVar20) & uVar25 ^ uVar20) +
           (uVar30 >> 0x1b | uVar30 * 0x20);
  uVar13 = uVar12 ^ uVar2 ^ uVar6 ^ uVar28;
  uVar13 = uVar13 >> 0x1f | uVar13 << 1;
  uVar25 = uVar30 >> 2 | uVar30 * 0x40000000;
  uVar30 = uVar20 + DAT_0001a9e0 + uVar13 + ((uVar15 ^ uVar24) & uVar30 ^ uVar24) +
           (uVar23 >> 0x1b | uVar23 * 0x20);
  uVar20 = uVar18 ^ uVar11 ^ uVar21 ^ uVar4;
  uVar20 = uVar20 >> 0x1f | uVar20 << 1;
  uVar8 = uVar23 >> 2 | uVar23 * 0x40000000;
  uVar12 = uVar24 + DAT_0001a9e0 + uVar20 + ((uVar25 ^ uVar15) & uVar23 ^ uVar15) +
           (uVar30 >> 0x1b | uVar30 * 0x20);
  uVar2 = uVar19 ^ uVar2 ^ uVar22 ^ uVar9;
  uVar24 = uVar30 >> 2 | uVar30 * 0x40000000;
  uVar2 = uVar2 >> 0x1f | uVar2 << 1;
  uVar30 = uVar15 + DAT_0001aa04 + uVar2 + (uVar8 ^ uVar25 ^ uVar30) +
           (uVar12 >> 0x1b | uVar12 * 0x20);
  uVar15 = uVar29 ^ uVar18 ^ uVar16 ^ uVar13;
  uVar15 = uVar15 >> 0x1f | uVar15 << 1;
  uVar11 = uVar12 >> 2 | uVar12 * 0x40000000;
  uVar18 = uVar25 + DAT_0001aed0 + uVar15 + (uVar24 ^ uVar8 ^ uVar12) +
           (uVar30 >> 0x1b | uVar30 * 0x20);
  uVar25 = uVar5 ^ uVar19 ^ uVar27 ^ uVar20;
  uVar25 = uVar25 >> 0x1f | uVar25 << 1;
  uVar12 = uVar30 >> 2 | uVar30 * 0x40000000;
  uVar30 = DAT_0001aed0 + uVar25 + uVar8 + (uVar11 ^ uVar24 ^ uVar30) +
           (uVar18 >> 0x1b | uVar18 * 0x20);
  uVar8 = uVar26 ^ uVar29 ^ uVar28 ^ uVar2;
  uVar8 = uVar8 >> 0x1f | uVar8 << 1;
  uVar29 = uVar18 >> 2 | uVar18 * 0x40000000;
  uVar18 = uVar24 + DAT_0001aed0 + uVar8 + (uVar12 ^ uVar11 ^ uVar18) +
           (uVar30 >> 0x1b | uVar30 * 0x20);
  uVar24 = uVar6 ^ uVar5 ^ uVar4 ^ uVar15;
  uVar24 = uVar24 >> 0x1f | uVar24 << 1;
  uVar5 = uVar30 >> 2 | uVar30 * 0x40000000;
  uVar30 = uVar11 + DAT_0001aed0 + uVar24 + (uVar29 ^ uVar12 ^ uVar30) +
           (uVar18 >> 0x1b | uVar18 * 0x20);
  uVar11 = uVar21 ^ uVar26 ^ uVar9 ^ uVar25;
  uVar11 = uVar11 >> 0x1f | uVar11 << 1;
  uVar26 = uVar18 >> 2 | uVar18 * 0x40000000;
  uVar18 = DAT_0001aed0 + uVar11 + uVar12 + (uVar5 ^ uVar29 ^ uVar18) +
           (uVar30 >> 0x1b | uVar30 * 0x20);
  uVar12 = uVar22 ^ uVar6 ^ uVar13 ^ uVar8;
  uVar12 = uVar12 >> 0x1f | uVar12 << 1;
  uVar6 = uVar30 >> 2 | uVar30 * 0x40000000;
  uVar23 = DAT_0001aed0 + uVar12 + uVar29 + (uVar26 ^ uVar5 ^ uVar30) +
           (uVar18 >> 0x1b | uVar18 * 0x20);
  uVar29 = uVar16 ^ uVar21 ^ uVar20 ^ uVar24;
  uVar29 = uVar29 >> 0x1f | uVar29 << 1;
  uVar30 = uVar18 >> 2 | uVar18 * 0x40000000;
  uVar19 = DAT_0001aed0 + uVar29 + uVar5 + (uVar6 ^ uVar26 ^ uVar18) +
           (uVar23 >> 0x1b | uVar23 * 0x20);
  uVar5 = uVar27 ^ uVar22 ^ uVar2 ^ uVar11;
  uVar5 = uVar5 >> 0x1f | uVar5 << 1;
  uVar18 = uVar23 >> 2 | uVar23 * 0x40000000;
  uVar23 = DAT_0001aed0 + uVar5 + uVar26 + (uVar30 ^ uVar6 ^ uVar23) +
           (uVar19 >> 0x1b | uVar19 * 0x20);
  uVar26 = uVar28 ^ uVar16 ^ uVar15 ^ uVar12;
  uVar26 = uVar26 >> 0x1f | uVar26 << 1;
  uVar16 = uVar19 >> 2 | uVar19 * 0x40000000;
  uVar21 = DAT_0001aed0 + uVar26 + uVar6 + (uVar18 ^ uVar30 ^ uVar19) +
           (uVar23 >> 0x1b | uVar23 * 0x20);
  uVar6 = uVar4 ^ uVar27 ^ uVar25 ^ uVar29;
  uVar6 = uVar6 >> 0x1f | uVar6 << 1;
  uVar19 = uVar23 >> 2 | uVar23 * 0x40000000;
  uVar22 = uVar30 + DAT_0001aed0 + uVar6 + (uVar16 ^ uVar18 ^ uVar23) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar30 = uVar9 ^ uVar28 ^ uVar8 ^ uVar5;
  uVar30 = uVar30 >> 0x1f | uVar30 << 1;
  uVar23 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar27 = DAT_0001aed0 + uVar30 + uVar18 + (uVar19 ^ uVar16 ^ uVar21) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar18 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar4 = uVar13 ^ uVar4 ^ uVar24 ^ uVar26;
  uVar4 = uVar4 >> 0x1f | uVar4 << 1;
  uVar21 = uVar4 + DAT_0001aed0 + uVar16 + (uVar23 ^ uVar19 ^ uVar22) +
           (uVar27 >> 0x1b | uVar27 * 0x20);
  uVar9 = uVar9 ^ uVar20 ^ uVar11 ^ uVar6;
  uVar9 = uVar9 >> 0x1f | uVar9 << 1;
  uVar16 = uVar27 >> 2 | uVar27 * 0x40000000;
  uVar22 = uVar19 + uVar9 + DAT_0001aed0 + (uVar18 ^ uVar23 ^ uVar27) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar13 = uVar13 ^ uVar2 ^ uVar12 ^ uVar30;
  uVar13 = uVar13 >> 0x1f | uVar13 << 1;
  uVar19 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar21 = uVar13 + DAT_0001aed0 + uVar23 + (uVar16 ^ uVar18 ^ uVar21) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar20 = uVar15 ^ uVar20 ^ uVar29 ^ uVar4;
  uVar20 = uVar20 >> 0x1f | uVar20 << 1;
  uVar23 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar22 = uVar18 + uVar20 + DAT_0001aed0 + (uVar19 ^ uVar16 ^ uVar22) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar2 = uVar2 ^ uVar25 ^ uVar5 ^ uVar9;
  uVar2 = uVar2 >> 0x1f | uVar2 << 1;
  uVar18 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar27 = uVar16 + uVar2 + DAT_0001aed0 + (uVar23 ^ uVar19 ^ uVar21) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar15 = uVar8 ^ uVar15 ^ uVar26 ^ uVar13;
  uVar15 = uVar15 >> 0x1f | uVar15 << 1;
  uVar16 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar21 = DAT_0001aed0 + uVar15 + uVar19 + (uVar18 ^ uVar23 ^ uVar22) +
           (uVar27 >> 0x1b | uVar27 * 0x20);
  uVar25 = uVar24 ^ uVar25 ^ uVar6 ^ uVar20;
  uVar25 = uVar25 >> 0x1f | uVar25 << 1;
  uVar19 = uVar27 >> 2 | uVar27 * 0x40000000;
  uVar27 = uVar23 + DAT_0001aed0 + uVar25 + (uVar16 ^ uVar18 ^ uVar27) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar8 = uVar11 ^ uVar8 ^ uVar30 ^ uVar2;
  uVar8 = uVar8 >> 0x1f | uVar8 << 1;
  uVar23 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar22 = DAT_0001aed0 + uVar8 + uVar18 + (uVar19 ^ uVar16 ^ uVar21) +
           (uVar27 >> 0x1b | uVar27 * 0x20);
  uVar24 = uVar12 ^ uVar24 ^ uVar4 ^ uVar15;
  uVar24 = uVar24 >> 0x1f | uVar24 << 1;
  uVar18 = uVar27 >> 2 | uVar27 * 0x40000000;
  uVar21 = ((uVar27 | uVar23) & uVar19 | uVar27 & uVar23) + uVar16 + DAT_0001aed4 + uVar24 +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar11 = uVar29 ^ uVar11 ^ uVar9 ^ uVar25;
  uVar11 = uVar11 >> 0x1f | uVar11 << 1;
  uVar16 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar22 = uVar19 + DAT_0001aed4 + uVar11 + ((uVar22 | uVar18) & uVar23 | uVar22 & uVar18) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar12 = uVar5 ^ uVar12 ^ uVar13 ^ uVar8;
  uVar12 = uVar12 >> 0x1f | uVar12 << 1;
  uVar19 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar21 = uVar23 + DAT_0001aed4 + uVar12 + ((uVar21 | uVar16) & uVar18 | uVar21 & uVar16) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar29 = uVar26 ^ uVar29 ^ uVar20 ^ uVar24;
  uVar29 = uVar29 >> 0x1f | uVar29 << 1;
  uVar23 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar27 = uVar18 + DAT_0001b408 + uVar29 + ((uVar22 | uVar19) & uVar16 | uVar22 & uVar19) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar5 = uVar6 ^ uVar5 ^ uVar2 ^ uVar11;
  uVar5 = uVar5 >> 0x1f | uVar5 << 1;
  uVar18 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar22 = uVar16 + DAT_0001b408 + uVar5 + ((uVar21 | uVar23) & uVar19 | uVar21 & uVar23) +
           (uVar27 >> 0x1b | uVar27 * 0x20);
  uVar26 = uVar30 ^ uVar26 ^ uVar15 ^ uVar12;
  uVar26 = uVar26 >> 0x1f | uVar26 << 1;
  uVar16 = uVar27 >> 2 | uVar27 * 0x40000000;
  uVar21 = uVar19 + DAT_0001b408 + uVar26 + ((uVar27 | uVar18) & uVar23 | uVar27 & uVar18) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar6 = uVar4 ^ uVar6 ^ uVar25 ^ uVar29;
  uVar6 = uVar6 >> 0x1f | uVar6 << 1;
  uVar19 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar22 = ((uVar22 | uVar16) & uVar18 | uVar22 & uVar16) + uVar23 + DAT_0001b408 + uVar6 +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar30 = uVar9 ^ uVar30 ^ uVar8 ^ uVar5;
  uVar30 = uVar30 >> 0x1f | uVar30 << 1;
  uVar23 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar21 = uVar18 + DAT_0001b408 + uVar30 + ((uVar21 | uVar19) & uVar16 | uVar21 & uVar19) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar4 = uVar4 ^ uVar13 ^ uVar24 ^ uVar26;
  uVar4 = uVar4 >> 0x1f | uVar4 << 1;
  uVar18 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar22 = uVar16 + DAT_0001b408 + uVar4 + ((uVar22 | uVar23) & uVar19 | uVar22 & uVar23) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar9 = uVar9 ^ uVar20 ^ uVar11 ^ uVar6;
  uVar9 = uVar9 >> 0x1f | uVar9 << 1;
  uVar16 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar13 = uVar13 ^ uVar2 ^ uVar12 ^ uVar30;
  uVar13 = uVar13 >> 0x1f | uVar13 << 1;
  uVar20 = uVar15 ^ uVar20 ^ uVar29 ^ uVar4;
  uVar27 = ((uVar21 | uVar18) & uVar23 | uVar21 & uVar18) + DAT_0001b408 + uVar9 + uVar19 +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar20 = uVar20 >> 0x1f | uVar20 << 1;
  uVar19 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar21 = uVar13 + DAT_0001b408 + uVar23 + (uVar22 & uVar16 | (uVar22 | uVar16) & uVar18) +
           (uVar27 >> 0x1b | uVar27 * 0x20);
  uVar23 = uVar27 >> 2 | uVar27 * 0x40000000;
  uVar22 = (uVar27 & uVar19 | (uVar27 | uVar19) & uVar16) + uVar18 + uVar20 + DAT_0001b408 +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar2 = uVar2 ^ uVar25 ^ uVar5 ^ uVar9;
  uVar2 = uVar2 >> 0x1f | uVar2 << 1;
  uVar18 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar21 = uVar2 + DAT_0001b408 + uVar16 + ((uVar21 | uVar23) & uVar19 | uVar21 & uVar23) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar15 = uVar8 ^ uVar15 ^ uVar26 ^ uVar13;
  uVar15 = uVar15 >> 0x1f | uVar15 << 1;
  uVar16 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar22 = uVar19 + DAT_0001b408 + uVar15 + ((uVar22 | uVar18) & uVar23 | uVar22 & uVar18) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar25 = uVar24 ^ uVar25 ^ uVar6 ^ uVar20;
  uVar25 = uVar25 >> 0x1f | uVar25 << 1;
  uVar19 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar27 = uVar23 + DAT_0001b408 + uVar25 + ((uVar21 | uVar16) & uVar18 | uVar21 & uVar16) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar8 = uVar11 ^ uVar8 ^ uVar30 ^ uVar2;
  uVar8 = uVar8 >> 0x1f | uVar8 << 1;
  uVar23 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar21 = uVar18 + DAT_0001b408 + uVar8 + ((uVar22 | uVar19) & uVar16 | uVar22 & uVar19) +
           (uVar27 >> 0x1b | uVar27 * 0x20);
  uVar24 = uVar12 ^ uVar24 ^ uVar4 ^ uVar15;
  uVar24 = uVar24 >> 0x1f | uVar24 << 1;
  uVar18 = uVar27 >> 2 | uVar27 * 0x40000000;
  uVar22 = uVar16 + DAT_0001b408 + uVar24 + ((uVar27 | uVar23) & uVar19 | uVar27 & uVar23) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar11 = uVar29 ^ uVar11 ^ uVar9 ^ uVar25;
  uVar11 = uVar11 >> 0x1f | uVar11 << 1;
  uVar16 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar21 = uVar19 + DAT_0001b408 + uVar11 + ((uVar21 | uVar18) & uVar23 | uVar21 & uVar18) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar12 = uVar5 ^ uVar12 ^ uVar13 ^ uVar8;
  uVar12 = uVar12 >> 0x1f | uVar12 << 1;
  uVar19 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar22 = ((uVar22 | uVar16) & uVar18 | uVar22 & uVar16) + uVar23 + DAT_0001b408 + uVar12 +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar29 = uVar26 ^ uVar29 ^ uVar20 ^ uVar24;
  uVar29 = uVar29 >> 0x1f | uVar29 << 1;
  uVar23 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar27 = uVar18 + DAT_0001b408 + uVar29 + ((uVar21 | uVar19) & uVar16 | uVar21 & uVar19) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar18 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar5 = uVar6 ^ uVar5 ^ uVar2 ^ uVar11;
  uVar5 = uVar5 >> 0x1f | uVar5 << 1;
  uVar21 = DAT_0001b40c + uVar5 + uVar16 + (uVar23 ^ uVar19 ^ uVar22) +
           (uVar27 >> 0x1b | uVar27 * 0x20);
  uVar26 = uVar30 ^ uVar26 ^ uVar15 ^ uVar12;
  uVar26 = uVar26 >> 0x1f | uVar26 << 1;
  uVar16 = uVar27 >> 2 | uVar27 * 0x40000000;
  uVar22 = DAT_0001b40c + uVar26 + uVar19 + (uVar18 ^ uVar23 ^ uVar27) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar19 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar6 = uVar4 ^ uVar6 ^ uVar25 ^ uVar29;
  uVar6 = uVar6 >> 0x1f | uVar6 << 1;
  uVar21 = uVar6 + DAT_0001b40c + uVar23 + (uVar16 ^ uVar18 ^ uVar21) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar30 = uVar9 ^ uVar30 ^ uVar8 ^ uVar5;
  uVar30 = uVar30 >> 0x1f | uVar30 << 1;
  uVar23 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar22 = (uVar19 ^ uVar16 ^ uVar22) + DAT_0001b40c + uVar30 + uVar18 +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar4 = uVar4 ^ uVar13 ^ uVar24 ^ uVar26;
  uVar4 = uVar4 >> 0x1f | uVar4 << 1;
  uVar18 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar27 = uVar16 + DAT_0001b40c + uVar4 + (uVar23 ^ uVar19 ^ uVar21) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar9 = uVar20 ^ uVar9 ^ uVar11 ^ uVar6;
  uVar9 = uVar9 >> 0x1f | uVar9 << 1;
  uVar16 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar13 = uVar13 ^ uVar2 ^ uVar12 ^ uVar30;
  uVar13 = uVar13 >> 0x1f | uVar13 << 1;
  uVar21 = uVar19 + DAT_0001b714 + uVar9 + (uVar18 ^ uVar23 ^ uVar22) +
           (uVar27 >> 0x1b | uVar27 * 0x20);
  uVar19 = uVar27 >> 2 | uVar27 * 0x40000000;
  uVar22 = uVar23 + uVar13 + DAT_0001b714 + (uVar16 ^ uVar18 ^ uVar27) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar20 = uVar20 ^ uVar15 ^ uVar29 ^ uVar4;
  uVar20 = uVar20 >> 0x1f | uVar20 << 1;
  uVar23 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar21 = uVar20 + DAT_0001b714 + uVar18 + (uVar19 ^ uVar16 ^ uVar21) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar2 = uVar2 ^ uVar25 ^ uVar5 ^ uVar9;
  uVar2 = uVar2 >> 0x1f | uVar2 << 1;
  uVar18 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar22 = uVar16 + uVar2 + DAT_0001b714 + (uVar23 ^ uVar19 ^ uVar22) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar15 = uVar8 ^ uVar15 ^ uVar26 ^ uVar13;
  uVar15 = uVar15 >> 0x1f | uVar15 << 1;
  uVar16 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar27 = uVar19 + uVar15 + DAT_0001b714 + (uVar18 ^ uVar23 ^ uVar21) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar25 = uVar24 ^ uVar25 ^ uVar6 ^ uVar20;
  uVar25 = uVar25 >> 0x1f | uVar25 << 1;
  uVar19 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar21 = uVar23 + uVar25 + DAT_0001b714 + (uVar16 ^ uVar18 ^ uVar22) +
           (uVar27 >> 0x1b | uVar27 * 0x20);
  uVar23 = uVar27 >> 2 | uVar27 * 0x40000000;
  uVar8 = uVar11 ^ uVar8 ^ uVar30 ^ uVar2;
  uVar8 = uVar8 >> 0x1f | uVar8 << 1;
  uVar22 = uVar8 + DAT_0001b714 + uVar18 + (uVar19 ^ uVar16 ^ uVar27) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar24 = uVar12 ^ uVar24 ^ uVar4 ^ uVar15;
  uVar24 = uVar24 >> 0x1f | uVar24 << 1;
  uVar18 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar21 = uVar16 + DAT_0001b714 + uVar24 + (uVar23 ^ uVar19 ^ uVar21) +
           (uVar22 >> 0x1b | uVar22 * 0x20);
  uVar11 = uVar29 ^ uVar11 ^ uVar9 ^ uVar25;
  uVar11 = uVar11 >> 0x1f | uVar11 << 1;
  uVar16 = uVar22 >> 2 | uVar22 * 0x40000000;
  uVar19 = uVar19 + DAT_0001b714 + uVar11 + (uVar18 ^ uVar23 ^ uVar22) +
           (uVar21 >> 0x1b | uVar21 * 0x20);
  uVar13 = uVar5 ^ uVar12 ^ uVar13 ^ uVar8;
  uVar13 = uVar13 >> 0x1f | uVar13 << 1;
  uVar12 = uVar21 >> 2 | uVar21 * 0x40000000;
  uVar23 = uVar23 + DAT_0001b714 + uVar13 + (uVar16 ^ uVar18 ^ uVar21) +
           (uVar19 >> 0x1b | uVar19 * 0x20);
  uVar24 = uVar26 ^ uVar29 ^ uVar20 ^ uVar24;
  uVar24 = uVar24 >> 0x1f | uVar24 << 1;
  uVar20 = uVar19 >> 2 | uVar19 * 0x40000000;
  uVar29 = uVar18 + DAT_0001b714 + uVar24 + (uVar12 ^ uVar16 ^ uVar19) +
           (uVar23 >> 0x1b | uVar23 * 0x20);
  uVar11 = uVar6 ^ uVar5 ^ uVar2 ^ uVar11;
  uVar2 = uVar11 >> 0x1f | uVar11 << 1;
  uVar11 = uVar23 >> 2 | uVar23 * 0x40000000;
  uVar5 = uVar16 + DAT_0001b714 + uVar2 + (uVar20 ^ uVar12 ^ uVar23) +
          (uVar29 >> 0x1b | uVar29 * 0x20);
  uVar13 = uVar30 ^ uVar26 ^ uVar15 ^ uVar13;
  uVar15 = uVar29 >> 2 | uVar29 * 0x40000000;
  uVar12 = DAT_0001b714 + (uVar13 >> 0x1f | uVar13 << 1) + uVar12 + (uVar11 ^ uVar20 ^ uVar29) +
           (uVar5 >> 0x1b | uVar5 * 0x20);
  uVar24 = uVar6 ^ uVar4 ^ uVar25 ^ uVar24;
  uVar13 = uVar5 >> 2 | uVar5 * 0x40000000;
  uVar2 = uVar9 ^ uVar30 ^ uVar8 ^ uVar2;
  uVar24 = DAT_0001b714 + (uVar24 >> 0x1f | uVar24 << 1) + uVar20 + (uVar15 ^ uVar11 ^ uVar5) +
           (uVar12 >> 0x1b | uVar12 * 0x20);
  *param_1 = uVar11 + uVar14 + DAT_0001b714 + (uVar2 >> 0x1f | uVar2 << 1) +
             (uVar13 ^ uVar15 ^ uVar12) + (uVar24 >> 0x1b | uVar24 * 0x20);
  iVar10 = *piVar7;
  param_1[1] = uVar24 + uVar17;
  param_1[2] = uVar1 + (uVar12 >> 2 | uVar12 * 0x40000000);
  param_1[3] = uVar13 + uVar3;
  param_1[4] = uVar15 + param_1[4];
  if (local_2c != iVar10) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== SHA1Init @ 0001b718 size=58 ==== */

void SHA1Init(int *param_1)

{
  int iVar1;
  
  if (param_1 == (int *)0x0) {
    __assert2(DAT_0001b764 + 0x1b72c,0xe3,DAT_0001b760 + 0x1b73a,DAT_0001b768 + 0x1b730);
  }
  iVar1 = DAT_0001b754;
  *param_1 = DAT_0001b754;
  param_1[1] = iVar1 + -0x77777778;
  iVar1 = DAT_0001b758;
  param_1[2] = DAT_0001b758;
  param_1[3] = iVar1 + 0x77777778;
  param_1[4] = DAT_0001b75c;
  param_1[6] = 0;
  param_1[5] = 0;
  return;
}


/* ==== SHA1Update @ 0001b76c size=152 ==== */

void SHA1Update(int param_1,void *param_2,uint param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  size_t __n;
  
  if (param_1 == 0) {
    __assert2(DAT_0001b808 + 0x1b784,0xf6,DAT_0001b804 + 0x1b7a2,DAT_0001b80c + 0x1b788);
  }
  if (param_2 == (void *)0x0) {
    __assert2(DAT_0001b814 + 0x1b79a,0xf7,DAT_0001b810 + 0x1b7b8,DAT_0001b818 + 0x1b79e);
  }
  uVar1 = *(uint *)(param_1 + 0x14);
  uVar2 = uVar1 + param_3 * 8;
  *(uint *)(param_1 + 0x14) = uVar2;
  if (uVar2 < uVar1) {
    *(uint *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + 1 + (param_3 >> 0x1d);
  }
  uVar1 = (uVar1 & 0x1ff) >> 3;
  __n = 0;
  if (0x3f < param_3 + uVar1) {
    __n = 0x40 - uVar1;
    memcpy((void *)(param_1 + uVar1 + 0x1c),param_2,__n);
    SHA1Transform(param_1,param_1 + 0x1c);
    for (; __n + 0x3f < param_3; __n = __n + 0x40) {
      SHA1Transform(param_1,(int)param_2 + __n);
    }
    uVar1 = 0;
  }
  (*(code *)PTR_memcpy_0002532c)(param_1 + uVar1 + 0x1c,(int)param_2 + __n,param_3 - __n,param_4);
  return;
}


/* ==== SHA1Final @ 0001b81c size=204 ==== */

undefined8 SHA1Final(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  int local_24 [3];
  
  piVar4 = *(int **)(DAT_0001b8e8 + 0x1b82c + DAT_0001b8ec);
  local_24[2] = *piVar4;
  local_24[0] = param_2;
  local_24[1] = param_3;
  if (param_1 == 0) {
    __assert2(DAT_0001b8f4 + 0x1b842,0x112,DAT_0001b8f0 + 0x1b870,DAT_0001b8f8 + 0x1b846);
  }
  if (param_2 == 0) {
    __assert2(DAT_0001b900 + 0x1b85a,0x113,DAT_0001b8fc + 0x1b888,DAT_0001b904 + 0x1b85e);
  }
  iVar1 = DAT_0001b90c;
  uVar3 = 0;
  do {
    if (uVar3 < 4) {
      iVar2 = 0x14;
    }
    else {
      iVar2 = 0x10;
    }
    *(char *)(uVar3 + (int)local_24) = (char)(*(uint *)(param_2 + iVar2 + 4) >> ((~uVar3 & 3) << 3))
    ;
    uVar3 = uVar3 + 1;
  } while (uVar3 != 8);
  SHA1Update(param_2,DAT_0001b908 + 0x1b892,1);
  while ((*(uint *)(param_2 + 0x14) & 0x1f8) != 0x1c0) {
    SHA1Update(param_2,iVar1 + 0x1b8ce,1);
  }
  SHA1Update(param_2,local_24,8);
  if (param_1 != 0) {
    uVar3 = 0;
    do {
      *(char *)(param_1 + uVar3) =
           (char)(*(uint *)(param_2 + (uVar3 & 0xfffffffc)) >> ((~uVar3 & 3) << 3));
      uVar3 = uVar3 + 1;
    } while (uVar3 != 0x14);
  }
  if (local_24[2] != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return CONCAT44(local_24[0],param_1);
}


/* ==== strcasestr @ 0001b910 size=122 ==== */

char * strcasestr(char *__haystack,char *__needle)

{
  char cVar1;
  size_t __n;
  int iVar2;
  int iVar3;
  byte *__s1;
  
  iVar3 = DAT_0001b98c + 0x1b91e;
  if (__haystack == (char *)0x0) {
    __assert2(DAT_0001b990 + 0x1b92a,0x3a,DAT_0001b994 + 0x1b92c,DAT_0001b998 + 0x1b92e);
  }
  if (__needle == (char *)0x0) {
    __assert2(DAT_0001b99c + 0x1b93e,0x3b,DAT_0001b9a0 + 0x1b940,DAT_0001b9a4 + 0x1b942);
  }
  if ((byte)*__needle != 0) {
    iVar3 = **(int **)(iVar3 + DAT_0001b9a8);
    cVar1 = *(char *)(iVar3 + (uint)(byte)*__needle * 2);
    __n = strlen(__needle + 1);
    __s1 = (byte *)__haystack;
    do {
      __haystack = (char *)__s1;
      __s1 = (byte *)(__haystack + 1);
      if ((byte)*__haystack == 0) {
        return (char *)0x0;
      }
    } while ((*(char *)(iVar3 + (uint)(byte)*__haystack * 2) != cVar1) ||
            (iVar2 = strncasecmp((char *)__s1,__needle + 1,__n), iVar2 != 0));
  }
  return (char *)(byte *)__haystack;
}


/* ==== __atomic_cmpxchg @ 0001b9ac size=24 ==== */

bool __atomic_cmpxchg(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = _smp_cmpxchg(param_3,param_1,param_2);
  return iVar1 != param_1;
}


/* ==== __atomic_swap @ 0001b9c4 size=12 ==== */

void __atomic_swap(undefined4 param_1,undefined4 param_2)

{
  (*(code *)&LAB_00014b78)(param_2,param_1);
  return;
}


/* ==== __atomic_dec @ 0001b9ce size=8 ==== */

void __atomic_dec(undefined4 param_1)

{
  (*(code *)&LAB_00014e30)(param_1,1);
  return;
}


/* ==== __atomic_inc @ 0001b9d4 size=8 ==== */

void __atomic_inc(undefined4 param_1)

{
  (*(code *)&LAB_00015318)(param_1,1);
  return;
}


/* ==== __aeabi_memcpy8 @ 0001b9da size=4 ==== */

void __aeabi_memcpy8(void *param_1,void *param_2,size_t param_3)

{
  memcpy(param_1,param_2,param_3);
  return;
}


/* ==== __aeabi_memcpy4 @ 0001b9de size=4 ==== */

void __aeabi_memcpy4(void *param_1,void *param_2,size_t param_3)

{
  memcpy(param_1,param_2,param_3);
  return;
}


/* ==== __aeabi_memcpy @ 0001b9e2 size=4 ==== */

void __aeabi_memcpy(void *param_1,void *param_2,size_t param_3)

{
  memcpy(param_1,param_2,param_3);
  return;
}


/* ==== __aeabi_memset8 @ 0001b9f2 size=10 ==== */

void __aeabi_memset8(void *param_1,size_t param_2,int param_3)

{
  memset(param_1,param_3,param_2);
  return;
}


/* ==== __aeabi_memset4 @ 0001b9fc size=10 ==== */

void __aeabi_memset4(void *param_1,size_t param_2,int param_3)

{
  memset(param_1,param_3,param_2);
  return;
}


/* ==== __aeabi_memset @ 0001ba06 size=12 ==== */

void __aeabi_memset(void *param_1,size_t param_2,int param_3)

{
  memset(param_1,param_3,param_2);
  return;
}


/* ==== __aeabi_memclr8 @ 0001ba10 size=8 ==== */

void __aeabi_memclr8(undefined4 param_1,undefined4 param_2)

{
  (*(code *)&LAB_00015038)(param_1,param_2,0);
  return;
}


/* ==== __aeabi_memclr4 @ 0001ba16 size=8 ==== */

void __aeabi_memclr4(undefined4 param_1,undefined4 param_2)

{
  (*(code *)&LAB_00014fe0)(param_1,param_2,0);
  return;
}


/* ==== __aeabi_memclr @ 0001ba1c size=8 ==== */

void __aeabi_memclr(undefined4 param_1,undefined4 param_2)

{
  (*(code *)&LAB_000153ec)(param_1,param_2,0);
  return;
}


/* ==== FUN_0001ba24 @ 0001ba24 size=138 ==== */

uint FUN_0001ba24(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  if ((param_1 & 1) != 0) {
    param_1 = param_1 & 0xfffffffe;
    uVar1 = 0x10000000;
  }
  if ((int)(param_1 << 0x1d) < 0) {
    param_1 = param_1 & 0xfffffffb;
    uVar1 = uVar1 | 0x20000000;
  }
  if ((int)(param_1 << 0x1e) < 0) {
    param_1 = param_1 & 0xfffffffd;
    uVar1 = uVar1 | 0x80000008;
  }
  if ((int)(param_1 << 0x1c) < 0) {
    param_1 = param_1 & 0xfffffff7;
    uVar1 = uVar1 | 0x80000020;
  }
  if ((int)(param_1 << 0x1b) < 0) {
    param_1 = param_1 & 0xffffffef;
    uVar1 = uVar1 | 0x80000040;
  }
  if ((int)(param_1 << 0x19) < 0) {
    param_1 = param_1 & 0xffffffbf;
    uVar1 = uVar1 | 0x80000001;
  }
  if ((int)(param_1 << 0x18) < 0) {
    param_1 = param_1 & 0xffffff7f;
    uVar1 = uVar1 | 0x80000004;
  }
  if ((int)(param_1 << 0x17) < 0) {
    param_1 = param_1 & 0xfffffeff;
    uVar1 = uVar1 | 0x80000002;
  }
  if ((int)(param_1 << 0x16) < 0) {
    uVar1 = uVar1 | 0x80000010;
  }
  return uVar1;
}


/* ==== epoll_create @ 0001bf04 size=150 ==== */

int epoll_create(int __size)

{
  __pid_t _Var1;
  undefined4 *puVar2;
  int *piVar3;
  int iVar4;
  char acStack_5c [64];
  int local_1c;
  
  piVar3 = *(int **)(DAT_0001bf9c + 0x1bf10 + DAT_0001bfa0);
  local_1c = *piVar3;
  _Var1 = getpid();
  slogf(0x2777,5,DAT_0001bfa4 + 0x1bf2c,_Var1,__size);
  if (__size < 1) {
    puVar2 = (undefined4 *)__get_errno_ptr();
    iVar4 = -1;
    *puVar2 = 0x16;
  }
  else {
    pthread_once((pthread_once_t *)(DAT_0001bfa8 + 0x1bf4c),
                 (__init_routine *)(DAT_0001bfac + 0x1bf4c));
    strncpy(acStack_5c,(char *)(DAT_0001bfb0 + 0x1bf58),0x40);
    iVar4 = open(acStack_5c,2);
    if (iVar4 < 0) {
      _Var1 = getpid();
      puVar2 = (undefined4 *)__get_errno_ptr();
      slogf(0x2777,2,DAT_0001bfb4 + 0x1bf86,_Var1,__size,*puVar2);
    }
  }
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar4;
}


/* ==== epoll_ctl @ 0001bfb8 size=198 ==== */

int epoll_ctl(int __epfd,int __op,int __fd,epoll_event *__event)

{
  __pid_t _Var1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  undefined4 uVar7;
  int *piVar8;
  int local_38;
  int local_34;
  uint32_t local_30;
  undefined4 uStack_2c;
  void *pvStack_28;
  undefined4 uStack_24;
  int local_1c;
  
  piVar8 = *(int **)(DAT_0001c084 + 0x1bfce + DAT_0001c088);
  local_1c = *piVar8;
  _Var1 = getpid();
  slogf(0x2777,5,DAT_0001c08c + 0x1bfec,_Var1,__epfd,__op,__fd,__event);
  if (__epfd == __fd) {
    puVar2 = (undefined4 *)__get_errno_ptr();
    uVar7 = 0x16;
LAB_0001c00a:
    *puVar2 = uVar7;
  }
  else if (__op == 2) {
    __event = (epoll_event *)(DAT_0001c090 + 0x1c03e);
LAB_0001c02e:
    memset(&local_38,0,0x18);
    local_30 = __event->events;
    uStack_2c = *(undefined4 *)&__event->field_0x4;
    pvStack_28 = (__event->data).ptr;
    uStack_24 = *(undefined4 *)((int)&(__event->data).u64 + 4);
    local_38 = __op;
    local_34 = __fd;
    iVar4 = devctl(__epfd,DAT_0001c080,&local_38,0x18,0);
    iVar6 = 0;
    if (iVar4 == 0) goto LAB_0001c06a;
    if (iVar4 == 0x19) {
      iVar4 = 0x16;
    }
    piVar5 = (int *)__get_errno_ptr();
    *piVar5 = iVar4;
  }
  else {
    if (__event == (epoll_event *)0x0) {
      puVar2 = (undefined4 *)__get_errno_ptr();
      uVar7 = 0xe;
      goto LAB_0001c00a;
    }
    uVar3 = FUN_0001ba24(__event->events);
    iVar6 = ionotify(__fd,2,uVar3 & 0x70000000,0);
    if (-1 < iVar6) goto LAB_0001c02e;
  }
  iVar6 = -1;
LAB_0001c06a:
  if (local_1c != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar6;
}


/* ==== epoll_wait @ 0001c094 size=1102 ==== */

int epoll_wait(int __epfd,epoll_event *__events,int __maxevents,int __timeout)

{
  undefined4 *puVar1;
  int iVar2;
  int *piVar3;
  undefined1 *__ptr;
  pollfd *__fds;
  int iVar4;
  undefined1 *puVar5;
  long lVar6;
  __time_t _Var7;
  uint uVar8;
  ushort uVar9;
  __time_t _Var10;
  undefined4 uVar11;
  int iVar12;
  __time_t *p_Var13;
  pollfd *ppVar14;
  uint uVar15;
  int iVar16;
  pollfd local_160 [10];
  undefined1 local_110 [140];
  int local_84;
  int local_80;
  pthread_mutex_t *local_7c;
  int *local_78;
  pollfd *local_74;
  undefined1 *local_70;
  undefined1 *local_6c;
  int local_68;
  int local_64;
  int local_60;
  timespec *local_5c;
  timespec local_58;
  __time_t _Stack_50;
  __time_t _Stack_4c;
  timespec local_48 [2];
  uint local_38 [2];
  uint32_t local_30;
  int local_2c;
  
  local_70 = local_110;
  local_78 = *(int **)(DAT_0001c41c + 0x1c0b0 + DAT_0001c420);
  local_80 = DAT_0001c424 + 0x1c0bc;
  local_2c = *local_78;
  local_74 = local_160;
  local_7c = (pthread_mutex_t *)(DAT_0001c428 + 0x1c0ce);
  local_5c = local_48;
  local_68 = __maxevents;
  local_64 = __epfd;
  do {
    __ptr = local_70;
    __fds = local_74;
    uVar15 = 1 - (int)__events;
    if ((epoll_event *)0x1 < __events) {
      uVar15 = 0;
    }
    if (local_68 < 1) {
      uVar15 = uVar15 | 1;
    }
    if ((uVar15 != 0) || (__timeout < -1)) {
      puVar1 = (undefined4 *)__get_errno_ptr();
      *puVar1 = 0x16;
LAB_0001c502:
      iVar12 = -1;
      break;
    }
    local_38[0] = uVar15;
    pthread_mutex_lock(local_7c);
    local_60 = 0;
    uVar15 = 8;
    while( true ) {
      iVar2 = devctl(local_64,DAT_0001c400,__ptr,uVar15 << 4,local_38);
      uVar8 = local_38[0];
      if (iVar2 != 0) {
        if (iVar2 == 0x19) {
          iVar2 = 0x16;
        }
        pthread_mutex_unlock((pthread_mutex_t *)(DAT_0001c42c + 0x1c148));
        piVar3 = (int *)__get_errno_ptr();
        *piVar3 = iVar2;
        goto LAB_0001c502;
      }
      if ((int)local_38[0] <= (int)uVar15) break;
      if (local_60 != 0) {
        free(__ptr);
        free(__fds);
      }
      __ptr = malloc(uVar8 << 4);
      __fds = malloc((local_38[0] + 1) * 8);
      uVar15 = 1 - (int)__ptr;
      if ((undefined1 *)0x1 < __ptr) {
        uVar15 = 0;
      }
      if (__fds == (pollfd *)0x0) {
        uVar15 = uVar15 | 1;
      }
      if (uVar15 != 0) {
        pthread_mutex_unlock((pthread_mutex_t *)(DAT_0001c430 + 0x1c1b0));
        puVar1 = (undefined4 *)__get_errno_ptr();
        *puVar1 = 0xc;
        goto LAB_0001c4f6;
      }
      local_60 = 1;
      uVar15 = uVar8;
    }
    p_Var13 = (__time_t *)(__ptr + 8);
    iVar12 = 0;
    local_6c = __ptr;
    for (iVar2 = 0; __ptr = local_6c, iVar2 < (int)local_38[0]; iVar2 = iVar2 + 1) {
      iVar16 = iVar12;
      if (p_Var13[-1] < 0) {
        uVar11 = FUN_0001ba24(p_Var13[-1] & 0x145);
        uVar15 = ionotify(p_Var13[-2],2,uVar11,0);
        if (uVar15 == 0) {
          local_58.tv_sec = p_Var13[-2];
          _Stack_50 = *p_Var13;
          _Stack_4c = p_Var13[1];
          local_58.tv_nsec = p_Var13[-1] & 0x145U | 0x80000000;
          iVar4 = devctl(local_64,DAT_0001c404,&local_58,0x10,0);
          if (iVar4 != 0) {
            iVar2 = DAT_0001c434 + 0x1c21e;
LAB_0001c2b4:
            __ptr = local_6c;
            local_84 = iVar4;
            pthread_mutex_unlock((pthread_mutex_t *)(iVar2 + 4));
            piVar3 = (int *)__get_errno_ptr();
            *piVar3 = local_84;
            goto LAB_0001c4f2;
          }
        }
        else if (uVar15 != 0xffffffff && iVar12 < local_68) {
          lVar6 = p_Var13[-1];
          _Var7 = *p_Var13;
          _Var10 = p_Var13[1];
          local_5c->tv_sec = p_Var13[-2];
          local_5c->tv_nsec = lVar6;
          local_5c[1].tv_sec = _Var7;
          local_5c[1].tv_nsec = _Var10;
          if ((DAT_0001c408 & uVar15) == 0) {
            local_48[0].tv_nsec = 0;
          }
          else {
            local_48[0].tv_nsec = 0x41;
          }
          if ((DAT_0001c40c & uVar15) != 0) {
            local_48[0].tv_nsec = local_48[0].tv_nsec | 0x104;
          }
          if ((DAT_0001c410 & uVar15) != 0) {
            local_48[0].tv_nsec = local_48[0].tv_nsec | 0x80;
          }
          if ((int)(uVar15 << 0x1b) < 0) {
            local_48[0].tv_nsec = local_48[0].tv_nsec | 0x200;
          }
          if ((int)(uVar15 << 0x1c) < 0) {
            local_48[0].tv_nsec = local_48[0].tv_nsec | 2;
          }
          if ((int)(uVar15 << 0x1a) < 0) {
            local_48[0].tv_nsec = local_48[0].tv_nsec | 8;
          }
          if ((int)(uVar15 << 0x19) < 0) {
            local_48[0].tv_nsec = local_48[0].tv_nsec | 0x10;
          }
          local_48[0].tv_nsec = local_48[0].tv_nsec | 0x80000000;
          local_30 = 0;
          iVar4 = devctl(local_64,DAT_0001c404,local_48,0x10,&local_30);
          if (iVar4 != 0) {
            iVar2 = DAT_0001c438 + 0x1c2b6;
            goto LAB_0001c2b4;
          }
          if (local_30 != 0) {
            iVar16 = iVar12 + 1;
            __events[iVar12].events = local_30;
            _Var7 = p_Var13[1];
            __events[iVar12].data.ptr = (void *)*p_Var13;
            *(__time_t *)((int)&__events[iVar12].data.u64 + 4) = _Var7;
          }
        }
        p_Var13[-1] = DAT_0001c414 & p_Var13[-1];
      }
      p_Var13 = p_Var13 + 4;
      iVar12 = iVar16;
    }
    if (iVar12 != 0) {
      __timeout = 0;
    }
    pthread_mutex_unlock((pthread_mutex_t *)(local_80 + 4));
    iVar2 = 0;
    __fds->events = 5;
    iVar16 = 0;
    __fds->fd = local_64;
    ppVar14 = __fds;
    while (iVar16 < (int)local_38[0]) {
      iVar16 = iVar16 + 1;
      ppVar14[1].fd = *(int *)(__ptr + iVar2);
      uVar15 = *(uint *)(__ptr + iVar2 + 4);
      uVar9 = (ushort)uVar15 & 1;
      if ((uVar15 & 4) != 0) {
        uVar9 = uVar9 | 2;
      }
      if ((uVar15 & 2) != 0) {
        uVar9 = uVar9 | 8;
      }
      if ((uVar15 & 0x40) != 0) {
        uVar9 = uVar9 | 1;
      }
      if ((uVar15 & 0x80) != 0) {
        uVar9 = uVar9 | 4;
      }
      if ((uVar15 & 0x100) != 0) {
        uVar9 = uVar9 | 2;
      }
      if ((int)(uVar15 << 0x16) < 0) {
        uVar9 = uVar9 | 0x10;
      }
      iVar2 = iVar2 + 0x10;
      ppVar14[1].events = uVar9;
      ppVar14 = ppVar14 + 1;
    }
    if (__timeout < 1) {
      iVar2 = poll(__fds,local_38[0] + 1,__timeout);
    }
    else {
      clock_gettime(2,local_48);
      iVar2 = poll(__fds,local_38[0] + 1,__timeout);
      clock_gettime(2,&local_58);
      iVar16 = __aeabi_idiv((local_58.tv_nsec - local_48[0].tv_nsec) + 500000,DAT_0001c418);
      iVar16 = (local_58.tv_sec - local_48[0].tv_sec) * 1000 + iVar16;
      if (__timeout < iVar16) {
        __timeout = 0;
      }
      else {
        __timeout = __timeout - iVar16;
      }
    }
    if (iVar2 < 0) {
LAB_0001c4f2:
      if (local_60 != 0) {
LAB_0001c4f6:
        free(__fds);
        free(__ptr);
      }
      goto LAB_0001c502;
    }
    if (iVar2 != 0) {
      puVar5 = __ptr;
      ppVar14 = __fds;
      for (iVar2 = 0; iVar12 < local_68 && iVar2 < (int)local_38[0]; iVar2 = iVar2 + 1) {
        iVar16 = iVar12;
        if (ppVar14[1].revents != 0) {
          uVar8 = (uint)ppVar14[1].revents;
          uVar15 = 0;
          if ((uVar8 & 8) != 0) {
            uVar15 = 2;
          }
          if ((uVar8 & 0x20) != 0) {
            uVar15 = uVar15 | 8;
          }
          if ((uVar8 & 0x40) != 0) {
            uVar15 = uVar15 | 0x10;
          }
          if ((uVar8 & 1) != 0) {
            uVar15 = uVar15 | 0x41;
          }
          if ((uVar8 & 4) != 0) {
            uVar15 = uVar15 | 4;
          }
          if ((uVar8 & 2) != 0) {
            uVar15 = uVar15 | 6;
          }
          if ((int)(uVar8 << 0x1b) < 0) {
            uVar15 = uVar15 | 0x10;
          }
          iVar16 = iVar12 + 1;
          __events[iVar12].events = uVar15;
          uVar11 = *(undefined4 *)(puVar5 + 0xc);
          __events[iVar12].data.ptr = *(void **)(puVar5 + 8);
          *(undefined4 *)((int)&__events[iVar12].data.u64 + 4) = uVar11;
        }
        ppVar14 = ppVar14 + 1;
        puVar5 = puVar5 + 0x10;
        iVar12 = iVar16;
      }
    }
    if (local_60 != 0) {
      free(__fds);
      free(__ptr);
    }
  } while (iVar12 == 0 && __timeout != 0);
  if (local_2c != *local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar12;
}


/* ==== _epoll_notify_close @ 0001c520 size=68 ==== */

undefined4 _epoll_notify_close(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  int local_c;
  
  if (param_1 == *(int *)(DAT_0001c568 + 0x1c52a)) {
    *(int *)(DAT_0001c568 + 0x1c52a) = -1;
  }
  if ((*(int *)(DAT_0001c56c + 0x1c53a) == -1) ||
     (local_c = param_1,
     iVar1 = devctl(*(int *)(DAT_0001c56c + 0x1c53a),DAT_0001c564,&local_c,4,0,param_2,param_3),
     iVar1 == 0)) {
    uVar3 = 0;
  }
  else {
    piVar2 = (int *)__get_errno_ptr();
    *piVar2 = iVar1;
    uVar3 = 0xffffffff;
  }
  return uVar3;
}


/* ==== eventfd @ 0001c570 size=114 ==== */

int eventfd(int __count,int __flags)

{
  int __fd;
  ssize_t sVar1;
  uint __oflag;
  int *piVar2;
  undefined4 local_30;
  undefined4 uStack_2c;
  int local_28;
  uint local_24;
  int local_1c;
  
  __oflag = 2;
  piVar2 = *(int **)(DAT_0001c5e4 + 0x1c57c + DAT_0001c5e8);
  if (__flags << 0x18 < 0) {
    __flags = __flags & 0xffffff7f;
    __oflag = 0x82;
  }
  local_1c = *piVar2;
  if (__flags << 0x12 < 0) {
    __oflag = __oflag | 0x2000;
    __flags = __flags & 0xffffdfff;
  }
  __fd = open((char *)(DAT_0001c5ec + 0x1c594),__oflag);
  if (-1 < __fd) {
    local_30 = 0xffffffff;
    uStack_2c = 0xffffffff;
    local_28 = __count;
    local_24 = __flags;
    sVar1 = write(__fd,&local_30,0x10);
    if (-1 < sVar1) goto LAB_0001c5d0;
    close(__fd);
  }
  __fd = -1;
LAB_0001c5d0:
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return __fd;
}


/* ==== eventfd_read @ 0001c5f0 size=34 ==== */

int eventfd_read(int __fd,eventfd_t *__value)

{
  ssize_t sVar1;
  undefined4 *puVar2;
  
  sVar1 = read(__fd,__value,8);
  if (-1 < sVar1) {
    if (sVar1 == 8) {
      return 0;
    }
    puVar2 = (undefined4 *)__get_errno_ptr();
    *puVar2 = 0x16;
  }
  return -1;
}


/* ==== eventfd_write @ 0001c612 size=42 ==== */

int eventfd_write(int __fd,eventfd_t __value)

{
  ssize_t sVar1;
  undefined4 *puVar2;
  eventfd_t local_10;
  undefined4 uStack_8;
  
  uStack_8 = (undefined4)__value;
  local_10 = __value;
  sVar1 = write(__fd,&local_10,8);
  if (-1 < sVar1) {
    if (sVar1 == 8) {
      return 0;
    }
    puVar2 = (undefined4 *)__get_errno_ptr();
    *puVar2 = 0x16;
  }
  return -1;
}


/* ==== vfdprintf @ 0001c63c size=70 ==== */

void vfdprintf(int param_1,char *param_2,__gnuc_va_list param_3)

{
  size_t __n;
  int *piVar1;
  char *local_18;
  int local_14;
  
  piVar1 = *(int **)(DAT_0001c684 + 0x1c648 + DAT_0001c688);
  local_14 = *piVar1;
  local_18 = (char *)0x0;
  __n = vasprintf(&local_18,param_2,param_3);
  if (-1 < (int)__n) {
    __n = write(param_1,local_18,__n);
    free(local_18);
  }
  if (local_14 != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(__n);
  }
  return;
}


/* ==== fdprintf @ 0001c68c size=48 ==== */

void fdprintf(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int *piVar2;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  piVar2 = *(int **)(DAT_0001c6bc + 0x1c69a + DAT_0001c6c0);
  iVar1 = *piVar2;
  uStack_8 = param_3;
  uStack_4 = param_4;
  vfdprintf(param_1,param_2,&uStack_8,iVar1,&uStack_8,iVar1,param_3);
  if (iVar1 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== futex @ 0001c718 size=500 ==== */

void futex(int *param_1,uint param_2,int param_3,uint *param_4)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int *piVar8;
  longlong local_30;
  int local_24;
  
  iVar7 = DAT_0001c910 + 0x1c72e;
  piVar8 = *(int **)(iVar7 + DAT_0001c914);
  local_24 = *piVar8;
  if ((int)(param_2 << 0x18) < 0) {
    if ((param_2 & 0xffffff7f) == 0) {
      pthread_mutex_lock((pthread_mutex_t *)(DAT_0001c918 + 0x1c750));
      if (*param_1 == param_3) {
        piVar4 = *(int **)(iVar7 + DAT_0001c91c);
        for (piVar6 = (int *)*piVar4; piVar6 != (int *)0x0; piVar6 = (int *)piVar6[4]) {
          if ((int *)*piVar6 == param_1) goto LAB_0001c7ba;
        }
        piVar6 = (int *)**(undefined4 **)(iVar7 + DAT_0001c924);
        if (piVar6 == (int *)0x0) {
          piVar6 = malloc(0x18);
          if (piVar6 == (int *)0x0) {
            puVar1 = (undefined4 *)__get_errno_ptr();
            uVar3 = 0xc;
            goto LAB_0001c804;
          }
        }
        else {
          if (piVar6[4] != 0) {
            *(int *)(piVar6[4] + 0x14) = piVar6[5];
          }
          *(int *)piVar6[5] = piVar6[4];
        }
        *piVar6 = (int)param_1;
        pthread_cond_init((pthread_cond_t *)(piVar6 + 1),(pthread_condattr_t *)0x0);
        piVar6[3] = 0;
        iVar2 = *piVar4;
        piVar6[4] = iVar2;
        if (iVar2 != 0) {
          *(int **)(iVar2 + 0x14) = piVar6 + 4;
        }
        *piVar4 = (int)piVar6;
        piVar6[5] = (int)piVar4;
LAB_0001c7ba:
        piVar6[3] = piVar6[3] + 1;
        if (param_4 == (uint *)0x0) {
LAB_0001c7f0:
          iVar2 = SyncCondvarWait(piVar6 + 1,DAT_0001c920 + 0x1c7f8);
        }
        else {
          local_30 = (ulonglong)DAT_0001c90c * (ulonglong)*param_4 + (longlong)(int)param_4[1];
          iVar2 = TimerTimeout(0,0x4000,0,&local_30,0);
          if (iVar2 != -1) goto LAB_0001c7f0;
        }
        iVar5 = piVar6[3];
        piVar6[3] = iVar5 + -1;
        if (iVar5 + -1 == 0) {
          pthread_cond_destroy((pthread_cond_t *)(piVar6 + 1));
          if (piVar6[4] != 0) {
            *(int *)(piVar6[4] + 0x14) = piVar6[5];
          }
          *(int *)piVar6[5] = piVar6[4];
          piVar4 = *(int **)(iVar7 + DAT_0001c924);
          iVar7 = *piVar4;
          piVar6[4] = iVar7;
          if (iVar7 != 0) {
            *(int **)(iVar7 + 0x14) = piVar6 + 4;
          }
          *piVar4 = (int)piVar6;
          piVar6[5] = (int)piVar4;
        }
      }
      else {
        puVar1 = (undefined4 *)__get_errno_ptr();
        uVar3 = 0xb;
LAB_0001c804:
        *puVar1 = uVar3;
        iVar2 = -1;
      }
      if (iVar2 == -1) {
        iVar7 = -1;
      }
      else {
        iVar7 = 0;
      }
      pthread_mutex_unlock((pthread_mutex_t *)(DAT_0001c928 + 0x1c84e));
      goto LAB_0001c8e8;
    }
    if ((param_2 & 0xffffff7f) == 1) {
      pthread_mutex_lock((pthread_mutex_t *)(DAT_0001c92c + 0x1c858));
      for (puVar1 = (undefined4 *)**(undefined4 **)(iVar7 + DAT_0001c91c);
          puVar1 != (undefined4 *)0x0; puVar1 = (undefined4 *)puVar1[4]) {
        if ((int *)*puVar1 == param_1) {
          if (param_3 == 1) {
            iVar2 = SyncCondvarSignal(puVar1 + 1,0);
            iVar7 = 1;
          }
          else if (param_3 < (int)puVar1[3]) {
            iVar7 = 0;
            iVar2 = 0;
            while ((iVar7 < param_3 && (iVar2 = SyncCondvarSignal(puVar1 + 1,0), iVar2 != -1))) {
              iVar7 = iVar7 + 1;
            }
          }
          else {
            iVar2 = SyncCondvarSignal(puVar1 + 1,1);
            iVar7 = puVar1[3];
          }
          goto LAB_0001c8c8;
        }
      }
      iVar7 = 0;
      iVar2 = 0;
LAB_0001c8c8:
      if (iVar2 == -1) {
        iVar7 = -1;
      }
      pthread_mutex_unlock((pthread_mutex_t *)(DAT_0001c930 + 0x1c8d8));
      goto LAB_0001c8e8;
    }
    puVar1 = (undefined4 *)__get_errno_ptr();
    uVar3 = 0x59;
  }
  else {
    puVar1 = (undefined4 *)__get_errno_ptr();
    uVar3 = 0x16;
  }
  iVar7 = -1;
  *puVar1 = uVar3;
LAB_0001c8e8:
  if (local_24 != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar7);
  }
  return;
}


/* ==== klogctl @ 0001c934 size=16 ==== */

int klogctl(int __type,char *__bufp,int __len)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)__get_errno_ptr(__type);
  *puVar1 = 0x59;
  return -1;
}


/* ==== mkdtemp @ 0001c944 size=374 ==== */

char * mkdtemp(char *__template)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined4 *puVar3;
  __pid_t _Var4;
  int iVar5;
  int *piVar6;
  char extraout_r1;
  char cVar7;
  int extraout_r1_00;
  int *piVar8;
  char *pcVar9;
  char *pcVar10;
  char *pcVar11;
  char *pcVar12;
  int iVar13;
  undefined1 auStack_78 [44];
  uint local_4c;
  int local_2c;
  
  iVar13 = DAT_0001cabc + 0x1c956;
  piVar8 = *(int **)(iVar13 + DAT_0001cac0);
  local_2c = *piVar8;
  pcVar12 = __template;
  do {
    pcVar9 = pcVar12;
    pcVar12 = pcVar9 + 1;
  } while (*pcVar9 != '\0');
  if (pcVar9 + -1 < __template) {
    puVar3 = (undefined4 *)__get_errno_ptr();
    *puVar3 = 0x16;
    pcVar11 = (char *)0x0;
  }
  else {
    _Var4 = getpid();
    pcVar12 = pcVar9 + -1;
    do {
      pcVar11 = pcVar12 + -1;
      if (*pcVar12 != 'X' || _Var4 == 0) break;
      __aeabi_idivmod(_Var4,10);
      *pcVar12 = extraout_r1 + '0';
      _Var4 = __aeabi_idiv(_Var4,10);
      pcVar12 = pcVar11;
    } while (__template <= pcVar11);
    for (; (__template <= pcVar12 && (*pcVar12 == 'X')); pcVar12 = pcVar12 + -1) {
      uVar2 = arc4random();
      __aeabi_uidivmod(uVar2,0x34);
      if (extraout_r1_00 < 0x1a) {
        cVar7 = (char)extraout_r1_00 + 'A';
      }
      else {
        cVar7 = (char)extraout_r1_00 + 'G';
      }
      *pcVar12 = cVar7;
    }
    pcVar11 = pcVar12;
    do {
      pcVar10 = pcVar11;
      if (pcVar10 <= __template) goto LAB_0001ca3e;
      pcVar11 = pcVar10 + -1;
    } while (*pcVar10 != '/');
    *pcVar10 = '\0';
    iVar5 = stat(__template,(stat *)auStack_78);
    *pcVar10 = '/';
    if (iVar5 == 0) {
      if ((local_4c & 0xf000) == 0x4000) {
LAB_0001ca3e:
        iVar5 = mkdir(__template,0x1c0);
        pcVar11 = __template;
        if (iVar5 != 0) {
          piVar6 = (int *)__get_errno_ptr();
          pcVar10 = pcVar12;
          if (*piVar6 != 0x11) {
LAB_0001ca9e:
            pcVar11 = (char *)0x0;
            goto LAB_0001caa4;
          }
          while( true ) {
            pcVar10 = pcVar10 + 1;
            cVar7 = *pcVar10;
            if (cVar7 == '\0') {
              pcVar11 = (char *)0x0;
              goto LAB_0001caa4;
            }
            iVar5 = (int)cVar7;
            if (iVar5 != 0x5a) break;
            if (pcVar10 == pcVar9) goto LAB_0001ca9e;
            *pcVar10 = 'a';
          }
          uVar1 = *(ushort *)(**(int **)(iVar13 + DAT_0001cac4) + iVar5 * 2);
          pcVar11 = (char *)(uVar1 & 0x20);
          if ((uVar1 & 0x20) == 0) {
            if (iVar5 == 0x7a) {
              *pcVar10 = 'A';
            }
            else {
              if (pcVar10 == pcVar9) goto LAB_0001caa4;
              *pcVar10 = cVar7 + '\x01';
            }
          }
          else {
            *pcVar10 = 'a';
          }
          goto LAB_0001ca3e;
        }
      }
      else {
        puVar3 = (undefined4 *)__get_errno_ptr();
        *puVar3 = 0x14;
        pcVar11 = (char *)0x0;
      }
    }
    else {
      pcVar11 = (char *)0x0;
    }
  }
LAB_0001caa4:
  if (local_2c != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return pcVar11;
}


/* ==== FUN_0001cac8 @ 0001cac8 size=104 ==== */

undefined8 FUN_0001cac8(char *param_1,undefined4 param_2,char *param_3)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  char *__dest;
  size_t __n;
  int iVar4;
  char *pcVar5;
  
  if (*param_3 == '/') {
    __n = 0x400;
    __dest = param_1;
    pcVar5 = param_1;
  }
  else {
    pcVar5 = (char *)0x400;
    iVar1 = iofdinfo(param_2,1,0,param_1,0x400,param_2,param_3);
    if (iVar1 < 1) {
      puVar2 = (undefined4 *)__get_errno_ptr();
      *puVar2 = 9;
      uVar3 = 0xffffffff;
      goto LAB_0001cb2e;
    }
    iVar4 = iVar1;
    if (param_1[iVar1 + -2] != '/') {
      iVar4 = iVar1 + 1;
      param_1[iVar1 + -1] = '/';
    }
    __dest = param_1 + iVar4 + -1;
    __n = 0x401 - iVar4;
  }
  strncpy(__dest,param_3,__n);
  uVar3 = 0;
  param_1[0x3ff] = '\0';
LAB_0001cb2e:
  return CONCAT44(pcVar5,uVar3);
}


/* ==== openat @ 0001cb30 size=128 ==== */

int openat(int __fd,char *__file,int __oflag,...)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 in_r3;
  undefined4 uVar3;
  int *piVar4;
  char acStack_41c [1024];
  int local_1c;
  
  piVar4 = *(int **)(DAT_0001cbb0 + 0x1cb40 + DAT_0001cbb4);
  local_1c = *piVar4;
  if (__fd < 0) {
    puVar1 = (undefined4 *)__get_errno_ptr();
    uVar3 = 9;
LAB_0001cb64:
    *puVar1 = uVar3;
  }
  else {
    if (__file == (char *)0x0) {
      puVar1 = (undefined4 *)__get_errno_ptr();
      uVar3 = 0x16;
      goto LAB_0001cb64;
    }
    iVar2 = FUN_0001cac8(acStack_41c,__fd);
    if (-1 < iVar2) {
      uVar3 = 0;
      if ((__oflag & 0x100U) != 0) {
        uVar3 = in_r3;
      }
      iVar2 = open(acStack_41c,__oflag | 0x8000,uVar3);
      goto LAB_0001cb94;
    }
  }
  iVar2 = -1;
LAB_0001cb94:
  if (local_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}


/* ==== fstatat @ 0001cbb8 size=134 ==== */

int fstatat(int __fd,char *__file,stat *__buf,int __flag)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int *piVar5;
  char acStack_41c [1024];
  int local_1c;
  
  piVar5 = *(int **)(DAT_0001cc40 + 0x1cbd0 + DAT_0001cc44);
  local_1c = *piVar5;
  if (__fd < 0) {
    puVar1 = (undefined4 *)__get_errno_ptr();
    uVar3 = 9;
LAB_0001cbfa:
    *puVar1 = uVar3;
  }
  else {
    uVar4 = 1 - (int)__file;
    if ((char *)0x1 < __file) {
      uVar4 = 0;
    }
    if (__buf == (stat *)0x0) {
      uVar4 = uVar4 | 1;
    }
    if (uVar4 != 0) {
      puVar1 = (undefined4 *)__get_errno_ptr();
      uVar3 = 0x16;
      goto LAB_0001cbfa;
    }
    iVar2 = FUN_0001cac8(acStack_41c,__fd,__file);
    if (-1 < iVar2) {
      if ((__flag & 0x100U) == 0) {
        iVar2 = stat(acStack_41c,__buf);
      }
      else {
        iVar2 = lstat(acStack_41c,__buf);
      }
      goto LAB_0001cc26;
    }
  }
  iVar2 = -1;
LAB_0001cc26:
  if (local_1c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}


/* ==== fstatat64 @ 0001cc48 size=134 ==== */

int fstatat64(int __fd,char *__file,stat64 *__buf,int __flag)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int *piVar5;
  char acStack_41c [1024];
  int local_1c;
  
  piVar5 = *(int **)(DAT_0001ccd0 + 0x1cc60 + DAT_0001ccd4);
  local_1c = *piVar5;
  if (__fd < 0) {
    puVar1 = (undefined4 *)__get_errno_ptr();
    uVar3 = 9;
LAB_0001cc8a:
    *puVar1 = uVar3;
  }
  else {
    uVar4 = 1 - (int)__file;
    if ((char *)0x1 < __file) {
      uVar4 = 0;
    }
    if (__buf == (stat64 *)0x0) {
      uVar4 = uVar4 | 1;
    }
    if (uVar4 != 0) {
      puVar1 = (undefined4 *)__get_errno_ptr();
      uVar3 = 0x16;
      goto LAB_0001cc8a;
    }
    iVar2 = FUN_0001cac8(acStack_41c,__fd,__file);
    if (-1 < iVar2) {
      if ((__flag & 0x100U) == 0) {
        iVar2 = stat64(acStack_41c,__buf);
      }
      else {
        iVar2 = lstat64(acStack_41c,__buf);
      }
      goto LAB_0001ccb6;
    }
  }
  iVar2 = -1;
LAB_0001ccb6:
  if (local_1c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}


/* ==== unlinkat @ 0001ccd8 size=124 ==== */

int unlinkat(int __fd,char *__name,int __flag)

{
  undefined4 *puVar1;
  __gid_t _Var2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  char acStack_414 [1024];
  int local_14;
  
  piVar5 = *(int **)(DAT_0001cd54 + 0x1ccee + DAT_0001cd58);
  local_14 = *piVar5;
  if (__fd < 0) {
    puVar1 = (undefined4 *)__get_errno_ptr();
    uVar4 = 9;
LAB_0001cd06:
    *puVar1 = uVar4;
  }
  else {
    if (__name == (char *)0x0) {
      puVar1 = (undefined4 *)__get_errno_ptr();
      uVar4 = 0x16;
      goto LAB_0001cd06;
    }
    iVar3 = FUN_0001cac8(acStack_414,__fd,__name);
    if (-1 < iVar3) {
      _Var2 = getegid();
      if (_Var2 == 0) {
        lchown(acStack_414,0,0);
      }
      if (__flag << 0x16 < 0) {
        iVar3 = rmdir(acStack_414);
      }
      else {
        iVar3 = unlink(acStack_414);
      }
      goto LAB_0001cd3e;
    }
  }
  iVar3 = -1;
LAB_0001cd3e:
  if (local_14 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar3;
}


/* ==== fchownat @ 0001cd5c size=130 ==== */

int fchownat(int __fd,char *__file,__uid_t __owner,__gid_t __group,int __flag)

{
  undefined4 *puVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  char acStack_424 [1024];
  int local_24;
  
  piVar3 = *(int **)(DAT_0001cde0 + 0x1cd74 + DAT_0001cde4);
  local_24 = *piVar3;
  if (__fd < 0) {
    puVar1 = (undefined4 *)__get_errno_ptr();
    uVar4 = 9;
LAB_0001cd96:
    *puVar1 = uVar4;
  }
  else {
    if (__file == (char *)0x0) {
      puVar1 = (undefined4 *)__get_errno_ptr();
      uVar4 = 0x16;
      goto LAB_0001cd96;
    }
    iVar2 = FUN_0001cac8(acStack_424,__fd,__file);
    if (-1 < iVar2) {
      if ((__flag & 0x100U) == 0) {
        iVar2 = chown(acStack_424,__owner,__group);
      }
      else {
        iVar2 = lchown(acStack_424,__owner,__group);
      }
      goto LAB_0001cdc4;
    }
  }
  iVar2 = -1;
LAB_0001cdc4:
  if (local_24 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}


/* ==== renameat @ 0001cde8 size=152 ==== */

int renameat(int __oldfd,char *__old,int __newfd,char *__new)

{
  undefined4 *puVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  uint uVar5;
  char acStack_81c [1024];
  char acStack_41c [1024];
  int local_1c;
  
  piVar3 = *(int **)(DAT_0001ce80 + 0x1ce00 + DAT_0001ce84);
  local_1c = *piVar3;
  if ((__newfd | __oldfd) < 0) {
    puVar1 = (undefined4 *)__get_errno_ptr();
    uVar4 = 9;
LAB_0001ce30:
    *puVar1 = uVar4;
  }
  else {
    uVar5 = 1 - (int)__old;
    if ((char *)0x1 < __old) {
      uVar5 = 0;
    }
    if (__new == (char *)0x0) {
      uVar5 = uVar5 | 1;
    }
    if (uVar5 != 0) {
      puVar1 = (undefined4 *)__get_errno_ptr();
      uVar4 = 0x16;
      goto LAB_0001ce30;
    }
    iVar2 = FUN_0001cac8(acStack_81c,__oldfd,__old);
    if ((-1 < iVar2) && (iVar2 = FUN_0001cac8(acStack_41c,__newfd,__new), -1 < iVar2)) {
      iVar2 = rename(acStack_81c,acStack_41c);
      goto LAB_0001ce66;
    }
  }
  iVar2 = -1;
LAB_0001ce66:
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}


/* ==== mkdirat @ 0001ce88 size=76 ==== */

int mkdirat(int __fd,char *__path,__mode_t __mode)

{
  int iVar1;
  int *piVar2;
  char acStack_414 [1024];
  int local_14;
  
  piVar2 = *(int **)(DAT_0001ced4 + 0x1ce9e + DAT_0001ced8);
  local_14 = *piVar2;
  iVar1 = FUN_0001cac8(acStack_414,__fd,__path);
  if (iVar1 < 0) {
    iVar1 = -1;
  }
  else {
    iVar1 = mkdir(acStack_414,__mode);
  }
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}


/* ==== fchmodat @ 0001cedc size=94 ==== */

int fchmodat(int __fd,char *__file,__mode_t __mode,int __flag)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  char acStack_41c [1024];
  int local_1c;
  
  piVar3 = *(int **)(DAT_0001cf3c + 0x1cef2 + DAT_0001cf40);
  local_1c = *piVar3;
  iVar1 = FUN_0001cac8(acStack_41c,__fd,__file);
  if (-1 < iVar1) {
    if (-1 < __flag << 0x17) {
      iVar1 = chmod(acStack_41c,__mode);
      goto LAB_0001cf24;
    }
    puVar2 = (undefined4 *)__get_errno_ptr();
    *puVar2 = 0x16;
  }
  iVar1 = -1;
LAB_0001cf24:
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}


/* ==== faccessat @ 0001cf44 size=76 ==== */

int faccessat(int __fd,char *__file,int __type,int __flag)

{
  int iVar1;
  int *piVar2;
  char acStack_414 [1024];
  int local_14;
  
  piVar2 = *(int **)(DAT_0001cf90 + 0x1cf5a + DAT_0001cf94);
  local_14 = *piVar2;
  iVar1 = FUN_0001cac8(acStack_414,__fd,__file);
  if (iVar1 < 0) {
    iVar1 = -1;
  }
  else {
    iVar1 = access(acStack_414,__type);
  }
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}


/* ==== utimensat @ 0001cf98 size=112 ==== */

int utimensat(int __fd,char *__path,timespec *__times,int __flags)

{
  int iVar1;
  timeval *__tvp;
  int *piVar2;
  timeval local_428;
  __time_t local_420;
  undefined4 local_41c;
  char acStack_414 [1024];
  int local_14;
  
  piVar2 = *(int **)(DAT_0001d008 + 0x1cfae + DAT_0001d00c);
  local_14 = *piVar2;
  iVar1 = FUN_0001cac8(acStack_414,__fd,__path);
  if (iVar1 < 0) {
    iVar1 = -1;
  }
  else {
    __tvp = (timeval *)0x0;
    if (__times != (timespec *)0x0) {
      local_428.tv_sec = __times->tv_sec;
      local_428.tv_usec = __aeabi_idiv(__times->tv_nsec,1000);
      local_420 = __times[1].tv_sec;
      local_41c = __aeabi_idiv(__times[1].tv_nsec,1000);
      __tvp = &local_428;
    }
    iVar1 = utimes(acStack_414,__tvp);
  }
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}


/* ==== isdir @ 0001d010 size=126 ==== */

undefined4 isdir(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  ushort *puVar3;
  
  if (param_1 == 0) {
    puVar1 = (undefined4 *)__get_errno_ptr();
    *puVar1 = 0x16;
    return 0;
  }
  iVar2 = strcmp((char *)(param_1 + 0x14),(char *)(DAT_0001d090 + 0x1d02e));
  if ((iVar2 != 0) &&
     (iVar2 = strcmp((char *)(param_1 + 0x14),(char *)(DAT_0001d094 + 0x1d03a)), iVar2 != 0)) {
    puVar3 = (ushort *)(param_1 + ((int)*(short *)(param_1 + 0x12) + 0x1cU & 0xfffffff8));
    while( true ) {
      if ((int)*(short *)(param_1 + 0x10) < (int)puVar3 + (8 - param_1)) {
        return 0;
      }
      if ((int)*(short *)(param_1 + 0x10) < (int)((int)puVar3 + ((*puVar3 + 8) - param_1))) {
        return 0;
      }
      if ((puVar3[1] - 1 < 2) && ((*(uint *)(puVar3 + 0x1a) & 0xf000) == 0x4000)) break;
      puVar3 = (ushort *)((int)puVar3 + *puVar3 + 0xf & 0xfffffff8);
    }
  }
  return 1;
}


/* ==== isreg @ 0001d098 size=98 ==== */

undefined4 isreg(int param_1)

{
  undefined4 *puVar1;
  ushort *puVar2;
  
  if (param_1 == 0) {
    puVar1 = (undefined4 *)__get_errno_ptr();
    *puVar1 = 0x16;
    return 0;
  }
  puVar2 = (ushort *)(param_1 + ((int)*(short *)(param_1 + 0x12) + 0x1cU & 0xfffffff8));
  while( true ) {
    if ((int)*(short *)(param_1 + 0x10) < (int)puVar2 + (8 - param_1)) {
      return 0;
    }
    if ((int)*(short *)(param_1 + 0x10) < (int)((int)puVar2 + ((*puVar2 + 8) - param_1))) break;
    if ((puVar2[1] - 1 < 2) && ((*(uint *)(puVar2 + 0x1a) & 0xf000) == 0x8000)) {
      return 1;
    }
    puVar2 = (ushort *)((int)puVar2 + *puVar2 + 0xf & 0xfffffff8);
  }
  return 0;
}


/* ==== islnk @ 0001d0fa size=98 ==== */

undefined4 islnk(int param_1)

{
  undefined4 *puVar1;
  ushort *puVar2;
  
  if (param_1 == 0) {
    puVar1 = (undefined4 *)__get_errno_ptr();
    *puVar1 = 0x16;
    return 0;
  }
  puVar2 = (ushort *)(param_1 + ((int)*(short *)(param_1 + 0x12) + 0x1cU & 0xfffffff8));
  while( true ) {
    if ((int)*(short *)(param_1 + 0x10) < (int)puVar2 + (8 - param_1)) {
      return 0;
    }
    if ((int)*(short *)(param_1 + 0x10) < (int)((int)puVar2 + ((*puVar2 + 8) - param_1))) break;
    if ((puVar2[1] - 1 < 2) && ((*(uint *)(puVar2 + 0x1a) & 0xf000) == 0xa000)) {
      return 1;
    }
    puVar2 = (ushort *)((int)puVar2 + *puVar2 + 0xf & 0xfffffff8);
  }
  return 0;
}


/* ==== prctl @ 0001d15c size=42 ==== */

int prctl(int __option,...)

{
  pthread_t __target_thread;
  char *in_r1;
  
  switch(__option) {
  case 3:
    return 1;
  case 4:
  case 8:
    return 0;
  default:
    return -1;
  case 0xf:
    __target_thread = pthread_self();
    pthread_setname_np(__target_thread,in_r1);
    return 0;
  }
}


/* ==== setpriority @ 0001d194 size=172 ==== */

int setpriority(__priority_which_t __which,id_t __who,int __prio)

{
  __uid_t _Var1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *piVar5;
  undefined4 local_40 [11];
  int local_14;
  
  piVar5 = *(int **)(DAT_0001d240 + 0x1d1a2 + DAT_0001d244);
  local_14 = *piVar5;
  if (__which == PRIO_PROCESS) {
    if ((__prio < 10) && (__prio < -1)) {
      local_40[0] = 0xc;
      if (__prio != -2) {
        if (__prio < -4) {
          local_40[0] = 0xf;
          if ((__prio < -8) && (local_40[0] = 0x19, __prio < -0x10)) {
            if (__prio < -0x13) {
              local_40[0] = 0x1b;
            }
            else {
              local_40[0] = 0x1a;
            }
          }
        }
        else {
          local_40[0] = 0xe;
        }
      }
    }
    else {
      local_40[0] = 10;
    }
    _Var1 = getuid();
    if ((9999 < (int)_Var1) && (local_40[0] = 0xc, __who != 1)) {
      local_40[0] = 10;
    }
    iVar2 = SchedSet(0,__who,0,local_40);
    if ((iVar2 < 0) && (piVar3 = (int *)__get_errno_ptr(), *piVar3 == 3)) {
      iVar2 = SchedSet(__who,1,0,local_40);
    }
  }
  else {
    iVar2 = -1;
    puVar4 = (undefined4 *)__get_errno_ptr();
    *puVar4 = 0x30;
  }
  if (local_14 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar2;
}


/* ==== getpriority @ 0001d248 size=136 ==== */

int getpriority(__priority_which_t __which,id_t __who)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 local_40 [11];
  int local_14;
  
  piVar4 = *(int **)(DAT_0001d2e4 + 0x1d254 + DAT_0001d2e8);
  local_14 = *piVar4;
  if (__which == PRIO_PROCESS) {
    iVar1 = SchedGet(0,__who,local_40);
    if ((iVar1 < 0) && (piVar2 = (int *)__get_errno_ptr(), *piVar2 == 3)) {
      SchedGet(__who,1,local_40);
    }
    switch(local_40[0]) {
    case 9:
      iVar1 = 10;
      break;
    case 10:
      iVar1 = 0;
      break;
    default:
      goto switchD_0001d284_caseD_b;
    case 0xc:
      iVar1 = -2;
      break;
    case 0xe:
      iVar1 = -4;
      break;
    case 0xf:
      iVar1 = -8;
      break;
    case 0x19:
      iVar1 = -0x10;
      break;
    case 0x1a:
      iVar1 = -0x13;
      break;
    case 0x1b:
      iVar1 = -0x14;
    }
  }
  else {
switchD_0001d284_caseD_b:
    puVar3 = (undefined4 *)__get_errno_ptr();
    *puVar3 = 0x30;
    iVar1 = -1;
  }
  if (local_14 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}


/* ==== sendfile @ 0001d2ec size=182 ==== */

ssize_t sendfile(int __out_fd,int __in_fd,off_t *__offset,size_t __count)

{
  __off_t _Var1;
  size_t sVar2;
  size_t sVar3;
  int *piVar4;
  size_t sVar5;
  undefined1 auStack_102c [4096];
  int local_2c;
  
  piVar4 = *(int **)(DAT_0001d3a4 + 0x1d304 + DAT_0001d3a8);
  local_2c = *piVar4;
  if ((__offset == (off_t *)0x0) || (_Var1 = lseek(__in_fd,*__offset,0), _Var1 != -1)) {
    sVar5 = 0;
    do {
      sVar3 = __count - sVar5;
      if (0xfff < sVar3) {
        sVar3 = 0x1000;
      }
      sVar3 = read(__in_fd,auStack_102c,sVar3);
      if ((int)sVar3 < 1) {
        sVar2 = sVar3;
        break;
      }
      sVar2 = write(__out_fd,auStack_102c,sVar3);
      if (sVar2 != sVar3) {
        if (0 < (int)sVar2) {
          sVar5 = sVar2 + sVar5;
        }
        break;
      }
      sVar5 = sVar5 + sVar2;
    } while (sVar5 != __count);
    if (__offset != (off_t *)0x0) {
      *__offset = *__offset + sVar5;
    }
    if (sVar5 != __count) {
      lseek(__in_fd,*__offset,0);
    }
    if (sVar5 != 0) {
      sVar2 = sVar5;
    }
  }
  else {
    sVar2 = 0xffffffff;
  }
  if (local_2c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return sVar2;
}


/* ==== strndup @ 0001d3ac size=44 ==== */

char * strndup(char *__string,size_t __n)

{
  size_t sVar1;
  char *__dest;
  
  sVar1 = strlen(__string);
  if (sVar1 < __n) {
    __n = sVar1;
  }
  __dest = malloc(__n + 1);
  if (__dest != (char *)0x0) {
    memcpy(__dest,__string,__n);
    __dest[__n] = '\0';
  }
  return __dest;
}


/* ==== __assert2 @ 0001d3d8 size=2 ==== */

void __assert2(void)

{
  return;
}


/* ==== chdir @ 0001d3dc size=124 ==== */

int chdir(char *__path)

{
  void *__pointer;
  __pid_t _Var1;
  undefined4 uVar2;
  int iVar3;
  pthread_key_t *ppVar4;
  int iVar5;
  int *piVar6;
  
  iVar3 = DAT_0001d458 + 0x1d3ea;
  ppVar4 = *(pthread_key_t **)(iVar3 + DAT_0001d45c);
  piVar6 = (int *)(DAT_0001d460 + 0x1d3f2);
  __pointer = pthread_getspecific(*ppVar4);
  pthread_setspecific(*ppVar4,(void *)((int)__pointer + 1));
  if (*piVar6 == 0) {
    iVar5 = DAT_0001d468 + 0x1d410;
    iVar3 = dlsym(**(undefined4 **)(iVar3 + DAT_0001d464),iVar5);
    *piVar6 = iVar3;
    if (iVar3 == 0) {
      _Var1 = getpid();
      uVar2 = dlerror();
      slogf(0x2777,2,DAT_0001d46c + 0x1d438,_Var1,iVar5,uVar2);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar3 = (**(code **)(DAT_0001d470 + 0x1d446))(__path);
  pthread_setspecific(*ppVar4,__pointer);
  return iVar3;
}


/* ==== fchown @ 0001d474 size=108 ==== */

int fchown(int __fd,__uid_t __owner,__gid_t __group)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  __pid_t _Var4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar7 = __fd;
  uVar1 = android_uid_to_qnx(__owner);
  iVar5 = DAT_0001d4e0;
  uVar2 = android_gid_to_qnx(__group);
  if (*(int *)(iVar5 + 0x1d494) == 0) {
    iVar6 = DAT_0001d4ec + 0x1d4a4;
    iVar3 = dlsym(**(undefined4 **)(DAT_0001d4e4 + 0x1d498 + DAT_0001d4e8),iVar6);
    *(int *)(iVar5 + 0x1d494) = iVar3;
    if (iVar3 == 0) {
      _Var4 = getpid();
      uVar1 = dlerror();
      slogf(0x2777,2,DAT_0001d4f0 + 0x1d4c8,_Var4,iVar6,uVar1);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar5 = (**(code **)(DAT_0001d4f4 + 0x1d4da))
                    (__fd,uVar1,uVar2,*(code **)(DAT_0001d4f4 + 0x1d4da),iVar7,__owner);
  return iVar5;
}


/* ==== lchown @ 0001d4f8 size=108 ==== */

int lchown(char *__file,__uid_t __owner,__gid_t __group)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  __pid_t _Var4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  
  pcVar7 = __file;
  uVar1 = android_uid_to_qnx(__owner);
  iVar5 = DAT_0001d564;
  uVar2 = android_gid_to_qnx(__group);
  if (*(int *)(iVar5 + 0x1d51c) == 0) {
    iVar6 = DAT_0001d570 + 0x1d528;
    iVar3 = dlsym(**(undefined4 **)(DAT_0001d568 + 0x1d51c + DAT_0001d56c),iVar6);
    *(int *)(iVar5 + 0x1d51c) = iVar3;
    if (iVar3 == 0) {
      _Var4 = getpid();
      uVar1 = dlerror();
      slogf(0x2777,2,DAT_0001d574 + 0x1d54c,_Var4,iVar6,uVar1);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar5 = (**(code **)(DAT_0001d578 + 0x1d562))
                    (__file,uVar1,uVar2,*(code **)(DAT_0001d578 + 0x1d562),pcVar7,__owner);
  return iVar5;
}


/* ==== chown @ 0001d57c size=108 ==== */

int chown(char *__file,__uid_t __owner,__gid_t __group)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  __pid_t _Var4;
  int iVar5;
  code *pcVar6;
  int iVar7;
  char *pcVar8;
  
  pcVar8 = __file;
  uVar1 = android_uid_to_qnx(__owner);
  iVar5 = DAT_0001d5e8;
  uVar2 = android_gid_to_qnx(__group);
  if (*(int *)(iVar5 + 0x1d5a4) == 0) {
    iVar7 = DAT_0001d5f4 + 0x1d5ac;
    iVar3 = dlsym(**(undefined4 **)(DAT_0001d5ec + 0x1d5a0 + DAT_0001d5f0),iVar7);
    *(int *)(iVar5 + 0x1d5a4) = iVar3;
    if (iVar3 == 0) {
      _Var4 = getpid();
      uVar1 = dlerror();
      slogf(0x2777,2,DAT_0001d5f8 + 0x1d5d0,_Var4,iVar7,uVar1);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  pcVar6 = *(code **)((int)&DAT_0001d5e8 + DAT_0001d5fc + 2);
  iVar5 = (*pcVar6)(__file,uVar1,uVar2,pcVar6,pcVar8,__owner);
  return iVar5;
}


/* ==== close @ 0001d600 size=86 ==== */

int close(int __fd)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  
  iVar1 = DAT_0001d65c;
  piVar5 = (int *)(DAT_0001d658 + 0x1d60c);
  _epoll_notify_close();
  if (*piVar5 == 0) {
    iVar4 = DAT_0001d664 + 0x1d620;
    iVar1 = dlsym(**(undefined4 **)(iVar1 + 0x1d614 + DAT_0001d660),iVar4);
    *piVar5 = iVar1;
    if (iVar1 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001d668 + 0x1d644,_Var2,iVar4,uVar3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar1 = (**(code **)(DAT_0001d66c + 0x1d652))(__fd);
  return iVar1;
}


/* ==== creat @ 0001d670 size=12 ==== */

int creat(char *__file,__mode_t __mode)

{
  int iVar1;
  
  iVar1 = open(__file,0x301);
  return iVar1;
}


/* ==== creat64 @ 0001d67a size=12 ==== */

int creat64(char *__file,__mode_t __mode)

{
  int iVar1;
  
  iVar1 = (*(code *)&LAB_00015478)(__file,0x301,__mode);
  return iVar1;
}


/* ==== FUN_0001d684 @ 0001d684 size=292 ==== */

void FUN_0001d684(char *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  __off_t _Var2;
  ssize_t sVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  int *piVar7;
  int iVar8;
  undefined4 *puVar9;
  size_t __n;
  uint uVar10;
  int *piVar11;
  int *piVar12;
  bool bVar13;
  int local_10e8;
  undefined4 uStack_10e4;
  undefined4 local_10dc [22];
  undefined4 local_1084 [22];
  int aiStack_102c [7];
  int local_1010;
  ushort local_1000;
  int local_2c;
  
  piVar11 = &local_10e8;
  piVar7 = *(int **)(DAT_0001d7a8 + 0x1d698 + DAT_0001d7ac);
  local_2c = *piVar7;
  iVar1 = open(param_1,0);
  if (-1 < iVar1) {
    _Var2 = lseek(iVar1,0,0);
    if ((-1 < _Var2) && (sVar3 = read(iVar1,aiStack_102c,0x1000), -1 < sVar3)) {
      close(iVar1);
      bVar13 = false;
      iVar1 = 0;
      while (iVar1 < (int)(uint)local_1000) {
        iVar8 = iVar1 * 0x20;
        iVar1 = iVar1 + 1;
        if (*(int *)((int)aiStack_102c + iVar8 + local_1010) == 3) {
          bVar13 = true;
        }
      }
      if (bVar13) {
        local_10dc[0] = 0x10000;
        puVar6 = local_10dc;
        local_10e8 = param_2;
        uStack_10e4 = param_3;
      }
      else {
        iVar1 = 0;
        __n = 0;
        while( true ) {
          iVar1 = iVar1 + 1;
          if (*(int *)(param_2 + __n) == 0) break;
          __n = __n + 4;
        }
        uVar10 = iVar1 * 4;
        puVar9 = (undefined4 *)0x0;
        piVar12 = &local_10e8;
        if (uVar10 < 0xffffff79) {
          uVar4 = __stackavail();
          bVar13 = (uVar10 + 7 & 0xfffffff8) + 0x80 < uVar4;
          if (bVar13) {
            piVar11 = (int *)((int)local_10dc + (-0xc - (uVar10 + 0xe & 0xfffffff8)));
          }
          piVar12 = piVar11;
          if (bVar13) {
            puVar9 = (undefined4 *)((int)piVar11 + 8);
          }
        }
        *puVar9 = param_1;
        memcpy(puVar9 + 1,(void *)(param_2 + 4),__n);
        local_1084[0] = 0x10000;
        puVar6 = local_1084;
        param_1 = (char *)(DAT_0001d7b0 + 0x1d776);
        *piVar12 = (int)puVar9;
        piVar12[1] = param_3;
      }
      uVar5 = spawn(param_1,0,0,puVar6);
      goto LAB_0001d788;
    }
    close(iVar1);
  }
  uVar5 = 0xffffffff;
LAB_0001d788:
  if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar5);
  }
  return;
}


/* ==== execve @ 0001d7b4 size=354 ==== */

int execve(char *__path,char **__argv,char **__envp)

{
  ushort uVar1;
  undefined4 *puVar2;
  int iVar3;
  FILE *__stream;
  size_t sVar4;
  char *pcVar5;
  int *piVar6;
  int *piVar7;
  undefined4 uVar8;
  char *pcVar9;
  char *pcVar10;
  int iVar11;
  char *pcVar12;
  char acStack_a9 [133];
  int local_24;
  
  iVar11 = DAT_0001d918 + 0x1d7c8;
  piVar7 = *(int **)(iVar11 + DAT_0001d91c);
  local_24 = *piVar7;
  if ((__path == (char *)0x0) || (*__path == '\0')) {
    puVar2 = (undefined4 *)__get_errno_ptr();
    uVar8 = 2;
LAB_0001d8fc:
    *puVar2 = uVar8;
  }
  else {
    iVar3 = access(__path,1);
    if ((iVar3 == 0) &&
       (__stream = fopen(__path,(char *)(DAT_0001d920 + 0x1d7f2)), __stream != (FILE *)0x0)) {
      sVar4 = fread(acStack_a9 + 1,1,2,__stream);
      if (sVar4 == 2) {
        if (acStack_a9[1] == '\x7f') {
          if (acStack_a9[2] == 'E') {
            fclose(__stream);
            iVar11 = FUN_0001d684(__path,__argv,__envp);
            goto LAB_0001d902;
          }
          goto LAB_0001d8f0;
        }
        if ((acStack_a9[1] != '#') || (acStack_a9[2] != '!')) goto LAB_0001d8f0;
        pcVar5 = fgets(acStack_a9 + 1,0x80,__stream);
        fclose(__stream);
        if ((pcVar5 != (char *)0x0) && (sVar4 = strlen(acStack_a9 + 1), sVar4 != 0)) {
          if (acStack_a9[sVar4] == '\n') {
            acStack_a9[sVar4] = '\0';
            sVar4 = sVar4 - 1;
          }
          piVar6 = *(int **)(iVar11 + DAT_0001d924);
          iVar11 = *piVar6;
          do {
            pcVar12 = pcVar5;
            if (*pcVar12 == '\0') goto LAB_0001d8f6;
            pcVar5 = pcVar12 + 1;
          } while ((*(ushort *)(iVar11 + *pcVar12 * 2) & 0x144) != 0);
          pcVar5 = pcVar12;
          do {
            pcVar10 = pcVar5;
            pcVar5 = (char *)0x0;
            if (*pcVar10 == '\0') goto LAB_0001d8e4;
            pcVar5 = pcVar10 + 1;
          } while ((*(ushort *)(iVar11 + *pcVar10 * 2) & 0x144) == 0);
          *pcVar10 = '\0';
          iVar11 = *piVar6;
          pcVar5 = pcVar10;
          do {
            pcVar10 = pcVar5 + 1;
            pcVar5 = pcVar5 + 1;
            if (*pcVar10 == '\0') {
              pcVar5 = (char *)0x0;
              goto LAB_0001d8e4;
            }
          } while ((*(ushort *)(iVar11 + *pcVar10 * 2) & 0x144) != 0);
          pcVar10 = acStack_a9 + sVar4;
          do {
            pcVar9 = pcVar10;
            uVar1 = *(ushort *)(iVar11 + *pcVar9 * 2);
            pcVar10 = pcVar9 + -1;
          } while ((uVar1 & 0x144) != 0);
          pcVar9[1] = (byte)uVar1 & 0x44;
LAB_0001d8e4:
          iVar11 = FUN_0001d928(pcVar12,pcVar5,__path,__argv,__envp);
          goto LAB_0001d902;
        }
      }
      else {
LAB_0001d8f0:
        fclose(__stream);
      }
LAB_0001d8f6:
      puVar2 = (undefined4 *)__get_errno_ptr();
      uVar8 = 8;
      goto LAB_0001d8fc;
    }
  }
  iVar11 = -1;
LAB_0001d902:
  if (local_24 != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar11;
}


/* ==== FUN_0001d928 @ 0001d928 size=212 ==== */

void FUN_0001d928(char *param_1,int param_2,undefined4 param_3,int param_4,char **param_5)

{
  int iVar1;
  uint uVar2;
  void *__dest;
  undefined4 *puVar3;
  int *piVar4;
  int iVar5;
  uint uVar6;
  size_t __n;
  char **__argv;
  int aiStack_38 [2];
  undefined4 uStack_30;
  int local_2c [2];
  
  piVar4 = *(int **)(DAT_0001d9fc + 0x1d93e + DAT_0001da00);
  iVar5 = 0;
  local_2c[0] = *piVar4;
  __n = 0;
  while( true ) {
    if (*(int *)(param_4 + __n) == 0) break;
    iVar5 = iVar5 + 1;
    __n = __n + 4;
  }
  if (param_2 == 0) {
    uVar6 = (iVar5 + 2) * 4;
    if (uVar6 < 0xffffff79) {
      aiStack_38[1] = param_4;
      uVar2 = __stackavail();
      iVar5 = aiStack_38[1];
      if ((uVar6 + 7 & 0xfffffff8) + 0x80 < uVar2) {
        iVar1 = -(uVar6 + 0xe & 0xfffffff8);
        __argv = (char **)((int)aiStack_38 + iVar1);
        __dest = (void *)((int)aiStack_38 + iVar1 + 8);
        *(char **)((int)aiStack_38 + iVar1) = param_1;
        *(undefined4 *)((int)aiStack_38 + iVar1 + 4) = param_3;
        goto LAB_0001d9c4;
      }
    }
  }
  else {
    uVar6 = (iVar5 + 3) * 4;
    if (uVar6 < 0xffffff79) {
      aiStack_38[1] = param_4;
      uVar2 = __stackavail();
      iVar5 = aiStack_38[1];
      if ((uVar6 + 7 & 0xfffffff8) + 0x80 < uVar2) {
        iVar1 = -(uVar6 + 0xe & 0xfffffff8);
        __argv = (char **)((int)aiStack_38 + iVar1);
        *(char **)((int)aiStack_38 + iVar1) = param_1;
        *(int *)((int)aiStack_38 + iVar1 + 4) = param_2;
        *(undefined4 *)((int)aiStack_38 + iVar1 + 8) = param_3;
        __dest = (void *)((int)local_2c + iVar1);
LAB_0001d9c4:
        memcpy(__dest,(void *)(iVar5 + 4),__n);
        iVar5 = execve(param_1,__argv,param_5);
        goto LAB_0001d9e4;
      }
    }
  }
  puVar3 = (undefined4 *)__get_errno_ptr();
  *puVar3 = 0xc;
  iVar5 = -1;
LAB_0001d9e4:
  if (local_2c[0] != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar5);
  }
  return;
}


/* ==== execvpe @ 0001da04 size=322 ==== */

int execvpe(char *__file,char **__argv,char **__envp)

{
  int *piVar1;
  char *pcVar2;
  size_t sVar3;
  size_t sVar4;
  uint uVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  char *local_48;
  char *local_44;
  char *local_40;
  int *local_3c;
  uint local_38;
  int local_34;
  int local_2c;
  
  local_3c = *(int **)(DAT_0001db48 + 0x1da14 + DAT_0001db4c);
  local_2c = *local_3c;
  if ((__file == (char *)0x0) || (*__file == '\0')) {
    piVar1 = (int *)__get_errno_ptr();
LAB_0001db26:
    iVar8 = 2;
  }
  else {
    pcVar2 = strchr(__file,0x2f);
    if (pcVar2 != (char *)0x0) {
      iVar8 = execve(__file,__argv,__envp);
      goto LAB_0001db2e;
    }
    pcVar2 = getenv((char *)(DAT_0001db50 + 0x1da48));
    if (pcVar2 == (char *)0x0) {
      pcVar2 = (char *)(DAT_0001db54 + 0x1da56);
    }
    sVar3 = strlen(__file);
    sVar4 = strlen(pcVar2);
    iVar8 = sVar3 + sVar4;
    local_38 = iVar8 + 3;
    if ((local_38 < 0xffffff78 || iVar8 == -0x8b) &&
       (uVar5 = __stackavail(), (iVar8 + 10U & 0xfffffff8) + 0x80 < uVar5)) {
      local_34 = 0;
      iVar8 = -(iVar8 + 0x11U & 0xfffffff8);
      local_40 = pcVar2 + sVar4;
      local_44 = (char *)(DAT_0001db58 + 0x1da98);
      local_48 = (char *)(DAT_0001db5c + 0x1da9c);
      do {
        pcVar6 = strchr(pcVar2,0x3a);
        if (pcVar6 == (char *)0x0) {
          pcVar6 = local_40;
        }
        sVar3 = (int)pcVar6 - (int)pcVar2;
        if (sVar3 == 0) {
          sVar3 = 1;
          pcVar2 = local_44;
        }
        else {
        }
        memcpy((void *)((int)&local_48 + iVar8),pcVar2,sVar3);
        snprintf((char *)((int)&local_48 + sVar3 + iVar8),local_38 - sVar3,local_48,__file);
        execve((char *)((int)&local_48 + iVar8),__argv,__envp);
        piVar1 = (int *)__get_errno_ptr();
        iVar7 = *piVar1;
        if (iVar7 < 0x16) {
          if ((iVar7 < 0x14) && (iVar7 != 2)) {
            if (iVar7 != 0xd) goto LAB_0001db2a;
            local_34 = 1;
          }
        }
        else if ((iVar7 != 0x4e) && (iVar7 != 0x5a)) goto LAB_0001db2a;
        pcVar2 = pcVar6 + 1;
      } while (*pcVar6 != '\0');
      if (local_34 == 0) goto LAB_0001db26;
      iVar8 = 0xd;
    }
    else {
      piVar1 = (int *)__get_errno_ptr();
      iVar8 = 0xc;
    }
  }
  *piVar1 = iVar8;
LAB_0001db2a:
  iVar8 = -1;
LAB_0001db2e:
  if (local_2c != *local_3c) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar8;
}


/* ==== execl @ 0001db60 size=168 ==== */

int execl(char *__path,char *__arg,...)

{
  uint uVar1;
  undefined4 *puVar2;
  int in_r2;
  int *piVar3;
  undefined4 in_r3;
  int iVar4;
  int *piVar5;
  int iVar6;
  uint uVar7;
  int *local_30;
  int local_2c;
  int local_8;
  undefined4 uStack_4;
  
  piVar5 = *(int **)(DAT_0001dc08 + 0x1db70 + DAT_0001dc0c);
  iVar6 = 1;
  local_2c = *piVar5;
  if (__arg != (char *)0x0) {
    iVar6 = 2;
    local_30 = &local_8;
    while (piVar3 = local_30 + 1, iVar4 = *local_30, local_30 = piVar3, iVar4 != 0) {
      iVar6 = iVar6 + 1;
    }
  }
  uVar7 = iVar6 * 4;
  local_8 = in_r2;
  uStack_4 = in_r3;
  if ((uVar7 < 0xffffff79) && (uVar1 = __stackavail(), (uVar7 + 7 & 0xfffffff8) + 0x80 < uVar1)) {
    local_30 = &local_8;
    iVar6 = -(uVar7 + 0xe & 0xfffffff8);
    piVar3 = (int *)((int)&local_30 + iVar6);
    *(char **)((int)&local_30 + iVar6) = __arg;
    while (__arg != (char *)0x0) {
      __arg = (char *)*local_30;
      piVar3 = piVar3 + 1;
      *piVar3 = (int)__arg;
      local_30 = local_30 + 1;
    }
    iVar6 = execve(__path,(char **)((int)&local_30 + iVar6),(char **)0x0);
  }
  else {
    puVar2 = (undefined4 *)__get_errno_ptr();
    *puVar2 = 0xc;
    iVar6 = -1;
  }
  if (local_2c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar6;
}


/* ==== execle @ 0001dc10 size=174 ==== */

int execle(char *__path,char *__arg,...)

{
  int *piVar1;
  uint uVar2;
  undefined4 *puVar3;
  int in_r2;
  int *piVar4;
  undefined4 in_r3;
  int iVar5;
  int *piVar6;
  int iVar7;
  uint uVar8;
  int *local_30;
  int local_2c;
  int local_8;
  undefined4 uStack_4;
  
  piVar6 = *(int **)(DAT_0001dcc0 + 0x1dc20 + DAT_0001dcc4);
  iVar7 = 1;
  local_2c = *piVar6;
  if (__arg != (char *)0x0) {
    iVar7 = 2;
    local_30 = &local_8;
    while (piVar4 = local_30 + 1, iVar5 = *local_30, local_30 = piVar4, iVar5 != 0) {
      iVar7 = iVar7 + 1;
    }
  }
  uVar8 = iVar7 * 4;
  local_8 = in_r2;
  uStack_4 = in_r3;
  if ((uVar8 < 0xffffff79) && (uVar2 = __stackavail(), (uVar8 + 7 & 0xfffffff8) + 0x80 < uVar2)) {
    local_30 = &local_8;
    iVar7 = -(uVar8 + 0xe & 0xfffffff8);
    piVar4 = (int *)((int)&local_30 + iVar7);
    *(char **)((int)&local_30 + iVar7) = __arg;
    piVar1 = local_30;
    while (__arg != (char *)0x0) {
      __arg = (char *)*piVar1;
      piVar4 = piVar4 + 1;
      *piVar4 = (int)__arg;
      piVar1 = piVar1 + 1;
    }
    local_30 = piVar1 + 1;
    iVar7 = execve(__path,(char **)((int)&local_30 + iVar7),(char **)*piVar1);
  }
  else {
    puVar3 = (undefined4 *)__get_errno_ptr();
    *puVar3 = 0xc;
    iVar7 = -1;
  }
  if (local_2c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar7;
}


/* ==== execlp @ 0001dcc8 size=168 ==== */

int execlp(char *__file,char *__arg,...)

{
  uint uVar1;
  undefined4 *puVar2;
  int in_r2;
  int *piVar3;
  undefined4 in_r3;
  int iVar4;
  int *piVar5;
  int iVar6;
  uint uVar7;
  int *local_30;
  int local_2c;
  int local_8;
  undefined4 uStack_4;
  
  piVar5 = *(int **)(DAT_0001dd70 + 0x1dcd8 + DAT_0001dd74);
  iVar6 = 1;
  local_2c = *piVar5;
  if (__arg != (char *)0x0) {
    iVar6 = 2;
    local_30 = &local_8;
    while (piVar3 = local_30 + 1, iVar4 = *local_30, local_30 = piVar3, iVar4 != 0) {
      iVar6 = iVar6 + 1;
    }
  }
  uVar7 = iVar6 * 4;
  local_8 = in_r2;
  uStack_4 = in_r3;
  if ((uVar7 < 0xffffff79) && (uVar1 = __stackavail(), (uVar7 + 7 & 0xfffffff8) + 0x80 < uVar1)) {
    local_30 = &local_8;
    iVar6 = -(uVar7 + 0xe & 0xfffffff8);
    piVar3 = (int *)((int)&local_30 + iVar6);
    *(char **)((int)&local_30 + iVar6) = __arg;
    while (__arg != (char *)0x0) {
      __arg = (char *)*local_30;
      piVar3 = piVar3 + 1;
      *piVar3 = (int)__arg;
      local_30 = local_30 + 1;
    }
    iVar6 = execvpe(__file,(char **)((int)&local_30 + iVar6),(char **)0x0);
  }
  else {
    puVar2 = (undefined4 *)__get_errno_ptr();
    *puVar2 = 0xc;
    iVar6 = -1;
  }
  if (local_2c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar6;
}


/* ==== execlpe @ 0001dd78 size=174 ==== */

void execlpe(char *param_1,int param_2,int param_3,undefined4 param_4)

{
  int *piVar1;
  uint uVar2;
  undefined4 *puVar3;
  int *piVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  uint uVar8;
  int *local_30;
  int local_2c;
  int local_8;
  undefined4 uStack_4;
  
  piVar6 = *(int **)(DAT_0001de28 + 0x1dd88 + DAT_0001de2c);
  iVar7 = 1;
  local_2c = *piVar6;
  if (param_2 != 0) {
    iVar7 = 2;
    local_30 = &local_8;
    while (piVar4 = local_30 + 1, iVar5 = *local_30, local_30 = piVar4, iVar5 != 0) {
      iVar7 = iVar7 + 1;
    }
  }
  uVar8 = iVar7 * 4;
  local_8 = param_3;
  uStack_4 = param_4;
  if ((uVar8 < 0xffffff79) && (uVar2 = __stackavail(), (uVar8 + 7 & 0xfffffff8) + 0x80 < uVar2)) {
    local_30 = &local_8;
    iVar7 = -(uVar8 + 0xe & 0xfffffff8);
    piVar4 = (int *)((int)&local_30 + iVar7);
    *(int *)((int)&local_30 + iVar7) = param_2;
    piVar1 = local_30;
    while (param_2 != 0) {
      param_2 = *piVar1;
      piVar4 = piVar4 + 1;
      *piVar4 = param_2;
      piVar1 = piVar1 + 1;
    }
    local_30 = piVar1 + 1;
    iVar7 = execvpe(param_1,(char **)((int)&local_30 + iVar7),(char **)*piVar1);
  }
  else {
    puVar3 = (undefined4 *)__get_errno_ptr();
    *puVar3 = 0xc;
    iVar7 = -1;
  }
  if (local_2c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar7);
  }
  return;
}


/* ==== execv @ 0001de30 size=8 ==== */

int execv(char *__path,char **__argv)

{
  int iVar1;
  
  iVar1 = execve(__path,__argv,(char **)0x0);
  return iVar1;
}


/* ==== execvp @ 0001de36 size=8 ==== */

int execvp(char *__file,char **__argv)

{
  int iVar1;
  
  iVar1 = execvpe(__file,__argv,(char **)0x0);
  return iVar1;
}


/* ==== _fork @ 0001de3c size=126 ==== */

undefined8 _fork(uint param_1,undefined4 param_2,undefined4 param_3)

{
  char *pcVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  uint uVar7;
  
  iVar4 = DAT_0001dec0 + 0x1de4c;
  uVar7 = param_1;
  pcVar1 = getenv((char *)(DAT_0001debc + 0x1de4a));
  if (pcVar1 != (char *)0x0) {
    param_1 = param_1 | 8;
  }
  piVar6 = (int *)(DAT_0001dec4 + 0x1de5a);
  if (*piVar6 == 0) {
    iVar5 = DAT_0001decc + 0x1de68;
    iVar4 = dlsym(**(undefined4 **)(iVar4 + DAT_0001dec8),iVar5);
    *piVar6 = iVar4;
    if (iVar4 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001ded0 + 0x1de8c,_Var2,iVar5,uVar3,param_3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar4 = (**(code **)(DAT_0001ded4 + 0x1de9c))(param_1,param_2);
  if (iVar4 == 0) {
    __fix_fpscr();
    qnx_log_init();
    ThreadCtl_r(0xd,0);
    lmk_register();
  }
  return CONCAT44(uVar7,iVar4);
}


/* ==== fork @ 0001ded8 size=10 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

__pid_t fork(void)

{
  __pid_t _Var1;
  
  _Var1 = (*(code *)&LAB_00015298)(1,0);
  return _Var1;
}


/* ==== getgroups @ 0001dee0 size=286 ==== */

int getgroups(int __size,__gid_t *__list)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined4 *puVar5;
  int iVar6;
  __gid_t _Var7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined1 *puVar13;
  undefined1 auStack_b78 [2868];
  int local_44;
  int local_40;
  undefined1 *local_3c;
  int *local_38;
  __gid_t *local_34;
  int local_2c;
  
  local_38 = *(int **)(DAT_0001e000 + 0x1def0 + DAT_0001e004);
  local_2c = *local_38;
  local_34 = __list;
  if ((__size < 0) || (__list == (__gid_t *)0x0 && 0 < __size)) {
LAB_0001df82:
    puVar5 = (undefined4 *)__get_errno_ptr();
    *puVar5 = 0x16;
    iVar10 = -1;
  }
  else {
    uVar1 = __stackavail();
    puVar13 = (undefined1 *)0x0;
    if (0xba8 < uVar1) {
      puVar13 = auStack_b78;
    }
    iVar10 = 0;
    ConnectClientInfo(0xffffffff,puVar13,300);
    iVar2 = getAccountGid();
    iVar3 = getAndroidPlayerGid();
    iVar12 = *(int *)(puVar13 + 0x28);
    puVar4 = puVar13;
    for (iVar8 = 0; iVar8 < iVar12; iVar8 = iVar8 + 1) {
      iVar9 = *(int *)(puVar4 + 0x2c);
      if ((iVar2 <= iVar9) && (iVar9 <= iVar2 + 1)) {
        iVar10 = iVar10 + 1;
      }
      if ((iVar9 == iVar3) || (iVar9 == 0x2ee)) {
        iVar10 = iVar10 + 1;
      }
      puVar4 = puVar4 + 4;
    }
    if (__size != 0) {
      if (__size < iVar12 - iVar10) goto LAB_0001df82;
      iVar9 = 0;
      local_3c = puVar13;
      iVar8 = 0x2ee;
      for (iVar11 = 0; iVar11 < iVar12; iVar11 = iVar11 + 1) {
        iVar6 = *(int *)(puVar13 + 0x2c);
        if ((((iVar6 < iVar2) || (iVar2 + 3 < iVar6)) && (iVar6 != iVar3)) && (iVar6 != iVar8)) {
          local_44 = iVar10;
          local_40 = iVar8;
          _Var7 = qnx_gid_to_android();
          local_34[iVar9] = _Var7;
          iVar9 = iVar9 + 1;
          iVar8 = local_40;
          iVar10 = local_44;
        }
        puVar13 = puVar13 + 4;
      }
      puVar13 = local_3c;
    }
    iVar10 = *(int *)(puVar13 + 0x28) - iVar10;
  }
  if (local_2c != *local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar10;
}


/* ==== getuid @ 0001e008 size=50 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

__uid_t getuid(void)

{
  __uid_t _Var1;
  int *piVar2;
  undefined1 auStack_58 [16];
  undefined4 local_48;
  int local_c;
  
  piVar2 = *(int **)(DAT_0001e03c + 0x1e018 + DAT_0001e040);
  local_c = *piVar2;
  ConnectClientInfo(0xffffffff,auStack_58,0);
  _Var1 = qnx_uid_to_android(local_48);
  if (local_c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return _Var1;
}


/* ==== geteuid @ 0001e044 size=50 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

__uid_t geteuid(void)

{
  __uid_t _Var1;
  int *piVar2;
  undefined1 auStack_58 [20];
  undefined4 local_44;
  int local_c;
  
  piVar2 = *(int **)(DAT_0001e078 + 0x1e054 + DAT_0001e07c);
  local_c = *piVar2;
  ConnectClientInfo(0xffffffff,auStack_58,0);
  _Var1 = qnx_uid_to_android(local_44);
  if (local_c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return _Var1;
}


/* ==== getresuid @ 0001e080 size=82 ==== */

int getresuid(__uid_t *__ruid,__uid_t *__euid,__uid_t *__suid)

{
  __uid_t _Var1;
  int *piVar2;
  undefined1 auStack_68 [16];
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_1c;
  
  piVar2 = *(int **)(DAT_0001e0d4 + 0x1e08e + DAT_0001e0d8);
  local_1c = *piVar2;
  ConnectClientInfo(0xffffffff,auStack_68,0);
  if (__ruid != (__uid_t *)0x0) {
    _Var1 = qnx_uid_to_android(local_58);
    *__ruid = _Var1;
  }
  if (__euid != (__uid_t *)0x0) {
    _Var1 = qnx_uid_to_android(local_54);
    *__euid = _Var1;
  }
  if (__suid != (__uid_t *)0x0) {
    _Var1 = qnx_uid_to_android(local_50);
    *__suid = _Var1;
  }
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}


/* ==== getgid @ 0001e0dc size=50 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

__gid_t getgid(void)

{
  __gid_t _Var1;
  int *piVar2;
  undefined1 auStack_58 [28];
  undefined4 local_3c;
  int local_c;
  
  piVar2 = *(int **)(DAT_0001e110 + 0x1e0ec + DAT_0001e114);
  local_c = *piVar2;
  ConnectClientInfo(0xffffffff,auStack_58,0);
  _Var1 = qnx_gid_to_android(local_3c);
  if (local_c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return _Var1;
}


/* ==== getegid @ 0001e118 size=50 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

__gid_t getegid(void)

{
  __gid_t _Var1;
  int *piVar2;
  undefined1 auStack_58 [32];
  undefined4 local_38;
  int local_c;
  
  piVar2 = *(int **)(DAT_0001e14c + 0x1e128 + DAT_0001e150);
  local_c = *piVar2;
  ConnectClientInfo(0xffffffff,auStack_58,0);
  _Var1 = qnx_gid_to_android(local_38);
  if (local_c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return _Var1;
}


/* ==== getresgid @ 0001e154 size=82 ==== */

int getresgid(__gid_t *__rgid,__gid_t *__egid,__gid_t *__sgid)

{
  __gid_t _Var1;
  int *piVar2;
  undefined1 auStack_68 [28];
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  int local_1c;
  
  piVar2 = *(int **)(DAT_0001e1a8 + 0x1e162 + DAT_0001e1ac);
  local_1c = *piVar2;
  ConnectClientInfo(0xffffffff,auStack_68,0);
  if (__rgid != (__gid_t *)0x0) {
    _Var1 = qnx_gid_to_android(local_4c);
    *__rgid = _Var1;
  }
  if (__egid != (__gid_t *)0x0) {
    _Var1 = qnx_gid_to_android(local_48);
    *__egid = _Var1;
  }
  if (__sgid != (__gid_t *)0x0) {
    _Var1 = qnx_gid_to_android(local_44);
    *__sgid = _Var1;
  }
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}


/* ==== __is_sdcard_path @ 0001e1b0 size=270 ==== */

void __is_sdcard_path(char *param_1)

{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  size_t sVar4;
  char *__dest;
  uint uVar5;
  int *piVar6;
  char local_118 [260];
  int local_14;
  
  piVar6 = *(int **)(DAT_0001e2c0 + 0x1e1bc + DAT_0001e2c4);
  local_14 = *piVar6;
  iVar2 = 0;
  if (param_1 == (char *)0x0) goto LAB_0001e2ae;
  if (*param_1 == '/') {
    iVar2 = strncmp((char *)(DAT_0001e2c8 + 0x1e1d8),param_1,8);
    if ((((iVar2 != 0) &&
         (iVar2 = strncmp((char *)(DAT_0001e2cc + 0x1e1e6),param_1,0xc), iVar2 != 0)) &&
        (iVar2 = strncmp((char *)(DAT_0001e2d0 + 0x1e1f4),param_1,0x15), iVar2 != 0)) ||
       (pcVar3 = strstr(param_1,(char *)(DAT_0001e2d4 + 0x1e200)), pcVar3 != (char *)0x0)) {
      sVar4 = strlen(param_1);
      if (0x101 < sVar4) goto LAB_0001e2a8;
      memcpy(local_118,param_1,sVar4 + 1);
      pcVar3 = local_118;
      do {
        if (((pcVar3[1] == '.') && (pcVar3[2] == '.')) && (pcVar3[3] == '\0' || pcVar3[3] == '/')) {
          pcVar1 = pcVar3 + -1;
          if (pcVar3 == local_118) {
            pcVar1 = local_118;
          }
          do {
            __dest = pcVar1;
            pcVar1 = __dest + -1;
          } while (*__dest != '/');
          strcpy(__dest,pcVar3 + 3);
        }
        else {
          __dest = strchr(pcVar3 + 1,0x2f);
        }
        pcVar3 = __dest;
      } while (__dest != (char *)0x0);
      iVar2 = strncmp((char *)(DAT_0001e2d8 + 0x1e280),local_118,8);
      if ((iVar2 != 0) &&
         (iVar2 = strncmp((char *)(DAT_0001e2dc + 0x1e28e),local_118,0xc), iVar2 != 0)) {
        uVar5 = strncmp((char *)(DAT_0001e2e0 + 0x1e29c),local_118,0x15);
        iVar2 = 1 - uVar5;
        if (1 < uVar5) {
          iVar2 = 0;
        }
        goto LAB_0001e2ae;
      }
    }
    iVar2 = 1;
  }
  else {
LAB_0001e2a8:
    iVar2 = 0;
  }
LAB_0001e2ae:
  if (local_14 != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar2);
  }
  return;
}


/* ==== __sdcard_adjust @ 0001e2e4 size=90 ==== */

void __sdcard_adjust(undefined4 param_1,int param_2)

{
  int iVar1;
  __mode_t __mode;
  int *piVar2;
  undefined1 auStack_60 [44];
  uint local_34;
  int local_14;
  
  piVar2 = *(int **)(DAT_0001e340 + 0x1e2f0 + DAT_0001e344);
  local_14 = *piVar2;
  iVar1 = __is_sdcard_path();
  if ((iVar1 != 0) && (iVar1 = fstat(param_2,(stat *)auStack_60), -1 < iVar1)) {
    __mode = local_34 & 0xffff0fcf | 0x30;
    if (((local_34 & 0xf000) == 0x4000) || ((int)(local_34 << 0x19) < 0)) {
      __mode = local_34 & 0xffff0fcf | 0x38;
    }
    fchmod(param_2,__mode);
  }
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== open @ 0001e348 size=74 ==== */

int open(char *__file,int __oflag,...)

{
  int iVar1;
  undefined4 in_r2;
  int iVar2;
  undefined4 in_r3;
  int *piVar3;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  piVar3 = *(int **)(DAT_0001e394 + 0x1e356 + DAT_0001e398);
  iVar2 = *piVar3;
  uStack_8 = in_r2;
  uStack_4 = in_r3;
  iVar1 = _vopen(__file,__oflag,0x40,&uStack_8,&uStack_8);
  if ((-1 < iVar1) && (__oflag << 0x17 < 0)) {
    __sdcard_adjust(__file,iVar1);
  }
  if (iVar2 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}


/* ==== open64 @ 0001e39c size=60 ==== */

int open64(char *__file,int __oflag,...)

{
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 in_r2;
  undefined4 in_r3;
  char *pcVar4;
  int *piVar5;
  char *pcVar6;
  undefined4 uStack_4;
  
  piVar5 = *(int **)(DAT_0001e3d8 + 0x1e3a8 + DAT_0001e3dc);
  pcVar4 = (char *)*piVar5;
  pcVar1 = pcVar4;
  pcVar6 = __file;
  uVar2 = 0;
  if ((__oflag & 0x100U) != 0) {
    pcVar1 = (char *)&uStack_4;
    pcVar6 = (char *)&uStack_4;
    uVar2 = in_r2;
  }
  uStack_4 = in_r3;
  iVar3 = open(__file,__oflag | 0x8000,uVar2,pcVar1,pcVar6,pcVar4,in_r2);
  if (pcVar4 != (char *)*piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar3;
}


/* ==== opendir @ 0001e3e0 size=122 ==== */

DIR * opendir(char *__name)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  DIR *pDVar4;
  uint uVar5;
  undefined4 *puVar6;
  int *piVar7;
  int iVar8;
  
  piVar7 = (int *)(DAT_0001e45c + 0x1e3ec);
  if (*piVar7 == 0) {
    puVar6 = *(undefined4 **)(DAT_0001e460 + 0x1e3f0 + DAT_0001e464);
    iVar8 = DAT_0001e468 + 0x1e3fa;
    iVar1 = dlsym(*puVar6,iVar8,DAT_0001e464,puVar6,__name);
    *piVar7 = iVar1;
    if (iVar1 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001e46c + 0x1e420,_Var2,iVar8,uVar3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  pDVar4 = (DIR *)(**(code **)(DAT_0001e470 + 0x1e42e))(__name);
  if (pDVar4 != (DIR *)0x0) {
    uVar5 = dircntl(pDVar4,1);
    if (uVar5 == 0xffffffff) {
      pDVar4 = (DIR *)0x0;
    }
    else {
      iVar1 = dircntl(pDVar4,2,uVar5 | 2);
      if (iVar1 == -1) {
        pDVar4 = (DIR *)0x0;
      }
    }
  }
  return pDVar4;
}


/* ==== fdopendir @ 0001e474 size=82 ==== */

DIR * fdopendir(int __fd)

{
  int iVar1;
  undefined4 *puVar2;
  DIR *pDVar3;
  int *piVar4;
  char acStack_40c [1024];
  int local_c;
  
  piVar4 = *(int **)(DAT_0001e4c8 + 0x1e484 + DAT_0001e4cc);
  local_c = *piVar4;
  if (-1 < __fd) {
    iVar1 = iofdinfo(__fd,1,0,acStack_40c,0x400);
    if (0 < iVar1) {
      pDVar3 = opendir(acStack_40c);
      goto LAB_0001e4b2;
    }
  }
  puVar2 = (undefined4 *)__get_errno_ptr();
  *puVar2 = 9;
  pDVar3 = (DIR *)0x0;
LAB_0001e4b2:
  if (local_c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return pDVar3;
}


/* ==== mkdir @ 0001e4d0 size=38 ==== */

int mkdir(char *__path,__mode_t __mode)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 in_r3;
  
  if (__path == (char *)0x0) {
    puVar2 = (undefined4 *)__get_errno_ptr();
    *puVar2 = 0x16;
    return -1;
  }
                    /* WARNING: Could not recover jumptable at 0x000151d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = (*(code *)PTR_mknod_00025254)(__path,__mode & 0xffff0fff | 0x4000,0,in_r3);
  return iVar1;
}


/* ==== mknod @ 0001e4f4 size=256 ==== */

int mknod(char *__path,__mode_t __mode,__dev_t __dev)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  __uid_t _Var4;
  __mode_t _Var5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  undefined1 auStack_70 [24];
  __uid_t local_58;
  int local_24;
  
  iVar7 = DAT_0001e5f4 + 0x1e50a;
  piVar6 = *(int **)(iVar7 + DAT_0001e5f8);
  local_24 = *piVar6;
  iVar1 = __is_sdcard_path();
  _Var5 = __mode;
  if ((iVar1 != 0) &&
     ((_Var5 = __mode | 0x30, (__mode & 0xf000) == 0x4000 || ((int)(_Var5 << 0x19) < 0)))) {
    _Var5 = __mode | 0x38;
  }
  piVar9 = (int *)(DAT_0001e5fc + 0x1e536);
  if (*piVar9 == 0) {
    iVar8 = DAT_0001e604 + 0x1e54a;
    iVar7 = dlsym(**(undefined4 **)(iVar7 + DAT_0001e600),iVar8);
    *piVar9 = iVar7;
    if (iVar7 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001e608 + 0x1e572,_Var2,iVar8,uVar3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar7 = (**(code **)(DAT_0001e60c + 0x1e584))(__path,_Var5,(int)__dev);
  if (iVar7 < 0) {
    piVar9 = (int *)__get_errno_ptr();
    if ((*piVar9 != 0x11) || (_Var4 = getuid(), _Var4 != 0)) goto LAB_0001e5e0;
    iVar1 = *piVar9;
    iVar8 = stat(__path,(stat *)auStack_70);
    if ((iVar8 == 0) && (local_58 == 0)) goto LAB_0001e5d4;
  }
  else {
    if (iVar1 != 0) {
      __sdcard_adjust(__path,iVar7);
    }
    _Var4 = getuid();
    if (_Var4 != 0) goto LAB_0001e5e0;
    piVar9 = (int *)__get_errno_ptr();
    iVar1 = *piVar9;
LAB_0001e5d4:
    chown(__path,0,0xffffffff);
  }
  *piVar9 = iVar1;
LAB_0001e5e0:
  if (local_24 != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar7;
}


/* ==== poll @ 0001e610 size=138 ==== */

int poll(pollfd *__fds,nfds_t __nfds,int __timeout)

{
  ushort uVar1;
  int iVar2;
  __pid_t _Var3;
  undefined4 uVar4;
  nfds_t nVar5;
  undefined4 *puVar6;
  int iVar7;
  int *piVar8;
  
  piVar8 = (int *)(DAT_0001e69c + 0x1e622);
  if (*piVar8 == 0) {
    puVar6 = *(undefined4 **)(DAT_0001e6a0 + 0x1e626 + DAT_0001e6a4);
    iVar7 = DAT_0001e6a8 + 0x1e630;
    iVar2 = dlsym(*puVar6,iVar7,DAT_0001e6a4,puVar6,__fds,__nfds);
    *piVar8 = iVar2;
    if (iVar2 == 0) {
      _Var3 = getpid();
      uVar4 = dlerror();
      slogf(0x2777,2,DAT_0001e6ac + 0x1e656,_Var3,iVar7,uVar4);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar2 = (**(code **)(DAT_0001e6b0 + 0x1e668))(__fds,__nfds,__timeout);
  iVar7 = 0;
  nVar5 = 0;
  if (0 < iVar2) {
    for (; nVar5 != __nfds; nVar5 = nVar5 + 1) {
      if ((*(ushort *)((int)&__fds->events + iVar7) & 5) == 5) {
        uVar1 = *(ushort *)((int)&__fds->revents + iVar7);
        if ((uVar1 & 5) != 0) {
          *(ushort *)((int)&__fds->revents + iVar7) = uVar1 | 5;
        }
      }
      iVar7 = iVar7 + 8;
    }
  }
  return iVar2;
}


/* ==== FUN_0001e6b4 @ 0001e6b4 size=24 ==== */

void FUN_0001e6b4(undefined4 *param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  
  __fix_fpscr();
  pcVar1 = (code *)*param_1;
  uVar2 = param_1[1];
  free(param_1);
  (*pcVar1)(uVar2);
  return;
}


/* ==== pthread_create @ 0001e6cc size=120 ==== */

int pthread_create(pthread_t *__newthread,pthread_attr_t *__attr,__start_routine *__start_routine,
                  void *__arg)

{
  undefined4 *puVar1;
  int iVar2;
  __pid_t _Var3;
  undefined4 uVar4;
  int *piVar5;
  int iVar6;
  pthread_t *ppVar7;
  pthread_attr_t *ppVar8;
  __start_routine *p_Var9;
  
  ppVar7 = __newthread;
  ppVar8 = __attr;
  p_Var9 = __start_routine;
  puVar1 = malloc(8);
  *puVar1 = __start_routine;
  puVar1[1] = __arg;
  piVar5 = (int *)(DAT_0001e744 + 0x1e6ee);
  if (*piVar5 == 0) {
    iVar6 = DAT_0001e750 + 0x1e702;
    iVar2 = dlsym(**(undefined4 **)(DAT_0001e748 + 0x1e6f2 + DAT_0001e74c),iVar6);
    *piVar5 = iVar2;
    if (iVar2 == 0) {
      _Var3 = getpid();
      uVar4 = dlerror();
      slogf(0x2777,2,DAT_0001e754 + 0x1e728,_Var3,iVar6,uVar4);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar2 = (**(code **)(DAT_0001e758 + 0x1e73a))
                    (__newthread,__attr,DAT_0001e75c + 0x1e73e,puVar1,ppVar7,ppVar8,p_Var9);
  return iVar2;
}


/* ==== pthread_attr_init @ 0001e760 size=396 ==== */

int pthread_attr_init(pthread_attr_t *__attr)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  undefined4 local_4c [10];
  int local_24;
  
  iVar5 = DAT_0001e8f4;
  iVar6 = DAT_0001e8ec + 0x1e770;
  piVar8 = *(int **)(iVar6 + DAT_0001e8f0);
  local_24 = *piVar8;
  if (*(int *)(DAT_0001e8f4 + 0x1e77c) == 0) {
    iVar7 = DAT_0001e8fc + 0x1e78a;
    iVar1 = dlsym(**(undefined4 **)(iVar6 + DAT_0001e8f8),iVar7);
    *(int *)(iVar5 + 0x1e77c) = iVar1;
    if (iVar1 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      iVar5 = DAT_0001e900 + 0x1e7b0;
      goto LAB_0001e7f6;
    }
  }
  iVar5 = DAT_0001e904;
  iVar1 = (**(code **)(DAT_0001e904 + 0x1e7bc))(__attr);
  if (__attr != (pthread_attr_t *)0x0) {
    if (*(int *)(iVar5 + 0x1e7c0) == 0) {
      iVar7 = DAT_0001e908 + 0x1e7d2;
      iVar4 = dlsym(**(undefined4 **)(iVar6 + DAT_0001e8f8),iVar7);
      *(int *)(iVar5 + 0x1e7c0) = iVar4;
      if (iVar4 == 0) {
        _Var2 = getpid();
        uVar3 = dlerror();
        iVar5 = DAT_0001e90c + 0x1e7f8;
        goto LAB_0001e7f6;
      }
    }
    iVar5 = DAT_0001e910;
    (**(code **)(DAT_0001e910 + 0x1e814))(__attr,0x100000);
    local_4c[0] = 10;
    if (*(int *)(iVar5 + 0x1e818) == 0) {
      iVar7 = DAT_0001e914 + 0x1e822;
      iVar4 = dlsym(**(undefined4 **)(iVar6 + DAT_0001e8f8),iVar7);
      *(int *)(iVar5 + 0x1e818) = iVar4;
      if (iVar4 == 0) {
        _Var2 = getpid();
        uVar3 = dlerror();
        iVar5 = DAT_0001e918 + 0x1e848;
        goto LAB_0001e7f6;
      }
    }
    iVar5 = DAT_0001e91c;
    (**(code **)(DAT_0001e91c + 0x1e85e))(__attr,2);
    if (*(int *)(iVar5 + 0x1e862) == 0) {
      iVar7 = DAT_0001e920 + 0x1e864;
      iVar4 = dlsym(**(undefined4 **)(iVar6 + DAT_0001e8f8),iVar7);
      *(int *)(iVar5 + 0x1e862) = iVar4;
      if (iVar4 == 0) {
        _Var2 = getpid();
        uVar3 = dlerror();
        iVar5 = DAT_0001e924 + 0x1e88a;
        goto LAB_0001e7f6;
      }
    }
    iVar5 = DAT_0001e928;
    (**(code **)(DAT_0001e928 + 0x1e8a4))(__attr,2);
    if (*(int *)(iVar5 + 0x1e8a8) == 0) {
      iVar7 = DAT_0001e92c + 0x1e8a6;
      iVar6 = dlsym(**(undefined4 **)(iVar6 + DAT_0001e8f8),iVar7);
      *(int *)(iVar5 + 0x1e8a8) = iVar6;
      if (iVar6 == 0) {
        _Var2 = getpid();
        uVar3 = dlerror();
        iVar5 = DAT_0001e930 + 0x1e8cc;
LAB_0001e7f6:
        slogf(0x2777,2,iVar5,_Var2,iVar7,uVar3);
                    /* WARNING: Subroutine does not return */
        abort();
      }
    }
    (**(code **)(DAT_0001e934 + 0x1e8ea))(__attr,local_4c);
  }
  if (local_24 != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1;
}


/* ==== rmdir @ 0001e938 size=98 ==== */

int rmdir(char *__path)

{
  __gid_t _Var1;
  int iVar2;
  __pid_t _Var3;
  undefined4 uVar4;
  int iVar5;
  int *piVar6;
  
  iVar2 = DAT_0001e99c;
  _Var1 = getegid();
  if (_Var1 == 0) {
    chown(__path,0,0);
  }
  piVar6 = (int *)(DAT_0001e9a0 + 0x1e956);
  if (*piVar6 == 0) {
    iVar5 = DAT_0001e9a8 + 0x1e964;
    iVar2 = dlsym(**(undefined4 **)(iVar2 + 0x1e946 + DAT_0001e9a4),iVar5);
    *piVar6 = iVar2;
    if (iVar2 == 0) {
      _Var3 = getpid();
      uVar4 = dlerror();
      slogf(0x2777,2,DAT_0001e9ac + 0x1e988,_Var3,iVar5,uVar4);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar2 = (**(code **)(DAT_0001e9b0 + 0x1e996))(__path);
  return iVar2;
}


/* ==== setgroups @ 0001e9b4 size=246 ==== */

int setgroups(size_t __n,__gid_t *__groups)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *__ptr;
  undefined4 uVar4;
  __pid_t _Var5;
  int iVar6;
  size_t sVar7;
  int iVar8;
  bool bVar9;
  int *piVar10;
  
  iVar6 = DAT_0001eaac + 0x1e9c6;
  if (((int)__n < 0) || (__groups == (__gid_t *)0x0 && 0 < (int)__n)) {
    puVar1 = (undefined4 *)__get_errno_ptr();
    iVar6 = -1;
    *puVar1 = 0x16;
  }
  else {
    iVar2 = getAccountGid();
    uVar3 = getAndroidPlayerGid();
    __ptr = malloc((__n + 4) * 4);
    sVar7 = 0;
    bVar9 = false;
    puVar1 = __ptr;
    while (sVar7 != __n) {
      sVar7 = sVar7 + 1;
      if (*__groups == 0x3f7) {
        bVar9 = true;
      }
      uVar4 = android_gid_to_qnx();
      *puVar1 = uVar4;
      __groups = __groups + 1;
      puVar1 = puVar1 + 1;
    }
    __ptr[sVar7] = uVar3;
    __ptr[sVar7 + 1] = 0x2ee;
    __ptr[sVar7 + 2] = iVar2;
    iVar8 = sVar7 + 3;
    if (bVar9) {
      __ptr[sVar7 + 3] = iVar2 + 1;
      iVar8 = __n + 4;
    }
    piVar10 = (int *)(DAT_0001eab0 + 0x1ea54);
    if (*piVar10 == 0) {
      iVar2 = DAT_0001eab8 + 0x1ea62;
      iVar6 = dlsym(**(undefined4 **)(iVar6 + DAT_0001eab4),iVar2);
      *piVar10 = iVar6;
      if (iVar6 == 0) {
        _Var5 = getpid();
        uVar3 = dlerror();
        slogf(0x2777,2,DAT_0001eabc + 0x1ea88,_Var5,iVar2,uVar3);
                    /* WARNING: Subroutine does not return */
        abort();
      }
    }
    iVar6 = (**(code **)(DAT_0001eac0 + 0x1ea98))(iVar8,__ptr);
    free(__ptr);
  }
  return iVar6;
}


/* ==== seteuid @ 0001eac4 size=86 ==== */

int seteuid(__uid_t __uid)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int *piVar5;
  code *pcVar6;
  int iVar7;
  
  piVar5 = (int *)(DAT_0001eb1c + 0x1ead0);
  if (*piVar5 == 0) {
    puVar4 = *(undefined4 **)(DAT_0001eb20 + 0x1ead4 + DAT_0001eb24);
    iVar7 = DAT_0001eb28 + 0x1eade;
    iVar1 = dlsym(*puVar4,iVar7,DAT_0001eb24,puVar4,__uid);
    *piVar5 = iVar1;
    if (iVar1 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001eb2c + 0x1eb04,_Var2,iVar7,uVar3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  pcVar6 = *(code **)(DAT_0001eb30 + 0x1eb12);
  android_uid_to_qnx(__uid);
  iVar1 = (*pcVar6)();
  return iVar1;
}


/* ==== setreuid @ 0001eb34 size=98 ==== */

int setreuid(__uid_t __ruid,__uid_t __euid)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  __pid_t _Var4;
  int iVar5;
  int iVar6;
  
  uVar1 = android_uid_to_qnx();
  iVar5 = DAT_0001eb98;
  uVar2 = android_uid_to_qnx(__euid);
  if (*(int *)(iVar5 + 0x1eb52) == 0) {
    iVar6 = DAT_0001eba4 + 0x1eb5e;
    iVar3 = dlsym(**(undefined4 **)(DAT_0001eb9c + 0x1eb52 + DAT_0001eba0),iVar6);
    *(int *)(iVar5 + 0x1eb52) = iVar3;
    if (iVar3 == 0) {
      _Var4 = getpid();
      uVar1 = dlerror();
      slogf(0x2777,2,DAT_0001eba8 + 0x1eb82,_Var4,iVar6,uVar1);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar5 = (**(code **)(&UNK_0001eb96 + DAT_0001ebac))(uVar1,uVar2);
  return iVar5;
}


/* ==== setuid @ 0001ebb0 size=116 ==== */

int setuid(__uid_t __uid)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  void *pvVar4;
  int iVar5;
  undefined4 in_r2;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  code *pcVar9;
  
  iVar5 = DAT_0001ec24;
  iVar7 = DAT_0001ec28 + 0x1ebc0;
  if (*(int *)(DAT_0001ec24 + 0x1ebc4) == 0) {
    puVar6 = *(undefined4 **)(iVar7 + DAT_0001ec2c);
    iVar8 = DAT_0001ec30 + 0x1ebca;
    iVar1 = dlsym(*puVar6,iVar8,in_r2,puVar6,__uid);
    *(int *)(iVar5 + 0x1ebc4) = iVar1;
    if (iVar1 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001ec34 + 0x1ebf0,_Var2,iVar8,uVar3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  pcVar9 = *(code **)(DAT_0001ec38 + 0x1ec04);
  pvVar4 = pthread_getspecific(**(pthread_key_t **)(iVar7 + DAT_0001ec3c));
  if ((int)pvVar4 < 1) {
    if (__uid == 0) {
      iVar5 = setreuid(0,0);
      return iVar5;
    }
    android_uid_to_qnx();
  }
  iVar5 = (*pcVar9)();
  return iVar5;
}


/* ==== setegid @ 0001ec40 size=86 ==== */

int setegid(__gid_t __gid)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *puVar5;
  code *pcVar6;
  int iVar7;
  
  iVar4 = DAT_0001ec98;
  if (*(int *)(DAT_0001ec98 + 0x1ec58) == 0) {
    puVar5 = *(undefined4 **)(DAT_0001ec9c + 0x1ec50 + DAT_0001eca0);
    iVar7 = DAT_0001eca4 + 0x1ec5a;
    iVar1 = dlsym(*puVar5,iVar7,DAT_0001eca0,puVar5,__gid);
    *(int *)(iVar4 + 0x1ec58) = iVar1;
    if (iVar1 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001eca8 + 0x1ec80,_Var2,iVar7,uVar3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  pcVar6 = *(code **)((int)&DAT_0001ec98 + DAT_0001ecac + 2);
  android_gid_to_qnx(__gid);
  iVar4 = (*pcVar6)();
  return iVar4;
}


/* ==== setregid @ 0001ecb0 size=98 ==== */

int setregid(__gid_t __rgid,__gid_t __egid)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  __pid_t _Var4;
  int iVar5;
  int iVar6;
  
  uVar1 = android_gid_to_qnx();
  iVar5 = DAT_0001ed14;
  uVar2 = android_gid_to_qnx(__egid);
  if (*(int *)(iVar5 + 0x1ecda) == 0) {
    iVar6 = DAT_0001ed20 + 0x1ecda;
    iVar3 = dlsym(**(undefined4 **)(DAT_0001ed18 + 0x1ecce + DAT_0001ed1c),iVar6);
    *(int *)(iVar5 + 0x1ecda) = iVar3;
    if (iVar3 == 0) {
      _Var4 = getpid();
      uVar1 = dlerror();
      slogf(0x2777,2,DAT_0001ed24 + 0x1ecfe,_Var4,iVar6,uVar1);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar5 = (**(code **)((int)&DAT_0001ed1c + DAT_0001ed28 + 2))(uVar1,uVar2);
  return iVar5;
}


/* ==== setgid @ 0001ed2c size=118 ==== */

int setgid(__gid_t __gid)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  void *pvVar4;
  int iVar5;
  undefined4 in_r2;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  code *pcVar9;
  
  iVar5 = DAT_0001eda0;
  iVar7 = DAT_0001eda4 + 0x1ed3c;
  if (*(int *)(DAT_0001eda0 + 0x1ed4c) == 0) {
    puVar6 = *(undefined4 **)(iVar7 + DAT_0001eda8);
    iVar8 = DAT_0001edac + 0x1ed46;
    iVar1 = dlsym(*puVar6,iVar8,in_r2,puVar6,__gid);
    *(int *)(iVar5 + 0x1ed4c) = iVar1;
    if (iVar1 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001edb0 + 0x1ed6c,_Var2,iVar8,uVar3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  pcVar9 = *(code **)(DAT_0001edb4 + 0x1ed8c);
  pvVar4 = pthread_getspecific(**(pthread_key_t **)(iVar7 + DAT_0001edb8));
  if ((int)pvVar4 < 1) {
    if (__gid == 0) {
                    /* WARNING: Could not recover jumptable at 0x00015370. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      iVar5 = (*(code *)PTR_setregid_000252d4)(0,0);
      return iVar5;
    }
    android_gid_to_qnx(__gid);
  }
  iVar5 = (*pcVar9)();
  return iVar5;
}


/* ==== setresgid @ 0001edc0 size=4 ==== */

int setresgid(__gid_t __rgid,__gid_t __egid,__gid_t __sgid)

{
  int iVar1;
  
  iVar1 = (*(code *)&LAB_00015368)(__rgid);
  return iVar1;
}


/* ==== fstat @ 0001edc4 size=110 ==== */

int fstat(int __fd,stat *__buf)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  __uid_t _Var4;
  __gid_t _Var5;
  undefined4 *puVar6;
  int iVar7;
  int *piVar8;
  
  piVar8 = (int *)(DAT_0001ee34 + 0x1edd2);
  if (*piVar8 == 0) {
    puVar6 = *(undefined4 **)(DAT_0001ee38 + 0x1edd6 + DAT_0001ee3c);
    iVar7 = DAT_0001ee40 + 0x1ede0;
    iVar1 = dlsym(*puVar6,iVar7,DAT_0001ee3c,puVar6,__fd,__buf);
    *piVar8 = iVar1;
    if (iVar1 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001ee44 + 0x1ee06,_Var2,iVar7,uVar3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar1 = (**(code **)(DAT_0001ee48 + 0x1ee16))(__fd,__buf);
  if (-1 < iVar1) {
    _Var4 = qnx_uid_to_android(__buf->st_uid);
    __buf->st_uid = _Var4;
    _Var5 = qnx_gid_to_android(__buf->st_gid);
    __buf->st_gid = _Var5;
  }
  return iVar1;
}


/* ==== fstat64 @ 0001ee4c size=110 ==== */

int fstat64(int __fd,stat64 *__buf)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  int iVar4;
  __uid_t _Var5;
  __gid_t _Var6;
  undefined4 *puVar7;
  int iVar8;
  
  iVar4 = DAT_0001eebc;
  if (*(int *)(DAT_0001eebc + 0x1ee5e) == 0) {
    puVar7 = *(undefined4 **)(DAT_0001eec0 + 0x1ee5e + DAT_0001eec4);
    iVar8 = DAT_0001eec8 + 0x1ee68;
    iVar1 = dlsym(*puVar7,iVar8,DAT_0001eec4,puVar7,__fd,__buf);
    *(int *)(iVar4 + 0x1ee5e) = iVar1;
    if (iVar1 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001eecc + 0x1ee8e,_Var2,iVar8,uVar3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar4 = (**(code **)(DAT_0001eed0 + 0x1eea2))(__fd,__buf);
  if (-1 < iVar4) {
    _Var5 = qnx_uid_to_android(__buf->st_uid);
    __buf->st_uid = _Var5;
    _Var6 = qnx_gid_to_android(__buf->st_gid);
    __buf->st_gid = _Var6;
  }
  return iVar4;
}


/* ==== lstat @ 0001eed4 size=110 ==== */

int lstat(char *__file,stat *__buf)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  int iVar4;
  __uid_t _Var5;
  __gid_t _Var6;
  undefined4 *puVar7;
  int iVar8;
  
  iVar4 = DAT_0001ef44;
  if (*(int *)(DAT_0001ef44 + 0x1eeea) == 0) {
    puVar7 = *(undefined4 **)(DAT_0001ef48 + 0x1eee6 + DAT_0001ef4c);
    iVar8 = DAT_0001ef50 + 0x1eef0;
    iVar1 = dlsym(*puVar7,iVar8,DAT_0001ef4c,puVar7,__file,__buf);
    *(int *)(iVar4 + 0x1eeea) = iVar1;
    if (iVar1 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001ef54 + 0x1ef16,_Var2,iVar8,uVar3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar4 = (**(code **)(DAT_0001ef58 + 0x1ef2e))(__file,__buf);
  if (-1 < iVar4) {
    _Var5 = qnx_uid_to_android(__buf->st_uid);
    __buf->st_uid = _Var5;
    _Var6 = qnx_gid_to_android(__buf->st_gid);
    __buf->st_gid = _Var6;
  }
  return iVar4;
}


/* ==== stat @ 0001ef5c size=110 ==== */

int stat(char *__file,stat *__buf)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  int iVar4;
  __uid_t _Var5;
  __gid_t _Var6;
  undefined4 *puVar7;
  int iVar8;
  
  iVar4 = DAT_0001efcc;
  if (*(int *)(DAT_0001efcc + 0x1ef76) == 0) {
    puVar7 = *(undefined4 **)(DAT_0001efd0 + 0x1ef6e + DAT_0001efd4);
    iVar8 = DAT_0001efd8 + 0x1ef78;
    iVar1 = dlsym(*puVar7,iVar8,DAT_0001efd4,puVar7,__file,__buf);
    *(int *)(iVar4 + 0x1ef76) = iVar1;
    if (iVar1 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001efdc + 0x1ef9e,_Var2,iVar8,uVar3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar4 = (**(code **)(DAT_0001efe0 + 0x1efba))(__file,__buf);
  if (-1 < iVar4) {
    _Var5 = qnx_uid_to_android(__buf->st_uid);
    __buf->st_uid = _Var5;
    _Var6 = qnx_gid_to_android(__buf->st_gid);
    __buf->st_gid = _Var6;
  }
  return iVar4;
}


/* ==== stat64 @ 0001efe4 size=110 ==== */

int stat64(char *__file,stat64 *__buf)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  int iVar4;
  __uid_t _Var5;
  __gid_t _Var6;
  undefined4 *puVar7;
  int iVar8;
  
  iVar4 = DAT_0001f054;
  if (*(int *)(DAT_0001f054 + 0x1f002) == 0) {
    puVar7 = *(undefined4 **)(DAT_0001f058 + 0x1eff6 + DAT_0001f05c);
    iVar8 = DAT_0001f060 + 0x1f000;
    iVar1 = dlsym(*puVar7,iVar8,DAT_0001f05c,puVar7,__file,__buf);
    *(int *)(iVar4 + 0x1f002) = iVar1;
    if (iVar1 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001f064 + 0x1f026,_Var2,iVar8,uVar3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar4 = (**(code **)(DAT_0001f068 + 0x1f046))(__file,__buf);
  if (-1 < iVar4) {
    _Var5 = qnx_uid_to_android(__buf->st_uid);
    __buf->st_uid = _Var5;
    _Var6 = qnx_gid_to_android(__buf->st_gid);
    __buf->st_gid = _Var6;
  }
  return iVar4;
}


/* ==== lstat64 @ 0001f06c size=254 ==== */

int lstat64(char *__file,stat64 *__buf)

{
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  int iVar4;
  size_t sVar5;
  __uid_t _Var6;
  __gid_t _Var7;
  undefined4 *puVar8;
  int iVar9;
  char *__s1;
  
  iVar4 = DAT_0001f168;
  if (*(int *)(DAT_0001f168 + 0x1f08e) == 0) {
    puVar8 = *(undefined4 **)(DAT_0001f16c + 0x1f07e + DAT_0001f170);
    iVar9 = DAT_0001f174 + 0x1f088;
    iVar1 = dlsym(*puVar8,iVar9,DAT_0001f170,puVar8,__file,__buf);
    *(int *)(iVar4 + 0x1f08e) = iVar1;
    if (iVar1 == 0) {
      _Var2 = getpid();
      uVar3 = dlerror();
      slogf(0x2777,2,DAT_0001f178 + 0x1f0ae,_Var2,iVar9,uVar3);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar4 = (**(code **)(DAT_0001f17c + 0x1f0d2))(__file,__buf);
  if (-1 < iVar4) {
    if ((((*(uint *)&__buf->field_0x2c & 0xf000) == 0xa000) && (sVar5 = strlen(__file), 0xc < sVar5)
        ) && (iVar1 = strncmp(__file,(char *)(DAT_0001f180 + 0x1f0e6),0xc), iVar1 == 0)) {
      __s1 = __file + 0xc;
      iVar1 = strcmp(__s1,(char *)(DAT_0001f184 + 0x1f0f8));
      if (((((iVar1 == 0) || (iVar1 = strcmp(__s1,(char *)(DAT_0001f188 + 0x1f104)), iVar1 == 0)) ||
           ((iVar1 = strcmp(__s1,(char *)(DAT_0001f18c + 0x1f110)), iVar1 == 0 ||
            ((iVar1 = strcmp(__s1,(char *)(DAT_0001f190 + 0x1f11c)), iVar1 == 0 ||
             (iVar1 = strcmp(__s1,(char *)(DAT_0001f194 + 0x1f128)), iVar1 == 0)))))) ||
          (iVar1 = strcmp(__s1,(char *)(DAT_0001f198 + 0x1f134)), iVar1 == 0)) ||
         (iVar1 = strcmp(__s1,(char *)(DAT_0001f19c + 0x1f140)), iVar1 == 0)) {
        iVar4 = (*(code *)PTR_stat64_00025094)(__file,__buf);
        return iVar4;
      }
    }
    _Var6 = qnx_uid_to_android(__buf->st_uid);
    __buf->st_uid = _Var6;
    _Var7 = qnx_gid_to_android(__buf->st_gid);
    __buf->st_gid = _Var7;
  }
  return iVar4;
}


/* ==== statvfs @ 0001f1a0 size=110 ==== */

int statvfs(char *__file,statvfs *__buf)

{
  char *__ptr;
  int iVar1;
  __pid_t _Var2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  
  iVar1 = DAT_0001f210;
  __ptr = realpath(__file,(char *)0x0);
  if (__ptr == (char *)0x0) {
    iVar1 = -1;
  }
  else {
    piVar5 = (int *)(DAT_0001f214 + 0x1f1b8);
    if (*piVar5 == 0) {
      iVar4 = DAT_0001f21c + 0x1f1c6;
      iVar1 = dlsym(**(undefined4 **)(iVar1 + 0x1f1b0 + DAT_0001f218),iVar4);
      *piVar5 = iVar1;
      if (iVar1 == 0) {
        _Var2 = getpid();
        uVar3 = dlerror();
        slogf(0x2777,2,DAT_0001f220 + 0x1f1ea,_Var2,iVar4,uVar3);
                    /* WARNING: Subroutine does not return */
        abort();
      }
    }
    iVar1 = (**(code **)(DAT_0001f224 + 0x1f1fa))(__ptr,__buf);
    free(__ptr);
  }
  return iVar1;
}


/* ==== ioctl_binder @ 0001f228 size=496 ==== */

void ioctl_binder(int param_1,ulong param_2,int *param_3,undefined4 param_4)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  int iVar6;
  uint uVar7;
  uint *puVar8;
  undefined4 uVar9;
  uint *puVar10;
  int iVar11;
  uint uVar12;
  int local_c8;
  int local_c4;
  int local_c0;
  int local_bc;
  int local_b8;
  int local_b4;
  undefined2 local_b0;
  undefined2 local_ae;
  ulong local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 *local_a0;
  undefined4 local_9c;
  undefined2 *local_98;
  undefined4 local_94;
  int *local_90;
  undefined4 local_8c;
  uint *local_88;
  int local_84;
  uint auStack_80 [12];
  undefined2 *local_50;
  int local_4c;
  int *local_48;
  undefined4 local_44;
  int local_40;
  int local_3c;
  int local_34;
  undefined4 uStack_4;
  
  iVar6 = DAT_0001f424 + 0x1f240;
  local_a0 = &uStack_4;
  piVar2 = *(int **)(iVar6 + DAT_0001f428);
  local_34 = *piVar2;
  uStack_4 = param_4;
  if (param_2 == DAT_0001f418) {
    local_b0 = 0x106;
    local_90 = &local_c8;
    local_a4 = 0;
    local_98 = &local_b0;
    local_4c = 0x10;
    local_44 = 0x18;
    local_a8 = 0x18;
    local_8c = 0x18;
    local_ae = 0x10;
    local_94 = 0x10;
    local_c8 = *param_3;
    local_c4 = param_3[1];
    local_c0 = param_3[2];
    local_bc = param_3[3];
    puVar8 = (uint *)param_3[2];
    local_b8 = param_3[4];
    local_b4 = param_3[5];
    if (local_bc < 1) {
      uVar9 = 2;
    }
    else {
      uVar9 = 3;
      local_40 = local_b4;
      local_3c = local_bc;
    }
    local_ac = param_2;
    local_50 = local_98;
    local_48 = local_90;
    if (local_c8 < 1) {
      iVar4 = 2;
    }
    else {
      uVar7 = local_c8 + 0x28;
      local_c0 = 0x28;
      uVar3 = local_c8 - local_c4;
      uVar12 = uVar3 & ~((int)uVar3 >> 0x20);
      if ((int)uVar3 < 0) {
        uVar12 = uVar3 + 3;
      }
      iVar4 = 3;
      puVar10 = (uint *)((uVar12 & 0xfffffffc) + (int)puVar8);
      for (puVar5 = puVar8; local_88 = puVar8, local_84 = local_c8, puVar5 < puVar10;
          puVar5 = puVar5 + 1 + ((uVar12 & 0x3fffffff) >> 0x12)) {
        uVar12 = *puVar5;
        if (DAT_0001f42c + uVar12 < 2) {
          if (((int)puVar10 - (int)(puVar5 + 1) & 0xfffffffcU) < 0x28) {
            fputs((char *)(DAT_0001f434 + 0x1f316),*(FILE **)(iVar6 + DAT_0001f430));
            goto LAB_0001f398;
          }
          if (7 < iVar4) {
            fputs((char *)(DAT_0001f438 + 0x1f32a),*(FILE **)(iVar6 + DAT_0001f430));
            piVar1 = (int *)__get_errno_ptr();
            iVar6 = 0x4f;
            goto LAB_0001f396;
          }
          auStack_80[iVar4 * 2 + -6] = puVar5[9];
          auStack_80[iVar4 * 2 + -5] = puVar5[7];
          uVar3 = puVar5[7];
          puVar5[9] = uVar7;
          iVar11 = iVar4 + 1;
          auStack_80[iVar11 * 2 + -6] = puVar5[10];
          iVar4 = iVar4 + 2;
          auStack_80[iVar11 * 2 + -5] = puVar5[8];
          puVar5[10] = uVar7 + uVar3;
          uVar7 = uVar7 + uVar3 + puVar5[8];
        }
      }
    }
    iVar6 = MsgSendv_r(param_1,&local_98,iVar4,&local_50,uVar9);
    if (iVar6 == 0) {
      *param_3 = local_c8;
      param_3[1] = local_c4;
      param_3[2] = local_c0;
      param_3[3] = local_bc;
      param_3[4] = local_b8;
      param_3[5] = local_b4;
      param_3[2] = (int)puVar8;
      iVar6 = 0;
    }
    else {
      piVar1 = (int *)__get_errno_ptr();
      iVar6 = -iVar6;
LAB_0001f396:
      *piVar1 = iVar6;
LAB_0001f398:
      iVar6 = -1;
    }
  }
  else if (param_2 == DAT_0001f41c) {
    iVar6 = ioctl(param_1,param_2,param_3);
    if (-1 < iVar6) {
      local_50 = DAT_0001f420;
      local_4c = param_3[0x40];
      local_48 = (int *)param_3[0x41];
      local_44 = 0;
      local_40 = 0;
      local_3c = 0;
      local_9c = 0;
    }
  }
  else {
    iVar6 = ioctl(param_1,param_2,param_3);
  }
  if (local_34 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar6);
  }
  return;
}


/* ==== FUN_0001f454 @ 0001f454 size=78 ==== */

void FUN_0001f454(undefined4 param_1,void *param_2)

{
  void *pvVar1;
  int *piVar2;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  
  piVar2 = *(int **)(DAT_0001f4a4 + 0x1f460 + DAT_0001f4a8);
  local_14 = *piVar2;
  pthread_once((pthread_once_t *)(DAT_0001f4ac + 0x1f46e),(__init_routine *)(DAT_0001f4b0 + 0x1f470)
              );
  local_18 = 0;
  local_1c = param_1;
  pvVar1 = bsearch(&local_1c,param_2,0x31,8,(__compar_fn_t)(DAT_0001f4b4 + 0x1f486));
  if (pvVar1 != (void *)0x0) {
    param_1 = *(undefined4 *)((int)pvVar1 + 4);
  }
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(param_1);
  }
  return;
}


/* ==== FUN_0001f500 @ 0001f500 size=66 ==== */

void FUN_0001f500(uint *param_1)

{
  __pid_t _Var1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  qsort(param_1,0x31,8,(__compar_fn_t)(DAT_0001f544 + 0x1f50e));
  iVar4 = 0;
  uVar3 = *param_1;
  while( true ) {
    uVar2 = *(uint *)((int)param_1 + iVar4 + 8);
    if (uVar2 <= uVar3) {
      _Var1 = getpid();
      slogf(0x2777,2,DAT_0001f548 + 0x1f532,_Var1);
                    /* WARNING: Subroutine does not return */
      abort();
    }
    iVar4 = iVar4 + 8;
    if (iVar4 == 0x180) break;
    uVar3 = uVar2;
  }
  return;
}


/* ==== FUN_0001f54c @ 0001f54c size=182 ==== */

void FUN_0001f54c(void)

{
  int iVar1;
  int iVar2;
  __pid_t _Var3;
  undefined4 uVar4;
  int *piVar5;
  char *pcVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  undefined1 auStack_60 [28];
  undefined4 local_44;
  int local_14;
  
  iVar2 = DAT_0001f60c;
  iVar8 = DAT_0001f604 + 0x1f558;
  piVar7 = *(int **)(iVar8 + DAT_0001f608);
  local_14 = *piVar7;
  FUN_0001f500(DAT_0001f60c + 0x1f6f2);
  iVar1 = DAT_0001f610;
  FUN_0001f500(iVar2 + 0x1f56a);
  if (*(int *)(iVar1 + 0x1f576) == 0) {
    iVar9 = DAT_0001f618 + 0x1f584;
    iVar2 = dlsym(**(undefined4 **)(iVar8 + DAT_0001f614),iVar9);
    *(int *)(iVar1 + 0x1f576) = iVar2;
    if (iVar2 == 0) {
      _Var3 = getpid();
      uVar4 = dlerror();
      slogf(0x2777,2,DAT_0001f61c + 0x1f5a8,_Var3,iVar9,uVar4);
                    /* WARNING: Subroutine does not return */
      abort();
    }
  }
  iVar2 = (**(code **)(DAT_0001f620 + 0x1f5b8))(DAT_0001f624 + 0x1f5bc,auStack_60);
  if (iVar2 < 0) {
    _Var3 = getpid();
    piVar5 = (int *)__get_errno_ptr();
    iVar2 = *piVar5;
    pcVar6 = strerror(iVar2);
    slogf(0x2777,2,DAT_0001f628 + 0x1f5e4,_Var3,iVar2,pcVar6);
  }
  else {
    *(undefined4 *)(DAT_0001f62c + 0x1f90c) = local_44;
  }
  if (local_14 != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== getAndroidPlayerGid @ 0001f630 size=22 ==== */

undefined4 getAndroidPlayerGid(void)

{
  int iVar1;
  
  iVar1 = DAT_0001f648;
  pthread_once((pthread_once_t *)(DAT_0001f648 + 0x1f63a),(__init_routine *)(DAT_0001f64c + 0x1f63e)
              );
  return *(undefined4 *)(iVar1 + 0x1f956);
}


/* ==== getAccountGid @ 0001f650 size=6 ==== */

undefined4 getAccountGid(void)

{
  return 1000;
}


/* ==== android_gid_to_qnx @ 0001f65a size=32 ==== */

void android_gid_to_qnx(int param_1)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  
  pvVar3 = pthread_getspecific(**(pthread_key_t **)(DAT_0001f67c + 0x1f666 + DAT_0001f680));
  iVar1 = DAT_0001f4d8;
  if (0 < (int)pvVar3) {
    return;
  }
  iVar2 = FUN_0001f454(param_1,DAT_0001f4d8 + 0x1f4ce);
  if (iVar2 == param_1) {
    FUN_0001f454(iVar2,getAccountPerimeterGid + iVar1);
    return;
  }
  return;
}


/* ==== qnx_gid_to_android @ 0001f684 size=64 ==== */

void qnx_gid_to_android(int param_1)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  
  pvVar3 = pthread_getspecific(**(pthread_key_t **)(DAT_0001f6a4 + 0x1f690 + DAT_0001f6a8));
  iVar1 = DAT_0001f4fc;
  if (0 < (int)pvVar3) {
    return;
  }
  iVar2 = FUN_0001f454(param_1,&UNK_0001f67a + DAT_0001f4fc);
  if (iVar2 == param_1) {
    FUN_0001f454(iVar2,iVar1 + 0x1f4f2);
    return;
  }
  return;
}


/* ==== android_uid_to_qnx @ 0001f6ac size=60 ==== */

uint android_uid_to_qnx(uint param_1)

{
  uint uVar1;
  void *pvVar2;
  int iVar3;
  int iVar4;
  
  pvVar2 = pthread_getspecific(**(pthread_key_t **)(DAT_0001f6e8 + 0x1f6b8 + DAT_0001f6ec));
  iVar3 = DAT_0001f4d8;
  if ((int)pvVar2 < 1) {
    if (param_1 < 10000) {
      uVar1 = FUN_0001f454(param_1,DAT_0001f4d8 + 0x1f4ce);
      if (uVar1 == param_1) {
        uVar1 = FUN_0001f454(uVar1,getAccountPerimeterGid + iVar3);
        return uVar1;
      }
      return uVar1;
    }
    iVar3 = android_gid_to_qnx();
    iVar4 = getAccountPerimeterGid();
    param_1 = iVar3 * 10000 + iVar4;
  }
  return param_1;
}


/* ==== qnx_uid_to_android @ 0001f6f0 size=70 ==== */

int qnx_uid_to_android(int param_1)

{
  int iVar1;
  void *pvVar2;
  int iVar3;
  
  pvVar2 = pthread_getspecific(**(pthread_key_t **)(DAT_0001f738 + 0x1f6fc + DAT_0001f73c));
  if (0 < (int)pvVar2) {
    return param_1;
  }
  if ((param_1 < 0) ||
     (iVar3 = getAccountPerimeterGid(), iVar1 = DAT_0001f4fc, iVar3 + DAT_0001f734 <= param_1)) {
    __aeabi_idiv(param_1,10000);
    iVar1 = (*(code *)PTR_qnx_gid_to_android_000250f8)();
    return iVar1;
  }
  iVar3 = FUN_0001f454(param_1,&UNK_0001f67a + DAT_0001f4fc);
  if (iVar3 == param_1) {
    iVar1 = FUN_0001f454(iVar3,iVar1 + 0x1f4f2);
    return iVar1;
  }
  return iVar3;
}


/* ==== isAndroidClient @ 0001f740 size=136 ==== */

void isAndroidClient(int param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int *piVar7;
  undefined4 uVar8;
  int local_18;
  int local_14;
  
  piVar7 = *(int **)(DAT_0001f7c8 + 0x1f74c + DAT_0001f7cc);
  local_14 = *piVar7;
  local_18 = param_1;
  iVar1 = getAndroidPlayerGid();
  iVar2 = iofunc_client_info_ext(param_1,0,&local_18,1);
  if (iVar2 == 0) {
    uVar5 = *(uint *)(local_18 + 0x14);
    uVar4 = 1 - uVar5;
    if (1 < uVar5) {
      uVar4 = 0;
    }
    if (uVar5 == 800) {
      uVar4 = uVar4 | 1;
    }
    if (((uVar4 == 0) && (*(int *)(local_18 + 0x20) != 800)) && (*(int *)(local_18 + 0x20) != iVar1)
       ) {
      iVar6 = local_18;
      for (iVar2 = 0; iVar2 != *(int *)(local_18 + 0x28); iVar2 = iVar2 + 1) {
        if (*(int *)(iVar6 + 0x2c) == iVar1) goto LAB_0001f7b0;
        iVar6 = iVar6 + 4;
      }
      uVar8 = 0;
    }
    else {
LAB_0001f7b0:
      uVar8 = 1;
    }
    iofunc_client_info_ext_free(&local_18);
  }
  else {
    piVar3 = (int *)__get_errno_ptr();
    *piVar3 = iVar2;
    uVar8 = 0xffffffff;
  }
  if (local_14 != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar8);
  }
  return;
}


/* ==== lmk_set_oomadj @ 0001f7d0 size=124 ==== */

void lmk_set_oomadj(int param_1)

{
  __pid_t param3;
  int __fd;
  undefined4 *puVar1;
  undefined4 uVar2;
  size_t __n;
  int iVar3;
  int *piVar4;
  char acStack_6c [80];
  int local_1c;
  
  iVar3 = DAT_0001f84c + 0x1f7de;
  piVar4 = *(int **)(iVar3 + DAT_0001f850);
  local_1c = *piVar4;
  param3 = getpid();
  snprintf(acStack_6c,0x50,(char *)(DAT_0001f854 + 0x1f7f2),param3);
  __fd = open(acStack_6c,1);
  if (__fd < 0) {
    fputs((char *)(DAT_0001f85c + 0x1f80c),*(FILE **)(iVar3 + DAT_0001f858));
    puVar1 = (undefined4 *)__get_errno_ptr();
    uVar2 = *puVar1;
  }
  else {
    snprintf(acStack_6c,0x50,(char *)(DAT_0001f860 + 0x1f822),param_1);
    __n = strlen(acStack_6c);
    write(__fd,acStack_6c,__n);
    close(__fd);
    uVar2 = 0;
  }
  if (local_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}


/* ==== oomadj_shrink @ 0001f864 size=126 ==== */

void oomadj_shrink(char *param_1)

{
  size_t sVar1;
  int __fd;
  int *piVar2;
  int iVar3;
  char acStack_6c [80];
  int local_1c;
  
  iVar3 = DAT_0001f8e4 + 0x1f872;
  piVar2 = *(int **)(iVar3 + DAT_0001f8e8);
  local_1c = *piVar2;
  if ((param_1 == (char *)0x0) || (sVar1 = strlen(param_1), sVar1 < 0xc)) {
    __fd = open((char *)(DAT_0001f8ec + 0x1f888),1);
    if (__fd < 0) {
      fputs((char *)(DAT_0001f8fc + 0x1f8d0),*(FILE **)(iVar3 + DAT_0001f8f8));
    }
    else {
      strcpy(acStack_6c,(char *)(DAT_0001f8f0 + 0x1f898));
      if (param_1 != (char *)0x0) {
        strcat(acStack_6c,(char *)(DAT_0001f8f4 + 0x1f8a4));
        strcat(acStack_6c,param_1);
      }
      sVar1 = strlen(acStack_6c);
      write(__fd,acStack_6c,sVar1);
      close(__fd);
    }
  }
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== oomadj_extend_watchdog @ 0001f900 size=94 ==== */

void oomadj_extend_watchdog(void)

{
  int __fd;
  size_t __n;
  int *piVar1;
  int iVar2;
  char acStack_64 [80];
  int local_14;
  
  iVar2 = DAT_0001f960 + 0x1f90e;
  piVar1 = *(int **)(iVar2 + DAT_0001f964);
  local_14 = *piVar1;
  __fd = open((char *)(DAT_0001f968 + 0x1f914),1);
  if (__fd < 0) {
    fputs((char *)(DAT_0001f974 + 0x1f94c),*(FILE **)(iVar2 + DAT_0001f970));
  }
  else {
    strcpy(acStack_64,(char *)(DAT_0001f96c + 0x1f928));
    __n = strlen(acStack_64);
    write(__fd,acStack_64,__n);
    close(__fd);
  }
  if (local_14 != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== _mmap2_peer @ 0001f978 size=148 ==== */

void _mmap2_peer(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,
                undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
                undefined4 param_9,undefined4 param_10,undefined4 *param_11,undefined4 *param_12)

{
  int iVar1;
  int *piVar2;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  int local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 uStack_44;
  undefined2 local_40;
  undefined2 local_3e;
  undefined4 local_3c;
  undefined2 *local_2c;
  undefined4 local_28;
  undefined4 *local_24;
  undefined4 local_20;
  int local_1c;
  
  piVar2 = *(int **)(DAT_0001fa0c + 0x1f984 + DAT_0001fa10);
  local_1c = *piVar2;
  local_5c = param_5;
  local_58 = param_6;
  local_48 = param_7;
  uStack_44 = param_8;
  local_2c = &local_40;
  local_20 = 0x38;
  local_50 = param_9;
  local_78 = 0x40;
  local_54 = param_10;
  local_40 = 0x47;
  local_3e = 0x10;
  local_28 = 0x10;
  local_24 = &local_78;
  local_6c = 0;
  local_64 = 0;
  local_4c = 0;
  local_74 = 0;
  local_70 = param_2;
  local_68 = param_3;
  local_60 = param_4;
  local_3c = param_1;
  iVar1 = MsgSendvsnc(0x40000000,&local_2c,2,local_24,0x18);
  if (iVar1 != -1) {
    if (param_11 != (undefined4 *)0x0) {
      *param_11 = local_70;
    }
    if (param_12 != (undefined4 *)0x0) {
      *param_12 = local_78;
    }
    iVar1 = local_68;
  }
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== mmap64_peer @ 0001fa14 size=38 ==== */

void mmap64_peer(void)

{
  _mmap2_peer();
  return;
}


/* ==== mmap_peer @ 0001fa3a size=36 ==== */

void mmap_peer(void)

{
  _mmap2_peer();
  return;
}


/* ==== munmap_flags_peer @ 0001fa5e size=98 ==== */

void munmap_flags_peer(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  undefined2 local_50;
  undefined2 local_4e;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined2 local_38;
  undefined2 local_36;
  undefined4 local_34;
  undefined2 *local_24;
  undefined4 local_20;
  undefined2 *local_1c;
  undefined4 local_18;
  int local_14;
  
  piVar1 = *(int **)(DAT_0001fac0 + 0x1fa6c + DAT_0001fac4);
  local_38 = 0x47;
  local_14 = *piVar1;
  local_36 = 0x10;
  local_20 = 0x10;
  local_1c = &local_50;
  local_24 = &local_38;
  local_50 = 0x41;
  local_18 = 0x18;
  local_4e = 0;
  local_44 = 0;
  local_3c = 0;
  local_4c = param_4;
  local_48 = param_2;
  local_40 = param_3;
  local_34 = param_1;
  MsgSendvsnc(0x40000000,&local_24,2,0,0);
  if (local_14 != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== munmap_peer @ 0001fac8 size=8 ==== */

void munmap_peer(void)

{
  (*(code *)&LAB_00015498)();
  return;
}


/* ==== mem_offset64_peer @ 0001face size=128 ==== */

void mem_offset64_peer(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4,
                      undefined4 *param_5)

{
  int iVar1;
  int *piVar2;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 uStack_44;
  undefined2 local_40;
  undefined2 local_3e;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  int local_24;
  
  piVar2 = *(int **)(DAT_0001fb50 + 0x1fae6 + DAT_0001fb54);
  local_24 = *piVar2;
  local_48 = 0;
  uStack_44 = 0;
  local_50 = 0x100047;
  local_40 = 0x43;
  local_3c = 0xffffffff;
  local_3e = 0;
  local_34 = 0;
  local_2c = 0;
  local_4c = param_1;
  local_38 = param_2;
  local_30 = param_3;
  iVar1 = MsgSendnc(0x40000000,&local_50,0x28,&local_50,0x18);
  if (iVar1 != -1) {
    iVar1 = 0;
    *param_4 = local_48;
    param_4[1] = uStack_44;
    *param_5 = local_50;
  }
  if (local_24 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== setrootgroups @ 0001fb58 size=52 ==== */

void setrootgroups(void)

{
  int *piVar1;
  __gid_t a_Stack_b8 [43];
  int local_c;
  
  piVar1 = *(int **)(DAT_0001fb8c + 0x1fb64 + DAT_0001fb90);
  local_c = *piVar1;
  memcpy(a_Stack_b8,(void *)(DAT_0001fb94 + 0x1fb6e),0xac);
  setgroups(0x2b,a_Stack_b8);
  if (local_c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== injectGidIntoSupplementaryGroups @ 0001fb98 size=122 ==== */

void injectGidIntoSupplementaryGroups(__gid_t param_1)

{
  int iVar1;
  __gid_t *p_Var2;
  int iVar3;
  int *piVar4;
  __gid_t _Stack_4ac;
  __gid_t local_4a8 [293];
  int local_14;
  
  piVar4 = *(int **)(DAT_0001fc14 + 0x1fba6 + DAT_0001fc18);
  local_14 = *piVar4;
  iVar1 = getgroups(0x124,local_4a8);
  if (iVar1 != -1) {
    iVar3 = 0;
    p_Var2 = &_Stack_4ac;
    if (iVar1 < 0x124) {
      for (; iVar3 < iVar1; iVar3 = iVar3 + 1) {
        p_Var2 = p_Var2 + 1;
        if (*p_Var2 == param_1) {
          iVar1 = 0;
          goto LAB_0001fbfc;
        }
      }
      local_4a8[iVar1] = param_1;
      iVar1 = setgroups(iVar1 + 1,local_4a8);
      if (iVar1 == -1) {
        iVar1 = -1;
      }
      else {
        iVar1 = 0;
      }
    }
    else {
      iVar1 = -1;
    }
  }
LAB_0001fbfc:
  if (local_14 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== removeGidFromSupplementaryGroups @ 0001fc1c size=126 ==== */

void removeGidFromSupplementaryGroups(int param_1)

{
  int iVar1;
  int *piVar2;
  __gid_t *p_Var3;
  int iVar4;
  int *piVar5;
  int iStack_4ac;
  __gid_t local_4a8 [293];
  int local_14;
  
  piVar5 = *(int **)(DAT_0001fc9c + 0x1fc2a + DAT_0001fca0);
  local_14 = *piVar5;
  iVar1 = getgroups(0x124,local_4a8);
  if (iVar1 != -1) {
    piVar2 = &iStack_4ac;
    for (iVar4 = 0; iVar4 < iVar1; iVar4 = iVar4 + 1) {
      piVar2 = piVar2 + 1;
      if (*piVar2 == param_1) {
        p_Var3 = local_4a8 + iVar4;
        while (iVar4 = iVar4 + 1, iVar4 < iVar1) {
          *p_Var3 = p_Var3[1];
          p_Var3 = p_Var3 + 1;
        }
        iVar1 = setgroups(iVar1 - 1,local_4a8);
        if (iVar1 == -1) {
          iVar1 = -1;
        }
        else {
          iVar1 = 0;
        }
        goto LAB_0001fc84;
      }
    }
    iVar1 = 0;
  }
LAB_0001fc84:
  if (local_14 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== injectAppGidIntoSupplementaryGroups @ 0001fca4 size=22 ==== */

void injectAppGidIntoSupplementaryGroups(void)

{
  int iVar1;
  
  iVar1 = getAppGidFromSymlink();
  if (iVar1 == -1) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00014ae0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)PTR_injectGidIntoSupplementaryGroups_00025020)();
  return;
}


/* ==== startsWith @ 0001fcb8 size=68 ==== */

int startsWith(char *param_1,char *param_2)

{
  size_t sVar1;
  size_t __n;
  int iVar2;
  uint uVar3;
  
  uVar3 = 1 - (int)param_1;
  if ((char *)0x1 < param_1) {
    uVar3 = 0;
  }
  if (param_2 == (char *)0x0) {
    uVar3 = uVar3 | 1;
  }
  if (uVar3 != 0) {
    return 0;
  }
  sVar1 = strlen(param_1);
  __n = strlen(param_2);
  if ((int)sVar1 < (int)__n) {
    return 0;
  }
  uVar3 = strncmp(param_1,param_2,__n);
  iVar2 = 1 - uVar3;
  if (1 < uVar3) {
    iVar2 = 0;
  }
  return iVar2;
}


/* ==== endsWith @ 0001fcfc size=70 ==== */

int endsWith(char *param_1,char *param_2)

{
  size_t sVar1;
  size_t __n;
  int iVar2;
  uint uVar3;
  
  uVar3 = 1 - (int)param_1;
  if ((char *)0x1 < param_1) {
    uVar3 = 0;
  }
  if (param_2 == (char *)0x0) {
    uVar3 = uVar3 | 1;
  }
  if (uVar3 != 0) {
    return 0;
  }
  sVar1 = strlen(param_1);
  __n = strlen(param_2);
  if ((int)sVar1 < (int)__n) {
    return 0;
  }
  uVar3 = strncmp(param_1 + (sVar1 - __n),param_2,__n);
  iVar2 = 1 - uVar3;
  if (1 < uVar3) {
    iVar2 = 0;
  }
  return iVar2;
}


/* ==== getAppGidFromApkSymlink @ 0001fd42 size=142 ==== */

void getAppGidFromApkSymlink(char *param_1)

{
  long *__buf;
  int iVar1;
  __gid_t _Var2;
  char *pcVar3;
  int *piVar4;
  stat asStack_868 [12];
  char acStack_41c [1024];
  int local_1c;
  
  piVar4 = *(int **)(DAT_0001fdd0 + 0x1fd50 + DAT_0001fdd4);
  local_1c = *piVar4;
  if ((param_1 != (char *)0x0) && (iVar1 = startsWith(param_1,DAT_0001fdd8 + 0x1fd62), iVar1 != 0))
  {
    __buf = &asStack_868[0].st_ctim.tv_nsec;
    _Var2 = readlink(param_1,(char *)__buf,0x400);
    if (_Var2 == 0xffffffff) goto LAB_0001fdba;
    iVar1 = startsWith(__buf,DAT_0001fddc + 0x1fd80);
    if ((iVar1 != 0) &&
       (pcVar3 = strchr((char *)((int)&asStack_868[0].__unused4 + 2),0x2f), pcVar3 != (char *)0x0))
    {
      strcpy(acStack_41c,(char *)__buf);
      acStack_41c[(int)pcVar3 - (int)__buf] = '\0';
      _Var2 = stat(acStack_41c,asStack_868);
      if (_Var2 != 0xffffffff) {
        _Var2 = asStack_868[0].st_gid;
      }
      goto LAB_0001fdba;
    }
  }
  _Var2 = 0xffffffff;
LAB_0001fdba:
  if (local_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(_Var2);
  }
  return;
}


/* ==== getAppGidFromAppDataSymlink @ 0001fde0 size=142 ==== */

void getAppGidFromAppDataSymlink(char *param_1)

{
  long *__buf;
  int iVar1;
  __gid_t _Var2;
  char *pcVar3;
  int *piVar4;
  stat sStack_868;
  char acStack_805 [1001];
  char acStack_41c [1024];
  int local_1c;
  
  piVar4 = *(int **)(DAT_0001fe70 + 0x1fdee + DAT_0001fe74);
  local_1c = *piVar4;
  if ((param_1 != (char *)0x0) && (iVar1 = startsWith(param_1,DAT_0001fe78 + 0x1fe00), iVar1 != 0))
  {
    __buf = &sStack_868.st_ctim.tv_nsec;
    _Var2 = readlink(param_1,(char *)__buf,0x400);
    if (_Var2 == 0xffffffff) goto LAB_0001fe58;
    iVar1 = startsWith(__buf,DAT_0001fe7c + 0x1fe1e);
    if ((iVar1 != 0) && (pcVar3 = strchr(acStack_805,0x2f), pcVar3 != (char *)0x0)) {
      strcpy(acStack_41c,(char *)__buf);
      acStack_41c[(int)pcVar3 - (int)__buf] = '\0';
      _Var2 = stat(acStack_41c,&sStack_868);
      if (_Var2 != 0xffffffff) {
        _Var2 = sStack_868.st_gid;
      }
      goto LAB_0001fe58;
    }
  }
  _Var2 = 0xffffffff;
LAB_0001fe58:
  if (local_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(_Var2);
  }
  return;
}


/* ==== getAppGidFromSymlink @ 0001fe80 size=26 ==== */

void getAppGidFromSymlink(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = getAppGidFromApkSymlink();
  if (iVar1 == -1) {
                    /* WARNING: Could not recover jumptable at 0x00014ee4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)PTR_getAppGidFromAppDataSymlink_00025168)(param_1);
    return;
  }
  return;
}


/* ==== FUN_0001fe98 @ 0001fe98 size=444 ==== */

void FUN_0001fe98(int param_1,uint param_2,int param_3,int param_4,int *param_5,undefined4 param_6,
                 int param_7,int param_8)

{
  size_t sVar1;
  char *pcVar2;
  char *__src;
  int *piVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  char *pcVar9;
  char local_230;
  char acStack_22f [515];
  int local_2c;
  
  iVar6 = DAT_00020054 + 0x1febc;
  piVar3 = *(int **)(iVar6 + DAT_00020058);
  local_230 = '\0';
  local_2c = *piVar3;
  if (param_1 != 0) {
    sVar1 = strlen(&local_230);
    if (0x200 - sVar1 < 0x31) {
      pcVar2 = (char *)0x0;
      goto LAB_0002003e;
    }
    strcat(&local_230,(char *)(DAT_0002005c + 0x1fee6));
    strcat(&local_230,(char *)(DAT_00020060 + 0x1fef0));
  }
  pcVar2 = (char *)(DAT_00020064 + 0x1ff04);
  pcVar8 = (char *)(DAT_00020068 + 0x1ff06);
  pcVar9 = (char *)(DAT_0002006c + 0x1ff0a);
  for (iVar7 = 0; iVar7 < param_4; iVar7 = iVar7 + 1) {
    iVar4 = *param_5;
    if (iVar4 == 0x3ee) {
      sVar1 = strlen(&local_230);
      if (0x200 - sVar1 < 0xc) goto LAB_0002003c;
      __src = pcVar8;
LAB_0001ff62:
      strcat(&local_230,__src);
    }
    else {
      if (iVar4 == 0x3f7) {
        sVar1 = strlen(&local_230);
        if (0xe < 0x200 - sVar1) {
          __src = pcVar9;
          goto LAB_0001ff62;
        }
        goto LAB_0002003c;
      }
      if (iVar4 == 0x3ed) {
        sVar1 = strlen(&local_230);
        if (0xd < 0x200 - sVar1) {
          __src = pcVar2;
          goto LAB_0001ff62;
        }
        goto LAB_0002003c;
      }
    }
    param_5 = param_5 + 1;
  }
  uVar5 = 1 - param_2;
  if (1 < param_2) {
    uVar5 = 0;
  }
  if (param_3 == 0) {
    uVar5 = uVar5 | 1;
  }
  if ((uVar5 == 0) && (param_8 < (int)(uint)(param_7 == 0))) {
    if (param_3 == 0x3ea && param_1 != 0) {
      pcVar2 = (char *)(DAT_0002008c + 0x2001a);
LAB_00020018:
      strcat(&local_230,pcVar2);
    }
  }
  else {
    sVar1 = strlen(&local_230);
    if (0x200 - sVar1 < 0x11c) {
LAB_0002003c:
      pcVar2 = (char *)0x0;
      goto LAB_0002003e;
    }
    strcat(&local_230,(char *)(DAT_00020070 + 0x1ffa4));
    strcat(&local_230,(char *)(DAT_00020074 + 0x1ffae));
    strcat(&local_230,(char *)(DAT_00020078 + 0x1ffb8));
    strcat(&local_230,(char *)(DAT_0002007c + 0x1ffc2));
    strcat(&local_230,(char *)(DAT_00020080 + 0x1ffcc));
    strcat(&local_230,(char *)(DAT_00020084 + 0x1ffd6));
    if (param_1 != 0 && (int)(uint)(param_7 == 0) <= param_8) {
      pcVar2 = (char *)(DAT_00020088 + 0x1fffc);
      goto LAB_00020018;
    }
  }
  pcVar2 = &local_230;
  if ((*(ushort *)(**(int **)(iVar6 + DAT_00020090) + local_230 * 2) & 0x144) != 0) {
    pcVar2 = acStack_22f;
  }
  pcVar2 = strdup(pcVar2);
LAB_0002003e:
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(pcVar2);
  }
  return;
}


/* ==== authman_send @ 00020094 size=174 ==== */

void authman_send(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,uint *param_5
                 )

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  undefined8 local_50;
  undefined4 local_48;
  uint local_44;
  undefined8 *local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined8 *local_2c;
  undefined4 local_28;
  int local_24;
  uint local_20;
  int local_1c;
  
  piVar4 = *(int **)(DAT_00020150 + 0x200a4 + DAT_00020154);
  local_1c = *piVar4;
  if (param_5 == (uint *)0x0 && param_4 != 0) {
    piVar1 = (int *)__get_errno_ptr();
    iVar3 = 0x16;
  }
  else {
    local_50 = DAT_00020148;
    local_44 = 0;
    if (param_5 != (uint *)0x0) {
      local_44 = *param_5;
    }
    local_3c = &local_50;
    local_38 = 0x10;
    local_28 = 0x10;
    local_48 = param_3;
    local_34 = param_2;
    local_30 = param_3;
    local_2c = local_3c;
    local_24 = param_4;
    local_20 = local_44;
    iVar3 = MsgSendv_r(param_1,&local_3c,2,&local_2c,2);
    if (-1 < iVar3) {
      if (param_4 != 0) {
        if ((int)local_44 < (int)*param_5) {
          uVar2 = local_44 & ~((int)local_44 >> 0x1f);
        }
        else {
          uVar2 = *param_5 - 1;
        }
        *(undefined1 *)(param_4 + uVar2) = 0;
        *param_5 = local_44;
      }
      goto LAB_0002012e;
    }
    piVar1 = (int *)__get_errno_ptr();
    iVar3 = -iVar3;
  }
  *piVar1 = iVar3;
  iVar3 = -1;
LAB_0002012e:
  if (local_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar3);
  }
  return;
}


/* ==== setMediaCapabilities @ 00020158 size=180 ==== */

void setMediaCapabilities(int param_1,int param_2)

{
  int __fd;
  __pid_t _Var1;
  size_t sVar2;
  int *piVar3;
  undefined4 uVar4;
  char *__file;
  char acStack_41c [1024];
  int local_1c;
  
  piVar3 = *(int **)(DAT_0002020c + 0x20166 + DAT_00020210);
  __file = (char *)(DAT_00020214 + 0x20176);
  local_1c = *piVar3;
  __fd = open(__file,1);
  if (__fd < 0) {
    _Var1 = getpid();
    uVar4 = 0xffffffff;
    slogf(0x2777,2,DAT_00020218 + 0x201a0,_Var1,__file);
  }
  else {
    snprintf(acStack_41c,0x400,(char *)(DAT_00020220 + 0x201ba),param_1,param_2,
             (char *)(DAT_0002021c + 0x201b4),param_2,(char *)(DAT_00020224 + 0x201be),
             (char *)(DAT_00020228 + 0x201c4),(char *)(DAT_0002022c + 0x201ca),
             (char *)(DAT_00020230 + 0x201d0));
    sVar2 = strlen(acStack_41c);
    uVar4 = authman_send(__fd,acStack_41c,sVar2 + 1,0,0);
    close(__fd);
  }
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== checkAppCapabilities @ 00020234 size=166 ==== */

void checkAppCapabilities(undefined4 param_1,undefined4 param_2,char *param_3)

{
  int __fd;
  __pid_t _Var1;
  int param3;
  int param4;
  size_t sVar2;
  int *piVar3;
  undefined4 uVar4;
  char *__file;
  char acStack_424 [1024];
  int local_24;
  
  piVar3 = *(int **)(DAT_000202dc + 0x20246 + DAT_000202e0);
  __file = (char *)(DAT_000202e4 + 0x20256);
  local_24 = *piVar3;
  __fd = open(__file,1);
  if (__fd < 0) {
    _Var1 = getpid();
    uVar4 = 0;
    slogf(0x2777,2,DAT_000202e8 + 0x2027e,_Var1,__file);
  }
  else {
    param3 = android_uid_to_qnx(param_1);
    param4 = android_gid_to_qnx(param_2);
    snprintf(acStack_424,0x400,(char *)(DAT_000202ec + 0x202a2),param3,param4,param_3);
    sVar2 = strlen(acStack_424);
    uVar4 = authman_send(__fd,acStack_424,sVar2 + 1,0,0);
    close(__fd);
  }
  if (local_24 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== defineAppCapabilities @ 000202f0 size=354 ==== */

void defineAppCapabilities
               (undefined4 param_1,undefined4 param_2,char *param_3,char *param_4,char *param_5,
               undefined4 param_6,undefined4 param_7)

{
  int __fd;
  __pid_t _Var1;
  int iVar2;
  int iVar3;
  int param6;
  size_t sVar4;
  undefined4 uVar5;
  char *pcVar6;
  int *piVar7;
  char acStack_42c [1024];
  int local_2c;
  
  piVar7 = *(int **)(DAT_00020454 + 0x2031a + DAT_00020458);
  pcVar6 = (char *)(DAT_0002045c + 0x2032a);
  local_2c = *piVar7;
  __fd = open(pcVar6,1);
  if (__fd < 0) {
    _Var1 = getpid();
    uVar5 = 0xffffffff;
    slogf(0x2777,2,DAT_00020460 + 0x2035c,_Var1,pcVar6);
  }
  else {
    pcVar6 = (char *)FUN_0001fe98(1,param_1,param_2,param_6,param_7);
    if (pcVar6 == (char *)0x0) {
      uVar5 = 0xffffffff;
    }
    else {
      if (param_4 == (char *)0x0) {
        param_4 = (char *)(DAT_00020464 + 0x2038a);
      }
      if (param_5 == (char *)0x0) {
        param_5 = (char *)(DAT_00020468 + 0x20396);
      }
      if (param_3 == (char *)0x0) {
        iVar2 = android_uid_to_qnx(param_1);
        iVar3 = android_gid_to_qnx(param_2);
        param6 = android_gid_to_qnx(param_2);
        snprintf(acStack_42c,0x400,(char *)(DAT_00020478 + 0x203fa),iVar2,iVar3,
                 (char *)(DAT_00020474 + 0x203f2),param6,param_4,param_5,
                 (char *)(DAT_0002047c + 0x20406),pcVar6);
      }
      else {
        iVar2 = android_uid_to_qnx(param_1);
        iVar3 = android_gid_to_qnx(param_2);
        snprintf(acStack_42c,0x400,(char *)(DAT_00020470 + 0x203c2),iVar2,iVar3,param_3,param_4,
                 param_5,(char *)(DAT_0002046c + 0x203ba),pcVar6);
      }
      free(pcVar6);
      sVar4 = strlen(acStack_42c);
      uVar5 = authman_send(__fd,acStack_42c,sVar4 + 1,0,0);
    }
    close(__fd);
  }
  if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar5);
  }
  return;
}


/* ==== defineAppSandbox @ 00020480 size=150 ==== */

void defineAppSandbox(undefined4 param_1)

{
  int __fd;
  __pid_t _Var1;
  int param3;
  size_t sVar2;
  int *piVar3;
  char *__file;
  undefined4 uVar4;
  char acStack_41c [1024];
  int local_1c;
  
  piVar3 = *(int **)(DAT_00020518 + 0x20490 + DAT_0002051c);
  __file = (char *)(DAT_00020520 + 0x2049a);
  local_1c = *piVar3;
  __fd = open(__file,1);
  if (__fd < 0) {
    _Var1 = getpid();
    uVar4 = 0xffffffff;
    slogf(0x2777,2,DAT_00020524 + 0x204c2,_Var1,__file);
  }
  else {
    param3 = android_gid_to_qnx(param_1);
    snprintf(acStack_41c,0x400,(char *)(DAT_0002052c + 0x204e0),param3,
             (char *)(DAT_00020528 + 0x204da));
    sVar2 = strlen(acStack_41c);
    uVar4 = authman_send(__fd,acStack_41c,sVar2 + 1,0,0);
    close(__fd);
  }
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== clrAppCapabilities @ 00020530 size=144 ==== */

void clrAppCapabilities(undefined4 param_1)

{
  int __fd;
  __pid_t _Var1;
  int param3;
  size_t sVar2;
  int *piVar3;
  char *__file;
  undefined4 uVar4;
  char acStack_41c [1024];
  int local_1c;
  
  piVar3 = *(int **)(DAT_000205c0 + 0x20540 + DAT_000205c4);
  __file = (char *)(DAT_000205c8 + 0x2054a);
  local_1c = *piVar3;
  __fd = open(__file,1);
  if (__fd < 0) {
    _Var1 = getpid();
    uVar4 = 0xffffffff;
    slogf(0x2777,2,DAT_000205cc + 0x20572,_Var1,__file);
  }
  else {
    param3 = android_gid_to_qnx(param_1);
    snprintf(acStack_41c,0x400,(char *)(DAT_000205d0 + 0x2058a),param3);
    sVar2 = strlen(acStack_41c);
    uVar4 = authman_send(__fd,acStack_41c,sVar2 + 1,0,0);
    close(__fd);
  }
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== setUserCapabilities @ 000205d4 size=200 ==== */

void setUserCapabilities(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4
                        )

{
  int __fd;
  __pid_t _Var1;
  size_t sVar2;
  undefined4 uVar3;
  int *piVar4;
  char *pcVar5;
  char acStack_424 [1024];
  int local_24;
  
  piVar4 = *(int **)(DAT_0002069c + 0x205f8 + DAT_000206a0);
  pcVar5 = (char *)(DAT_000206a4 + 0x205fc);
  local_24 = *piVar4;
  __fd = open(pcVar5,1);
  if (__fd < 0) {
    _Var1 = getpid();
    uVar3 = 0xffffffff;
    slogf(0x2777,2,DAT_000206a8 + 0x20630,_Var1,pcVar5);
  }
  else {
    pcVar5 = (char *)FUN_0001fe98(0,param_1,param_2,param_3,param_4);
    if (pcVar5 == (char *)0x0) {
      uVar3 = 0xffffffff;
    }
    else {
      snprintf(acStack_424,0x400,(char *)(DAT_000206ac + 0x2065a),pcVar5);
      free(pcVar5);
      sVar2 = strlen(acStack_424);
      uVar3 = authman_send(__fd,acStack_424,sVar2 + 1,0,0);
    }
    close(__fd);
  }
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}


/* ==== dynamicUserCapabilities @ 000206b0 size=154 ==== */

void dynamicUserCapabilities(char *param_1,char *param_2,char *param_3)

{
  int __fd;
  __pid_t _Var1;
  size_t sVar2;
  int *piVar3;
  undefined4 uVar4;
  char *__file;
  char acStack_424 [1024];
  int local_24;
  
  piVar3 = *(int **)(DAT_0002074c + 0x206c2 + DAT_00020750);
  __file = (char *)(DAT_00020754 + 0x206d2);
  local_24 = *piVar3;
  __fd = open(__file,1);
  if (__fd < 0) {
    _Var1 = getpid();
    uVar4 = 0xffffffff;
    slogf(0x2777,2,DAT_00020758 + 0x206fc,_Var1,__file);
  }
  else {
    snprintf(acStack_424,0x400,(char *)(DAT_0002075c + 0x20712),param_1,param_2,param_3);
    sVar2 = strlen(acStack_424);
    uVar4 = authman_send(__fd,acStack_424,sVar2 + 1,0,0);
    close(__fd);
  }
  if (local_24 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== renameUserCapabilities @ 00020760 size=144 ==== */

void renameUserCapabilities(char *param_1,char *param_2)

{
  int __fd;
  __pid_t _Var1;
  size_t sVar2;
  int *piVar3;
  undefined4 uVar4;
  char *__file;
  char acStack_41c [1024];
  int local_1c;
  
  piVar3 = *(int **)(DAT_000207f0 + 0x2076e + DAT_000207f4);
  __file = (char *)(DAT_000207f8 + 0x2077c);
  local_1c = *piVar3;
  __fd = open(__file,1);
  if (__fd < 0) {
    _Var1 = getpid();
    uVar4 = 0xffffffff;
    slogf(0x2777,2,DAT_000207fc + 0x207a4,_Var1,__file);
  }
  else {
    snprintf(acStack_41c,0x400,(char *)(DAT_00020800 + 0x207ba),param_1,param_2);
    sVar2 = strlen(acStack_41c);
    uVar4 = authman_send(__fd,acStack_41c,sVar2 + 1,0,0);
    close(__fd);
  }
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== retainBinderSystemCapabilities @ 00020804 size=70 ==== */

int retainBinderSystemCapabilities(void)

{
  __pid_t _Var1;
  int __errnum;
  char *pcVar2;
  
  _Var1 = getpid();
  __errnum = procmgr_ability(_Var1,DAT_00020850,DAT_00020854,DAT_00020858,DAT_0002084c);
  if (__errnum != 0) {
    _Var1 = getpid();
    pcVar2 = strerror(__errnum);
    slogf(0x2777,2,DAT_00020860 + 0x20840,_Var1,DAT_0002085c + 0x2083a,pcVar2,__errnum);
  }
  return __errnum;
}


/* ==== retainEpolldSystemCapabilities @ 00020864 size=66 ==== */

int retainEpolldSystemCapabilities(void)

{
  __pid_t _Var1;
  int __errnum;
  char *pcVar2;
  
  _Var1 = getpid();
  __errnum = procmgr_ability(_Var1,DAT_000208a8,DAT_000208ac);
  if (__errnum != 0) {
    _Var1 = getpid();
    pcVar2 = strerror(__errnum);
    slogf(0x2777,2,DAT_000208b4 + 0x2089a,_Var1,(int)&DAT_000208b4 + DAT_000208b0,pcVar2,__errnum);
  }
  return __errnum;
}


/* ==== retainAndroidResmgrSystemCapabilities @ 000208b8 size=108 ==== */

int retainAndroidResmgrSystemCapabilities(void)

{
  __pid_t _Var1;
  int __errnum;
  char *pcVar2;
  
  _Var1 = getpid();
  __errnum = procmgr_ability(_Var1,DAT_00020928,DAT_0002092c,DAT_00020934,DAT_00020924,
                             DAT_00020924 + 0x23,DAT_00020924 + 0x27,DAT_00020924 + 0x2c,
                             DAT_00020924 + 0x12,DAT_00020924 + 0x13,DAT_00020924 + 0x14,
                             DAT_00020924 + 0x32,DAT_00020924 + 0x2e,DAT_00020930);
  if (__errnum != 0) {
    _Var1 = getpid();
    pcVar2 = strerror(__errnum);
    slogf(0x2777,2,DAT_0002093c + 0x20918,_Var1,DAT_00020938 + 0x20952,pcVar2,__errnum);
  }
  return __errnum;
}


/* ==== retainLowMemoryKillerSystemCapabilities @ 00020940 size=84 ==== */

int retainLowMemoryKillerSystemCapabilities(void)

{
  __pid_t _Var1;
  int __errnum;
  char *pcVar2;
  
  _Var1 = getpid();
  __errnum = procmgr_ability(_Var1,DAT_00020998,DAT_0002099c,DAT_000209a4,DAT_00020994,
                             DAT_00020994 + -0x12,DAT_00020994 + 0xd,DAT_000209a0);
  if (__errnum != 0) {
    _Var1 = getpid();
    pcVar2 = strerror(__errnum);
    slogf(0x2777,2,DAT_000209ac + 0x20988,_Var1,DAT_000209a8 + 0x209ea,pcVar2,__errnum);
  }
  return __errnum;
}


/* ==== retainAdbdSystemCapabilities @ 000209b0 size=88 ==== */

int retainAdbdSystemCapabilities(void)

{
  __pid_t _Var1;
  int __errnum;
  char *pcVar2;
  
  _Var1 = getpid();
  __errnum = procmgr_ability(_Var1,DAT_00020a0c,DAT_00020a10,DAT_00020a1c,DAT_00020a08,DAT_00020a14,
                             DAT_00020a14 + 1,DAT_00020a14 + 0x24,DAT_00020a18);
  if (__errnum != 0) {
    _Var1 = getpid();
    pcVar2 = strerror(__errnum);
    slogf(0x2777,2,DAT_00020a24 + 0x209fc,_Var1,DAT_00020a20 + 0x20a86,pcVar2,__errnum);
  }
  return __errnum;
}


/* ==== retainDexoptSystemCapabilities @ 00020a28 size=80 ==== */

int retainDexoptSystemCapabilities(void)

{
  __pid_t _Var1;
  int __errnum;
  char *pcVar2;
  
  _Var1 = getpid();
  __errnum = procmgr_ability(_Var1,DAT_00020a7c,DAT_00020a80,DAT_00020a88,DAT_00020a78,
                             DAT_00020a78 + 0x1e,DAT_00020a84);
  if (__errnum != 0) {
    _Var1 = getpid();
    pcVar2 = strerror(__errnum);
    slogf(0x2777,2,DAT_00020a90 + 0x20a6c,_Var1,DAT_00020a8c + 0x20b16,pcVar2,__errnum);
  }
  return __errnum;
}


/* ==== retainBootAnimSystemCapabilities @ 00020a94 size=76 ==== */

int retainBootAnimSystemCapabilities(void)

{
  __pid_t _Var1;
  int __errnum;
  char *pcVar2;
  
  _Var1 = getpid();
  __errnum = procmgr_ability(_Var1,DAT_00020aec,DAT_00020ae8,DAT_00020af0,DAT_00020ae0,DAT_00020ae4)
  ;
  if (__errnum != 0) {
    _Var1 = getpid();
    pcVar2 = strerror(__errnum);
    slogf(0x2777,2,DAT_00020af8 + 0x20ad4,_Var1,DAT_00020af4 + 0x20b9e,pcVar2,__errnum);
  }
  return __errnum;
}


/* ==== retainMediaServerSystemCapabilities @ 00020afc size=474 ==== */

int retainMediaServerSystemCapabilities(void)

{
  __pid_t _Var1;
  int iVar2;
  char *pcVar3;
  
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00020cd8,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00020d04 + 0x20b34,_Var1,DAT_00020d00 + 0x20c26,pcVar3,iVar2);
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00020cdc,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00020d0c + 0x20b6e,_Var1,DAT_00020d08 + 0x20c60,pcVar3,iVar2);
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00020ce0,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00020d14 + 0x20ba8,_Var1,DAT_00020d10 + 0x20c9a,pcVar3,iVar2);
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00020ce4,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00020d1c + 0x20be2,_Var1,DAT_00020d18 + 0x20cd4,pcVar3,iVar2);
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00020ce8,DAT_00020cec,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00020d24 + 0x20c1e,_Var1,(int)&DAT_00020d10 + DAT_00020d20,pcVar3,iVar2);
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00020cf0,DAT_00020cf4,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00020d2c + 0x20c5a,_Var1,DAT_00020d28 + 0x20d4c,pcVar3,iVar2);
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00020cf8,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00020d34 + 0x20c94,_Var1,DAT_00020d30 + 0x20d86,pcVar3,iVar2);
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00020cfc);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00020d3c + 0x20cca,_Var1,DAT_00020d38 + 0x20dbc,pcVar3,iVar2);
  }
  return iVar2;
}


/* ==== retainDrmServerSystemCapabilities @ 00020d40 size=68 ==== */

int retainDrmServerSystemCapabilities(void)

{
  __pid_t _Var1;
  int __errnum;
  char *pcVar2;
  
  _Var1 = getpid();
  __errnum = procmgr_ability(_Var1,DAT_00020d84,DAT_00020d88);
  if (__errnum != 0) {
    _Var1 = getpid();
    pcVar2 = strerror(__errnum);
    slogf(0x2777,2,DAT_00020d90 + 0x20d78,_Var1,DAT_00020d8c + 0x20e90,pcVar2,__errnum);
  }
  return __errnum;
}


/* ==== retainKeystoreSystemCapabilities @ 00020d94 size=78 ==== */

int retainKeystoreSystemCapabilities(void)

{
  __pid_t _Var1;
  int __errnum;
  char *pcVar2;
  
  _Var1 = getpid();
  __errnum = procmgr_ability(_Var1,DAT_00020dec,DAT_00020df0,DAT_00020df4,DAT_00020de8,DAT_00020de4)
  ;
  if (__errnum != 0) {
    _Var1 = getpid();
    pcVar2 = strerror(__errnum);
    slogf(0x2777,2,DAT_00020dfc + 0x20dd6,_Var1,DAT_00020df8 + 0x20f16,pcVar2,__errnum);
  }
  return __errnum;
}


/* ==== retainRildSystemCapabilities @ 00020e00 size=70 ==== */

int retainRildSystemCapabilities(void)

{
  __pid_t _Var1;
  int __errnum;
  char *pcVar2;
  
  _Var1 = getpid();
  __errnum = procmgr_ability(_Var1,DAT_00020e48,DAT_00020e4c,DAT_00020e50);
  if (__errnum != 0) {
    _Var1 = getpid();
    pcVar2 = strerror(__errnum);
    slogf(0x2777,2,DAT_00020e58 + 0x20e3a,_Var1,DAT_00020e54 + 0x20fa2,pcVar2,__errnum);
  }
  return __errnum;
}


/* ==== retainInitSystemCapabilities @ 00020e5c size=132 ==== */

int retainInitSystemCapabilities(void)

{
  __pid_t _Var1;
  int iVar2;
  char *pcVar3;
  
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00020ee0,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00020ef0 + 0x20e96,_Var1,DAT_00020eec + 0x2101e,pcVar3,iVar2);
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00020ee4,DAT_00020ee8,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00020ef8 + 0x20ed4,_Var1,DAT_00020ef4 + 0x2105c,pcVar3,iVar2);
  }
  return iVar2;
}


/* ==== dropWriteAndExecSystemCapabilities @ 00020efc size=70 ==== */

int dropWriteAndExecSystemCapabilities(void)

{
  __pid_t _Var1;
  int __errnum;
  char *pcVar2;
  
  _Var1 = getpid();
  __errnum = procmgr_ability(_Var1,DAT_00020f44,0xffff);
  if (__errnum != 0) {
    _Var1 = getpid();
    pcVar2 = strerror(__errnum);
    slogf(0x2777,2,DAT_00020f4c + 0x20f36,_Var1,DAT_00020f48 + 0x210de,pcVar2,__errnum);
  }
  return __errnum;
}


/* ==== retainSystemProcessSystemCapabilities @ 00020f50 size=208 ==== */

int retainSystemProcessSystemCapabilities(void)

{
  __pid_t _Var1;
  int iVar2;
  char *pcVar3;
  
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00021020,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_0002103c + 0x20f8a,_Var1,DAT_00021038 + 0x2115a,pcVar3,iVar2);
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00021028,DAT_0002102c,DAT_00021030,DAT_00021024,
                          DAT_00021024 + -4,DAT_00021024 + -1,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00021044 + 0x20fd8,_Var1,DAT_00021040 + 0x211a8,pcVar3,iVar2);
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00021034,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_0002104c + 0x21014,_Var1,DAT_00021048 + 0x211e4,pcVar3,iVar2);
  }
  return iVar2;
}


/* ==== retainSystemServerSystemCapabilities @ 00021050 size=256 ==== */

int retainSystemServerSystemCapabilities
              (undefined4 param_1,char *param_2,int param_3,undefined4 param_4)

{
  __pid_t _Var1;
  int iVar2;
  char *pcVar3;
  
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00021150,DAT_00021154,DAT_00021158,0xffff,param_2,param_3,
                          param_4);
  if (iVar2 != 0) {
    _Var1 = getpid();
    param_2 = strerror(iVar2);
    slogf(0x2777,2,DAT_00021174 + 0x2108e,_Var1,DAT_00021170 + 0x21286,param_2,iVar2);
    param_3 = iVar2;
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_0002115c,DAT_00021160,DAT_00021164,0xffff,param_2,param_3,
                          param_4);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_0002117c + 0x210cc,_Var1,DAT_00021178 + 0x212c4,pcVar3,iVar2);
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00021168,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00021184 + 0x21108,_Var1,DAT_00021180 + 0x21300,pcVar3,iVar2);
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_0002116c,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_0002118c + 0x21144,_Var1,DAT_00021188 + 0x2133c,pcVar3,iVar2);
  }
  return iVar2;
}


/* ==== retainJavaProcessSystemCapabilities @ 00021190 size=146 ==== */

int retainJavaProcessSystemCapabilities(void)

{
  __pid_t _Var1;
  int iVar2;
  char *pcVar3;
  
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_00021224,0xffff);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00021240 + 0x211ca,_Var1,DAT_0002123c + 0x213ea,pcVar3,iVar2);
  }
  _Var1 = getpid();
  iVar2 = procmgr_ability(_Var1,DAT_0002122c,DAT_00021230,DAT_00021238,DAT_00021228,
                          DAT_00021228 + -9,DAT_00021228 + -0xf,DAT_00021234);
  if (iVar2 != 0) {
    _Var1 = getpid();
    pcVar3 = strerror(iVar2);
    slogf(0x2777,2,DAT_00021248 + 0x21216,_Var1,DAT_00021244 + 0x21436,pcVar3,iVar2);
  }
  return iVar2;
}


/* ==== retainMinimalSystemCapabilities @ 0002124c size=66 ==== */

int retainMinimalSystemCapabilities(void)

{
  __pid_t _Var1;
  int __errnum;
  char *pcVar2;
  
  _Var1 = getpid();
  __errnum = procmgr_ability(_Var1,DAT_00021290);
  if (__errnum != 0) {
    _Var1 = getpid();
    pcVar2 = strerror(__errnum);
    slogf(0x2777,2,DAT_00021298 + 0x21282,_Var1,DAT_00021294 + 0x214ca,pcVar2,__errnum);
  }
  return __errnum;
}


/* ==== dropSetUidGid @ 0002129c size=72 ==== */

int dropSetUidGid(void)

{
  __pid_t _Var1;
  int __errnum;
  char *pcVar2;
  
  _Var1 = getpid();
  __errnum = procmgr_ability(_Var1,DAT_000212e4,DAT_000212e8,0xffff);
  if (__errnum != 0) {
    _Var1 = getpid();
    pcVar2 = strerror(__errnum);
    slogf(0x2777,2,DAT_000212f0 + 0x212d8,_Var1,DAT_000212ec + 0x21540,pcVar2,__errnum);
  }
  return __errnum;
}


/* ==== FUN_000212f8 @ 000212f8 size=698 ==== */

void FUN_000212f8(undefined4 param_1,undefined4 param_2,undefined4 *param_3,int param_4,
                 char *param_5,undefined4 param_6,undefined4 param_7)

{
  int iVar1;
  size_t __n;
  void *__buf;
  ssize_t sVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int *piVar6;
  undefined1 auStack_8a4 [28];
  int local_888;
  char local_881;
  undefined1 auStack_880 [980];
  undefined1 auStack_4ac [1024];
  char acStack_ac [128];
  int local_2c;
  
  piVar6 = *(int **)(DAT_000215b4 + 0x21310 + DAT_000215b8);
  local_2c = *piVar6;
  uVar5 = 0;
  if (param_4 == 0) goto LAB_00021598;
  pps_encoder_initialize(auStack_8a4,0);
  pps_encoder_add_string(auStack_8a4,DAT_000215bc + 0x21346,DAT_000215c0 + 0x21348);
  iVar1 = *(int *)(DAT_000215c4 + 0x21352);
  *(int *)(DAT_000215c4 + 0x21352) = iVar1 + 1;
  itoa(iVar1,auStack_4ac,10);
  pps_encoder_add_string(auStack_8a4,DAT_000215c8 + 0x21366,auStack_4ac);
  pps_encoder_start_object(auStack_8a4,DAT_000215cc + 0x21370);
  pps_encoder_add_string(auStack_8a4,DAT_000215d0 + 0x2137c,DAT_000215d4 + 0x2137e);
  pps_encoder_start_object(auStack_8a4,DAT_000215d8 + 0x21388);
  pps_encoder_add_string(auStack_8a4,DAT_000215dc + 0x21394,param_1);
  pps_encoder_add_string(auStack_8a4,DAT_000215e0 + 0x213a0,param_1);
  pps_encoder_add_string(auStack_8a4,DAT_000215e4 + 0x213ac,param_2);
  iVar1 = 0;
  snprintf(acStack_ac,0x80,param_5,param_1);
  pps_encoder_add_string(auStack_8a4,DAT_000215e8 + 0x213ce,acStack_ac);
  pps_encoder_add_string(auStack_8a4,DAT_000215ec + 0x213da,DAT_000215f0 + 0x213dc);
  pps_encoder_add_bool(auStack_8a4,DAT_000215f4 + 0x213e8,1);
  pps_encoder_start_array(auStack_8a4,DAT_000215f8 + 0x213f2);
  do {
    iVar1 = iVar1 + 1;
    pps_encoder_add_string(auStack_8a4,0,*param_3);
    iVar3 = DAT_000215fc;
    param_3 = param_3 + 1;
  } while (iVar1 != param_4);
  pps_encoder_end_array(auStack_8a4);
  iVar1 = DAT_00021604;
  pps_encoder_start_array(auStack_8a4,DAT_00021600 + 0x2141a);
  pps_encoder_start_object(auStack_8a4,0);
  pps_encoder_add_string(auStack_8a4,iVar3 + 0x21418,param_7);
  pps_encoder_add_bool(auStack_8a4,iVar1 + 0x21428,1);
  pps_encoder_end_object(auStack_8a4);
  pps_encoder_start_object(auStack_8a4,0);
  pps_encoder_add_string(auStack_8a4,iVar3 + 0x21418,param_6);
  pps_encoder_add_bool(auStack_8a4,iVar1 + 0x21428,1);
  pps_encoder_end_object(auStack_8a4);
  pps_encoder_end_array(auStack_8a4);
  pps_encoder_end_object(auStack_8a4);
  iVar1 = pps_encoder_end_object(auStack_8a4);
  if (iVar1 == 0) {
    __n = pps_encoder_length(auStack_8a4);
    __buf = (void *)pps_encoder_buffer(auStack_8a4);
    if (__buf == (void *)0x0 || (int)__n < 1) goto LAB_0002149a;
    iVar1 = open((char *)(DAT_00021608 + 0x214aa),2);
    if (iVar1 == -1) {
      pps_encoder_cleanup(auStack_8a4);
      uVar5 = 0xffffffff;
      goto LAB_00021598;
    }
    sVar2 = write(iVar1,__buf,__n);
    if (sVar2 == -1) {
      pps_encoder_cleanup(auStack_8a4);
      close(iVar1);
      uVar5 = 0xffffffff;
      goto LAB_00021598;
    }
    pps_encoder_cleanup(auStack_8a4);
    sVar2 = read(iVar1,auStack_4ac,0x3ff);
    if ((sVar2 < 1) || (0x3ff < sVar2)) {
      close(iVar1);
    }
    else {
      close(iVar1);
      auStack_4ac[sVar2] = 0;
      iVar1 = pps_decoder_initialize(auStack_880,auStack_4ac);
      if (iVar1 == 0) {
        iVar3 = pps_decoder_push(auStack_880,0);
        iVar1 = 0;
        if (iVar3 == 0) {
          iVar1 = pps_decoder_push(auStack_880,DAT_0002160c + 0x2152c);
          if ((iVar1 == 0) &&
             (iVar1 = pps_decoder_push(auStack_880,DAT_00021610 + 0x21538), iVar1 == 0)) {
            local_888 = iVar1;
            pps_decoder_get_int(auStack_880,DAT_00021614 + 0x2154a,&local_888);
            iVar1 = 0;
            if ((local_888 == 1) &&
               (iVar3 = pps_decoder_push(auStack_880,DAT_00021618 + 0x2155a), iVar3 == 0)) {
              iVar1 = 0;
              iVar3 = 0;
              do {
                iVar4 = pps_decoder_get_bool(auStack_880,0,&local_881);
                if (iVar4 != 0) break;
                if (local_881 != '\0') {
                  iVar1 = iVar1 + 1;
                }
                iVar3 = iVar3 + 1;
              } while (iVar3 != param_4);
            }
          }
          else {
            iVar1 = 0;
          }
        }
        pps_decoder_cleanup(auStack_880);
        if (iVar1 == param_4) {
          uVar5 = 0;
        }
        else {
          uVar5 = 0xffffffff;
        }
        goto LAB_00021598;
      }
    }
  }
  else {
LAB_0002149a:
    pps_encoder_cleanup(auStack_8a4);
  }
  uVar5 = 0xffffffff;
LAB_00021598:
  if (local_2c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar5);
  }
  return;
}


/* ==== setPermissions @ 0002161c size=236 ==== */

int setPermissions(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,int param_5,
                  int param_6,undefined4 param_7,undefined4 param_8,undefined4 param_9,char param_10
                  )

{
  undefined4 *__ptr;
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  int iVar8;
  uint uVar9;
  
  uVar9 = 0;
  iVar4 = 0;
  iVar8 = DAT_00021708 + 0x21640;
  __ptr = malloc(param_6 << 2);
  for (iVar6 = 0; iVar6 < param_6; iVar6 = iVar6 + 1) {
    iVar5 = 0;
    do {
      iVar1 = strcmp(*(char **)(param_5 + iVar6 * 4),*(char **)(iVar5 + iVar8));
      if (iVar1 == 0) {
        uVar3 = *(uint *)(iVar8 + iVar5 + 4);
        uVar2 = 1 << (uVar3 & 0xff);
        if ((uVar2 & uVar9) == 0) {
          uVar9 = uVar9 | uVar2;
          __ptr[iVar4] = *(undefined4 *)(iVar8 + uVar3 * 4 + 0x50);
          iVar4 = iVar4 + 1;
        }
      }
      iVar5 = iVar5 + 8;
    } while (iVar5 != 0x50);
  }
  if (iVar4 == 0) {
    free(__ptr);
    iVar6 = 0;
  }
  else {
    if ((param_10 == '\0') ||
       (iVar6 = FUN_000212f8(param_3,param_4,__ptr,iVar4,param_7,param_8,param_9), iVar6 == 0)) {
      if (param_1 != 0) {
        renameUserCapabilities(param_1,param_2);
      }
      iVar6 = 0;
      iVar8 = DAT_0002170c + 0x216e6;
      puVar7 = __ptr;
      do {
        iVar6 = iVar6 + 1;
        dynamicUserCapabilities(param_2,*puVar7,iVar8);
        puVar7 = puVar7 + 1;
      } while (iVar6 < iVar4);
      iVar6 = 0;
    }
    free(__ptr);
  }
  return iVar6;
}


/* ==== androidPlayerShuttingDown @ 00021710 size=116 ==== */

void androidPlayerShuttingDown(void)

{
  int iVar1;
  ssize_t sVar2;
  char *pcVar3;
  uint uVar4;
  int *piVar5;
  char acStack_404 [1000];
  int local_1c;
  
  piVar5 = *(int **)(DAT_00021784 + 0x21720 + DAT_00021788);
  local_1c = *piVar5;
  iVar1 = open((char *)(DAT_0002178c + 0x21726),0);
  if (-1 < iVar1) {
    sVar2 = read(iVar1,acStack_404,999);
    close(iVar1);
    if (-1 < sVar2) {
      acStack_404[sVar2] = '\0';
      pcVar3 = strstr(acStack_404,(char *)(DAT_00021790 + 0x21756));
      if (pcVar3 != (char *)0x0) {
        uVar4 = strncmp(pcVar3 + 10,(char *)(DAT_00021794 + 0x21764),7);
        iVar1 = 1 - uVar4;
        if (1 < uVar4) {
          iVar1 = 0;
        }
        goto LAB_00021772;
      }
    }
  }
  iVar1 = 1;
LAB_00021772:
  if (local_1c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== sendQuipEvent @ 00021798 size=128 ==== */

void sendQuipEvent(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int local_38 [4];
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_18 [2];
  int local_14;
  
  piVar1 = *(int **)(DAT_00021818 + 0x217a4 + DAT_0002181c);
  local_14 = *piVar1;
  local_38[0] = DAT_00021820 + 0x217ba;
  local_38[1] = 0x19;
  local_38[2] = param_2;
  memset(&local_28,0,0x10);
  local_28 = 0x1025;
  local_26 = 0x1002;
  local_24 = 0x1010;
  local_20 = 0x1007;
  local_1e = 0x100d;
  local_18[0] = 0;
  local_1c = 0x1008;
  local_22 = 1;
  forensics_logworthy_async(1,param_1,local_38,local_18,&local_28,0);
  if (local_14 != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== __fix_fpscr @ 00021824 size=14 ==== */

void __fix_fpscr(void)

{
  return;
}


/* ==== aps_move_app @ 00021890 size=14 ==== */

void aps_move_app(undefined4 param_1,undefined2 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined2 auStack_2c [2];
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  int iStack_1c;
  
  piVar4 = *(int **)(DAT_00021888 + 0x2184a + DAT_0002188c);
  iStack_1c = *piVar4;
  memset(auStack_2c,0,0x10);
  uStack_28 = 0xffffffff;
  uStack_24 = 0xfffffffe;
  auStack_2c[0] = param_2;
  uStack_20 = param_1;
  iVar1 = SchedCtl(0xcd,auStack_2c,0x10);
  uVar3 = 0;
  if (iVar1 != 0) {
    puVar2 = (undefined4 *)__get_errno_ptr();
    uVar3 = *puVar2;
  }
  if (iStack_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}


/* ==== aps_move_pid @ 0002189e size=96 ==== */

void aps_move_pid(undefined4 param_1,undefined2 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined2 local_2c [2];
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_1c;
  
  piVar4 = *(int **)(DAT_00021888 + 0x2184a + DAT_0002188c);
  local_1c = *piVar4;
  memset(local_2c,0,0x10);
  local_24 = 0xfffffffe;
  local_20 = 0;
  local_2c[0] = param_2;
  local_28 = param_1;
  iVar1 = SchedCtl(0xcd,local_2c,0x10);
  uVar3 = 0;
  if (iVar1 != 0) {
    puVar2 = (undefined4 *)__get_errno_ptr();
    uVar3 = *puVar2;
  }
  if (local_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}


/* ==== aps_move_tid @ 000218ac size=6 ==== */

void aps_move_tid(undefined4 param_1,undefined4 param_2,undefined2 param_3)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined2 auStack_2c [2];
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  int iStack_1c;
  
  piVar4 = *(int **)(DAT_00021888 + 0x2184a + DAT_0002188c);
  iStack_1c = *piVar4;
  memset(auStack_2c,0,0x10);
  uStack_20 = 0;
  auStack_2c[0] = param_3;
  uStack_28 = param_2;
  uStack_24 = param_1;
  iVar1 = SchedCtl(0xcd,auStack_2c,0x10);
  uVar3 = 0;
  if (iVar1 != 0) {
    puVar2 = (undefined4 *)__get_errno_ptr();
    uVar3 = *puVar2;
  }
  if (iStack_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}


/* ==== aps_stop @ 000218b2 size=28 ==== */

undefined4 aps_stop(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  
  uVar1 = 1;
  if (param_2 == 0) {
    uVar1 = 2;
  }
  iVar2 = SchedCtl(uVar1,param_1,4,param_1,param_4);
  uVar1 = 0;
  if (iVar2 != 0) {
    puVar3 = (undefined4 *)__get_errno_ptr();
    uVar1 = *puVar3;
  }
  return uVar1;
}


/* ==== aps_min @ 000218ce size=68 ==== */

void aps_min(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 local_20;
  undefined4 uStack_1c;
  undefined4 local_18;
  int local_14;
  
  piVar4 = *(int **)(DAT_00021914 + 0x218e0 + DAT_00021918);
  local_14 = *piVar4;
  local_20 = param_1;
  uStack_1c = param_2;
  local_18 = param_3;
  memset(&local_20,0,0xc);
  local_20 = CONCAT22(local_20._2_2_,(short)param_2);
  local_18 = param_1;
  iVar1 = SchedCtl(0xd7,&local_20,0xc);
  uVar3 = 0;
  if (iVar1 != 0) {
    puVar2 = (undefined4 *)__get_errno_ptr();
    uVar3 = *puVar2;
  }
  if (local_14 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}


/* ==== cacheflush @ 0002191c size=14 ==== */

undefined4 cacheflush(void *param_1,int param_2)

{
  msync(param_1,param_2 - (int)param_1,DAT_0002192c);
  return 0;
}


/* ==== __aeabi_lasr @ 00021930 size=28 ==== */

undefined8 __aeabi_lasr(uint param_1,int param_2,uint param_3)

{
  uint uVar1;
  
  if ((int)(param_3 - 0x20) < 0) {
    uVar1 = param_1 >> (param_3 & 0xff) | param_2 << (0x20 - param_3 & 0xff);
  }
  else {
    uVar1 = param_2 >> (param_3 - 0x20 & 0xff);
  }
  return CONCAT44(param_2 >> (param_3 & 0xff),uVar1);
}


/* ==== _fini @ 0002194c size=8 ==== */

void _fini(void)

{
  return;
}


