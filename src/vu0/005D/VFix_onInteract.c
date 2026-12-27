#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU matrix products. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

/* The query returns eight-byte records. The callback receives the model and its transformed origin. */
typedef struct { u8 pad[0x1A0]; Vec row[4]; } Model;
typedef struct { u8 pad[0x14]; Model *model; } VFix;
typedef struct Target Target;
typedef void (*Callback)(Target *, Model *, s32, s32, s128);
struct Target { Callback *vt; };
typedef struct { Target *target; s32 value; } Record;
typedef struct { Record *items; s32 count; u8 status; u8 pad[7]; } Results;

void FoundObjects_constructInSphere(Results *, s128, f32, Model *, u8);
void EntityHitList_destruct(Results *);

void VFix_onInteract(VFix *self)
{
    Results results;
    Model *model = self->model;
    /* matching device: hold the third and second rows in vf3 and vf4. */
    register Vec z asm("vf3") = model->row[2];
    register Vec y asm("vf4") = model->row[1];
    Vec acc = __builtin_mips5900_vmulbc(15, model->row[0], unit, 1, model->row[0]);
    acc = __builtin_mips5900_vmaddbc(15, acc, y, unit, 2, y);
    acc = __builtin_mips5900_vmaddbc(15, acc, z, unit, 4, z);
    Vec pos = __builtin_mips5900_vmaddbc(15, acc, model->row[3], unit, 8, model->row[3]);
    FoundObjects_constructInSphere(&results, (s128)pos, 10.0f, model, 1);

    s32 i = 0;
    while (i < results.count) {
        Model *rows = self->model;
        Model *source = rows;
        /* matching device: add the byte offset to the record base in this order. */
        Record *item = (Record *)(i * sizeof(Record) + (u32)results.items);
        Target *target = item->target;
        /* matching device: reuse vf2 and vf3 for the last two rows of this product. */
        register Vec even asm("vf2") = rows->row[0];
        register Vec odd asm("vf3") = rows->row[1];
        Vec sum = __builtin_mips5900_vmulbc(15, even, unit, 1, even);
        sum = __builtin_mips5900_vmaddbc(15, sum, odd, unit, 2, odd);
        ++i;
        s32 value = item->value;
        Callback *vt = target->vt;
        /* matching device: load the second pair of rows after reading the target. */
        __asm__("" : "+r"(rows) : "r"(target));
        even = rows->row[2];
        odd = rows->row[3];
        sum = __builtin_mips5900_vmaddbc(15, sum, even, unit, 4, even);
        Vec point = __builtin_mips5900_vmaddbc(15, sum, odd, unit, 8, odd);
        vt[5](target, source, 0, value, (s128)point);
    }
    EntityHitList_destruct(&results);
}
