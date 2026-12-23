// func_004D7248: while the timer at +0x18 is negative, resets it and either tells "player" (D_006DF2D0, virtual +8
// with 1, 0) or, without the flag at +0x10, calls entities_setRunningKinds(0) and moves on at once; counts the timer
// up by D_00635488 and past 3.0 installs D_006DF2B8 (&X::func_004D7358) and calls it.
typedef unsigned int u128 __attribute__((mode(TI)));
struct Actor {
    virtual void v00();
    virtual void v04();
    virtual void Show(int, int);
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
    bool flag;
    char pad11[7];
    float timer;
};
extern "C" void entities_setRunningKinds(int);
extern "C" Stage *getPlayer(void);
extern "C" float D_00635488;
extern const u128 D_006DF2D0;
extern const Fn D_006DF2B8;
extern "C" int func_004D7248(X *self)
{
    float zero = 0.0f;
    if (self->timer < zero) {
        self->timer = zero;
        if (self->flag) {
            getPlayer()->Find(D_006DF2D0)->Show(1, 0);
        } else {
            entities_setRunningKinds(0);
            self->fn = D_006DF2B8;
            return (self->*self->fn)();
        }
    }
    self->timer += D_00635488;
    if (3.0f < self->timer) {
        self->fn = D_006DF2B8;
        return (self->*self->fn)();
    }
    return 0;
}

