/* decompiled from gralloc.Adreno.so */
/* ==== _init @ 00011174 size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== entry @ 00011444 size=56 ==== */

void processEntry entry(void)

{
  int iVar1;
  
  iVar1 = DAT_00011480 + 0x11452;
  if (*(char *)(DAT_0001147c + 0x11450) == '\0') {
    if (*(int *)(iVar1 + DAT_00011484) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_00011488 + 0x11460));
    }
    if (*(int *)(iVar1 + DAT_0001148c) != 0) {
      __deregister_frame_info(DAT_00011490 + 0x11470);
    }
    *(undefined1 *)(DAT_00011494 + 0x1147a) = 1;
  }
  return;
}


/* ==== _INIT_0 @ 00011498 size=44 ==== */

void _INIT_0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_000114c4 + 0x114a4;
  iVar1 = *(int *)(iVar3 + DAT_000114c8);
  if (iVar1 != 0) {
    __register_frame_info(DAT_000114cc + 0x114ae,DAT_000114d0 + 0x114b0,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_000114d4 + 0x114b8) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_000114d8), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== FUN_000114ec @ 000114ec size=20 ==== */

undefined4 FUN_000114ec(void *param_1)

{
  gralloc_garbage_collect();
  if (param_1 != (void *)0x0) {
    free(param_1);
  }
  return 0;
}


/* ==== FUN_00011500 @ 00011500 size=166 ==== */

void FUN_00011500(undefined4 param_1,char *param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 *__s;
  int *piVar2;
  int local_2c;
  int local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_1c;
  
  piVar2 = *(int **)(DAT_000115ac + 0x11510 + DAT_000115b0);
  local_1c = *piVar2;
  iVar1 = strcmp(param_2,(char *)(DAT_000115b4 + 0x1151c));
  if (iVar1 == 0) {
    __s = malloc(0x68);
    memset(__s,0,0x68);
    *__s = DAT_000115a8;
    __s[1] = 0;
    __s[2] = param_1;
    __s[0xf] = DAT_000115b8 + 0x11544;
    __s[0x10] = DAT_000115bc + 0x1154a;
    __s[0x11] = DAT_000115c0 + 0x11550;
    __s[0x13] = DAT_000115c4 + 0x11556;
    __s[0x14] = DAT_000115c8 + 0x1155c;
    *param_3 = __s;
    iVar1 = 0;
  }
  else {
    iVar1 = load_pmem_wrap_client();
    if (iVar1 == 0) {
      memset(&local_2c,0,0x10);
      local_2c = DAT_000115cc + 0x1157c;
      local_28 = DAT_000115d0 + 0x11582;
      local_24 = 6;
      local_20 = 3;
      iVar1 = fb_device_open(param_1,param_2,param_3,&local_2c);
    }
  }
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== FUN_000115d4 @ 000115d4 size=1262 ==== */

void FUN_000115d4(int param_1,uint param_2,uint param_3,int param_4,uint param_5,void *param_6,
                 int param_7,uint param_8,undefined4 *param_9,uint *param_10)

{
  private_handle_t *ppVar1;
  __pid_t _Var2;
  int *piVar3;
  void *__addr;
  char *pcVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  pthread_mutex_t *__mutex;
  int iVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  undefined4 uVar14;
  uint uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  uint local_110 [2];
  gralloc_screen_buffer agStack_108 [16];
  int local_f8;
  int local_e8;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d0;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  int local_b0;
  uint local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  int local_a0;
  undefined4 local_98;
  char acStack_90 [100];
  int local_2c;
  
  piVar5 = *(int **)(DAT_000118dc + 0x11600 + DAT_000118d8);
  local_2c = *piVar5;
  uVar8 = 1 - (int)param_9;
  if ((undefined4 *)0x1 < param_9) {
    uVar8 = 0;
  }
  if (param_10 == (uint *)0x0) {
    uVar8 = uVar8 | 1;
  }
  if (uVar8 == 0) {
    gralloc_garbage_collect();
    uVar15 = param_2 + 0x1f & 0xffffffe0;
    uVar8 = param_3 + 0x1f & 0xffffffe0;
    if (param_4 == 0x10) {
LAB_0001171c:
      if ((int)(param_2 << 0x1f) < 0) {
        iVar11 = DAT_000118e8 + 0x1172a;
        iVar7 = DAT_000118ec + 0x1172c;
LAB_0001172a:
        __android_log_print(6,iVar11,iVar7);
        goto LAB_00011ae6;
      }
      uVar15 = param_2 + 0xf & 0xfffffff0;
      uVar8 = uVar15 * param_3 * 2 + 0xfff;
LAB_00011746:
      uVar8 = uVar8 & 0xfffff000;
    }
    else if (param_4 < 0x11) {
      if (param_4 == 4) {
LAB_00011694:
        iVar11 = uVar15 << 1;
      }
      else if (param_4 < 5) {
        if (param_4 < 1) {
LAB_00011766:
          __android_log_print(6,DAT_000118f0 + 0x11772,DAT_000118f4 + 0x11774,param_4);
          goto LAB_00011ae6;
        }
        if (param_4 < 3) goto LAB_00011684;
        iVar11 = uVar15 * 3;
      }
      else {
        if (param_4 != 5) {
          if (param_4 < 8) goto LAB_00011694;
          goto LAB_00011766;
        }
LAB_00011684:
        iVar11 = uVar15 << 2;
      }
      uVar8 = uVar8 * iVar11;
    }
    else {
      if (param_4 == 0x108) {
LAB_00011750:
        uVar15 = param_2 + 0x7f & 0xffffff80;
      }
      else {
        if (0x108 < param_4) {
          if (param_4 == 0x10b) goto LAB_0001171c;
          if (param_4 == DAT_000118cc) goto LAB_000116dc;
          if (param_4 != 0x10a) goto LAB_00011766;
          uVar8 = (((int)param_3 / 2 + 0x1fU & 0xffffffe0) *
                   ((int)param_2 / 2 + 0x1fU & 0xffffffe0) * 2 + 0xfff & 0xfffff000) +
                  (uVar15 * uVar8 + 0xfff & 0xfffff000);
          goto LAB_00011778;
        }
        if (param_4 == 0x21) goto LAB_00011750;
        if (param_4 != 0x102) {
          if (param_4 != 0x11) goto LAB_00011766;
LAB_000116dc:
          if ((param_4 != DAT_000118cc) || (-1 < (int)((param_3 | param_2) << 0x1f))) {
            uVar15 = param_2 + 0xf & 0xfffffff0;
            uVar8 = ((uVar15 >> 1) + 0xf & 0xfffffff0) * (param_3 & 0xfffffffe) +
                    param_3 * uVar15 + 0xfff;
            goto LAB_00011746;
          }
          iVar11 = DAT_000118e0 + 0x116f4;
          iVar7 = DAT_000118e4 + 0x116f6;
          goto LAB_0001172a;
        }
      }
      uVar8 = qc_get_frame_size_by_gralloc_format(param_4,param_2,param_3);
    }
LAB_00011778:
    if (0 < (int)uVar8) {
      uVar6 = param_5 & 0x1000;
      if (uVar6 == 0) {
        if ((param_5 & 0xf0000000) != 0) {
          local_110[0] = uVar6;
          memset(agStack_108,0,0x78);
          uVar8 = 1 - (int)param_6;
          if ((void *)0x1 < param_6) {
            uVar8 = 0;
          }
          if (param_8 == 0) {
            uVar8 = uVar8 | 1;
          }
          if (uVar8 != 0) goto LAB_00011ae6;
          iVar11 = gralloc_format_to_native(param_4,(int *)local_110);
          if ((param_5 & 0xf) == 0) {
            uVar8 = 0;
          }
          else {
            uVar8 = 2;
          }
          if ((param_5 & 0xf0) != 0) {
            uVar8 = uVar8 | 4;
          }
          if ((DAT_000118d0 & param_5) == 0) {
            uVar8 = 0xffffffd0;
            __android_log_print(6,DAT_00011900 + 0x118c4,DAT_00011904 + 0x118c6,0x30);
            goto LAB_00011aea;
          }
          uVar12 = uVar8 | 0x20;
          if ((DAT_000118d4 & param_5) != 0) {
            uVar12 = uVar8 | 0xa0;
          }
          if ((param_5 & 0x60000) != 0) {
            uVar12 = uVar12 | 0x100;
          }
          if ((int)(param_5 << 2) < 0) {
            uVar12 = uVar12 | 0x400;
          }
          local_98 = 1;
          uVar8 = gralloc_alloc_screen_buffer
                            (uVar12,iVar11,local_110[0],param_2,param_3,param_6,param_7,param_8,
                             agStack_108);
          if (uVar8 == 0) {
            *param_10 = local_ac;
            ppVar1 = operator_new(0x5c);
            private_handle_t::private_handle_t(ppVar1,local_b0,local_e8,0);
            if (ppVar1 != (private_handle_t *)0x0) {
              *(int *)(ppVar1 + 0x50) = param_4;
              *(uint *)(ppVar1 + 0x54) = param_2;
              *(undefined4 *)(ppVar1 + 0x1c) = local_a8;
              *(uint *)(ppVar1 + 0x58) = param_3;
              *(undefined4 *)(ppVar1 + 0x20) = local_d0;
              *(undefined4 *)(ppVar1 + 0x34) = local_c4;
              *(undefined4 *)(ppVar1 + 0x38) = local_c0;
              *(undefined4 *)(ppVar1 + 0x3c) = local_bc;
              *(int *)(ppVar1 + 0x40) = local_a0;
              *(undefined4 *)(ppVar1 + 0x44) = local_e0;
              *(undefined4 *)(ppVar1 + 0x48) = local_dc;
              uVar15 = *(uint *)(ppVar1 + 0x14);
              *(uint *)(ppVar1 + 0x14) = uVar15 | 0x1000;
              *(undefined4 *)(ppVar1 + 0x4c) = local_a4;
              if (-1 < local_f8 << 0x1e) {
                *(uint *)(ppVar1 + 0x14) = uVar15 | 0x1100;
              }
              *param_9 = ppVar1;
              uVar17 = *(undefined4 *)(ppVar1 + 0xc);
              uVar16 = *(undefined4 *)(ppVar1 + 0x20);
              uVar14 = *(undefined4 *)(ppVar1 + 0x4c);
              uVar15 = *param_10;
              _Var2 = getpid();
              __android_log_print(3,DAT_00011b00 + 0x119da,DAT_00011b04 + 0x119e4,ppVar1,uVar17,
                                  uVar16,local_e0,local_dc,local_e8,uVar14,local_d8,uVar15,_Var2);
              goto LAB_00011aea;
            }
            piVar3 = (int *)__get_errno_ptr();
            iVar11 = *piVar3;
            gralloc_free_screen_buffer(local_a0,CONCAT44(local_dc,local_e0));
            uVar8 = -iVar11;
            __android_log_print(6,DAT_00011b08 + 0x11a12,DAT_00011b0c + 0x11a14,uVar8);
            if (iVar11 == 0) goto LAB_00011aea;
          }
          goto LAB_00011abe;
        }
        __addr = (void *)pmem_malloc_ext_wrap(uVar8,3,0x10,0xc);
        if (__addr == (void *)0x0) {
          uVar8 = 0xfffffff4;
          pcVar4 = strerror(0xc);
          __android_log_print(3,DAT_00011b1c + 0x11ab8,DAT_00011b20 + 0x11aba,pcVar4);
          goto LAB_00011aea;
        }
        iVar11 = mlock(__addr,uVar8);
        if (iVar11 == -1) {
          piVar3 = (int *)__get_errno_ptr();
          pcVar4 = strerror(*piVar3);
          __android_log_print(6,DAT_00011b10 + 0x11a50,DAT_00011b14 + 0x11a54,__addr,uVar8,pcVar4);
        }
        iVar11 = pmem_get_fd_wrap(__addr);
        ppVar1 = operator_new(0x5c);
        private_handle_t::private_handle_t(ppVar1,iVar11,uVar8,0);
        iVar11 = DAT_00011b18;
        *(undefined4 *)(ppVar1 + 0x1c) = 0;
        *(void **)(ppVar1 + 0x20) = __addr;
        *(int *)(ppVar1 + 0x50) = param_4;
        *(uint *)(ppVar1 + 0x54) = param_2;
        *(uint *)(ppVar1 + 0x58) = param_3;
        *(undefined4 *)(ppVar1 + 0x24) = 0;
        *(undefined4 *)(ppVar1 + 0x2c) = 0;
        *param_9 = ppVar1;
        iVar11 = sprintf(acStack_90,(char *)(iVar11 + 0x11a86),*(int *)(ppVar1 + 0xc));
        write(*(int *)(ppVar1 + 0xc),acStack_90,iVar11 + 1);
      }
      else {
        __mutex = (pthread_mutex_t *)(*(int *)(param_1 + 8) + 0xbc);
        pthread_mutex_lock(__mutex);
        iVar11 = *(int *)(param_1 + 8);
        if ((*(int *)(iVar11 + 0xb4) != 0) ||
           (uVar8 = mapFrameBufferLocked(iVar11), -1 < (int)uVar8)) {
          uVar12 = *(uint *)(iVar11 + 0xb4);
          uVar13 = *(uint *)(iVar11 + 0xb8);
          iVar9 = *(int *)(iVar11 + 0x13c);
          iVar7 = *(int *)(iVar11 + 0x140);
          if (uVar13 < (1 << (uVar12 & 0xff)) - 1U) {
            ppVar1 = operator_new(0x5c);
            private_handle_t::private_handle_t(ppVar1,-1,iVar9 * iVar7,1);
            for (uVar8 = 0; uVar8 != uVar12; uVar8 = uVar8 + 1) {
              if ((uVar13 >> (uVar8 & 0xff) & 1) == 0) {
                *(uint *)(iVar11 + 0xb8) = 1 << (uVar8 & 0xff) | *(uint *)(iVar11 + 0xb8);
                *(undefined4 *)(ppVar1 + 0x20) = *(undefined4 *)(iVar11 + uVar8 * 4 + 0x15c);
                iVar7 = *(int *)(iVar11 + 0x148);
                iVar10 = *(int *)(iVar11 + 0x140);
                iVar9 = *(int *)(iVar11 + 0x144);
                iVar11 = *(int *)(iVar11 + 0x14c);
                *(undefined4 *)(ppVar1 + 0x2c) = 0;
                *(int *)(ppVar1 + 0x1c) = iVar10 * iVar7 + iVar11 * iVar9;
                break;
              }
            }
            *param_9 = ppVar1;
            uVar8 = 0;
          }
          else {
            uVar8 = 0xfffffff4;
            __android_log_print(6,DAT_000118f8 + 0x117da,DAT_000118fc + 0x117dc,uVar12,uVar13);
          }
        }
        pthread_mutex_unlock(__mutex);
LAB_00011abe:
        if ((int)uVar8 < 0) goto LAB_00011aea;
        if (uVar6 != 0) {
          uVar8 = __aeabi_idiv(*(undefined4 *)(*(int *)(param_1 + 8) + 0x140),
                               *(undefined4 *)(*(int *)(param_1 + 8) + 0x14c));
          *param_10 = uVar8;
          uVar8 = 0;
          goto LAB_00011aea;
        }
      }
      *param_10 = uVar15;
      uVar8 = uVar6;
      goto LAB_00011aea;
    }
  }
LAB_00011ae6:
  uVar8 = 0xffffffea;
LAB_00011aea:
  if (local_2c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar8);
  }
  return;
}


/* ==== FUN_00011b24 @ 00011b24 size=54 ==== */

void FUN_00011b24(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  __pid_t _Var1;
  
  _Var1 = getpid();
  FUN_000115d4(param_1,param_2,param_3,param_4,param_5,0,_Var1,1,param_6,param_7);
  return;
}


/* ==== FUN_00011b5a @ 00011b5a size=94 ==== */

undefined4 FUN_00011b5a(int param_1,native_handle *param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = private_handle_t::validate(param_2);
  if (iVar2 < 0) {
    return 0xffffffea;
  }
  iVar3 = 0;
  iVar2 = *(int *)(param_1 + 8);
  while( true ) {
    if (*(int *)(*(int *)(param_1 + 8) + 0xb4) <= iVar3) {
      __android_log_print(6,DAT_00011bb8 + 0x11ba6,DAT_00011bbc + 0x11ba8);
      return 0xffffffff;
    }
    if (*(int *)(iVar2 + 0x15c) == *(int *)(param_2 + 0x20)) break;
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 4;
  }
  uVar1 = (*(code *)PTR_fb_device_post_00014074)
                    (param_1,param_2,iVar3,*(uint *)(param_2 + 0x14) & 1 ^ 1);
  return uVar1;
}


/* ==== private_handle_t @ 00011ce8 size=72 ==== */

/* private_handle_t::private_handle_t(int, int, int) */

private_handle_t * __thiscall
private_handle_t::private_handle_t(private_handle_t *this,int param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  __pid_t _Var2;
  
  *(int *)(this + 0xc) = param_1;
  uVar1 = DAT_00011d30;
  *(int *)(this + 0x14) = param_3;
  *(int *)(this + 0x18) = param_2;
  *(undefined4 *)(this + 0x10) = uVar1;
  *(undefined4 *)(this + 0x1c) = 0;
  *(undefined4 *)(this + 0x20) = 0;
  *(undefined4 *)(this + 0x24) = 0;
  *(undefined4 *)(this + 0x28) = 0;
  *(undefined4 *)(this + 0x2c) = 0;
  _Var2 = getpid();
  *(undefined4 *)(this + 8) = 0x13;
  *(__pid_t *)(this + 0x30) = _Var2;
  *(undefined4 *)(this + 0x40) = 0;
  *(undefined4 *)(this + 0x44) = 0;
  *(undefined4 *)(this + 0x48) = 0;
  *(undefined4 *)(this + 0x4c) = 0;
  *(undefined4 *)(this + 0x50) = 0;
  *(undefined4 *)(this + 0x54) = 0;
  *(undefined4 *)(this + 0x58) = 0;
  *(undefined4 *)this = 0xc;
  *(undefined4 *)(this + 4) = 1;
  memset(this + 0x34,0,0xc);
  return this;
}


/* ==== validate @ 00011d34 size=56 ==== */

/* private_handle_t::validate(native_handle const*) */

undefined4 private_handle_t::validate(native_handle *param_1)

{
  if ((((param_1 == (native_handle *)0x0) || (*(int *)param_1 != 0xc)) ||
      (*(int *)(param_1 + 8) != 0x13)) ||
     ((*(int *)(param_1 + 4) != 1 || (*(int *)(param_1 + 0x10) != DAT_00011d6c)))) {
    __android_log_print(6,DAT_00011d70 + 0x11d5e,DAT_00011d74 + 0x11d60,param_1);
    return 0xffffffea;
  }
  return 0;
}


/* ==== FUN_00011d78 @ 00011d78 size=152 ==== */

int FUN_00011d78(int param_1,undefined4 *param_2)

{
  __pid_t _Var1;
  void *__addr;
  int *piVar2;
  char *pcVar3;
  int iVar4;
  size_t __len;
  int iVar5;
  bool bVar6;
  
  iVar4 = *(int *)(param_1 + 0x14);
  if (-1 < iVar4 << 0x1f) {
    bVar6 = -1 < iVar4 << 0x13;
    __len = *(size_t *)(param_1 + 0x18);
    if (bVar6) {
      iVar4 = *(int *)(param_1 + 0x1c);
    }
    iVar5 = *(int *)(param_1 + 0x30);
    if (bVar6) {
      __len = __len + iVar4;
    }
    _Var1 = getpid();
    if (iVar5 == _Var1) {
      if (-1 < (int)(*(uint *)(param_1 + 0x14) << 0x13)) {
        *(int *)(*(int *)(param_1 + 0x20) + *(int *)(param_1 + 0x1c)) =
             *(int *)(param_1 + 0x20) + *(int *)(param_1 + 0x1c);
      }
    }
    else {
      if ((*(uint *)(param_1 + 0x14) & 0x1000) == 0) {
        iVar4 = 0;
        iVar5 = 0;
      }
      else {
        iVar4 = *(int *)(param_1 + 0x1c);
        iVar5 = iVar4 >> 0x1f;
      }
      __addr = mmap64((void *)0x0,__len,0x300,1,*(int *)(param_1 + 0xc),CONCAT44(iVar5,iVar4));
      if (__addr == (void *)0xffffffff) {
        piVar2 = (int *)__get_errno_ptr();
        pcVar3 = strerror(*piVar2);
        __android_log_print(6,DAT_00011e10 + 0x11df4,DAT_00011e14 + 0x11df6,pcVar3);
        return -*piVar2;
      }
      mlock(__addr,__len);
      *(void **)(param_1 + 0x20) = __addr;
    }
  }
  *param_2 = *(undefined4 *)(param_1 + 0x20);
  return 0;
}


/* ==== FUN_00011e18 @ 00011e18 size=74 ==== */

undefined4 FUN_00011e18(int param_1)

{
  __pid_t _Var1;
  int *piVar2;
  char *pcVar3;
  int iVar4;
  
  if ((-1 < *(int *)(param_1 + 0x14) << 0x1f) &&
     (iVar4 = *(int *)(param_1 + 0x30), _Var1 = getpid(), iVar4 != _Var1)) {
    munlock(*(void **)(param_1 + 0x20),*(size_t *)(param_1 + 0x18));
    iVar4 = munmap(*(void **)(param_1 + 0x20),*(size_t *)(param_1 + 0x18));
    if (iVar4 < 0) {
      piVar2 = (int *)__get_errno_ptr();
      pcVar3 = strerror(*piVar2);
      __android_log_print(6,DAT_00011e64 + 0x11e56,DAT_00011e68 + 0x11e58,pcVar3);
    }
    *(undefined4 *)(param_1 + 0x20) = 0;
  }
  return 0;
}


/* ==== gralloc_register_buffer @ 00011e70 size=124 ==== */

/* gralloc_register_buffer(gralloc_module_t const*, native_handle const*) */

void gralloc_register_buffer(gralloc_module_t *param_1,native_handle *param_2)

{
  int iVar1;
  __pid_t _Var2;
  int iVar3;
  int *piVar4;
  undefined1 auStack_18 [4];
  int local_14;
  
  piVar4 = *(int **)(DAT_00011eec + 0x11e7e + DAT_00011ef0);
  local_14 = *piVar4;
  iVar1 = private_handle_t::validate(param_2);
  if (iVar1 < 0) {
    iVar1 = -0x16;
  }
  else {
    iVar3 = *(int *)(param_2 + 0x30);
    _Var2 = getpid();
    iVar1 = 0;
    if (iVar3 != _Var2) {
      *(undefined4 *)(param_2 + 0x20) = 0;
      *(undefined4 *)(param_2 + 0x24) = 0;
      *(undefined4 *)(param_2 + 0x28) = 0;
      iVar1 = FUN_00011d78(param_2,auStack_18);
      if (iVar1 == 0) {
        android_atomic_or(0x40000000,param_2 + 0x24);
        gralloc_register_screen_buffer
                  (*(int *)(param_2 + 0xc),*(longlong *)(param_2 + 0x44),*(int *)(param_2 + 0x4c));
      }
      else {
        __android_log_print(6,DAT_00011ef4 + 0x11eba,DAT_00011ef8 + 0x11ebc);
      }
    }
  }
  if (local_14 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== gralloc_unregister_buffer @ 00011efc size=98 ==== */

/* gralloc_unregister_buffer(gralloc_module_t const*, native_handle const*) */

undefined8 gralloc_unregister_buffer(gralloc_module_t *param_1,native_handle *param_2)

{
  int iVar1;
  undefined4 uVar2;
  __pid_t _Var3;
  gralloc_module_t *pgVar4;
  native_handle *pnVar5;
  
  pnVar5 = param_2;
  iVar1 = private_handle_t::validate(param_2);
  if (iVar1 < 0) {
    uVar2 = 0xffffffea;
  }
  else {
    pgVar4 = *(gralloc_module_t **)(param_2 + 0x24);
    if (((uint)pgVar4 & 0x3fffffff) != 0) {
      __android_log_print(6,DAT_00011f60 + 0x11f26,DAT_00011f64 + 0x11f28,param_2,pgVar4,pnVar5);
      param_1 = pgVar4;
    }
    iVar1 = *(int *)(param_2 + 0x30);
    _Var3 = getpid();
    if (iVar1 == _Var3) {
      uVar2 = 0;
    }
    else {
      if (*(int *)(param_2 + 0x24) << 1 < 0) {
        FUN_00011e18(param_2);
      }
      param_1 = *(gralloc_module_t **)(param_2 + 0x4c);
      *(undefined4 *)(param_2 + 0x20) = 0;
      *(undefined4 *)(param_2 + 0x24) = 0;
      *(undefined4 *)(param_2 + 0x28) = 0;
      gralloc_unregister_screen_buffer
                (*(int *)(param_2 + 0xc),*(longlong *)(param_2 + 0x44),(int)param_1);
      uVar2 = 0;
    }
  }
  return CONCAT44(param_1,uVar2);
}


/* ==== terminateBuffer @ 00011f68 size=64 ==== */

/* terminateBuffer(gralloc_module_t const*, private_handle_t*) */

longlong terminateBuffer(gralloc_module_t *param_1,private_handle_t *param_2)

{
  __pid_t _Var1;
  gralloc_module_t *pgVar2;
  int iVar3;
  
  pgVar2 = *(gralloc_module_t **)(param_2 + 0x24);
  if (((uint)pgVar2 & 0x3fffffff) != 0) {
    __android_log_print(6,DAT_00011fa8 + 0x11f82,DAT_00011fac + 0x11f84,param_2,pgVar2,param_2);
    param_1 = pgVar2;
  }
  if ((*(int *)(param_2 + 0x24) << 1 < 0) &&
     ((-1 < *(int *)(param_2 + 0x14) << 0x1e ||
      (iVar3 = *(int *)(param_2 + 0x30), _Var1 = getpid(), iVar3 != _Var1)))) {
    FUN_00011e18(param_2);
  }
  return ZEXT48(param_1) << 0x20;
}


/* ==== gralloc_lock @ 00011fb0 size=220 ==== */

/* gralloc_lock(gralloc_module_t const*, native_handle const*, int, int, int, int, int, void**) */

int gralloc_lock(gralloc_module_t *param_1,native_handle *param_2,int param_3,int param_4,
                int param_5,int param_6,int param_7,void **param_8)

{
  int iVar1;
  pthread_t pVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  iVar1 = private_handle_t::validate(param_2);
  if (iVar1 < 0) {
    iVar1 = -0x16;
  }
  else {
    do {
      uVar4 = *(uint *)(param_2 + 0x24);
      if ((int)uVar4 < 0) {
        iVar1 = DAT_0001208c + 0x11fe4;
        iVar3 = DAT_00012090 + 0x11fe6;
LAB_00011ffc:
        __android_log_print(6,iVar1,iVar3,param_2);
        return -0x10;
      }
      if (((uVar4 & 0x3fffffff) != 0) && ((param_3 & 0x6f0U) != 0)) {
        iVar1 = DAT_00012094 + 0x11ffc;
        iVar3 = DAT_00012098 + 0x11ffe;
        goto LAB_00011ffc;
      }
      uVar5 = uVar4 | 0x80000000;
      if ((param_3 & 0x6f0U) == 0) {
        uVar5 = uVar4;
      }
      iVar1 = android_atomic_release_cas(uVar4,uVar5 + 1,param_2 + 0x24);
    } while (iVar1 != 0);
    if ((int)(uVar5 + 1) < 0) {
      pVar2 = gettid();
      *(pthread_t *)(param_2 + 0x28) = pVar2;
    }
    if ((param_3 & 0xffU) == 0) {
      iVar1 = 0;
    }
    else {
      if ((uVar4 & 0x40000000) == 0) {
        pthread_mutex_lock((pthread_mutex_t *)(DAT_0001209c + 0x12042));
        if (*(int *)(param_2 + 0x24) << 1 < 0) {
          __android_log_print(4,DAT_000120a0 + 0x1206c,DAT_000120a4 + 0x1206e);
          iVar1 = 0;
        }
        else {
          iVar1 = FUN_00011d78(param_2,param_8);
          if (iVar1 == 0) {
            android_atomic_or(0x40000000,param_2 + 0x24);
          }
        }
        pthread_mutex_unlock((pthread_mutex_t *)(DAT_000120a8 + 0x12076));
      }
      else {
        iVar1 = 0;
      }
      *param_8 = *(void **)(param_2 + 0x20);
    }
  }
  return iVar1;
}


/* ==== gralloc_unlock @ 000120ac size=108 ==== */

/* gralloc_unlock(gralloc_module_t const*, native_handle const*) */

undefined4 gralloc_unlock(gralloc_module_t *param_1,native_handle *param_2)

{
  int iVar1;
  pthread_t pVar2;
  uint uVar3;
  pthread_t pVar4;
  uint uVar5;
  
  iVar1 = private_handle_t::validate(param_2);
  if (iVar1 < 0) {
    return 0xffffffea;
  }
  pVar4 = *(pthread_t *)(param_2 + 0x28);
  do {
    uVar5 = *(uint *)(param_2 + 0x24);
    if ((int)uVar5 < 0) {
      pVar2 = gettid();
      if (pVar4 != pVar2) goto LAB_000120de;
      *(undefined4 *)(param_2 + 0x28) = 0;
      uVar3 = uVar5 & 0x7fffffff;
    }
    else {
LAB_000120de:
      uVar3 = uVar5;
    }
    if ((uVar3 & 0x3fffffff) == 0) {
      __android_log_print(6,DAT_00012118 + 0x120f2,DAT_0001211c + 0x120f4,param_2);
      return 0xffffffea;
    }
    iVar1 = android_atomic_release_cas(uVar5,uVar3 - 1,param_2 + 0x24);
    if (iVar1 == 0) {
      return 0;
    }
  } while( true );
}


/* ==== gralloc_from_native_format @ 00012120 size=4 ==== */

/* gralloc_from_native_format(int) */

void gralloc_from_native_format(int param_1)

{
  native_format_to_gralloc_format(param_1);
  return;
}


/* ==== gralloc_from_native_usage @ 00012124 size=50 ==== */

/* gralloc_from_native_usage(int) */

uint gralloc_from_native_usage(int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 & 2;
  if (param_1 << 0x1d < 0) {
    uVar1 = uVar1 | 0x20;
  }
  if ((param_1 & 0x38U) != 0) {
    uVar1 = uVar1 | 0x100;
  }
  if (param_1 << 0x18 < 0) {
    uVar1 = uVar1 | 0x100;
  }
  if (param_1 << 0x17 < 0) {
    uVar1 = uVar1 | 0x60000;
  }
  if (param_1 << 0x15 < 0) {
    uVar1 = uVar1 | 0x20000000;
  }
  return uVar1;
}


/* ==== gralloc_format_to_native @ 00012156 size=42 ==== */

/* gralloc_format_to_native(int, int*) */

void gralloc_format_to_native(int param_1,int *param_2)

{
  undefined4 extraout_r2;
  undefined4 in_r3;
  undefined8 uVar1;
  
  uVar1 = get_bpp_for_format(param_1);
  if (-1 < (int)uVar1 && param_2 != (int *)0x0) {
    *param_2 = (int)uVar1;
  }
  (*(code *)PTR_gralloc_format_to_native_format_000140a0)
            (param_1,(int)((ulonglong)uVar1 >> 0x20),extraout_r2,in_r3);
  return;
}


/* ==== gralloc_perform @ 0001217e size=400 ==== */

/* gralloc_perform(gralloc_module_t const*, int, ...) */

void gralloc_perform(gralloc_module_t *param_1,int param_2,...)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  native_handle *in_r2;
  int *in_r3;
  undefined4 uVar4;
  uint uVar5;
  int *piVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  int in_stack_00000000;
  int local_30;
  int local_2c;
  
  piVar6 = *(int **)(DAT_00012310 + 0x12188 + DAT_00012314);
  local_2c = *piVar6;
  if (param_2 == 0xf001) {
LAB_000121e4:
    if ((in_r2 != (native_handle *)0x0) && (*(int *)(in_r2 + 0x40) != 0)) {
      for (iVar1 = 0; iVar1 < in_stack_00000000; iVar1 = iVar1 + 1) {
        *in_r3 = *(int *)(in_r2 + 0x34);
        in_r3 = in_r3 + 1;
        in_r2 = in_r2 + 4;
      }
    }
LAB_000122e2:
    iVar1 = 0;
  }
  else {
    if (param_2 < 0xf002) {
      if (param_2 == 0x1000) {
        iVar1 = private_handle_t::validate(in_r2);
        if (-1 < iVar1) goto LAB_000121d4;
      }
      else if (param_2 == 0x1001) {
LAB_000121d4:
        iVar1 = private_handle_t::validate(in_r2);
        if (-1 < iVar1) goto LAB_000121e4;
      }
      else {
LAB_000122e6:
        __android_log_print(6,DAT_00012318 + 0x122f0,DAT_0001231c + 0x122f2);
      }
    }
    else if (param_2 == 0xf003) {
      if (in_stack_00000000 == 2) {
        iVar1 = gralloc_from_native_format(*in_r3);
LAB_000122da:
        if (iVar1 == -0x30) goto LAB_000122f8;
        *in_r3 = iVar1;
        goto LAB_000122e2;
      }
    }
    else if (param_2 < 0xf003) {
      if ((in_stack_00000000 == 2) && (*(int *)(in_r2 + 0x24) << 1 < 0)) {
        puVar7 = (undefined4 *)in_r3[1];
        iVar1 = *in_r3;
        puVar8 = (undefined4 *)in_r3[2];
        puVar7[0xe] = *(undefined4 *)(in_r2 + 0x20);
        uVar4 = *(undefined4 *)(in_r2 + 0x48);
        puVar7[10] = *(undefined4 *)(in_r2 + 0x44);
        puVar7[0xb] = uVar4;
        uVar4 = gralloc_format_to_native(*(int *)(iVar1 + 0x2c),&local_30);
        puVar7[2] = uVar4;
        uVar5 = local_30 * *(int *)(iVar1 + 0x28);
        uVar3 = uVar5 & ~((int)uVar5 >> 0x20);
        if ((int)uVar5 < 0) {
          uVar3 = uVar5 + 7;
        }
        puVar7[0xc] = (int)uVar3 >> 3;
        iVar2 = qc_get_uv_stride(*(int *)(iVar1 + 0x2c),*(int *)(iVar1 + 0x20));
        if (iVar2 < 1) {
          iVar2 = *(int *)(iVar1 + 0x28);
        }
        uVar5 = local_30 * iVar2;
        uVar3 = uVar5 & ~((int)uVar5 >> 0x20);
        if ((int)uVar5 < 0) {
          uVar3 = uVar5 + 7;
        }
        puVar7[0xd] = (int)uVar3 >> 3;
        puVar7[8] = *(undefined4 *)(in_r2 + 0x18);
        iVar2 = *(int *)(in_r2 + 0x1c);
        puVar7[6] = iVar2;
        puVar7[7] = iVar2 >> 0x1f;
        puVar7[5] = *(undefined4 *)(in_r2 + 0xc);
        *puVar7 = *(undefined4 *)(iVar1 + 0x20);
        puVar7[1] = *(undefined4 *)(iVar1 + 0x24);
        if ((*(uint *)(in_r2 + 0x14) & 0x100) == 0) {
          uVar4 = 2;
        }
        else {
          uVar4 = 0;
        }
        puVar7[4] = uVar4;
        if (*(int *)(in_r2 + 0x40) != 0) {
          puVar7[0x11] = *(undefined4 *)(in_r2 + 0x34);
          puVar7[0x12] = *(undefined4 *)(in_r2 + 0x38);
          puVar7[0x13] = *(undefined4 *)(in_r2 + 0x3c);
        }
        *puVar8 = *(undefined4 *)(in_r2 + 0x30);
        goto LAB_000122e2;
      }
    }
    else {
      if (param_2 != 0xf004) goto LAB_000122e6;
      if (in_stack_00000000 == 2) {
        iVar1 = gralloc_from_native_usage(*in_r3);
        goto LAB_000122da;
      }
    }
    iVar1 = -0x16;
  }
LAB_000122f8:
  if (local_2c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== pmem_init_wrap @ 00012320 size=20 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* pmem_init_wrap() */

undefined4 pmem_init_wrap(void)

{
  undefined4 uVar1;
  
  if (*(code **)(DAT_00012334 + 0x12328) == (code *)0x0) {
    return 0xffffffff;
  }
  uVar1 = (**(code **)(DAT_00012334 + 0x12328))();
  return uVar1;
}


/* ==== load_pmem_wrap_client @ 00012338 size=212 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* load_pmem_wrap_client() */

int load_pmem_wrap_client(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  iVar1 = dlopen(DAT_0001240c + 0x12344,0x202);
  iVar3 = DAT_00012414;
  if (iVar1 != 0) {
    piVar4 = (int *)(DAT_00012414 + 0x12356);
    iVar2 = dlsym(iVar1,DAT_00012410 + 0x12354);
    *piVar4 = iVar2;
    if (iVar2 != 0) {
      iVar2 = dlsym(iVar1,DAT_00012418 + 0x12366);
      *(int *)(iVar3 + 0x1235a) = iVar2;
      if (iVar2 != 0) {
        iVar2 = dlsym(iVar1,DAT_0001241c + 0x12376);
        *(int *)(iVar3 + 0x1235e) = iVar2;
        if (iVar2 != 0) {
          iVar2 = dlsym(iVar1,DAT_00012420 + 0x12384);
          *(int *)(iVar3 + 0x12362) = iVar2;
          if (iVar2 != 0) {
            iVar2 = dlsym(iVar1,DAT_00012424 + 0x12392);
            *(int *)(iVar3 + 0x12366) = iVar2;
            if (iVar2 != 0) {
              iVar2 = dlsym(iVar1,DAT_00012428 + 0x123a0);
              *(int *)(iVar3 + 0x1236a) = iVar2;
              if (iVar2 != 0) {
                iVar1 = dlsym(iVar1,DAT_0001242c + 0x123ae);
                *(int *)(iVar3 + 0x1236e) = iVar1;
                if (iVar1 != 0) {
                  iVar1 = DAT_00012430 + 0x123be;
                  __android_log_print(3,iVar1,DAT_00012434 + 0x123c2);
                  iVar3 = pmem_init_wrap();
                  if (iVar3 == 0) {
                    return 0;
                  }
                  __android_log_print(6,iVar1,DAT_00012448 + 0x12406);
                  return iVar3;
                }
              }
            }
          }
        }
      }
    }
  }
  iVar3 = DAT_00012438 + 0x123d8;
  __android_log_print(6,iVar3,DAT_0001243c + 0x123dc);
  memset((void *)(DAT_00012440 + 0x123e8),0,0x1c);
  __android_log_print(6,iVar3,DAT_00012444 + 0x123f8);
  return -1;
}


/* ==== pmem_deinit_wrap @ 0001244c size=20 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* pmem_deinit_wrap() */

undefined4 pmem_deinit_wrap(void)

{
  undefined4 uVar1;
  
  if (*(code **)(DAT_00012460 + 0x12458) == (code *)0x0) {
    return 0xffffffff;
  }
  uVar1 = (**(code **)(DAT_00012460 + 0x12458))();
  return uVar1;
}


/* ==== pmem_malloc_ext_wrap @ 00012464 size=18 ==== */

/* pmem_malloc_ext_wrap(unsigned int, unsigned int, unsigned int, unsigned int) */

undefined4 pmem_malloc_ext_wrap(uint param_1,uint param_2,uint param_3,uint param_4)

{
  undefined4 uVar1;
  
  if (*(code **)(DAT_00012478 + 0x12474) == (code *)0x0) {
    return 0;
  }
  uVar1 = (**(code **)(DAT_00012478 + 0x12474))(param_1);
  return uVar1;
}


/* ==== pmem_malloc_wrap @ 0001247c size=18 ==== */

/* pmem_malloc_wrap(unsigned int, unsigned int) */

undefined4 pmem_malloc_wrap(uint param_1,uint param_2)

{
  undefined4 uVar1;
  
  if (*(code **)((int)&DAT_00012490 + DAT_00012490) == (code *)0x0) {
    return 0;
  }
  uVar1 = (**(code **)((int)&DAT_00012490 + DAT_00012490))(param_1);
  return uVar1;
}


/* ==== pmem_free_wrap @ 00012494 size=20 ==== */

/* pmem_free_wrap(void*) */

undefined4 pmem_free_wrap(void *param_1)

{
  undefined4 uVar1;
  
  if (*(code **)(pmem_get_phys_addr_wrap + DAT_000124a8) == (code *)0x0) {
    return 0xffffffff;
  }
  uVar1 = (**(code **)(pmem_get_phys_addr_wrap + DAT_000124a8))(param_1);
  return uVar1;
}


/* ==== pmem_get_phys_addr_wrap @ 000124ac size=18 ==== */

/* pmem_get_phys_addr_wrap(void*) */

undefined4 pmem_get_phys_addr_wrap(void *param_1)

{
  undefined4 uVar1;
  
  if (*(code **)(pmem_get_fd_wrap + DAT_000124c0 + 4) == (code *)0x0) {
    return 0;
  }
  uVar1 = (**(code **)(pmem_get_fd_wrap + DAT_000124c0 + 4))(param_1);
  return uVar1;
}


/* ==== pmem_get_fd_wrap @ 000124c4 size=72 ==== */

/* pmem_get_fd_wrap(void*) */

void pmem_get_fd_wrap(void *param_1)

{
  int iVar1;
  int *piVar2;
  void *apvStack_20 [2];
  undefined4 local_18;
  int local_14;
  
  piVar2 = *(int **)(DAT_0001250c + 0x124d2 + DAT_00012510);
  local_18 = 0xffffffff;
  local_14 = *piVar2;
  apvStack_20[0] = param_1;
  if ((*(code **)(DAT_00012514 + 0x124f6) != (code *)0x0) &&
     (iVar1 = (**(code **)(DAT_00012514 + 0x124f6))(param_1,3,&local_18,apvStack_20), iVar1 != 0)) {
    __android_log_print(6,DAT_00012518 + 0x124f4,DAT_0001251c + 0x124f6);
    local_18 = 0xffffffff;
  }
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(local_18);
  }
  return;
}


/* ==== _fini @ 00012520 size=8 ==== */

void _fini(void)

{
  return;
}


