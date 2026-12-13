#include "common.h"

typedef struct Member Member;
struct Member { void (**vtable)(Member *, int); };
typedef struct { u8 pad[0x14]; u8 *object; } Owner;

static inline void dispatch(Owner *owner, unsigned offset, int value) {
    Member *member = (Member *)(owner->object + offset);
    member->vtable[0](member, value);
}

void func_005D73B8(Owner *owner) { dispatch(owner, 0x58, 0); }
void func_005D77C0(Owner *owner) { dispatch(owner, 0x58, 1); }
void func_005F8558(Owner *owner) { dispatch(owner, 0xF74, 0); }
void func_005F9B34(Owner *owner) { dispatch(owner, 0xF74, 0); }
void func_0060A374(Owner *owner) { dispatch(owner, 0x284, 0); }
