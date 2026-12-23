#include "common.h"

/* Layout inferred from the panel update, resource lookups and navigation bounds. */
struct Name { u128 lo, hi; };
struct Cursor { void *data; };
struct Owner { u8 pad[0x114]; void *group; };
struct Panel {
    void *vt;
    u8 closed, pad5[3];
    Owner *owner;
    u8 padC[8];
    s32 page;
    u8 pad18[0x48];
    Name close;
    u8 pad80[0x40];
    Name change;
    u8 padE0[0x68];
    s32 key, pending, current;
    u8 ready, active, pad156[2];
    s32 base, unk15C, index, count;
    f32 scale;
};

extern "C" {
extern char D_00699D38[];
extern const char D_006F0AC0[], D_006F0C20[], D_006F0BE0[];
void func_002A7CF0(f32 *);
void Octaword_fromText(Name *, const char *);
void *func_002A8F60(void *, const Name *);
void func_002A88C0(void *, const char *, s32);
void func_002A8988(void *, f32, f32, f32);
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
void func_00295870(Panel *);
void func_00295A58(Panel *);
void func_00295658(Panel *, s32, s32);
s32 func_00362178(const Name &);
}

static inline void advance(Panel *self)
{
#ifdef VERSION_SCPS_15096
    /* The Japanese version goes on from the last entry to the first one. */
    if (self->count > 1) {
        if (++self->index >= self->count)
            self->index = 0;
        func_00362178(self->change);
    }
#else
    if (self->count > 1 && self->index < self->count - 1) {
        if (++self->index >= self->count)
            self->index = 0;
        func_00362178(self->change);
    }
#endif
    if (self->active)
        func_00295658(self, 0, self->count == 1);
}

extern "C" void func_00295A84(Panel *self)
{
    Name name;
    Cursor next, old;
    void *group = self->owner->group;
    func_002A7CF0(&self->scale);
    Octaword_fromText(&name, D_006F0AC0);
    void *item = func_002A8F60(group, &name);
    if (item) {
        func_002A88C0(item, D_006F0C20, self->ready);
        func_002A8988(item, self->scale, self->scale, self->scale);
    }

    void *mgr = func_00252E1C();
    void *input = D_00699D38;
    s32 action = func_0038AA78(input, 0);
    s32 id = self->page * 4 + self->index;
    if (self->current != id) {
        if (self->pending != id) {
            if (self->pending >= 0)
                func_00252CBC(mgr, self->key, self->base + self->pending);
            func_00252CA4(mgr, self->key, self->base + id);
            self->pending = id;
        }
        if (func_00252CD8(mgr, self->key, self->base + id)) {
            Cursor *incoming = &next;
            func_0026E704(incoming, func_00252CD8(mgr, self->key, self->base + id));
            void *table = func_0028A31C();
            func_0028A3D0(table, D_006F0BE0, func_0026E8D4(incoming, 0), 1);
            self->pending = -1;
            if (self->current >= 0) {
                Cursor *outgoing = &old;
                func_0026E704(outgoing, func_00252CD8(mgr, self->key, self->base + self->current));
                void *previous = func_0028A31C();
                func_0028A820(previous, D_006F0BE0, func_0026E8D4(outgoing, 0));
                func_00252CBC(mgr, self->key, self->base + self->current);
                func_0026E7D8(outgoing);
            }
            self->current = id;
            if (!self->active) {
                func_00295870(self);
#ifndef VERSION_SCPS_15096
                func_00295A58(self);
#endif
            }
            self->ready = 1;
            func_0026E7D8(incoming);
        }
    }

    if (action == 10) {
        if (self->active)
            func_00295658(self, 0, 1);
        else
            func_00295658(self, 1, 1);
    }
    if (action == 6) {
        func_00362178(self->close);
        self->closed = 1;
    } else if (action == 4 || action == 8) {
        advance(self);
    } else if (action == 3 || action == 7) {
#ifdef VERSION_SCPS_15096
        /* And back from the first entry to the last one. */
        if (self->count > 1) {
            if (--self->index < 0)
                self->index = self->count - 1;
            func_00362178(self->change);
        }
#else
        if (self->count > 1 && self->index > 0) {
            if (--self->index < 0)
                self->index = self->count - 1;
            func_00362178(self->change);
        }
#endif
        if (self->active)
            func_00295658(self, 0, self->count == 1);
    } else if (func_0038AA78(input, 0) == 5) {
        advance(self);
    }
}
