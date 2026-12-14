// func_00104170: per-frame update of an actor with an optional model (+0xDC) and body (+0xE0). Places both at the
// actor's matrix (virtual at slot 11), counts the hit invulnerability (+0x90) and the blink timer (+0x8C) down by the
// step at +0x120 and, while blinking (+0x80), toggles the visibility every frame count (every third frame, or every
// second pair once the timer is below 0.5).
#include "common.h"

struct Matrix {
    u128 q[4];
};
struct Model {
    u8 pad[0x30];
    u8 visible;
};
struct Body {
    u8 pad[0x80];
    u128 color;
    u8 pad90[0xF0];
    Matrix mtx;
};
extern "C" void func_00267F8C(Model *, Matrix *);
extern "C" void *func_00268A50(Model *);
extern "C" void func_002460A0(void *, void *);
extern "C" void *func_002689F8(Model *);
extern "C" void func_00285C44(void *, void *, int, int);
extern "C" void func_00276234(Body *, u128 *);
extern "C" void func_00276538(Body *, u128);
extern "C" void func_0027651C(Body *, u8);
extern "C" void func_0010E794(Body *);

struct Actor {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual Matrix GetMatrix();
    u8 pad4[0x2C];
    u128 pos;
    u8 pad40[0x39];
    bool effect1;
    bool effect2;
    u8 pad7B[5];
    bool blink;
    u8 pad81[7];
    int frame;
    f32 blinkTime;
    f32 invulnTime;
    u8 pad94[0x48];
    Model *model;
    Body *body;
    u8 padE4[0xC];
    u128 basePos;
    u128 rot;
    u128 color;
    f32 step;

    u8 Visible()
    {
        if (invulnTime != 0.0f)
            return 0;
        if (blinkTime < 0.5f)
            return frame % 3 != 0;
        return ((frame >> 1) & 1) == 0;
    }
    void Update();
};

static inline void SetMtx(Body *b, Matrix m) { b->mtx = m; }
extern "C" void func_00104170(Actor *self)
{
    self->pos = self->basePos;
    if (self->model) {
        Matrix m = self->GetMatrix();
        func_00267F8C(self->model, &m);
        if (self->effect1)
            func_002460A0(func_00268A50(self->model), self);
        if (self->effect2)
            func_00285C44(func_002689F8(self->model), self, -1, 0);
    }
    if (self->body) {
        Matrix m = self->GetMatrix();
        SetMtx(self->body, m);
        func_00276234(self->body, &m.q[3]);
        func_00276538(self->body, self->rot);
        Body *b = self->body;
        b->color = self->color;
        func_0010E794(b);
    }
    if (self->invulnTime == 0.0f) {
        if (self->blinkTime != 0.0f) {
            self->blinkTime -= self->step;
            if (0.0f < self->blinkTime)
                self->blink = 1;
            else {
                self->blinkTime = 0.0f;
                self->blink = 0;
            }
            if (self->model)
                self->model->visible = 1;
            if (self->body)
                func_0027651C(self->body, 1);
        }
    } else {
        f32 zero = 0.0f;
        self->invulnTime = zero >? self->invulnTime - self->step;
    }
    if (self->blink) {
        self->frame++;
        if (self->model)
            self->model->visible = self->Visible();
        if (self->body)
            func_0027651C(self->body, self->Visible());
    }
}
