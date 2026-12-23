#include "common.h"

struct Key { s128 q[2]; };
struct Item {
    void *vtable;
    Key key;
    u8 pad[0x380 - 0x30];
    u8 data[0x80];
    Item(const Item &);
};
extern "C" {
extern u8 D_006A5E40[], PolylineEmitter_vtable[];
void func_0049FAC0(Item *, const Item *) throw();
void func_0016142C(void *) throw();
void *func_00162028(void *, s32) throw();
void func_0016AF48(void *) throw();
void *func_0049FCB0(void *, const void *) throw();
}

inline Item::Item(const Item &src)
{
    func_0049FAC0(this, &src);
    vtable = D_006A5E40;
    func_0016142C((u8 *)this + 0x50);
    func_00162028(this, (s32)&src);
    vtable = PolylineEmitter_vtable;
    func_0016AF48(data);
    if (this != &src)
        func_0049FCB0(data, src.data);
}

extern "C" Item *PolylineEmitter_clone(const Item *src, const Key &key)
{
    Item *out = new Item(*src);
    if (out) {
        out->key.q[0] = key.q[0];
        out->key.q[1] = key.q[1];
    }
    return out;
}
