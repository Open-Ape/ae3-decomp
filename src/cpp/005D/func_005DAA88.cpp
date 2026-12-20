#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: collapse the four EE word comparisons into one flag. */
static inline s32 equal(u128 a, u128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

struct Name {
    u128 lo, hi;
};

/* Inferred from the list sentinel, the settings copy and the listener constructors. */
struct Settings { Name first, second, key, model; u128 tail; };
struct Link { Link *next, *prev; void *data; };
struct Listener { const char *vt; u8 pad[0x3C]; };
struct Extended : Listener { s32 count; u8 sub[12]; };
struct Self {
    const char *vt;
    u8 pad[0x54];
    s32 limit, a, b, c;
    Link *head;
    Settings settings;
    void *model, *handle, *manager;
    s32 d, e, f, g;
    bool matches(const Name &n) const {
        return equal(settings.key.lo, n.lo) && equal(settings.key.hi, n.hi);
    }
};
extern "C" {
extern const char D_006B4FF0[], D_006B5028[], D_006B5060[], D_00718410[], D_00718418[],
    D_00718420[], D_00718428[], D_00718430[];
void func_0020AE70(Self *, const char *, s32, const Name *, s32);
Link *func_0044E420(s32);
void *func_0025F0CC();
void *func_0025F14C(void *, const Name *);
void func_0025F5DC(void *, void *);
void func_005DB57C(Self *);
void func_00378AEC(void *, Self *);
void func_0035AB88(Name *, const char *);
void func_00378100(Listener *, const Name &);
void func_00378820(void *, Listener *);
void func_00378C50(void *);

void func_005DAA88(Self *self, const Settings *settings)
{
    /* matching device: reserve 48 bytes after the constructor temporaries to reproduce the stack frame. */
    u128 spare[3];
    Name key, name, other;
    func_0020AE70(self, D_00718410, 0x120, &settings->second, 5);
    self->a = 0;
    self->limit = 100;
    self->b = 0;
    self->c = 0;
    self->vt = D_006B4FF0;
    Link *head = func_0044E420(sizeof(Link));
    head->prev = head;
    self->head = head;
    /* matching device: form the copy limit only after publishing the list head. */
    __asm__("" : "+r"(settings) : "m"(self->head));
    /* matching device: let the copy limit issue before the sentinel links to itself. */
    __asm__("sw %1,%0" : "=m"(head->next) : "r"(head));
    self->settings = *settings;
    self->d = 0;
    self->e = 0;
    self->f = 0;
    self->g = 0;
    self->model = func_0025F14C(func_0025F0CC(), &self->settings.model);
    void *handle = ::operator new(4);
    func_0025F5DC(handle, self->model);
    self->handle = handle;
    func_005DB57C(self);
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->manager = manager;
    func_0035AB88(&key, D_00718418);
    if (self->matches(key)) {
        Listener *listener = (Listener *)::operator new(sizeof(Listener));
        func_0035AB88(&name, D_00718420);
        func_00378100(listener, name);
        listener->vt = D_006B5028;
        func_00378820(self->manager, listener);
    } else {
        func_0035AB88(&name, D_00718428);
        if (self->matches(name)) {
            Extended *listener = (Extended *)::operator new(sizeof(Extended));
            func_0035AB88(&other, D_00718430);
            func_00378100(listener, other);
            listener->vt = D_006B5060;
            func_00378C50(listener->sub);
            listener->count = 0;
            func_00378820(self->manager, listener);
        }
    }
}
}
