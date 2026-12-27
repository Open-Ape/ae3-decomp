#include "common.h"

struct Name { u128 a, b; };

struct BulletParam {
    Name name;
    Name animation;
    Name damage_attrib;
    Name eff_hit;
    Name eff_launch;
    Name eff_mark;
    Name eff_miss;
    Name eff_reflect;
    Name eff_trail;
    Name eff_trail2_a;
    Name eff_trail2_b;
    Name model;
    Name se_hit;
    Name se_launch;
    Name se_mark;
    Name se_trail;
    f32 Accel;
    f32 ReturnSpeedRate;
    f32 SerchAngle;
    f32 SerchLength;
    f32 collision_radius;
    f32 damage;
    f32 life;
    f32 scale;
    f32 sensor_radius;
    f32 shadow_radius;
    f32 traceAngle;
    f32 traceDistance;
    f32 traceRate;
    f32 traceTime;
    f32 velocity;
};

extern "C" {
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
}

/* Reads one line of w_returnbullet.exdb: effects, sounds, damage, how it follows a target and its speed after the
 * return; missing or empty values get a default. */
extern "C" void ExdbReturnBulletParam_readRow(void *self, BulletParam *out, void *x)
{
    out->name = exdb_getName(x, "name", Octaword_fromText("noname"));
    out->animation = exdb_getName(x, "animation", Octaword_fromText(""));
    out->damage_attrib = exdb_getName(x, "damage_attrib", Octaword_fromText(""));
    out->eff_hit = exdb_getName(x, "eff_hit", Octaword_fromText(""));
    out->eff_launch = exdb_getName(x, "eff_launch", Octaword_fromText(""));
    out->eff_mark = exdb_getName(x, "eff_mark", Octaword_fromText(""));
    out->eff_miss = exdb_getName(x, "eff_miss", Octaword_fromText(""));
    out->eff_reflect = exdb_getName(x, "eff_reflect", Octaword_fromText(""));
    out->eff_trail = exdb_getName(x, "eff_trail", Octaword_fromText(""));
    out->eff_trail2_a = exdb_getName(x, "eff_trail2_a", Octaword_fromText(""));
    out->eff_trail2_b = exdb_getName(x, "eff_trail2_b", Octaword_fromText(""));
    out->model = exdb_getName(x, "model", Octaword_fromText(""));
    out->se_hit = exdb_getName(x, "se_hit", Octaword_fromText(""));
    out->se_launch = exdb_getName(x, "se_launch", Octaword_fromText(""));
    out->se_mark = exdb_getName(x, "se_mark", Octaword_fromText(""));
    out->se_trail = exdb_getName(x, "se_trail", Octaword_fromText(""));
    out->Accel = exdb_getFloat(x, "Accel", 0.0f);
    out->ReturnSpeedRate = exdb_getFloat(x, "ReturnSpeedRate", 2.0f);
    out->SerchAngle = exdb_getFloat(x, "SerchAngle", 0.5f);
    out->SerchLength = exdb_getFloat(x, "SerchLength", 200.0f);
    out->collision_radius = exdb_getFloat(x, "collision_radius", 1.0f);
    out->damage = exdb_getFloat(x, "damage", 10.0f);
    out->life = exdb_getFloat(x, "life", 20.0f);
    out->scale = exdb_getFloat(x, "scale", 1.0f);
    out->sensor_radius = exdb_getFloat(x, "sensor_radius", 4.0f);
    out->shadow_radius = exdb_getFloat(x, "shadow_radius", 1.0f);
    out->traceAngle = exdb_getFloat(x, "traceAngle", 0.8f);
    out->traceDistance = exdb_getFloat(x, "traceDistance", 10.0f);
    out->traceRate = exdb_getFloat(x, "traceRate", 0.05f);
    out->traceTime = exdb_getFloat(x, "traceTime", 0.0f);
    out->velocity = exdb_getFloat(x, "velocity", 1.0f);
}
