#include "common.h"

/* Layout inferred from the panel controls and resource lookups. */
struct Name { u128 lo, hi; };
struct Cursor { void *data; };
struct Owner { u8 pad[0x114]; void *group; };
struct Item {
    u8 pad[0x22], flag22, pad23[0x65];
    void *model;
};
struct Tween { f32 value, step, target; s32 mode; f32 rate; u8 wrap; };
struct Panel {
    void *vt;
    u8 closed, pad5[3];
    Owner *owner;
    s32 base, count, index;
    u8 pad18[0x48];
    Name close;
    u8 pad80[0x40];
    Name change;
    u8 padE0[0x60];
    s32 first, second, key, pending, current, offset;
    u8 pad158[4], ready, closing, active;
    Tween scale, shift;
};

extern "C" {
extern char D_00699D38[];
extern const char D_006F0B08[], D_006F0B98[];
void func_002A7CF0(Tween *);
void Octaword_fromText(Name *, const char *);
Item *func_002A8F60(void *, const Name *);
Item *func_002A8FFC(void *, const char *);
void func_002A8930(Item *, s32);
void func_0038F998(void *, s32, f32, f32);
void func_0038EBB8(void *, f32, f32);
s32 func_00292F1C(s32, s32, s32, s32);
void func_00293330(Panel *, s32, s32);
void func_002944F0(Panel *);
void func_002932A0(Panel *);
void func_002932F0(Panel *);
void func_00294698(Panel *, s32);
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(s32);
void *func_00252E1C();
s32 func_0038AA78(void *, s32);
s32 func_00252CBC(void *, s32, s32);
void func_00252CA4(void *, s32, s32);
void *func_00252CD8(void *, s32, s32);
void func_0026E704(Cursor *, void *);
void func_0026E7D8(Cursor *);
void *func_0028A31C();
s32 func_0026E8D4(Cursor *, s32);
s32 func_0028A3D0(void *, const char *, s32, s32);
void func_0028A820(void *, const char *, s32);
s32 func_00362178(const Name &);
}

static inline void navigate(Panel *self, s32 dir)
{
    s32 index = func_00292F1C(self->base, self->count, self->index, dir);
    if (index != self->index) {
        self->index = index;
        func_00362178(self->change);
        func_002932A0(self);
        func_00294698(self, 0);
    }
}

extern "C" void func_002947F0(Panel *self)
{
    Name name;
    Cursor next, old;
    void *group = self->owner->group;
    void *mgr = func_00252E1C();
    s32 action = func_0038AA78(D_00699D38, 1);
    func_002A7CF0(&self->scale);
    func_002A7CF0(&self->shift);
    Item *item = func_002A8FFC(group, D_006F0B08);
    if (item)
        func_002A8930(item, self->ready);
    if (self->closing || self->closed) {
        self->closed = 1;
        return;
    }

    if (!self->active) {
        bool left = func_00292F1C(self->base, self->count, self->index, -1) != self->index;
        bool right = func_00292F1C(self->base, self->count, self->index, 1) != self->index;
        func_00293330(self, left, right);
    }
    Octaword_fromText(&name, D_006F0B08);
    item = func_002A8F60(group, &name);
    if (item) {
        f32 scale = self->scale.value;
        item->flag22 = 0;
        func_0038F998(item->model, 0, scale, scale);
        f32 shift = self->shift.value;
        func_0038EBB8(item->model, 0, shift);
    }

    if (self->current != self->index) {
        if (self->pending != self->index) {
            if (self->pending >= 0)
                func_00252CBC(mgr, self->key, self->offset + self->pending);
            func_00252CA4(mgr, self->key, self->offset + self->index);
            self->pending = self->index;
            self->ready = 0;
        }
        if (func_00252CD8(mgr, self->key, self->offset + self->index)) {
            Cursor *incoming = &next;
            func_0026E704(incoming, func_00252CD8(mgr, self->key, self->offset + self->index));
            void *table = func_0028A31C();
            func_0028A3D0(table, D_006F0B98, func_0026E8D4(incoming, 0), 1);
            self->pending = -1;
            if (self->current >= 0) {
                Cursor *outgoing = &old;
                func_0026E704(outgoing, func_00252CD8(mgr, self->key, self->offset + self->current));
                void *previous = func_0028A31C();
                func_0028A820(previous, D_006F0B98, func_0026E8D4(outgoing, 0));
                func_00252CBC(mgr, self->key, self->offset + self->current);
                func_0026E7D8(outgoing);
            }
            self->current = self->index;
            self->ready = 1;
            if (!self->active)
                func_002944F0(self);
            func_0026E7D8(incoming);
        }
    }

    if (action == 6) {
        self->closing = 1;
        self->ready = 0;
        func_00362178(self->close);
    } else if (action == 4 || action == 8 || action == 5) {
        navigate(self, 1);
    } else if (action == 3 || action == 7) {
        navigate(self, -1);
    } else if (action == 10) {
        if (self->active) {
            func_00294698(self, 0);
            func_002944F0(self);
            func_002932A0(self);
        } else {
            func_00294698(self, 1);
            if (func_0037052C(self->first) & 0xFF)
                func_001F0268(func_003704E8(self->first));
            if (func_0037052C(self->second) & 0xFF)
                func_001F0268(func_003704E8(self->second));
            func_002932F0(self);
        }
    }
}
