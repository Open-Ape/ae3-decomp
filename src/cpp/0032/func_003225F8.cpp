/* Builds a menu of labelled sliders and hands it to the window. */
#include "common.h"

extern int D_006A3638, D_006A3878, D_006A3848, D_006A5B78, D_006B1A68, D_006A5C10;
extern char D_00709728[], D_00709738[], D_00709758[], D_00709778[], D_00709788[], D_007097A8[], D_007097C8[],
    D_007097E8[], D_007097F8[], D_00709808[], D_00709818[], D_00709828[], D_00709838[], D_00709858[], D_00709868[],
    D_00709888[], D_00709898[], D_007098B8[], D_007098C8[], D_007098D8[], D_007098E8[], D_007098F8[], D_00709908[],
    D_00709918[];
extern f32 D_00697080[];
extern f32 D_006970E8, D_006970EC;
extern const f32 D_00709934;
extern s32 D_00697074;
extern s32 D_00697070;

struct Menu {
    void *head;
};
extern "C" void func_0015DB9C(Menu *) throw();
extern "C" void func_0015DC24(Menu *) throw();
struct Record {
    u8 pad[0x70];
    char name[0x90];
};
extern Record *D_00697060;

/* menu entry header: vtable and entry type */
struct Entry {
    int *table;
    void *type;
    Entry(int *t, void *kind) : table(t), type(kind) {}
};

struct Handler {
    int *table;
    int unused;
    Handler() : table(&D_006B1A68) {}
    ~Handler() { table = &D_006A5C10; }
};

extern "C" {
void func_0015DC68(Menu *, const Entry &) throw();
void *func_0015C1E8() throw();
s32 func_0015C180(void *) throw();
void func_00322268(s32) throw();
void func_0015C098(void *, int, int, int, int, Menu *) throw();
void func_0015C0B4(void *, char *) throw();
void func_0015C07C(void *, const Handler &) throw();
}

struct Label : Entry {
    Label(void *kind) : Entry(&D_006A3638, kind) {}
    ~Label() { table = &D_006A3638; }
};
struct Title : Label {
    Title(char *d) : Label(d) { table = &D_006A3878; }
};
struct Head : Label {
    Head(char *d) : Label(d) { table = &D_006A5B78; }
};
struct Slider : Label {
    f32 *const target;
    f32 min;
    f32 max;
    f32 step;
    Slider(char *d, f32 *t, f32 lo, f32 hi, f32 st) : Label(d), target(t) {
        table = &D_006A3848;
        min = lo;
        max = hi;
        step = st;
    }
};

struct FinalSlider : Label {
    f32 *target;
    f32 min;
    f32 max;
    f32 step;
    FinalSlider(char *d, f32 *t, f32 lo, f32 hi, f32 st) : Label(d) {
        table = &D_006A3848;
        /* matching device: store the table before the last target pointer. */
        asm("" : "+m"(table));
        target = t;
        min = lo;
        max = hi;
        step = st;
    }
};

extern "C" void func_003225F8() {
    /* matching device: preserve zero in f23 for the final three sliders that use it. */
    register f32 zero asm("$f23") = 0.0f;
    f32 fine = 0.1f;
    f32 tiny = 0.01f;
    f32 big = 999.0f;
    /* matching device: keep the limit and step live beside zero. */
    __asm__("" : "+f"(big), "+f"(tiny), "+f"(zero));
    f32 range;
    s32 n;
    f32 *p = D_00697080;
    Menu menu;
    Menu *m = &menu;
    Menu *keep;

    n = func_0015C180(func_0015C1E8());
    D_00697074 = n;
    func_00322268(n);
    func_0015DB9C(m);
    {
        func_0015DC68(m, Head(D_00709738));
        func_0015DC68(m, Title(D_00709758));
        range = D_00709934;
        func_0015DC68(m, Slider(D_00709778, &p[7], -range, range, fine));
        func_0015DC68(m, Title(D_00709788));
        func_0015DC68(m, Slider(D_00709728, &D_006970E8, -range, range, fine));
        func_0015DC68(m, Title(D_007097A8));
        func_0015DC68(m, Slider(D_00709728, &D_006970EC, -range, range, fine));
        func_0015DC68(m, Title(D_007097C8));
        func_0015DC68(m, Slider(D_007097E8, &p[17], -range, range, fine));
        func_0015DC68(m, Slider(D_007097F8, &p[14], -range, range, fine));
        func_0015DC68(m, Slider(D_00709808, &p[18], -range, range, fine));
        func_0015DC68(m, Slider(D_00709818, &p[15], -range, range, fine));
        func_0015DC68(m, Slider(D_00709828, &p[16], -range, range, fine));
        func_0015DC68(m, Title(D_00709838));
        func_0015DC68(m, Slider(D_00709858, &p[12], zero, 99.0f, tiny));
        func_0015DC68(m, Title(D_00709868));
        func_0015DC68(m, Slider(D_00709888, &p[19], -range, range, fine));
        func_0015DC68(m, Title(D_00709898));
        func_0015DC68(m, Slider(D_007098B8, &p[20], zero, big, tiny));
        func_0015DC68(m, Slider(D_007098C8, &p[21], -range, range, fine));
        func_0015DC68(m, Slider(D_007098D8, &p[22], -range, range, fine));
        func_0015DC68(m, Slider(D_007098E8, &p[23], -range, range, fine));
        func_0015DC68(m, Slider(D_007098F8, &p[24], -range, range, fine));
        func_0015DC68(m, FinalSlider(D_00709908, &p[25], zero, big, tiny));
        
        func_0015C098(func_0015C1E8(), 0xC, 0x28, 0x96, 0x154, m);
        /* matching device: the pointer handed to the destructor is a second copy of &menu taken after the window call. */
        __asm__("" : "=r"(keep) : "0"(m));
        {
            void *w = func_0015C1E8();
            func_0015C07C(w, Handler());
        }
        {
            void *w = func_0015C1E8();
            char *name;
            if (D_00697074 != 0) {
                s32 i = D_00697074 - 1;
                name = D_00697060[i].name;
            } else {
                name = D_00709918;
            }
            func_0015C0B4(w, name);
        }
        D_00697070 = 1;
    }
    func_0015DC24(keep);
}
