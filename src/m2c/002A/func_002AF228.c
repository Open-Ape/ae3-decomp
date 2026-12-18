/* Gauge and widget fields are inferred from the layout reads and part lookups. */
typedef struct { int pad[2]; float value; } Layout;
typedef struct { Layout *layout; int fields[6]; } Widget;
typedef struct {
    Widget *widget;
    unsigned char active;
    float a, b;
    float value;
    int c;
    unsigned char parts[8];
    unsigned char mode;
    float x, y, z;
    unsigned char e, f;
} Gauge;

extern void *D_006A3320;
extern int D_00649990;
extern char D_006F69C0[], D_006F69C8[], D_006F6EE0[];
extern char D_006F6EF0[], D_006F6EF8[], D_006F6F00[], D_006F6F08[], D_006F6F18[], D_006F6F28[], D_006F6F38[],
    D_006F6F48[];
extern void *_Znwj(unsigned);
extern int func_0038FCC4(void *, char *, char *, char *);
extern void func_0038D2DC(Widget *, int);
extern void func_0038D610(Widget *, int);
extern void func_0038DA5C(Widget *, int);
extern void func_0038D280(Widget *);
extern int func_0038E4BC(Widget *, char *);

extern const float D_006F6F58[];

void func_002AF228(Gauge *p)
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
    func_0038D2DC(w, func_0038FCC4(D_006A3320, D_006F6EE0, D_006F69C0, D_006F69C8));
    func_0038D610(w, 4);
    func_0038DA5C(p->widget, 4);
    func_0038D280(p->widget);
    p->active = 1;

    /* matching device: keep the receiver in a0 and read its layout between the
     * two relocations for the first part name. Release t7 for the offset. */
    register Widget *first asm("a0") = p->widget;
    char *label;
    asm("lui %0,%%hi(D_006F6EF0)" : "=r"(label));
    Layout *layout = first->layout;
    asm("addiu %0,%0,%%lo(D_006F6EF0)" : "+r"(label) : "r"(layout) : "t7");

    /* matching device: finish the offset address before loading either float. */
    register const float *ptr asm("t7") = D_006F6F58;
    asm("" : "+r"(ptr), "+r"(layout));
    float raw = layout->value;
    float offset = *ptr;
    p->b = 0;
    /* matching device: clear b before subtracting the offset. */
    asm("" : "+f"(offset) : "f"(raw), "m"(p->b));
    p->a = 0;
    p->value = raw - offset;
    p->parts[0] = func_0038E4BC(first, label);
    p->parts[1] = func_0038E4BC(p->widget, D_006F6EF8);
    p->parts[2] = func_0038E4BC(p->widget, D_006F6F00);
    p->parts[3] = func_0038E4BC(p->widget, D_006F6F08);
    p->parts[4] = func_0038E4BC(p->widget, D_006F6F18);
    p->parts[5] = func_0038E4BC(p->widget, D_006F6F28);
    p->parts[6] = func_0038E4BC(p->widget, D_006F6F38);
    p->parts[7] = func_0038E4BC(p->widget, D_006F6F48);
    {
        int mode = D_00649990;
        __asm__("" : "+r"(mode)); /* matching device: keeps the word load */
        p->mode = mode;
    }
    /* matching device: share one floating zero for the three component stores. */
    float zero = 0.0f;
    p->z = zero;
    p->y = zero;
    p->x = zero;
    p->c = 0;
    p->e = 0;
    p->f = 0;
}
