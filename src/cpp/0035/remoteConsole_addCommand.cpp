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
extern "C" iterator tree_find_RemoteCommand(Map *, const void *);
extern "C" void tree_makeIterator_RemoteCommand(iterator *, void *);
extern "C" int &map_get_RemoteCommand(Map *, const Key &);
extern "C" void vector_pushBack_RemoteCommand(void *, Obj *const &);

/* Makes a command known to the remote console, so that a line that starts with its name runs it; a name that exists
 * already is ignored. */
extern "C" void remoteConsole_addCommand(Obj *obj)
{
    Group *g = D_00697D28->group;
    Map *m = &g->map;
    iterator it = tree_find_RemoteCommand(m, &obj->key);
    iterator end;
    tree_makeIterator_RemoteCommand(&end, m->header);
    if (it.node == end.node) {
        map_get_RemoteCommand(m, obj->key) = (s32)obj;
        vector_pushBack_RemoteCommand(g->vec, obj);
    }
}
