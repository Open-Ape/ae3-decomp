#include "common.h"

typedef struct { u128 lo, hi; } Name;
typedef struct { s32 a, b; } Pair;
typedef struct { u8 pad[8]; void *group, *a, *b, *c, *menu; } State;
typedef struct {
    void *vtable;
    u8 pad[0x23C];
    s32 current;
    void *root, *text;
} Menu;
typedef struct Obj Obj;

extern s8 ***D_0064943C;
extern s32 D_006AE778[], D_006E7560[];
extern const Name D_006E7530;
extern const Pair D_006E7550;
extern const char D_006E7558[], D_006E7570[], D_006E7580[];

void *_Znwj(u32);
void func_0015A708(void *, void *);
void func_001656F4(s32);
void func_00168360(void);
s32 **func_001683DC(void);
void func_00254094(s8 ***, f32);
void func_00254E68(char *, const char *);
void func_00255718(s32 *);
void *func_002559A0(void);
void func_0025B550(void *);
void func_0025D4FC(void *);
void func_0026706C(void *);
s32 **func_00267608(void);
void func_0026F0A0(void);
void ***func_00281870(void);
void func_002818B8(void *, const Name *);
void func_00286EA4(s32);
void func_00290630(u8);
void func_0036EDFC(const char *);
Obj *func_004F1880(void *, s32, Pair, s32);

void func_004F131C(State *self)
{
    /* matching device: perform the context load before the call */
    s8 ***context = *(s8 *** volatile *)&D_0064943C;
    void *group = &self->group;
    func_00254094(context, 60.0f);
    func_0036EDFC(D_006E7558);
    func_00255718(D_006E7560);
    func_00290630(0);
    Name name = D_006E7530;
    func_002818B8(func_00281870(), &name);
    func_0026706C(func_002559A0());
    func_00286EA4(0);
    func_0015A708(group, &self->a);
    func_0015A708(group, func_00267608());
    func_0015A708(group, &self->b);
    func_0015A708(group, func_001683DC());
    func_0015A708(group, &self->c);
    func_00168360();
    func_001656F4(0);
    func_0026F0A0();

    Menu *menu = _Znwj(0x250);
    func_0025B550(menu);
    menu->vtable = D_006AE778;
    void *root = _Znwj(0xC8);
    func_0025D4FC(root);
    menu->root = root;
    char *text = _Znwj(0x40);
    func_00254E68(text, D_006E7570);
    menu->text = text;
    menu->current = 0;
    func_004F1880(menu, (s32)D_006E7580, D_006E7550, 16);
    self->menu = menu;
}
