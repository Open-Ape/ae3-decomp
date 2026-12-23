#include "common.h"
#include "m2c_macros.h"
template <typename _Iterator> class __normal_iterator
{
  protected:
    _Iterator _M_current;

  public:
    __normal_iterator() : _M_current(_Iterator())
    {
    }
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i)
    {
    }
    __normal_iterator &operator++()
    {
        ++_M_current;
        return *this;
    }
    void *&operator*() const
    {
        return *_M_current;
    }
    const _Iterator &base() const
    {
        return _M_current;
    }
};

typedef __normal_iterator<void **> iterator;

inline bool operator!=(const iterator &a, const iterator &b)
{
    return a.base() != b.base();
}

extern "C" int func_0041A3B0(void *p);

struct Fn {
    void operator()(void *p)
    {
        func_0041A3B0(p);
    }
};

extern "C" {
void _ZdlPv(void *);
s32 func_0020B944(s32);
void func_00378B88(void **);
void func_0037D6B8(void *);
Fn func_00612054(iterator, iterator, Fn);
void func_006120A8(s32, s32);
extern void *D_006A2E98;
extern void *D_006B6DF8;

void func_00611FB0(void *arg0)
{
    s32 temp_t7;
    void **temp_s0;

    M2C_FIELD(arg0, void ***, 0) = &D_006B6DF8;
    temp_s0 = M2C_FIELD(arg0, void ***, 0x2E0);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        _ZdlPv(temp_s0);
    }
    func_0020B944(M2C_FIELD(arg0, s32 *, 0x2E4));
    func_0020B944(M2C_FIELD(arg0, s32 *, 0x2E8));
    func_00612054(iterator(M2C_FIELD(arg0, void ***, 0x324)), iterator(M2C_FIELD(arg0, void ***, 0x328)), Fn());
    func_0037D6B8((u8 *)arg0 + 0x334);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x324);
    func_006120A8(temp_t7, (s32)(M2C_FIELD(arg0, s32 *, 0x32C) - temp_t7) >> 2);
    M2C_FIELD(arg0, void ***, 0) = &D_006A2E98;
    _ZdlPv(arg0);
}
}
