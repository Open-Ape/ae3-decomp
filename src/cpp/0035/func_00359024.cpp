#include "common.h"

struct Key { int value; };
struct Obj {
    u8 pad[0x14];
    Key key;
};
struct iterator {
    void *node;
    iterator() {}
    iterator(const iterator &it) : node(it.node) {}
};
struct Map { void *header; };
struct Group { s32 pad; u8 vec[12]; Map map; };
struct Manager { s32 pad[2]; Group *group; };

extern "C" Manager *D_00697D28;
extern "C" iterator func_005B3CEC(Map *, const void *);
extern "C" void func_005B4B28(iterator *, void *);
extern "C" int &func_005B4B30(Map *, const Key &);
extern "C" void func_005B4C08(void *, Obj *const &);

extern "C" void func_00359024(Obj *obj)
{
    Group *g = D_00697D28->group;
    Map *m = &g->map;
    iterator it = func_005B3CEC(m, &obj->key);
    iterator end;
    func_005B4B28(&end, m->header);
    if (it.node == end.node) {
        func_005B4B30(m, obj->key) = (s32)obj;
        func_005B4C08(g->vec, obj);
    }
}
