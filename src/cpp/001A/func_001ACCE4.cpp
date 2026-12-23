#include "common.h"

/* The two calls read the last matrix row and the same direction from the model. */
struct Matrix { s128 row[4]; Matrix(); };
typedef int Words __attribute__((vector_size(16)));
struct Name { Words lo, hi; };
struct Manager {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual s32 lookup(s128 key, Matrix *);
};
struct Body {
    u8 pad[0xC];
    s32 id;
    u8 pad10[0x40];
    s128 direction;
};
struct Self {
    Body *body;
    s32 left, right;
    f32 timer;
    bool active;
};

extern f32 D_00635488;
extern s128 D_006D4330;
extern const Name D_006D4340, D_006D4360;
extern const char D_006D4380[];
extern "C" Manager *getPlayer();
extern "C" s32 func_00277C70(Body *, s32, Matrix *);
extern "C" void BulletEntity_006AEAB8_create(const Name *, const char *, s128, s128, s32);

extern "C" void func_001ACCE4(Self *self)
{
    if (!self->active)
        return;
    self->timer -= D_00635488;
    if (self->timer > 0.0f)
        return;
    self->timer = 0.5f;
    Matrix matrix;
    getPlayer()->lookup(D_006D4330, &matrix);
    Name name;
    func_00277C70(self->body, self->left, &matrix);
    {
        Body *body = self->body;
        s32 id = body->id;
        s128 dir = body->direction;
        name = D_006D4340;
        BulletEntity_006AEAB8_create(&name, D_006D4380, matrix.row[3], dir, id);
    }
    func_00277C70(self->body, self->right, &matrix);
    {
        Body *body = self->body;
        s32 id = body->id;
        s128 dir = body->direction;
        s128 position = matrix.row[3];
        name = D_006D4360;
        BulletEntity_006AEAB8_create(&name, D_006D4380, position, dir, id);
    }
}
