#include "common.h"

typedef int Words __attribute__((mode(V4SI)));

extern Words func_0016F584(const Words *point);
extern Words func_00183398(const Words *point);
extern Words func_0018C268(const Words *point);
extern Words func_00190900(const Words *point);
extern Words func_0019478C(const Words *point);
extern Words func_00195E50(const Words *point);
extern Words func_0019A738(const Words *point);
extern Words func_001A20C8(const Words *point);
extern Words func_001A727C(const Words *point);
extern Words func_001AE6D0(const Words *point);
extern Words func_001B351C(const Words *point);
extern void func_00276234(void *object, const Words *point);

typedef struct {
    u8 fields[0x40];
    Words position;
} ProbeObject;

static inline void update_position(ProbeObject *object, Words (*probe)(const Words *))
{
    Words point = object->position;
    Words result = probe(&point);
    func_00276234(object, &result);
}

void func_0016F60C(void *object)
{
    update_position(object, func_0016F584);
}

void func_00183420(void *object)
{
    update_position(object, func_00183398);
}

void func_0018C2F0(void *object)
{
    update_position(object, func_0018C268);
}

void func_00190988(void *object)
{
    update_position(object, func_00190900);
}

void func_00194814(void *object)
{
    update_position(object, func_0019478C);
}

void func_00195ED8(void *object)
{
    update_position(object, func_00195E50);
}

void func_0019A7C0(void *object)
{
    update_position(object, func_0019A738);
}

void func_001A2150(void *object)
{
    update_position(object, func_001A20C8);
}

void func_001A7304(void *object)
{
    update_position(object, func_001A727C);
}

void func_001AE758(void *object)
{
    update_position(object, func_001AE6D0);
}

void func_001B35A4(void *object)
{
    update_position(object, func_001B351C);
}
