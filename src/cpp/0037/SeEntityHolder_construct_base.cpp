#include "common.h"

struct Name { u128 q[2]; };
struct SeEntityHolder;
struct Child {
    u8 data[0x130];

};
extern "C" {
void SeEntityHolderData_construct(Child *, SeEntityHolder *);
extern char SeEntityHolder_vtable[];
void seEntityHolders_add(SeEntityHolder *);
}

struct SeEntityHolder {
    void *table;
    Name key;
    Child *child;
    SeEntityHolder(const Name &);
    void Init(Name name);
};

inline void SeEntityHolder::Init(Name name)
{
    key = name;
    Child *p = new Child;
    SeEntityHolderData_construct(p, this);
    child = p;
    seEntityHolders_add(this);
}

SeEntityHolder::SeEntityHolder(const Name &name)
{
    table = SeEntityHolder_vtable;
    Init(name);
}
