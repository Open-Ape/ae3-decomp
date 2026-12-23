// CSeUnit, the settings of one sound effect. The name of the class is from the text that Dump() prints, and so are the
// names of the members that it prints. The constructor belongs to the same class: it stands directly before Dump(), and
// the two members it sets lie before and after those that Dump() prints. Both copies of it come from here.
#include "common.h"

struct Name {
    u128 lo, hi;
};

class CSeUnit {
public:
    CSeUnit(void *owner, Name name);
    void Dump();

private:
    Name name;
    s32 nBank, nReq;
    bool bLoop;
    char reverb_setting[32] __attribute__((aligned(16)));
    s32 nPriority;
    void *owner;
};

extern "C" {
/* "CSeUnit::Dump:: nBank:%d nReq:%d bLoop:%d reverb_setting:%s nPriority:%d\n" */
extern const char D_00714218[];
void func_00370560(void *, const char *); /* a debug print; it does nothing */
s32 printf(const char *, ...);
}

CSeUnit::CSeUnit(void *owner, Name name) : owner(0)
{
    func_00370560(owner, "");
    this->owner = owner;
    this->name = name;
}

void CSeUnit::Dump()
{
    printf(D_00714218, nBank, nReq, bLoop, reverb_setting, nPriority);
}
