/* matching device: -fno-gcse keeps the menu address calculation after the loop. */
#include "common.h"

struct Name { u128 a, b; };
struct Node { Node *next, *prev; Name name; };
struct Menu { void *head; };
struct Entry { int *table; void *type; };
struct Option : Entry {
    Name name;
    bool enabled;
};
struct Control { u8 state; };

extern "C" {
extern Node **D_00630280;
extern int D_006A3578, D_006A3608, D_006A3638, D_006A35D8, D_006A35A8;
extern char D_006BA018[], D_006BA020[], D_006BA038[], D_006BA058[];
void func_0015DB9C(Menu *);
void func_0015DC24(Menu *);
void func_0015DC68(Menu *, const Entry &);
void func_0044E654(void *);
Control *func_0015C1E8();
s32 func_0015C040(Control *, s32, s32, s32, s32, Menu *);
void func_0015C0B4(Control *, const char *);
}

struct Iter { Node *node; u8 pad[12]; };
struct Label : Entry { u8 pad[8]; };

extern "C" void func_0010DB5C()
{
    struct {
        Iter it, begin, end;
        Option item;
        Name key, copy;
        Iter previous;
        Label first, second;
        Menu menu;
        Control control;
    } local;
    /* matching device: use s0 for the menu during initialization. */
    register Menu *menu asm("s0") = &local.menu;
    /* matching device: establish the menu register before construction. */
    asm("" : "+r"(menu));
    func_0015DB9C(menu);

    Node *head = *D_00630280;
    Node *begin = head->next;
    local.end.node = head;
    local.begin.node = begin;
    local.it.node = local.begin.node;
    if (local.it.node != local.end.node) {
        /* matching device: move the menu to s1 while s0 points to the item. */
        register Menu *loopMenu asm("s1") = menu;
        /* matching device: start the per-item lifetime on loop entry. */
        asm("" : "+r"(loopMenu));
        do {
            Option &item = local.item;
            item.type = D_006BA018;
            local.key = local.it.node->name;
            local.copy = local.key;
            item.name = local.copy;
            item.enabled = true;
            item.table = &D_006A3578;
            func_0015DC68(loopMenu, item);
            item.table = &D_006A3608;
            func_0044E654(&item);
            local.previous.node = local.it.node;
            local.it.node = local.it.node->next;
        } while (local.it.node != local.end.node);
    }
    Menu *tail = &local.menu;
    local.first.type = D_006BA020;
    local.first.table = &D_006A35D8;
    func_0015DC68(tail, local.first);
    local.first.table = &D_006A3638;
    local.second.type = D_006BA038;
    local.second.table = &D_006A35A8;
    func_0015DC68(tail, local.second);
    local.second.table = &D_006A3638;

    local.control = *func_0015C1E8();
    func_0015C040(&local.control, 10, 20, 160, 380, tail);
    func_0015C0B4(&local.control, D_006BA058);
    func_0015DC24(tail);
}
