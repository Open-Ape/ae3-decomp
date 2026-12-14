typedef struct { int pad[2]; float value; } Layout;
typedef struct { Layout *layout; int fields[6]; } Widget;
typedef struct {
    Widget *widget;
    int ids[11];
    int parts[18];
    float value;
    int f7C;
    _Bool f80, f81;
    int f84;
    float f88;
    _Bool f8C, f8D;
} Panel;

extern void *D_006A3320;
extern char D_006F3938[], D_006F3940[], D_006F3B40[];
extern char D_006F3B48[], D_006F3B50[], D_006F3B58[], D_006F3B60[], D_006F3B68[], D_006F3B70[], D_006F3B78[],
    D_006F3B88[], D_006F3B98[], D_006F3BA8[], D_006F3BB8[];
extern char *D_006B0260[];
extern void *_Znwj(unsigned);
extern void *func_0038FCC4(void *, char *, char *, char *);
extern void func_0038D2DC(Widget *, void *);
extern void func_0038D610(Widget *, int);
extern void func_0038DA5C(Widget *, int);
extern void func_0038E0F4(Widget *, int);
extern void func_0038D280(Widget *);
extern int func_0038E4BC(Widget *, char *);

void func_00537140(Panel *self)
{
    register Panel *p asm("$17") = self; /* matching device: register pin */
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
    func_0038D2DC(w, func_0038FCC4(D_006A3320, D_006F3B40, D_006F3938, D_006F3940));
    func_0038D610(w, 6);
    func_0038DA5C(p->widget, 12);
    func_0038E0F4(p->widget, 5);
    func_0038D280(p->widget);
    p->ids[0] = func_0038E4BC(p->widget, D_006F3B48);
    p->ids[1] = func_0038E4BC(p->widget, D_006F3B50);
    p->ids[2] = func_0038E4BC(p->widget, D_006F3B58);
    p->ids[3] = func_0038E4BC(p->widget, D_006F3B60);
    p->ids[4] = func_0038E4BC(p->widget, D_006F3B68);
    p->ids[5] = func_0038E4BC(p->widget, D_006F3B70);
    p->ids[6] = func_0038E4BC(p->widget, D_006F3B78);
    p->ids[7] = func_0038E4BC(p->widget, D_006F3B88);
    p->ids[8] = func_0038E4BC(p->widget, D_006F3B98);
    p->ids[9] = func_0038E4BC(p->widget, D_006F3BA8);
    p->ids[10] = func_0038E4BC(p->widget, D_006F3BB8);
    for (i = 0; i < 18; i++)
        p->parts[i] = func_0038E4BC(p->widget, D_006B0260[i]);
    p->value = p->widget->layout->value - 1.0f;
    p->f81 = 0;
    p->f80 = 0;
    p->f7C = 0;
    p->f84 = 0;
    p->f88 = 0.2f;
    p->f8D = 0;
    p->f8C = 0;
}
