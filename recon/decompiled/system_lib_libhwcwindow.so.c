/* decompiled from libhwcwindow.so */
/* ==== _init @ 000116c4 size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== entry @ 00011944 size=110 ==== */

void processEntry entry(void)

{
  int iVar1;
  void *pvVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  pthread_mutex_t *__mutex;
  undefined4 uVar6;
  
  iVar4 = DAT_000119b0 + 0x11950;
  piVar5 = *(int **)(iVar4 + DAT_000119b4);
  *piVar5 = *(int *)(iVar4 + DAT_000119b8) + 8;
  pvVar2 = operator_new__(0x10);
  iVar3 = 0;
  do {
    *(undefined1 *)((int)pvVar2 + iVar3) = 0;
    iVar1 = DAT_000119bc;
    iVar3 = iVar3 + 1;
  } while (iVar3 != 0x10);
  piVar5[1] = (int)pvVar2;
  *(ulonglong *)((int)pvVar2 + 8) = CONCAT44(pvVar2,pvVar2);
  uVar6 = *(undefined4 *)(iVar4 + DAT_000119c0);
  __aeabi_atexit(piVar5,*(undefined4 *)(iVar4 + iVar1),uVar6);
  __mutex = *(pthread_mutex_t **)(iVar4 + DAT_000119c4);
  iVar3 = pthread_mutex_init(__mutex,(pthread_mutexattr_t *)0x0);
  if (iVar3 != 0) {
    android::Mutex::report_error(__mutex->__size,DAT_000119c8 + 0x1199e);
  }
  (*(code *)PTR___aeabi_atexit_00014068)(__mutex,*(undefined4 *)(iVar4 + DAT_000119cc),uVar6);
  return;
}


/* ==== _FINI_0 @ 000119d0 size=56 ==== */

void _FINI_0(void)

{
  int iVar1;
  
  iVar1 = DAT_00011a0c + 0x119de;
  if (*(char *)(DAT_00011a08 + 0x119dc) == '\0') {
    if (*(int *)(iVar1 + DAT_00011a10) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_00011a14 + 0x119ec));
    }
    if (*(int *)(iVar1 + DAT_00011a18) != 0) {
      __deregister_frame_info(DAT_00011a1c + 0x119fc);
    }
    *(undefined1 *)(DAT_00011a20 + 0x11a06) = 1;
  }
  return;
}


/* ==== _INIT_0 @ 00011a24 size=44 ==== */

void _INIT_0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_00011a50 + 0x11a30;
  iVar1 = *(int *)(iVar3 + DAT_00011a54);
  if (iVar1 != 0) {
    __register_frame_info(DAT_00011a58 + 0x11a3a,DAT_00011a5c + 0x11a3c,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_00011a60 + 0x11a44) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_00011a64), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== ~HWCWindow @ 00011a68 size=32 ==== */

/* android::HWCWindow::~HWCWindow() */

HWCWindow * __thiscall android::HWCWindow::~HWCWindow(HWCWindow *this)

{
  *(int *)this = *(int *)(DAT_00011a88 + 0x11a74 + DAT_00011a8c) + 8;
  android::String8::~String8((String8 *)(this + 8));
  android::RefBase::~RefBase((RefBase *)this);
  return this;
}


/* ==== ~HWCWindow @ 00011a90 size=18 ==== */

/* android::HWCWindow::~HWCWindow() */

HWCWindow * __thiscall android::HWCWindow::~HWCWindow(HWCWindow *this)

{
  ~HWCWindow(this);
  operator_delete(this);
  return this;
}


/* ==== FUN_00011aa2 @ 00011aa2 size=42 ==== */

int * FUN_00011aa2(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(*param_2 + 0xc);
  iVar1 = *(int *)(*param_2 + 8);
  *(int *)(iVar1 + 0xc) = iVar2;
  *(int *)(iVar2 + 8) = iVar1;
  param_2 = (int *)*param_2;
  if (param_2 != (int *)0x0) {
    if (*param_2 != 0) {
      android::RefBase::weakref_type::decWeak((void *)param_2[1]);
    }
    operator_delete(param_2);
  }
  *param_1 = iVar2;
  return param_1;
}


/* ==== getWindowName @ 00011acc size=86 ==== */

/* android::HWCWindow::getWindowName(_screen_window*, android::String8&) */

void android::HWCWindow::getWindowName(_screen_window *param_1,String8 *param_2)

{
  int iVar1;
  int *piVar2;
  char local_58 [68];
  int local_14;
  
  piVar2 = *(int **)(DAT_00011b24 + 0x11ad8 + DAT_00011b28);
  local_14 = *piVar2;
  local_58[0] = '\0';
  iVar1 = screen_get_window_property_cv(param_1,0x14,0x40,local_58);
  if (iVar1 == -1) {
    __android_log_print(6,DAT_00011b2c + 0x11afe,DAT_00011b30 + 0x11b00);
  }
  else if (local_58[0] != '\0') {
    android::String8::setTo((char *)param_2);
  }
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== makeInvisible @ 00011b34 size=96 ==== */

/* android::HWCWindow::makeInvisible(_screen_window*, _screen_context*) */

void android::HWCWindow::makeInvisible(_screen_window *param_1,_screen_context *param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 local_18;
  int local_14;
  
  piVar2 = *(int **)(DAT_00011b94 + 0x11b40 + DAT_00011b98);
  local_14 = *piVar2;
  local_18 = 0;
  iVar1 = screen_set_window_property_iv(param_1,0x33,&local_18);
  if (iVar1 == -1) {
    __android_log_print(6,DAT_00011b9c + 0x11b66,DAT_00011ba0 + 0x11b68,param_1);
  }
  iVar1 = screen_flush_context(param_2,0);
  if (iVar1 == -1) {
    __android_log_print(6,DAT_00011ba4 + 0x11b82,DAT_00011ba8 + 0x11b84,param_2);
  }
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== HWCWindow @ 00011bac size=68 ==== */

/* android::HWCWindow::HWCWindow(android::String8&) */

HWCWindow * __thiscall android::HWCWindow::HWCWindow(HWCWindow *this,String8 *param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = DAT_00011bf0;
  android::RefBase::RefBase((RefBase *)this);
  *(int *)this = *(int *)(iVar2 + 0x11bbe + DAT_00011bf4) + 8;
  android::String8::String8((String8 *)(this + 8),param_1);
  *(undefined4 *)(this + 0xc) = 0;
  *(undefined4 *)(this + 0x10) = 0;
  this[0x18] = (HWCWindow)0x0;
  this[0x19] = (HWCWindow)0x0;
  this[0x1a] = (HWCWindow)0x0;
  this[0x1b] = (HWCWindow)0x1;
  piVar1 = *(int **)(iVar2 + 0x11bbe + DAT_00011bf8);
  iVar2 = *piVar1;
  *(int *)(this + 0x14) = iVar2;
  iVar2 = iVar2 + 1;
  if (iVar2 == 0) {
    iVar2 = 1;
  }
  *piVar1 = iVar2;
  return this;
}


/* ==== commit_l @ 00011bfc size=372 ==== */

/* android::HWCWindow::commit_l() */

void __thiscall android::HWCWindow::commit_l(HWCWindow *this)

{
  int iVar1;
  int *piVar2;
  bool bVar3;
  uint local_30 [2];
  uint local_28 [4];
  int local_18;
  int local_14;
  
  piVar2 = *(int **)(DAT_00011d70 + 0x11c08 + DAT_00011d74);
  local_14 = *piVar2;
  local_30[0] = 0;
  local_28[0] = 0;
  if (((this[0x1a] != (HWCWindow)0x0) && (this[0x19] != (HWCWindow)0x0)) &&
     (*(int *)(this + 0xc) != 0)) {
    iVar1 = *(int *)(this + 0x1c);
    local_28[0] = (uint)(iVar1 << 0x1f < 0);
    if (iVar1 << 0x1e < 0) {
      local_30[0] = 2;
      bVar3 = 1 < local_28[0];
      local_28[0] = 1 - local_28[0];
      if (bVar3) {
        local_28[0] = 0;
      }
    }
    if (iVar1 << 0x1d < 0) {
      if (local_28[0] == 0) {
        iVar1 = 1;
      }
      else {
        iVar1 = -1;
      }
      local_30[0] = local_30[0] + iVar1 & 3;
    }
    local_30[0] = local_30[0] * 0x5a;
    iVar1 = screen_set_window_property_iv(*(int *)(this + 0xc),0x26,local_30);
    if (iVar1 == -1) {
      __android_log_print(6,DAT_00011d78 + 0x11c86,DAT_00011d7c + 0x11c88);
    }
    iVar1 = screen_set_window_property_iv(*(undefined4 *)(this + 0xc),0x1d,local_28);
    if (iVar1 == -1) {
      __android_log_print(6,DAT_00011d80 + 0x11ca2,DAT_00011d84 + 0x11ca4);
    }
    local_28[3] = *(uint *)(this + 0x20);
    local_18 = *(int *)(this + 0x24);
    iVar1 = screen_set_window_property_iv(*(undefined4 *)(this + 0xc),0x23,local_28 + 3);
    if (iVar1 == -1) {
      __android_log_print(6,DAT_00011d88 + 0x11cc6,DAT_00011d8c + 0x11cc8);
    }
    local_28[3] = *(int *)(this + 0x28) - *(int *)(this + 0x20);
    local_18 = *(int *)(this + 0x2c) - *(int *)(this + 0x24);
    iVar1 = screen_set_window_property_iv(*(undefined4 *)(this + 0xc),0x28,local_28 + 3);
    if (iVar1 == -1) {
      __android_log_print(6,DAT_00011d90 + 0x11cf2,DAT_00011d94 + 0x11cf4);
    }
    local_28[1] = 0xffffffff;
    iVar1 = screen_set_window_property_iv(*(undefined4 *)(this + 0xc),0x36,local_28 + 1);
    if (iVar1 == -1) {
      __android_log_print(6,DAT_00011d98 + 0x11d16,DAT_00011d9c + 0x11d18);
    }
    local_28[2] = 1;
    iVar1 = screen_set_window_property_iv(*(undefined4 *)(this + 0xc),0x33,local_28 + 2);
    if (iVar1 == -1) {
      __android_log_print(6,DAT_00011da0 + 0x11d38,DAT_00011da4 + 0x11d3a);
    }
    iVar1 = screen_flush_context(*(undefined4 *)(this + 0x10),0);
    if (iVar1 == -1) {
      __android_log_print(6,DAT_00011da8 + 0x11d54,DAT_00011dac + 0x11d56,
                          *(undefined4 *)(this + 0x10));
    }
    this[0x19] = (HWCWindow)0x0;
    this[0x1b] = (HWCWindow)0x1;
  }
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== setInvisible_l @ 00011db0 size=24 ==== */

/* android::HWCWindow::setInvisible_l() */

void __thiscall android::HWCWindow::setInvisible_l(HWCWindow *this)

{
  if ((*(int *)(this + 0xc) == 0) || (this[0x1b] == (HWCWindow)0x0)) {
    return;
  }
  this[0x1b] = (HWCWindow)0x0;
  (*(code *)PTR_makeInvisible_00014018)(*(int *)(this + 0xc),*(undefined4 *)(this + 0x10));
  return;
}


/* ==== setWindow_l @ 00011dc6 size=78 ==== */

/* android::HWCWindow::setWindow_l(_screen_window*, _screen_context*) */

void __thiscall
android::HWCWindow::setWindow_l(HWCWindow *this,_screen_window *param_1,_screen_context *param_2)

{
  if (*(_screen_window **)(this + 0xc) != param_1) {
    *(ulonglong *)(this + 0xc) = CONCAT44(param_2,param_1);
    if (param_1 == (_screen_window *)0x0) {
      *(undefined4 *)(this + 0x10) = 0;
      this[0x1b] = (HWCWindow)0x1;
    }
    else {
      if ((this[0x1a] != (HWCWindow)0x0) && (this[0x18] == (HWCWindow)0x0)) {
        this[0x19] = (HWCWindow)0x1;
        (*(code *)PTR_commit_l_000140d0)();
        return;
      }
      setInvisible_l(this);
      if (this[0x18] != (HWCWindow)0x0) {
        this[0x19] = (HWCWindow)0x1;
      }
    }
  }
  return;
}


/* ==== nextWindow_l @ 00011e12 size=114 ==== */

/* android::HWCWindow::nextWindow_l(android::List<android::wp<android::HWCWindow>
   >::_ListIterator<android::wp<android::HWCWindow>, android::List<android::wp<android::HWCWindow>
   >::NON_CONST_ITERATOR>&) */

void __thiscall android::HWCWindow::nextWindow_l(HWCWindow *this,_ListIterator *param_1)

{
  int iVar1;
  int *piVar2;
  int local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_1c;
  
  iVar1 = DAT_00011e84 + 0x11e1e;
  piVar2 = *(int **)(iVar1 + DAT_00011e88);
  local_1c = *piVar2;
  *(undefined4 *)param_1 = *(undefined4 *)(*(int *)param_1 + 0xc);
  iVar1 = *(int *)(iVar1 + DAT_00011e8c);
  do {
    if (*(int *)param_1 == *(int *)(iVar1 + 4)) {
      *(undefined4 *)this = 0;
LAB_00011e72:
      if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail(this);
      }
      return;
    }
    wp<android::HWCWindow>::promote();
    if (local_28 != 0) {
      sp<android::HWCWindow>::sp((sp<android::HWCWindow> *)this,(sp *)&local_28);
      sp<android::HWCWindow>::~sp((sp<android::HWCWindow> *)&local_28);
      goto LAB_00011e72;
    }
    local_24 = *(undefined4 *)param_1;
    FUN_00011aa2(&local_20,&local_24);
    *(undefined4 *)param_1 = local_20;
    sp<android::HWCWindow>::~sp((sp<android::HWCWindow> *)&local_28);
  } while( true );
}


/* ==== firstWindow_l @ 00011e90 size=112 ==== */

/* android::HWCWindow::firstWindow_l(android::List<android::wp<android::HWCWindow>
   >::_ListIterator<android::wp<android::HWCWindow>, android::List<android::wp<android::HWCWindow>
   >::NON_CONST_ITERATOR>&) */

void __thiscall android::HWCWindow::firstWindow_l(HWCWindow *this,_ListIterator *param_1)

{
  int *piVar1;
  int iVar2;
  int local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_1c;
  
  piVar1 = *(int **)(DAT_00011f00 + 0x11e9c + DAT_00011f04);
  local_1c = *piVar1;
  iVar2 = *(int *)(DAT_00011f00 + 0x11e9c + DAT_00011f08);
  *(undefined4 *)param_1 = *(undefined4 *)(*(int *)(iVar2 + 4) + 0xc);
  do {
    if (*(int *)param_1 == *(int *)(iVar2 + 4)) {
      *(undefined4 *)this = 0;
LAB_00011eee:
      if (local_1c != *piVar1) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail(this);
      }
      return;
    }
    wp<android::HWCWindow>::promote();
    if (local_28 != 0) {
      sp<android::HWCWindow>::sp((sp<android::HWCWindow> *)this,(sp *)&local_28);
      sp<android::HWCWindow>::~sp((sp<android::HWCWindow> *)&local_28);
      goto LAB_00011eee;
    }
    local_24 = *(undefined4 *)param_1;
    FUN_00011aa2(&local_20,&local_24);
    *(undefined4 *)param_1 = local_20;
    sp<android::HWCWindow>::~sp((sp<android::HWCWindow> *)&local_28);
  } while( true );
}


/* ==== find_l @ 00011f0c size=114 ==== */

/* android::HWCWindow::find_l(int) */

void __thiscall android::HWCWindow::find_l(HWCWindow *this,int param_1)

{
  sp<android::HWCWindow> *this_00;
  int *piVar1;
  int local_28 [2];
  _ListIterator a_Stack_20 [4];
  HWCWindow aHStack_1c [4];
  HWCWindow aHStack_18 [4];
  int local_14;
  
  piVar1 = *(int **)(DAT_00011f80 + 0x11f18 + DAT_00011f84);
  local_14 = *piVar1;
  local_28[0] = 0;
  firstWindow_l(aHStack_1c,a_Stack_20);
  sp<android::HWCWindow>::operator=((sp<android::HWCWindow> *)local_28,(sp *)aHStack_1c);
  this_00 = (sp<android::HWCWindow> *)aHStack_1c;
  do {
    sp<android::HWCWindow>::~sp(this_00);
    if (local_28[0] == 0) {
      *(undefined4 *)this = 0;
LAB_00011f66:
      sp<android::HWCWindow>::~sp((sp<android::HWCWindow> *)local_28);
      if (local_14 != *piVar1) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail(this);
      }
      return;
    }
    if (*(int *)(local_28[0] + 0x14) == param_1) {
      sp<android::HWCWindow>::sp((sp<android::HWCWindow> *)this,(sp *)local_28);
      goto LAB_00011f66;
    }
    nextWindow_l(aHStack_18,a_Stack_20);
    sp<android::HWCWindow>::operator=((sp<android::HWCWindow> *)local_28,(sp *)aHStack_18);
    this_00 = (sp<android::HWCWindow> *)aHStack_18;
  } while( true );
}


/* ==== find_l @ 00011f88 size=118 ==== */

/* android::HWCWindow::find_l(android::String8&) */

void __thiscall android::HWCWindow::find_l(HWCWindow *this,String8 *param_1)

{
  int iVar1;
  sp<android::HWCWindow> *this_00;
  int *piVar2;
  int local_28 [2];
  _ListIterator a_Stack_20 [4];
  HWCWindow aHStack_1c [4];
  HWCWindow aHStack_18 [4];
  int local_14;
  
  piVar2 = *(int **)(DAT_00012000 + 0x11f94 + DAT_00012004);
  local_14 = *piVar2;
  local_28[0] = 0;
  firstWindow_l(aHStack_1c,a_Stack_20);
  sp<android::HWCWindow>::operator=((sp<android::HWCWindow> *)local_28,(sp *)aHStack_1c);
  this_00 = (sp<android::HWCWindow> *)aHStack_1c;
  do {
    sp<android::HWCWindow>::~sp(this_00);
    if (local_28[0] == 0) {
      *(undefined4 *)this = 0;
LAB_00011fe6:
      sp<android::HWCWindow>::~sp((sp<android::HWCWindow> *)local_28);
      if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail(this);
      }
      return;
    }
    iVar1 = strcmp(*(char **)(local_28[0] + 8),*(char **)param_1);
    if (iVar1 == 0) {
      sp<android::HWCWindow>::sp((sp<android::HWCWindow> *)this,(sp *)local_28);
      goto LAB_00011fe6;
    }
    nextWindow_l(aHStack_18,a_Stack_20);
    sp<android::HWCWindow>::operator=((sp<android::HWCWindow> *)local_28,(sp *)aHStack_18);
    this_00 = (sp<android::HWCWindow> *)aHStack_18;
  } while( true );
}


/* ==== screenWindowCreated @ 00012008 size=160 ==== */

/* android::HWCWindow::screenWindowCreated(_screen_window*) */

void android::HWCWindow::screenWindowCreated(_screen_window *param_1)

{
  int iVar1;
  int *piVar2;
  Autolock aAStack_24 [4];
  undefined4 local_20;
  _screen_context *local_1c;
  HWCWindow *local_18;
  int local_14;
  
  piVar2 = *(int **)(DAT_000120a8 + 0x12014 + DAT_000120ac);
  local_14 = *piVar2;
  Mutex::Autolock::Autolock(aAStack_24,*(Mutex **)(DAT_000120a8 + 0x12014 + DAT_000120b0));
  android::String8::String8((String8 *)&local_20);
  getWindowName(param_1,(String8 *)&local_20);
  local_1c = (_screen_context *)0x0;
  iVar1 = screen_get_window_property_pv(param_1,0x5f,&local_1c);
  if (iVar1 != 0) {
    __android_log_print(6,DAT_000120b4 + 0x12050,DAT_000120b8 + 0x12052,param_1);
  }
  find_l((HWCWindow *)&local_18,(String8 *)&local_20);
  if (local_18 == (HWCWindow *)0x0) {
    __android_log_print(6,DAT_000120bc + 0x1207a,DAT_000120c0 + 0x1207c,param_1,local_20);
    makeInvisible(param_1,local_1c);
  }
  else {
    setWindow_l(local_18,param_1,local_1c);
  }
  sp<android::HWCWindow>::~sp((sp<android::HWCWindow> *)&local_18);
  android::String8::~String8((String8 *)&local_20);
  Mutex::Autolock::~Autolock(aAStack_24);
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== getHWCWindow @ 000120c4 size=178 ==== */

/* android::HWCWindow::getHWCWindow(android::String8&) */

void android::HWCWindow::getHWCWindow(String8 *param_1)

{
  HWCWindow *this;
  undefined4 *puVar1;
  String8 *in_r1;
  int *piVar2;
  int iVar3;
  String8 *local_24;
  Autolock aAStack_20 [4];
  int local_1c;
  
  iVar3 = DAT_00012178 + 0x120d6;
  piVar2 = *(int **)(iVar3 + DAT_0001217c);
  local_1c = *piVar2;
  Mutex::Autolock::Autolock(aAStack_20,*(Mutex **)(iVar3 + DAT_00012180));
  find_l((HWCWindow *)param_1,in_r1);
  if (*(int *)param_1 == 0) {
    this = operator_new(0x30);
    HWCWindow(this,in_r1);
    if (this != (HWCWindow *)0x0) {
      android::RefBase::incStrong(this);
    }
    if (*(void **)param_1 != (void *)0x0) {
      android::RefBase::decStrong(*(void **)param_1);
    }
    *(HWCWindow **)param_1 = this;
    local_24 = in_r1;
    if (this != (HWCWindow *)0x0) {
      local_24 = (String8 *)android::RefBase::createWeak(this);
    }
    iVar3 = *(int *)(*(int *)(iVar3 + DAT_00012184) + 4);
    puVar1 = operator_new(0x10);
    *puVar1 = this;
    puVar1[1] = local_24;
    if (this != (HWCWindow *)0x0) {
      android::RefBase::weakref_type::incWeak(local_24);
    }
    puVar1[3] = iVar3;
    puVar1[2] = *(undefined4 *)(iVar3 + 8);
    *(undefined4 **)(*(int *)(iVar3 + 8) + 0xc) = puVar1;
    *(undefined4 **)(iVar3 + 8) = puVar1;
    if (this != (HWCWindow *)0x0) {
      android::RefBase::weakref_type::decWeak(local_24);
    }
  }
  Mutex::Autolock::~Autolock(aAStack_20);
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(param_1);
  }
  return;
}


/* ==== commit @ 00012188 size=138 ==== */

/* android::HWCWindow::commit() */

void android::HWCWindow::commit(void)

{
  sp<android::HWCWindow> *this;
  int iVar1;
  int *piVar2;
  char *pcVar3;
  HWCWindow *local_28;
  Autolock aAStack_24 [4];
  _ListIterator a_Stack_20 [4];
  HWCWindow aHStack_1c [4];
  HWCWindow aHStack_18 [4];
  int local_14;
  
  iVar1 = DAT_00012214 + 0x12196;
  piVar2 = *(int **)(iVar1 + DAT_00012218);
  local_14 = *piVar2;
  Mutex::Autolock::Autolock(aAStack_24,*(Mutex **)(iVar1 + DAT_0001221c));
  pcVar3 = *(char **)(iVar1 + DAT_00012220);
  if (*pcVar3 != '\0') {
    local_28 = (HWCWindow *)0x0;
    firstWindow_l(aHStack_1c,a_Stack_20);
    sp<android::HWCWindow>::operator=((sp<android::HWCWindow> *)&local_28,(sp *)aHStack_1c);
    this = (sp<android::HWCWindow> *)aHStack_1c;
    while( true ) {
      sp<android::HWCWindow>::~sp(this);
      if (local_28 == (HWCWindow *)0x0) break;
      if (*(int *)(local_28 + 0xc) != 0) {
        if (local_28[0x18] == (HWCWindow)0x0) {
          setInvisible_l(local_28);
        }
        else {
          commit_l(local_28);
        }
      }
      local_28[0x18] = (HWCWindow)0x0;
      nextWindow_l(aHStack_18,a_Stack_20);
      sp<android::HWCWindow>::operator=((sp<android::HWCWindow> *)&local_28,(sp *)aHStack_18);
      this = (sp<android::HWCWindow> *)aHStack_18;
    }
    *pcVar3 = '\0';
    sp<android::HWCWindow>::~sp((sp<android::HWCWindow> *)&local_28);
  }
  Mutex::Autolock::~Autolock(aAStack_24);
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== prepare @ 00012224 size=384 ==== */

/* android::HWCWindow::prepare(hwc_display_contents_1*) */

void android::HWCWindow::prepare(hwc_display_contents_1 *param_1)

{
  sp<android::HWCWindow> *psVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int local_48 [2];
  Autolock aAStack_40 [4];
  _ListIterator a_Stack_3c [4];
  HWCWindow aHStack_38 [4];
  HWCWindow aHStack_34 [4];
  int local_30;
  HWCWindow aHStack_2c [4];
  HWCWindow aHStack_28 [4];
  int local_24;
  
  iVar6 = DAT_000123a4 + 0x12234;
  piVar4 = *(int **)(iVar6 + DAT_000123a8);
  local_24 = *piVar4;
  if ((param_1 != (hwc_display_contents_1 *)0x0) && (*(int *)(param_1 + 0xc) << 0x1f < 0)) {
    Mutex::Autolock::Autolock(aAStack_40,*(Mutex **)(iVar6 + DAT_000123ac));
    local_48[0] = 0;
    **(undefined1 **)(iVar6 + DAT_000123b0) = 1;
    firstWindow_l(aHStack_38,a_Stack_3c);
    sp<android::HWCWindow>::operator=((sp<android::HWCWindow> *)local_48,(sp *)aHStack_38);
    psVar1 = (sp<android::HWCWindow> *)aHStack_38;
    while( true ) {
      sp<android::HWCWindow>::~sp(psVar1);
      if (local_48[0] == 0) break;
      *(undefined1 *)(local_48[0] + 0x18) = 0;
      *(undefined1 *)(local_48[0] + 0x19) = 0;
      nextWindow_l(aHStack_34,a_Stack_3c);
      sp<android::HWCWindow>::operator=((sp<android::HWCWindow> *)local_48,(sp *)aHStack_34);
      psVar1 = (sp<android::HWCWindow> *)aHStack_34;
    }
    iVar6 = DAT_000123b4 + 0x1229c;
    iVar8 = DAT_000123b8 + 0x1229e;
    for (uVar7 = 0; uVar7 < *(uint *)(param_1 + 0x10); uVar7 = uVar7 + 1) {
      if (*(int *)(param_1 + uVar7 * 100 + 0x60) != 0) {
        find_l((HWCWindow *)&local_30,*(int *)(param_1 + uVar7 * 100 + 0x60));
        if (*(int *)(local_30 + 0xc) != 0) {
          if (*(int *)(param_1 + uVar7 * 100 + 0x1c) << 0x1f < 0) {
            __android_log_print(5,iVar6,iVar8,*(undefined4 *)(local_30 + 0x14),
                                *(undefined4 *)(local_30 + 8));
          }
          else {
            *(undefined4 *)(param_1 + uVar7 * 100 + 0x14) = 1;
            *(uint *)(param_1 + uVar7 * 100 + 0x18) = *(uint *)(param_1 + uVar7 * 100 + 0x18) | 2;
          }
        }
        if ((((*(char *)(local_30 + 0x1a) == '\0') ||
             (*(int *)(local_30 + 0x1c) != *(int *)(param_1 + uVar7 * 100 + 0x24))) ||
            (*(int *)(local_30 + 0x20) != *(int *)(param_1 + uVar7 * 100 + 0x3c))) ||
           (((*(int *)(local_30 + 0x28) != *(int *)(param_1 + uVar7 * 100 + 0x44) ||
             (*(int *)(local_30 + 0x24) != *(int *)(param_1 + uVar7 * 100 + 0x40))) ||
            (*(int *)(local_30 + 0x2c) != *(int *)(param_1 + uVar7 * 100 + 0x48))))) {
          *(undefined1 *)(local_30 + 0x19) = 1;
          *(undefined4 *)(local_30 + 0x1c) = *(undefined4 *)(param_1 + uVar7 * 100 + 0x24);
          uVar2 = *(undefined4 *)(param_1 + uVar7 * 100 + 0x40);
          uVar3 = *(undefined4 *)(param_1 + uVar7 * 100 + 0x44);
          uVar5 = *(undefined4 *)(param_1 + uVar7 * 100 + 0x48);
          *(undefined4 *)(local_30 + 0x20) = *(undefined4 *)(param_1 + uVar7 * 100 + 0x3c);
          *(undefined4 *)(local_30 + 0x24) = uVar2;
          *(undefined4 *)(local_30 + 0x28) = uVar3;
          *(undefined4 *)(local_30 + 0x2c) = uVar5;
        }
        *(undefined1 *)(local_30 + 0x18) = 1;
        sp<android::HWCWindow>::~sp((sp<android::HWCWindow> *)&local_30);
      }
    }
    firstWindow_l(aHStack_2c,a_Stack_3c);
    sp<android::HWCWindow>::operator=((sp<android::HWCWindow> *)local_48,(sp *)aHStack_2c);
    psVar1 = (sp<android::HWCWindow> *)aHStack_2c;
    while( true ) {
      sp<android::HWCWindow>::~sp(psVar1);
      if (local_48[0] == 0) break;
      *(undefined1 *)(local_48[0] + 0x1a) = *(undefined1 *)(local_48[0] + 0x18);
      nextWindow_l(aHStack_28,a_Stack_3c);
      sp<android::HWCWindow>::operator=((sp<android::HWCWindow> *)local_48,(sp *)aHStack_28);
      psVar1 = (sp<android::HWCWindow> *)aHStack_28;
    }
    sp<android::HWCWindow>::~sp((sp<android::HWCWindow> *)local_48);
    Mutex::Autolock::~Autolock(aAStack_40);
  }
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== screenWindowDestroyed @ 000123bc size=140 ==== */

/* android::HWCWindow::screenWindowDestroyed(_screen_window*) */

void android::HWCWindow::screenWindowDestroyed(_screen_window *param_1)

{
  sp<android::HWCWindow> *this;
  int *piVar1;
  HWCWindow *local_28;
  Autolock aAStack_24 [4];
  _ListIterator a_Stack_20 [4];
  HWCWindow aHStack_1c [4];
  HWCWindow aHStack_18 [4];
  int local_14;
  
  piVar1 = *(int **)(DAT_00012448 + 0x123c8 + DAT_0001244c);
  local_14 = *piVar1;
  Mutex::Autolock::Autolock(aAStack_24,*(Mutex **)(DAT_00012448 + 0x123c8 + DAT_00012450));
  local_28 = (HWCWindow *)0x0;
  firstWindow_l(aHStack_1c,a_Stack_20);
  sp<android::HWCWindow>::operator=((sp<android::HWCWindow> *)&local_28,(sp *)aHStack_1c);
  this = (sp<android::HWCWindow> *)aHStack_1c;
  do {
    sp<android::HWCWindow>::~sp(this);
    if (local_28 == (HWCWindow *)0x0) {
      __android_log_print(6,DAT_00012454 + 0x12428,DAT_00012458 + 0x1242a,param_1);
LAB_0001242c:
      sp<android::HWCWindow>::~sp((sp<android::HWCWindow> *)&local_28);
      Mutex::Autolock::~Autolock(aAStack_24);
      if (local_14 != *piVar1) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
    if (*(_screen_window **)(local_28 + 0xc) == param_1) {
      setWindow_l(local_28,(_screen_window *)0x0,(_screen_context *)0x0);
      goto LAB_0001242c;
    }
    nextWindow_l(aHStack_18,a_Stack_20);
    sp<android::HWCWindow>::operator=((sp<android::HWCWindow> *)&local_28,(sp *)aHStack_18);
    this = (sp<android::HWCWindow> *)aHStack_18;
  } while( true );
}


/* ==== ~Mutex @ 0001245c size=26 ==== */

/* android::Mutex::~Mutex() */

Mutex * __thiscall android::Mutex::~Mutex(Mutex *this)

{
  int iVar1;
  
  iVar1 = pthread_mutex_destroy((pthread_mutex_t *)this);
  if (iVar1 != 0) {
    android::Mutex::report_error((char *)this,DAT_00012478 + 0x12470);
  }
  return this;
}


/* ==== ~List @ 0001247c size=68 ==== */

/* android::List<android::wp<android::HWCWindow> >::~List() */

List<android::wp<android::HWCWindow>> * __thiscall
android::List<android::wp<android::HWCWindow>>::~List(List<android::wp<android::HWCWindow>> *this)

{
  int *piVar1;
  int *piVar2;
  
  *(int *)this = *(int *)(DAT_000124c0 + 0x12488 + DAT_000124c4) + 8;
  piVar1 = *(int **)(*(int *)(this + 4) + 0xc);
  while (piVar1 != *(int **)(this + 4)) {
    piVar2 = (int *)piVar1[3];
    if (*piVar1 != 0) {
      android::RefBase::weakref_type::decWeak((void *)piVar1[1]);
    }
    operator_delete(piVar1);
    piVar1 = piVar2;
  }
  piVar1[2] = (int)piVar1;
  *(int *)(*(int *)(this + 4) + 0xc) = *(int *)(this + 4);
  if (*(void **)(this + 4) != (void *)0x0) {
    operator_delete__(*(void **)(this + 4));
  }
  return this;
}


/* ==== ~List @ 000124c8 size=18 ==== */

/* android::List<android::wp<android::HWCWindow> >::~List() */

List<android::wp<android::HWCWindow>> * __thiscall
android::List<android::wp<android::HWCWindow>>::~List(List<android::wp<android::HWCWindow>> *this)

{
  ~List(this);
  operator_delete(this);
  return this;
}


/* ==== Autolock @ 000124dc size=32 ==== */

/* android::Mutex::Autolock::Autolock(android::Mutex&) */

Autolock * __thiscall android::Mutex::Autolock::Autolock(Autolock *this,Mutex *param_1)

{
  int iVar1;
  
  *(Mutex **)this = param_1;
  iVar1 = pthread_mutex_lock((pthread_mutex_t *)param_1);
  if (iVar1 != 0) {
    android::Mutex::report_error((char *)param_1,DAT_000124fc + 0x124f6);
  }
  return this;
}


/* ==== ~Autolock @ 00012500 size=30 ==== */

/* android::Mutex::Autolock::~Autolock() */

Autolock * __thiscall android::Mutex::Autolock::~Autolock(Autolock *this)

{
  int iVar1;
  pthread_mutex_t *__mutex;
  
  __mutex = *(pthread_mutex_t **)this;
  iVar1 = pthread_mutex_unlock(__mutex);
  if (iVar1 != 0) {
    android::Mutex::report_error(__mutex->__size,DAT_00012520 + 0x12518);
  }
  return this;
}


/* ==== ~sp @ 00012524 size=18 ==== */

/* android::sp<android::HWCWindow>::~sp() */

sp<android::HWCWindow> * __thiscall
android::sp<android::HWCWindow>::~sp(sp<android::HWCWindow> *this)

{
  if (*(void **)this != (void *)0x0) {
    android::RefBase::decStrong(*(void **)this);
  }
  return this;
}


/* ==== sp @ 00012536 size=20 ==== */

/* android::sp<android::HWCWindow>::sp(android::sp<android::HWCWindow> const&) */

sp<android::HWCWindow> * __thiscall
android::sp<android::HWCWindow>::sp(sp<android::HWCWindow> *this,sp *param_1)

{
  void *pvVar1;
  
  pvVar1 = *(void **)param_1;
  *(void **)this = pvVar1;
  if (pvVar1 != (void *)0x0) {
    android::RefBase::incStrong(pvVar1);
  }
  return this;
}


/* ==== operator= @ 0001254a size=32 ==== */

/* android::sp<android::HWCWindow>::TEMPNAMEPLACEHOLDERVALUE(android::sp<android::HWCWindow> const&)
    */

sp<android::HWCWindow> * __thiscall
android::sp<android::HWCWindow>::operator=(sp<android::HWCWindow> *this,sp *param_1)

{
  void *pvVar1;
  
  pvVar1 = *(void **)param_1;
  if (pvVar1 != (void *)0x0) {
    android::RefBase::incStrong(pvVar1);
  }
  if (*(void **)this != (void *)0x0) {
    android::RefBase::decStrong(*(void **)this);
  }
  *(void **)this = pvVar1;
  return this;
}


/* ==== promote @ 0001256a size=32 ==== */

/* android::wp<android::HWCWindow>::promote() const */

void android::wp<android::HWCWindow>::promote(void)

{
  int *in_r0;
  int iVar1;
  int *in_r1;
  
  *in_r0 = 0;
  if ((*in_r1 != 0) &&
     (iVar1 = android::RefBase::weakref_type::attemptIncStrong((void *)in_r1[1]), iVar1 != 0)) {
    *in_r0 = *in_r1;
  }
  return;
}


/* ==== _fini @ 0001258c size=8 ==== */

void _fini(void)

{
  return;
}


