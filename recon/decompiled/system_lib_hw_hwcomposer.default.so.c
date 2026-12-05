/* decompiled from hwcomposer.default.so */
/* ==== _init @ 00010690 size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== entry @ 00010740 size=56 ==== */

void processEntry entry(void)

{
  int iVar1;
  
  iVar1 = DAT_0001077c + 0x1074e;
  if (*(char *)(DAT_00010778 + 0x1074c) == '\0') {
    if (*(int *)(iVar1 + DAT_00010780) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_00010784 + 0x1075c));
    }
    if (*(int *)(iVar1 + DAT_00010788) != 0) {
      __deregister_frame_info(DAT_0001078c + 0x1076c);
    }
    *(undefined1 *)(DAT_00010790 + 0x10776) = 1;
  }
  return;
}


/* ==== _INIT_0 @ 00010794 size=44 ==== */

void _INIT_0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_000107c0 + 0x107a0;
  iVar1 = *(int *)(iVar3 + DAT_000107c4);
  if (iVar1 != 0) {
    __register_frame_info(DAT_000107c8 + 0x107aa,DAT_000107cc + 0x107ac,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_000107d0 + 0x107b4) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_000107d4), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== FUN_000107de @ 000107de size=32 ==== */

undefined4 FUN_000107de(int param_1,undefined4 param_2,int param_3,int param_4)

{
  if (param_3 == 0) {
    (**(code **)(*(int *)(*(int *)(param_1 + 0x74) + 8) + 0x18c))
              (*(int *)(param_1 + 0x74),param_4 != 0);
    return 0;
  }
  return 0xffffffea;
}


/* ==== FUN_00010910 @ 00010910 size=44 ==== */

undefined4 FUN_00010910(undefined4 param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  while( true ) {
    if (iVar2 == param_2) {
      android::HWCWindow::commit();
      return 0;
    }
    iVar1 = eglSwapBuffers(*(undefined4 *)(*param_3 + 4),*(undefined4 *)(*param_3 + 8));
    if (iVar1 == 0) break;
    iVar2 = iVar2 + 1;
    param_3 = param_3 + 1;
  }
  return 0xffffffff;
}


/* ==== FUN_0001093c @ 0001093c size=68 ==== */

undefined4 FUN_0001093c(undefined4 param_1,int param_2,int *param_3)

{
  hwc_display_contents_1 *phVar1;
  uint uVar2;
  int iVar3;
  
  for (iVar3 = 0; iVar3 != param_2; iVar3 = iVar3 + 1) {
    if (*(int *)(*param_3 + 0xc) << 0x1f < 0) {
      for (uVar2 = 0; phVar1 = (hwc_display_contents_1 *)*param_3, uVar2 < *(uint *)(phVar1 + 0x10);
          uVar2 = uVar2 + 1) {
        *(undefined4 *)(phVar1 + uVar2 * 100 + 0x14) = 0;
      }
      android::HWCWindow::prepare(phVar1);
    }
    param_3 = param_3 + 1;
  }
  return 0;
}


/* ==== _fini @ 000109c8 size=8 ==== */

void _fini(void)

{
  return;
}


