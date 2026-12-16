// func_004D7F84: while the timer at +0x18 is negative, shows "player", sets "main_player" (virtual +0x38 with 2.0),
// creates the object at +0x14 (func_0038886C) and resets the timer; then counts the timer up by D_00635488 and from
// 2.0 on either starts the object and installs D_006DF548 (&X::func_004D7EA8), or hides "player" and returns
// func_00207AB4(owner, 0).
typedef unsigned int u128 __attribute__((mode(TI)));
struct Actor {
    virtual void v00();
    virtual void v04();
    virtual void Show(int, int);
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void SetScale(float);
};
struct Stage {
    virtual void v00();
    virtual void v04();
    virtual Actor *Find(u128 name);
};
struct Obj {
    virtual void v00();
    virtual void v04();
    virtual void Start();
};
struct X;
typedef int (X::*Fn)();
struct X {
    int unk0;
    int owner;
    Fn fn;
    bool unk10;
    bool next;
    char pad12[2];
    Obj *obj;
    float timer;
};
extern "C" Stage *func_00221644(void);
extern "C" Obj *func_0038886C(void);
extern "C" void *func_00207AB4(int, int);
extern "C" float D_00635488;
extern const u128 D_006DF2D0;
extern const u128 D_006DF300;
extern const Fn D_006DF548;
extern "C" int func_004D7F84(X *self)
{
    float zero = 0.0f;
    if (self->timer < zero) {
        func_00221644()->Find(D_006DF2D0)->Show(1, 0);
        Actor *a = func_00221644()->Find(D_006DF300);
        if (a != 0)
            a->SetScale(2.0f);
        self->obj = func_0038886C();
        self->timer = zero;
        return 0;
    }
    self->timer += D_00635488;
    if (self->timer < 2.0f)
        return 0;
    if (self->obj != 0) {
        self->next = 0;
        self->obj->Start();
        Fn f = D_006DF548;
        self->fn = f;
        return (self->*self->fn)();
    }
    func_00221644()->Find(D_006DF2D0)->Show(0, 0);
    return (int)func_00207AB4(self->owner, 0);
}
