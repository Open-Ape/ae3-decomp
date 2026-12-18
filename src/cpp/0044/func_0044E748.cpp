#include "common.h"

/* The menu layout follows the option entries and the distinct bounds of the two groups. */
struct Menu { void *head; };
extern int D_006A3848, D_006A3638;
extern char D_006BA088[], D_006BA098[], D_006BA0A8[], D_006BA0B8[], D_006BA0C8[];
extern char D_006BA0E0[], D_006BA0F8[], D_006BA108[], D_006BA020[];
extern const f32 D_006BA118;

struct Option {
    int *table;
    const char *label;
    f32 *value;
    f32 low, high, step;
    u8 padding[8];
};

extern "C" {
void func_0015DB9C(Menu *) throw();
void func_0015DC24(Menu *) throw();
void func_0015DC68(Menu *, Option *) throw();
void *func_0015C1E8() throw();
void func_0015C098(void *, s32, s32, s32, s32, Menu *) throw();
void func_0015C0B4(void *, const char *) throw();
void *func_0010FD24() throw();
void func_0010FE38() throw();

void func_0044E748()
{
    struct {
        Option options[8];
        Menu menu;
    } frame;
    Menu *m = &frame.menu;
    func_0015DB9C(m);
    f32 *values = (f32 *)func_0010FD24();
    f32 zero = 0.0f;
    f32 upper = 1000.0f;
    f32 step = 1.0f;
    frame.options[0].value = &values[0];
    frame.options[0].label = D_006BA088;
    frame.options[0].table = &D_006A3848;
    frame.options[0].low = zero;
    frame.options[0].high = upper;
    frame.options[0].step = step;
    func_0015DC68(m, &frame.options[0]);
    /* matching device: keep the base table in s2. */
    register int *base asm("s2") = &D_006A3638;
    /* matching device: share one base table address between destructors. */
    __asm__("" : "+r"(base));
    frame.options[0].table = base;

    frame.options[1].value = &values[5];
    frame.options[1].label = D_006BA098;
    frame.options[1].table = &D_006A3848;
    frame.options[1].low = zero;
    frame.options[1].high = upper;
    frame.options[1].step = step;
    func_0015DC68(m, &frame.options[1]);
    frame.options[1].table = base;

    frame.options[2].value = &values[2];
    frame.options[2].label = D_006BA0A8;
    frame.options[2].table = &D_006A3848;
    frame.options[2].low = zero;
    frame.options[2].high = upper;
    frame.options[2].step = step;
    func_0015DC68(m, &frame.options[2]);
    frame.options[2].table = base;

    frame.options[3].value = &values[1];
    frame.options[3].label = D_006BA0B8;
    frame.options[3].table = &D_006A3848;
    frame.options[3].low = -D_006BA118;
    frame.options[3].high = D_006BA118;
    frame.options[3].step = 0.1f;
    func_0015DC68(m, &frame.options[3]);
    frame.options[3].table = base;

    frame.options[4].value = &values[3];
    frame.options[4].label = D_006BA0C8;
    frame.options[4].table = &D_006A3848;
    frame.options[4].low = -D_006BA118;
    frame.options[4].high = D_006BA118;
    frame.options[4].step = 0.1f;
    func_0015DC68(m, &frame.options[4]);
    frame.options[4].table = base;

    frame.options[5].value = &values[4];
    frame.options[5].label = D_006BA0E0;
    frame.options[5].table = &D_006A3848;
    frame.options[5].low = -D_006BA118;
    frame.options[5].high = D_006BA118;
    frame.options[5].step = 0.1f;
    func_0015DC68(m, &frame.options[5]);
    frame.options[5].table = base;

    frame.options[6].value = &values[6];
    frame.options[6].label = D_006BA0F8;
    frame.options[6].table = &D_006A3848;
    frame.options[6].low = -D_006BA118;
    frame.options[6].high = D_006BA118;
    frame.options[6].step = 0.1f;
    func_0015DC68(m, &frame.options[6]);
    frame.options[6].table = base;

    frame.options[7].label = D_006BA108;
    frame.options[7].table = &D_006A3848;
    frame.options[7].value = &values[7];
    frame.options[7].low = -D_006BA118;
    frame.options[7].high = D_006BA118;
    frame.options[7].step = 0.1f;
    func_0015DC68(m, &frame.options[7]);
    frame.options[7].table = base;

    func_0015C098(func_0015C1E8(), 10, 20, 160, 380, m);
    func_0015C0B4(func_0015C1E8(), D_006BA020);
    func_0010FE38();
    func_0015DC24(m);
}
}
