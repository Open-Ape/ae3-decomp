#include "common.h"
typedef unsigned int size_t;

extern "C" void *operator_new(size_t) throw();

struct Obj_00359378 {
    virtual void update();
    bool *buf;
    s32 cap;
    s32 len;
};

/* Prepares a new connection and opens it; called once when the remote console is set up. */
extern "C" void RemoteConnection_open(Obj_00359378 *o) {
    bool *p = (bool *)operator_new(1);
    o->buf = p;
    p[0] = 0;
    o->len = 0;
    o->update();
}
