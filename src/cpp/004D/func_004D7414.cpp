// func_004D7414: while the timer at +0x18 is negative, resets it and wakes the player (func_00221644 lookup of
// "main_player" D_006DF300, virtual +0x34 with 1); counts the timer up by D_00635488 and past 1.0 installs
// D_006DF310 (&X::func_004D7520), sets the timer to -1.0 and calls the handler.
typedef unsigned int u128 __attribute__((mode(TI)));
struct Actor {
    virtual void v00();
    virtual void v04();
    virtual void v08();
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
    virtual void Wake(int);
};
struct Stage {
    virtual void v00();
    virtual void v04();
    virtual Actor *Find(u128 name);
};
struct X;
typedef int (X::*Fn)();
struct X {
    int unk0;
    int unk4;
    Fn fn;
    int unk10;
    int unk14;
    float timer;
};
extern "C" void func_00203660(void);
extern "C" void func_0036A5CC(int);
extern "C" Stage *func_00221644(void);
extern "C" int D_006981D8;
extern "C" float D_00635488;
extern const u128 D_006DF300;
extern const Fn D_006DF310;
extern "C" int func_004D7414(X *self)
{
    float zero = 0.0f;
    if (self->timer < zero) {
        self->timer = zero;
        func_00203660();
        func_0036A5CC(D_006981D8);
        func_00221644()->Find(D_006DF300)->Wake(1);
    }
    self->timer += D_00635488;
    if (1.0f < self->timer) {
        self->fn = D_006DF310;
        self->timer = -1.0f;
        return (self->*self->fn)();
    }
    return 0;
}
