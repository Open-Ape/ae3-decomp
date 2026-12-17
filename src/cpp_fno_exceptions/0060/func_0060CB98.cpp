// func_0060CB98 (D2/D1), func_0060CD4C (D0).
/* matching device: -fno-exceptions keeps exception cleanup out of the virtual call paths. */
#include "common.h"
#include "m2c_macros.h"

struct B_0060CB98 {
    virtual void key();
    virtual ~B_0060CB98() throw();
    u8 pad[0x4CC];
};

struct Iter { void **cur; };
struct DeleteObject {};
struct iterator { void **cur; };
struct Fn {};
struct KeyCopy { s128 a, b; };

extern "C" {
int func_00221644() throw();
void func_002801EC(void *, s32) throw();
void ***func_00281870() throw();
s32 func_0028197C(void ***, const s128 *) throw();
void func_00378B3C(void **) throw();
void func_0037D6B8(void *) throw();
void func_003818F0(void *) throw();
void func_003819A4(void *, s32) throw();
void func_00603860(char *) throw();
void func_0060A184(char *) throw();
DeleteObject func_0060CF08(Iter, Iter, DeleteObject) throw();
Fn func_0060CF68(iterator, iterator, Fn) throw();
void func_0060CFBC(s32, s32) throw();
void func_0060CFDC(s32, s32) throw();
extern void *D_006999F0;
extern s32 D_006A2E98;
extern s128 D_0071C360;
extern const KeyCopy D_0071C420;
}

B_0060CB98::~B_0060CB98() throw()
{
  KeyCopy key;
  s32 *handle;
  s32 **var_a0;
  s32 secondBase;
  s32 firstBase;
  s32 var_a0_2;
  s32 var_t7;
  void **temp_v0;
  void **temp_v0_2;
  void **temp_v0_3;
  void **object;
  char *self = (char *)this;

  temp_v0 = (void **)func_00221644();
  var_t7 = 0;
  if (temp_v0 != 0)
  {
    var_t7 = (*((s32 (**)(void **, s128)) (((s8 *) (*temp_v0)) + 8)))(temp_v0, D_0071C360);
  }
  if (var_t7 != 0)
  {
    temp_v0_2 = (void **)func_00221644();
    var_a0 = 0;
    if (temp_v0_2 != 0)
    {
      var_a0 = (*((s32 **(**)(void **, s128)) (((s8 *) (*temp_v0_2)) + 8)))(temp_v0_2, D_0071C360);
    }
    func_003818F0(var_a0);
    temp_v0_3 = (void **)func_00221644();
    var_a0_2 = 0;
    if (temp_v0_3 != 0)
    {
      var_a0_2 = (*((s32 (**)(void **, s128)) (((s8 *) (*temp_v0_3)) + 8)))(temp_v0_3, D_0071C360);
    }
    func_003819A4((void *)var_a0_2, (s32)self);
  }
  handle = (s32 *)(self + 0x4CC);
  if (*handle != 0)
  {
    void ***manager = func_00281870();
    key = D_0071C420;
    func_002801EC((void *)func_0028197C(manager, &key.a), *handle);
  }
  s32 different = (s32)D_006999F0 ^ (s32)self;
  /* matching device: finish the pointer comparison before selecting the global value. */
  asm("" : "+r"(different));
  D_006999F0 = different ? D_006999F0 : 0;

  Iter first = { M2C_FIELD(self, void ***, 0x260) };
  Iter last = { M2C_FIELD(self, void ***, 0x264) };
  func_0060CF08(first, last, DeleteObject());
  iterator begin = { M2C_FIELD(self, void ***, 0x26C) };
  iterator end = { M2C_FIELD(self, void ***, 0x270) };
  func_0060CF68(begin, end, Fn());
  object = M2C_FIELD(self, void ***, 0x280);
  if (object != 0)
  {
    func_00378B3C(object);
    operator delete(object);
  }
  func_0037D6B8(self + 0x4B0);
  func_00603860(self + 0x2F0);
  func_0060A184(self + 0x284);
  secondBase = M2C_FIELD(self, s32 *, 0x26C);
  func_0060CFDC(secondBase, ((s32) ((M2C_FIELD(self, s32 *, 0x274)) - secondBase)) >> 2);
  firstBase = M2C_FIELD(self, s32 *, 0x260);
  func_0060CFBC(firstBase, ((s32) ((M2C_FIELD(self, s32 *, 0x268)) - firstBase)) >> 2);
  M2C_FIELD(self, s32 **, 0) = &D_006A2E98;
}
