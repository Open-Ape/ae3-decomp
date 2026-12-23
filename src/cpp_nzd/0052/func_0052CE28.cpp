#include "common.h"

/* matching device: -mno-check-zero-division for the two constant remainders. */
/* Field names are inferred from frame ranges and the two scrolling lists. */
struct Name { char text[32]; };
struct Header { u8 pad[8]; f32 end; };
struct Model { Header *head; };
struct Tween { f32 value, step, target; s32 mode; f32 rate; u8 wrap; };
struct Item {
    u8 pad[0x20];
    bool flag20, flag21, flag22, flag23, flag24;
    u8 pad25[3];
    f32 frame, start, end;
    u8 pad34[8];
    bool flag3C;
    u8 pad3D[3];
    Tween fade, x, y;
    Model *model;
    void reset() {
        f32 last = model->head->end - 1.f;
        start = 1.f;
        end = last;
    }
    void select(f32 value) {
        flag23 = 0;
        frame = end = value;
        start = 1.f;
        flag20 = 0;
        flag21 = 0;
        flag22 = 0;
    }
};
struct Menu;
struct Vtable { void (*update)(Menu *); };
struct Menu {
    Vtable *vt;
    u8 pad04[0xAC];
    s32 arg;
    u8 padB4[0x4C], enabled[15], pad10F[3], open, pad113;
    void *page;
    u8 pad118[0x2C];
    s32 busy;
    u8 pad148[0x68];
    void *task;
    u8 initialized, pad1B5[0xB];
    Name n1C0, n1E0, n200, n220, n240, lower, upper, n2A0, n2C0, n2E0;
    u8 top;
    s32 index, second, pos, step, pos2, step2;
    u8 twoRows;
};
struct Entry { u8 pad[12]; const char *name; };

extern "C" {
extern Entry D_00692288[];
void func_0029B0C8(Menu *);
s32 func_00388858(void **);
void func_00388780(void **);
Item *func_002A8F60(void *, const Name &);
Item *func_002A91D8(void *, const char *);
void func_002A8930(Item *, s32);
void func_0038E364(Model *, s32);
void func_0038D280(Model *);
void func_002A89A0(Item *, const char *, f32);
char *strcpy(char *, const char *);
unsigned strlen(const char *);
void func_002A88C0(Item *, const char *, s32);
s32 func_0038E408(Model *, const char *);
void func_0038F180(Model *, s32, f32);
void func_0038F8EC(Model *, s32, f32, f32, f32);
void func_0038DAC8(Model *, s32, s32);
void func_0038DA38(Model *, s32, s32);
void func_00297710(void *, s32, s32, Menu *);
void func_0029ACDC(Menu *, void *);
void func_0029B0F4(Menu *);
}

static inline void numbered(char *text, int i, int n)
{
    strcpy(text, D_00692288[i].name);
    /* matching device: add the EE address to the length in the return register. */
    char *end = (char *)(strlen(text) + (u32)text);
    end[-1] = '0' + n;
}

extern "C" void func_0052CE28(Menu *self)
{
    char text[32];
    Item *p;
    func_0029B0C8(self);
    if (func_00388858(&self->task)) {
        func_00388780(&self->task);
        return;
    }
    if (!self->initialized) {
        p = func_002A8F60(self->page, self->n1C0);
        if (p) {
            func_002A8930(p, 1);
            p->flag21 = 0;
            p->reset();
            p->fade.target = 1.f;
            p->fade.step = 0.1f;
            p->flag24 = 1;
            func_0038E364(p->model, 7);
        }
        p = func_002A8F60(self->page, self->n1E0);
        if (p) {
            func_002A8930(p, 1);
            p->reset();
            p->flag3C = 1;
            p->fade.step = 0.1f;
            p->fade.target = 1.f;
            p->flag24 = 1;
        }
        p = func_002A8F60(self->page, self->n220);
        if (p) {
            func_002A8930(p, 1);
            p->reset();
        }
        p = func_002A8F60(self->page, self->n240);
        if (p) {
            func_002A8930(p, 1);
            p->reset();
            p->y.value = p->y.target = -0.5f;
            p->y.mode = 1;
            p->y.rate = 0.3f;
            p->x.rate = 0.3f;
            p->x.mode = 1;
            p->x.value = p->x.target = 0.2f;
        }
        p = func_002A91D8(self->page, self->n2C0.text);
        if (p) {
            func_002A8930(p, 0);
            p->x.target = p->x.value = -0.148f;
        }
        p = func_002A91D8(self->page, self->n2E0.text);
        if (p) {
            func_002A8930(p, 0);
            p->x.target = p->x.value = 0.023f;
            p->y.mode = 1;
            p->y.rate = 0.3f;
        }
        if (self->twoRows) {
            p = func_002A8F60(self->page, self->n200);
            if (p) {
                func_002A8930(p, 1);
                p->reset();
                p->flag3C = 1;
                p->fade.step = 0.1f;
                p->fade.target = 1.f;
                p->flag24 = 1;
            }
            p = func_002A8F60(self->page, self->n2A0);
            if (p) {
                func_002A8930(p, 1);
                /* matching device: share the integer one between the flag and tween mode. */
                s32 on = 1;
                p->flag24 = on;
                p->reset();
                p->fade.target = 0.5f;
                p->fade.step = 0.1f;
                p->y.value = p->y.target = 0.6f;
                p->y.rate = 0.3f;
                p->y.mode = on;
                func_0038E364(p->model, 7);
            }
            p = func_002A8F60(self->page, self->lower);
            if (p) {
                func_002A8930(p, 1);
                /* matching device: share the integer one between the flag and tween mode. */
                s32 on = 1;
                p->fade.value = 0.2f;
                p->select(self->pos2);
                p->flag24 = on;
                p->y.mode = on;
                p->fade.step = 0.05f;
                p->y.rate = 0.3f;
                p->y.value = p->y.target = 0.6f;
                p->fade.target = 1.f;
                func_0038D280(p->model);
                for (s32 i = 8; i < 15; ++i) {
                    if (!self->enabled[i]) {
                        func_002A89A0(p, D_00692288[i].name, 1.f);
                        for (s32 n = 1; n < 3; ++n) {
                            numbered(text, i, n);
                            func_002A88C0(p, text, 0);
                        }
                    }
                }
            }
        }
        p = func_002A8F60(self->page, self->upper);
        if (p) {
            func_002A8930(p, 1);
            p->select(self->pos);
            p->flag24 = 1;
            p->fade.step = 0.05f;
            p->fade.target = 1.f;
            p->fade.value = 0;
            for (s32 i = 0; i < 8; ++i) {
                if (!self->enabled[i])
                    func_002A89A0(p, D_00692288[i].name, 1.f);
            }
        }
        self->initialized = 1;
    }

    self->vt->update(self);
    if ((self->pos - 25) % 80 != self->index * 10) {
        self->pos += self->step;
        if (self->pos < 25)
            self->pos += 80;
        else if (self->pos >= 105)
            self->pos = 25;
    }
    if ((self->pos2 - 25) % 70 != self->second * 10 - 80) {
        self->pos2 += self->step2;
        if (self->pos2 < 25)
            self->pos2 += 70;
        else if (self->pos2 >= 95)
            self->pos2 = 25;
    }

    if (!self->busy) {
        if (self->top) {
            p = func_002A8F60(self->page, self->n240);
            if (p) {
                p->y.target = -0.6f;
                p->x.target = 0.35f;
            }
            p = func_002A8F60(self->page, self->n1C0);
            if (p)
                p->fade.target = 1.f;
            p = func_002A8F60(self->page, self->n1E0);
            if (p) {
                p->y.target = 0.f;
                p->y.step = 0.05f;
                p->fade.target = 1.f;
            }
            p = func_002A8F60(self->page, self->upper);
            if (p)
                p->fade.target = 1.f;
            if (self->twoRows) {
                p = func_002A8F60(self->page, self->n2A0);
                if (p) {
                    p->fade.target = 0.5f;
                    p->y.target = 0.6f;
                }
                p = func_002A8F60(self->page, self->lower);
                if (p) {
                    p->fade.target = 0.2f;
                    p->y.target = 0.6f;
                }
                p = func_002A8F60(self->page, self->n200);
                if (p)
                    p->fade.target = 1.f;
            }
            p = func_002A8F60(self->page, self->n2C0);
            if (p) {
                func_002A8930(p, 1);
                p->end = p->frame = self->index;
            }
            p = func_002A8F60(self->page, self->n2E0);
            if (p) {
                func_002A8930(p, 0);
                p->y.target = 0.f;
            }
        } else {
            p = func_002A8F60(self->page, self->n1E0);
            if (p) {
                p->y.target = 0.6f;
                p->y.step = 0.05f;
                p->fade.target = 1.f;
            }
            p = func_002A8F60(self->page, self->n240);
            if (p) {
                p->y.target = -0.36f;
                p->x.target = 0.05f;
            }
            p = func_002A8F60(self->page, self->n1C0);
            if (p)
                p->fade.target = 0.5f;
            p = func_002A8F60(self->page, self->n2A0);
            if (p) {
                p->fade.target = 1.f;
                p->y.target = 0.6f;
            }
            p = func_002A8F60(self->page, self->upper);
            if (p)
                p->fade.target = 0.2f;
            p = func_002A8F60(self->page, self->lower);
            if (p) {
                p->fade.target = 1.f;
                p->y.target = 0.6f;
            }
            p = func_002A8F60(self->page, self->n200);
            if (p)
                p->fade.target = 1.f;
            p = func_002A8F60(self->page, self->n2C0);
            if (p)
                func_002A8930(p, 0);
            p = func_002A8F60(self->page, self->n2E0);
            if (p) {
                func_002A8930(p, 1);
                p->y.target = 0.f;
                p->end = p->frame = self->second - 8;
            }
        }
    }

    p = func_002A8F60(self->page, self->upper);
    if (p) {
        for (s32 i = 0; i < 8; ++i) {
            s32 id = func_0038E408(p->model, D_00692288[i].name);
            s32 frame = self->pos;
            if (i < 3) {
                if (frame >= 80)
                    frame -= 80;
            } else if (i >= 6) {
                if (frame < 36)
                    frame += 80;
            }
            bool visible = frame <= i * 10 + 45 && frame >= i * 10 + 5;
            func_0038F180(p->model, id, frame);
            func_0038F8EC(p->model, id, frame, 1.f, 1.f);
            if (!visible)
                func_0038DAC8(p->model, id, 4);
            else
                func_0038DA38(p->model, id, 4);
        }
    }
    if (self->twoRows) {
        Item *row;
        row = func_002A8F60(self->page, self->lower);
        if (row) {
            for (s32 i = 8; i < 15; ++i) {
                s32 frame = self->pos2;
                if (i < 11 && self->pos2 >= 70)
                    frame = self->pos2 - 70;
                if (i >= 13 && self->pos2 < 36)
                    frame = self->pos2 + 70;
                bool visible = frame <= i * 10 - 35 && frame >= i * 10 - 75;
                for (s32 n = 0; n < 3; ++n) {
                    numbered(text, i, n);
                    s32 id = func_0038E408(row->model, text);
                    if (id < 0)
                        break;
                    func_0038F180(row->model, id, frame);
                    func_0038F8EC(row->model, id, frame, 1.f, 1.f);
                    if (!visible || (n > 0 && self->enabled[i] == 0))
                        func_0038DAC8(row->model, id, 4);
                    else
                        func_0038DA38(row->model, id, 4);
                }
            }
        }
    }
    if (self->open) {
        void *child = ::operator new(0x150);
        func_00297710(child, 1, self->arg, self);
        func_0029ACDC(self, child);
        p = func_002A8F60(self->page, self->n1E0);
        if (p)
            p->fade.target = 0.f;
        p = func_002A8F60(self->page, self->n200);
        if (p)
            p->fade.target = 0.f;
        p = func_002A8F60(self->page, self->n220);
        if (p)
            p->end = 0.f;
        if (self->top) {
            p = func_002A8F60(self->page, self->n2A0);
            if (p)
                p->fade.target = 0.f;
            p = func_002A8F60(self->page, self->lower);
            if (p)
                p->fade.target = 0.f;
        } else {
            p = func_002A8F60(self->page, self->n1C0);
            if (p)
                p->fade.target = 0.f;
            p = func_002A8F60(self->page, self->upper);
            if (p)
                p->fade.target = 0.f;
            p = func_002A8F60(self->page, self->n240);
            if (p) {
                p->y.target = -0.60999995f;
                p->x.target = 0.05f;
            }
            p = func_002A8F60(self->page, self->n2A0);
            if (p)
                p->y.target = 0.35f;
            p = func_002A8F60(self->page, self->lower);
            if (p)
                p->y.target = 0.35f;
            p = func_002A8F60(self->page, self->n2E0);
            if (p)
                p->y.target = -0.25f;
        }
        self->open = 0;
    }
    func_0029B0F4(self);
}
