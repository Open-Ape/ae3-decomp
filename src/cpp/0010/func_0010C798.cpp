#include "common.h"

extern "C" void *memset(void *, int, unsigned int);

struct _List_node_base {
    _List_node_base *_M_next;
    _List_node_base *_M_prev;
};
struct _List_iterator {
    _List_node_base *_M_node;
    _List_iterator(_List_node_base *x) : _M_node(x) {}
    _List_iterator(const _List_iterator &x) : _M_node(x._M_node) {}
};
struct Obj_10C798;
struct List_10C798;
extern "C" _List_node_base *func_0044E49C(List_10C798 *, Obj_10C798 *const &);
struct List_10C798 {
    _List_node_base *_M_node;
    _List_iterator end() { return _M_node; }
    _List_iterator insert(_List_iterator pos, Obj_10C798 *const &x)
    {
        _List_node_base *tmp = func_0044E49C(this, x);
        tmp->_M_next = pos._M_node;
        tmp->_M_prev = pos._M_node->_M_prev;
        pos._M_node->_M_prev->_M_next = tmp;
        pos._M_node->_M_prev = tmp;
        return tmp;
    }
    void push_back(Obj_10C798 *const &x) { insert(end(), x); }
};

extern "C" List_10C798 *D_00630278;
extern "C" u8 D_006A3550[];

struct Obj_10C798 {
    void *vtbl;
    u8 data[0x20];
    s32 p24;
    s32 p28;
    s32 p2C;
    s32 p30;
    s32 p34;
    bool b38;
    bool b39;
    bool b3A;
};

extern "C" void func_0010C798(Obj_10C798 *self)
{
    self->p28 = 0;
    self->vtbl = D_006A3550;
    self->p30 = 0;
    self->b38 = 0;
    self->p24 = 0;
    self->p2C = 0;
    self->b3A = 0;
    self->b39 = 0;
    memset(self->data, 0, sizeof(self->data));
    self->p34 = -1;
    Obj_10C798 *tmp = self;
    D_00630278->push_back(tmp);
}
