typedef struct { int pad[2]; float value; } Layout;
typedef struct { Layout *layout; int fields[6]; } Widget;
typedef struct { unsigned short pad[3], chips; } State;
typedef struct {
    Widget *widget;
    unsigned char active;
    float value;
    int reserved, flags[6];
    float digits[4];
    float a, b;
    int c, chips;
    unsigned char parts[6];
} Counter;

extern void *D_006A3320;
extern char D_006F69C0[], D_006F69C8[], D_006F69D8[];
extern char D_006F69E8[], D_006F69F0[], D_006F69F8[], D_006F6A00[], D_006F6A08[], D_006F6A10[];
extern void *_Znwj(unsigned);
extern void *func_0038FCC4(void *, char *, char *, char *);
extern void func_0038D2DC(Widget *, void *);
extern void func_0038D610(Widget *, int);
extern void func_0038DA5C(Widget *, int);
extern void func_0038E0F4(Widget *, int);
extern void func_0038D280(Widget *);
extern State *func_0029157C(void);
extern int func_0038E4BC(Widget *, char *);

static inline __attribute__((always_inline)) void initChipCounter(Counter *p)
{
    Widget *w = _Znwj(sizeof(Widget));
    int i;

    w->layout = 0;
    w->fields[0] = w->fields[1] = 0;
    w->fields[2] = 0;
    w->fields[3] = 0;
    w->fields[4] = 0;
    p->widget = w;
    if (!D_006A3320)
        D_006A3320 = _Znwj(1);
    func_0038D2DC(w, func_0038FCC4(D_006A3320, D_006F69D8, D_006F69C0, D_006F69C8));
    func_0038D610(w, 4);
    func_0038DA5C(p->widget, 12);
    func_0038E0F4(p->widget, 5);
    func_0038D280(p->widget);
    p->active = 1;
    p->value = p->widget->layout->value;
    p->b = 0;
    p->a = 0;
    p->chips = func_0029157C()->chips;
    p->parts[0] = func_0038E4BC(p->widget, D_006F69E8);
    p->parts[1] = func_0038E4BC(p->widget, D_006F69F0);
    p->parts[2] = func_0038E4BC(p->widget, D_006F69F8);
    p->parts[3] = func_0038E4BC(p->widget, D_006F6A00);
    p->parts[4] = func_0038E4BC(p->widget, D_006F6A08);
    p->parts[5] = func_0038E4BC(p->widget, D_006F6A10);
    float zero = 0.0f;
    __asm__("" : "+f"(zero));
    p->digits[0] = p->digits[1] = p->digits[2] = p->digits[3] = zero;
    for (i = 0; i < 6; ++i)
        p->flags[i] = 0;
    p->c = 0;
}

void func_002ABFC0(Counter *p)
{
    initChipCounter(p);
}

void func_002AC168(Counter *p)
{
    initChipCounter(p);
}
