#include "common.h"
#include "m2c_ee_packed.h"

/* Layouts inferred from the panel's menu traversal and the child constructors. */
struct Key { u128 lo, hi; };
struct Header { u8 pad[8]; f32 end; };
struct Model { Header *head; };
struct Part {
    u8 pad[0x2C];
    f32 start, end;
    u8 pad34[0x54];
    Model *model;
};
struct Slots { u8 pad[0x1F0]; s32 index; };
struct Page { s32 pad; Slots *slots; };
struct Info { u8 pad0[8]; s32 count; u8 padC[8]; s32 first; };
struct Host;
struct HostVtable { void *pad[6]; Info *(*info)(Host *); };
struct Host { HostVtable *vt; u8 pad[0x110]; Page *page; s32 handle; };
struct Child;
struct ChildVtable { void *pad; void (*destroy)(Child *); void (*update)(Child *); };
struct Child { ChildVtable *vt; bool done; u8 pad5[15]; s32 index; };
struct Option { s32 type; const char *name; };
struct State { s32 mode; u8 pad[0x302]; u8 flags[]; };
struct Fade { f32 value, step, target; s32 mode; f32 rate; u8 wrap; };
struct Panel {
    s32 field0, count, index, fieldC;
    u8 done;
    u8 pad11[3];
    s32 kind, first;
    char name[0x40];
    Child *child;
    Host *host;
    u8 pad64[12];
    Key result;
    u8 pad90[0x40];
    Key confirm, reject, image;
    s32 handle, previous;
    const char *part;
    u8 closing;
    u8 pad13D[3];
    Fade fade;
    u8 pad158[8];
    s128 position;
    s32 delay;
};
extern "C" {
extern State D_00649910;
extern Option D_00692198[];
extern u8 D_00699D38[];
extern char D_006F0A70[], D_006F0AE8[], D_006F0AF0[], D_006F0C50[];
extern char D_006F0CA8[], D_006F0CB8[], D_006F0CC0[], D_006F0CC8[], D_006F0CD8[];
void func_001E744C(s32, s32);
void func_001E7464(s32, s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(s32, s128);
#else
void func_001E7614(s32, s128, u8);
#endif
void func_001E7708(s32, s128);
s32 func_001E8BE8(const char *, const char *, const Key *);
void func_001F0268(s32);
void func_00203660();
s32 func_0026CC60();
void func_0026CCF0(f32);
void func_00292F04(s32);
void func_0029347C(Child *, const char *, s32, s32, s32, Host *);
void func_00293C60(Child *, const char *, s32, s32, s32, Host *);
void func_00294E58(Child *, const char *, s32, s32, s32, Host *);
void func_00295F1C(Child *, const char *, s32, s32, s32, Host *);
void func_00296C8C(Panel *);
void func_002A7CF0(Fade *);
void func_002A81D4(Slots *, s32);
void func_002A8204(Slots *);
void func_002A8384(Slots *, s32);
void func_002A8930(Part *, s32);
void func_002A8988(Part *, f32, f32, f32);
Part *func_002A8F60(Page *, const Key *);
Part *func_002A8FFC(Page *, const char *);
void func_002A9084(Page *, u8);
void func_0035AB88(Key *, const char *);
s32 func_00362178(const Key *);
s32 func_003704E8(s32);
s32 func_0037052C(s32);
s32 func_0038AA78(void *, s32);
s32 sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
u32 strlen(const char *);
}
void *operator new(unsigned int);

static inline Part *lookup(Page *page, const char *name, Key &key)
{
    func_0035AB88(&key, name);
    return func_002A8F60(page, &key);
}

static inline void shade(Panel *p, Page *page, Key &key)
{
    Part *part = lookup(page, p->part, key);
    if (part)
        func_002A8988(part, p->fade.value, p->fade.value, p->fade.value);
}

static inline void release(const s32 &handle)
{
    if ((u8)func_0037052C(handle))
        func_001F0268(func_003704E8(handle));
}

static inline void resetPart(Panel *p, Key &key)
{
    Part *part = lookup(p->host->page, D_006F0C50, key);
    if (part) {
        part->start = 1.0f;
        part->end = 0.0f;
    }
}

static inline bool available(Panel *p)
{
    s32 index = p->first + p->index;
    /* matching device: finish the index before adding the state address. */
    asm("" : "+r"(index));
    return D_00649910.flags[index] != 0;
}

extern "C" void func_00296DF4(Panel *p)
{
    Key key;
    char name[128];
    Key tmp;

    if (p->done)
        return;
    if (p->closing) {
        if (!func_0026CC60()) {
            func_002A9084(p->host->page, 0);
            p->done = 1;
        }
        return;
    }

    Page *page = p->host->page;
    func_002A7CF0(&p->fade);
    shade(p, page, key);
    if (p->child) {
        p->child->vt->update(p->child);
        p->fade.target = 0.4f;
        if (p->child->done) {
            func_002A8384(page->slots, p->child->index);
            if (p->child)
                p->child->vt->destroy(p->child);
            p->child = 0;
            func_002A8204(page->slots);
            func_002A81D4(page->slots, 1);
            func_002A8930(lookup(page, p->part, key), 1);
            Part *part = lookup(page, D_006F0A70, key);
            if (part)
                part->end = part->model->head->end - 1.0f;
            func_00296C8C(p);
            shade(p, page, key);
            part = func_002A8FFC(p->host->page, D_006F0C50);
            if (part) {
                func_002A8930(part, 1);
                f32 last = part->model->head->end - 1.0f;
                part->start = 1.0f;
                part->end = last;
            }
        }
        return;
    }

    p->index = page->slots->index;
    p->fade.target = 1.0f;
    void *pad = D_00699D38;
    if (p->previous != p->index || !(u8)func_0037052C(p->handle)) {
        release(p->handle);
        s32 selected = p->index;
        s32 index = p->first + selected;
        /* matching device: complete the index before adding the state address. */
        asm("" : "+r"(index));
        if (D_00649910.flags[index]) {
            sprintf(name, D_006F0AE8, p->name, selected + 1);
            tmp = p->image;
            p->handle = func_001E8BE8(D_006F0AF0, name, &tmp);
        } else if (p->kind != 7 || selected < 29) {
            key = p->image;
            p->handle = func_001E8BE8(D_006F0AF0, D_006F0CD8, &key);
        }
        if ((u8)func_0037052C(p->handle)) {
#ifdef VERSION_SCPS_15096
            func_001E7614(func_003704E8(p->handle), p->position);
#else
            func_001E7614(func_003704E8(p->handle), p->position, 0);
#endif
            func_001E7464(func_003704E8(p->handle), 1);
            func_001E744C(func_003704E8(p->handle), 1);
            func_001E7708(func_003704E8(p->handle), m2c_ee_vec4_bits(1.1f, 1.1f, 1, 1));
        }
        p->previous = p->index;
    }
    if (func_0038AA78(pad, 0) == 6) {
        func_0026CCF0(1.0f);
        p->closing = 1;
    } else if (func_0038AA78(pad, 0) == 5) {
        if (available(p)) {
            func_00362178(&p->confirm);
            switch (p->kind) {
            case 0: {
                Child *c = (Child *)operator new(0x150);
                func_0029347C(c, p->name, p->first, p->count, p->index, p->host);
                p->child = c;
                release(p->handle);
                release(p->host->handle);
                Key *target = &tmp;
                func_0035AB88(target, p->part);
                func_002A8930(func_002A8F60(page, target), 0);
                resetPart(p, key);
                break;
            }
            case 1: {
                /* matching device: hold the selected entry in s0 across allocation. */
                register Info *info asm("s0") = p->host->vt->info(p->host);
                /* matching device: establish the entry before the child allocation. */
                asm("" : "+r"(info));
                Child *c = (Child *)operator new(0x190);
                func_00293C60(c, p->name, info->first, info->count, p->index, p->host);
                p->child = c;
                s32 first = info->first, count = info->count;
                *(s32 *)((u8 *)c + 0x158) = count;
                *(s32 *)((u8 *)c + 0x154) = first;
                release(p->handle);
                release(p->host->handle);
                Page *other = p->host->page;
                Part *part = lookup(other, D_006F0C50, key);
                if (part) {
                    part->start = 1.0f;
                    part->end = 0.0f;
                }
                break;
            }
            case 2: {
                /* matching device: hold the selected entry in s0 across allocation. */
                register Info *info asm("s0") = p->host->vt->info(p->host);
                /* matching device: establish the entry before the child allocation. */
                asm("" : "+r"(info));
                Child *c = (Child *)operator new(0x180);
                func_00294E58(c, p->name, info->first, info->count, p->index, p->host);
                p->child = c;
                s32 first = info->first, count = info->count;
                *(s32 *)((u8 *)c + 0x15C) = count;
                *(s32 *)((u8 *)c + 0x158) = first;
                release(p->handle);
                release(p->host->handle);
                resetPart(p, key);
                break;
            }
            case 3: {
                Info *info = p->host->vt->info(p->host);
                Child *c = (Child *)operator new(0x180);
                func_00295F1C(c, p->name, info->first, info->count, p->index, p->host);
                p->child = c;
                break;
            }
            case 7: {
                Option *item = &D_00692198[p->index];
                func_00203660();
                switch (item->type) {
                case 1:
                    sprintf(name, D_006F0CA8, item->name);
                    if (item->name[strlen(item->name) - 1] == '_')
                    {
                        const char *tail;
                        if (!D_00649910.mode)
                            tail = D_006F0CC0;
                        else
                            tail = D_006F0CB8;
                        strcat(name, tail);
                    }
                    func_0035AB88(&tmp, name);
                    {
                        /* matching device: the pins keep this copy in other registers than the copy in case 0, so the two
                           endings are only merged from the call on. */
                        register u128 lo asm("t6") = tmp.lo;
                        register u128 hi asm("t7") = tmp.hi;
                        /* matching device: load both halves before the first store. */
                        asm("" : "+r"(lo), "+r"(hi));
                        p->result.lo = lo;
                        p->result.hi = hi;
                    }
                    func_0026CCF0(1.0f);
                    p->closing = 1;
#ifndef VERSION_SCPS_15096
                    func_00292F04(p->index);
#endif
                    break;
                case 0:
                    sprintf(name, D_006F0CC8, item->name);
                    func_0035AB88(&tmp, name);
                    p->result = tmp;
                    func_0026CCF0(1.0f);
                    p->closing = 1;
#ifndef VERSION_SCPS_15096
                    func_00292F04(p->index);
#endif
                    break;
                }
                break;
            }
            }
        } else {
            if (!p->delay) {
                func_00362178(&p->reject);
                p->delay = 50;
            }
            func_002A8204(page->slots);
        }
    }
    s32 next = p->delay - 1;
    if (next <= 0)
        next = 0;
    p->delay = next;
}
