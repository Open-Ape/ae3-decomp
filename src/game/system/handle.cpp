/*
 * Handles for objects that can go away at any time (see the header): one map for the whole game, from the number to the object.
 */
#include "game/system/handle.h"
#include "game/system/name_map.h"
#include "m2c_ee_packed.h"

struct Handles {
    s32 next;                   /* 0x00: the number of the next handle */
    HandleMap objects;          /* 0x04: only the objects that are still there */

    void construct()
    {
        HandleMap_construct(&objects);
        next = 1;
    }
    void destruct() { HandleMap_destruct(&objects); }
};

extern "C" {
extern Handles handles;

void SHandle_trace(SHandle *handle, const char *function);
}

/* The number as a key of the map. */
static inline u128 keyOf(s32 number)
{
    s128 low = m2c_ee_ppacw_bits(0, number);
    s128 high = m2c_ee_ppacw_bits(0, 0);
    return m2c_ee_ppacw(high, low);
}

extern "C" {

SHandle *SHandle_create(void *object)
{
    s32 number = handles.next;
    HandleMap_add(&handles.objects, keyOf(number), object);
    handles.next++;
    return (SHandle *)number;
}

void *SHandle_h2p(SHandle *handle)
{
    SHandle_trace(handle, "h2p");
    return HandleMap_find(&handles.objects, keyOf((s32)handle));
}

bool SHandle_isAlive(SHandle *handle)
{
    return HandleMap_find(&handles.objects, keyOf((s32)handle)) != 0;
}

/* Empty. Probably it said which function has used a handle that is wrong. */
void SHandle_trace(SHandle *, const char *)
{
}
}

void *SHandle::kill()
{
    SHandle_trace(this, "SHandle::kill()");
    return HandleMap_remove(&handles.objects, keyOf((s32)this));
}

extern "C" {

SHandle *SHandle_none()
{
    return 0;
}

/* matching device: an object with a destructor keeps the last call of a function a call. */
struct Frame {
    ~Frame() {}
};

/* The constructor and the destructor of handles. */
void handles_initGlobals(s32 construct, s32 priority)
{
    Frame frame;
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        handles.construct();
    }
    if (((priority ^ 0xFFFF) | construct) == 0)
        handles.destruct();
}

void handles_construct()
{
    handles_initGlobals(1, 0xFFFF);
}

void handles_destruct()
{
    handles_initGlobals(0, 0xFFFF);
}
}
