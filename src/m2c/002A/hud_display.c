typedef struct { int pad[2]; float value; } Layout;
typedef struct { Layout *layout; int fields[6]; } Widget;
typedef struct {
    Widget *widget;
    float value;
    float state;
    unsigned char parts[4];
    int timer;
    unsigned char flags[2];
    float scale;
} Counter;

extern void *D_006A3320;
extern char D_006F69C0[], D_006F69C8[], D_006F6F90[];
extern char D_006F6F98[], D_006F6FA0[], D_006F6FA8[], D_006F6FB0[];
extern void *_Znwj(unsigned);
extern void *func_0038FCC4(void *, char *, char *, char *);
extern void func_0038D2DC(Widget *, void *);
extern void func_0038D610(Widget *, int);
extern void func_0038DA5C(Widget *, int);
extern void func_0038E0F4(Widget *, int);
extern void func_0038D280(Widget *);
extern int func_0038E4BC(Widget *, char *);

static inline __attribute__((always_inline)) void initDisplay(Counter *p)
{
    Widget *w = _Znwj(sizeof(Widget));

    w->layout = 0;
    w->fields[0] = w->fields[1] = 0;
    w->fields[2] = 0;
    w->fields[3] = 0;
    w->fields[4] = 0;
    p->widget = w;
    if (!D_006A3320)
        D_006A3320 = _Znwj(1);
    func_0038D2DC(w, func_0038FCC4(D_006A3320, D_006F6F90, D_006F69C0, D_006F69C8));
    func_0038D610(w, 4);
    func_0038DA5C(p->widget, 4);
    func_0038E0F4(p->widget, 5);
    func_0038D280(p->widget);
    p->value = p->widget->layout->value - 1.0f;
    p->state = 0;
    p->parts[0] = func_0038E4BC(p->widget, D_006F6F98);
    p->parts[1] = func_0038E4BC(p->widget, D_006F6FA0);
    p->parts[2] = func_0038E4BC(p->widget, D_006F6FA8);
    p->parts[3] = func_0038E4BC(p->widget, D_006F6FB0);
    p->timer = 0;
    p->flags[0] = 0;
    p->flags[1] = 0;
    p->scale = 1.0f;
}

void func_002AFBC0(Counter *p)
{
    initDisplay(p);
}

void func_002AFD14(Counter *p)
{
    initDisplay(p);
}
