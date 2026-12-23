// func_004D7520: while the timer at +0x18 is negative, resets it, sets the two masks (func_0020AD90), tells the
// player (virtual +0x3C of "main_player") and plays "/etc/stageclear"; counts the timer up by D_00635488 and past 6.5
// calls func_0026CEDC, installs D_006DF2E8 (&X::func_004D7658) and calls it.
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
    virtual void v34();
    virtual void v38();
    virtual void Clear();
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
extern "C" void func_0020AD90(int *, int, int, int, int);
extern "C" void entities_killKinds(int);
extern "C" void entities_setRunningKinds(int);
extern "C" Stage *getPlayer(void);
extern "C" void func_002559AC(const char *);
extern "C" void func_0026CEDC(void);
extern "C" float D_00635488;
extern const u128 D_006DF300;
extern const Fn D_006DF2E8;
extern "C" int func_004D7520(X *self)
{
    float zero = 0.0f;
    if (self->timer < zero) {
        int m0, m1;
        self->timer = zero;
        func_0020AD90(&m0, 4, 3, 7, 8);
        entities_killKinds(m0);
        func_0020AD90(&m1, 1, 2, 0, 0);
        entities_setRunningKinds(m1);
        getPlayer()->Find(D_006DF300)->Clear();
        func_002559AC("/etc/stageclear");
    }
    self->timer += D_00635488;
    if (6.5f < self->timer) {
        func_0026CEDC();
        self->fn = D_006DF2E8;
        return (self->*self->fn)();
    }
    return 0;
}
