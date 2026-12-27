#include "common.h"

struct Name { u128 a, b; };

struct Data {
    Name name;
    Name attribute;
    Name animation;
    Name damage_attrib;
    Name eff_collide;
    Name eff_destroy;
    Name eff_hit;
    Name eff_launch;
    Name eff_trail;
    Name model;
    Name se_collide;
    Name se_destroy;
    Name se_hit;
    Name se_launch;
    f32 collision_radius;
    f32 damage;
    f32 gravity;
    f32 life;
    f32 reflection;
    f32 scale;
    f32 sensor_radius;
    f32 shadow_radius;
    f32 velocity;
};

extern "C" {
extern char D_006DAF08[];
extern char D_006DAF10[];
extern char D_006DAF18[];
extern char D_006DAF20[];
extern char D_006DAF30[];
extern char D_006DAF40[];
extern char D_006DAF50[];
extern char D_006DAF60[];
extern char D_006DAF70[];
extern char D_006DAF78[];
extern char D_006DAF88[];
extern char D_006DAF98[];
extern char D_006DAFA0[];
extern char D_006DAFB0[];
extern char D_006DAFC0[];
extern char D_006DAFC8[];
extern char D_006DAFD8[];
extern char D_006DAFF0[];
extern char D_006DAFF8[];
extern char D_006DB000[];
extern char D_006DB008[];
extern char D_006DB018[];
extern char D_006DB020[];
extern char D_006DB030[];
extern char D_006DB040[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Reads one line of w_stone.exdb: effects, sounds, damage, gravity, reflection and speed; missing or empty values get
 * a default. */
extern "C" void ExdbStoneParam_readRow(void *self, Data *out, void *x)
{
    out->name = exdb_getName(x, D_006DAF18, Octaword_fromText(D_006DAF08));
    out->attribute = exdb_getName(x, D_006DAF20, Octaword_fromText(D_006DAF10));
    out->animation = exdb_getName(x, D_006DAF30, Octaword_fromText(D_006DAF10));
    out->damage_attrib = exdb_getName(x, D_006DAF40, Octaword_fromText(D_006DAF10));
    out->eff_collide = exdb_getName(x, D_006DAF50, Octaword_fromText(D_006DAF10));
    out->eff_destroy = exdb_getName(x, D_006DAF60, Octaword_fromText(D_006DAF10));
    out->eff_hit = exdb_getName(x, D_006DAF70, Octaword_fromText(D_006DAF10));
    out->eff_launch = exdb_getName(x, D_006DAF78, Octaword_fromText(D_006DAF10));
    out->eff_trail = exdb_getName(x, D_006DAF88, Octaword_fromText(D_006DAF10));
    out->model = exdb_getName(x, D_006DAF98, Octaword_fromText(D_006DAF10));
    out->se_collide = exdb_getName(x, D_006DAFA0, Octaword_fromText(D_006DAF10));
    out->se_destroy = exdb_getName(x, D_006DAFB0, Octaword_fromText(D_006DAF10));
    out->se_hit = exdb_getName(x, D_006DAFC0, Octaword_fromText(D_006DAF10));
    out->se_launch = exdb_getName(x, D_006DAFC8, Octaword_fromText(D_006DAF10));
    out->collision_radius = exdb_getFloat(x, D_006DAFD8, 1.0f);
    out->damage = exdb_getFloat(x, D_006DAFF0, 1.0f);
    out->gravity = exdb_getFloat(x, D_006DAFF8, 1.0f);
    out->life = exdb_getFloat(x, D_006DB000, 1.0f);
    out->reflection = exdb_getFloat(x, D_006DB008, 1.0f);
    out->scale = exdb_getFloat(x, D_006DB018, 1.0f);
    out->sensor_radius = exdb_getFloat(x, D_006DB020, 1.0f);
    out->shadow_radius = exdb_getFloat(x, D_006DB030, 1.0f);
    out->velocity = exdb_getFloat(x, D_006DB040, 60.0f);
}
