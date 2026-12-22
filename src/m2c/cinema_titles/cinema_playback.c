/* matching device: -fno-optimize-sibling-calls */
#include "common.h"
#include "m2c_ee_packed.h"

extern void *D_006A5AA0, *D_006A5AA8;
extern struct {
    int unknown;
    float step;
    int unknown8, frames;
    int frame, unk14;
#ifndef VERSION_SCPS_15096
    float position;
#endif
} *D_006A59F8;
extern void *D_006A5AA4;
extern void func_001177C8(void *, int, int, int);
extern void func_0011783C(void *, int);
extern void func_00117A28(void *, int, s128);
extern void func_00117A68(void *, int, s128);
extern void func_00117B04(void *, int, int, float);
extern void func_0011866C(void *, int);

typedef struct {
    int unused[2], current;
    struct {
        u8 pad[0x64];
        short ids[4];
        u8 tail[0x94];
    } *records;
} CastCatalog;
extern void func_0011587C(void *, int);
extern void func_00131AF8(void *);

void func_001305AC(CastCatalog *catalog) {
    int i;
    func_0011587C(D_006A5AA0, 0);
    for (i = 0; i < 4; i++) {
        int id = catalog->records[catalog->current].ids[i];
        if (id != -1) {
            s128 zero;
            func_001177C8(D_006A5AA4, i, id, 1);
            func_0011783C(D_006A5AA4, i);
            zero = m2c_ee_ppacw_bits(0.0f, 0.0f);
            func_00117A28(D_006A5AA4, i, m2c_ee_ppacw(zero, zero));
            func_00117A68(D_006A5AA4, i, m2c_ee_ppacw(zero, m2c_ee_ppacw_bits(0.0f, 1.0f)));
            func_00117B04(D_006A5AA4, i, 1, 1.0f);
            func_0011866C(D_006A5AA4, i);
        }
    }
#ifndef VERSION_SCPS_15096
    D_006A59F8->position = 0.0f;
#endif
    D_006A59F8->frame = 0;
    D_006A59F8->step = 0.016666666f;
    func_00131AF8(D_006A5AA8);
}

extern int D_00635480;
extern void *D_006A5AB0;
extern void func_001151E4(void *, float);
extern void func_001151C0(void *, int);
extern void func_00116970(void *, int);
extern void func_00116320(void *, int);
extern void func_00131B04(void *, int);

#ifdef VERSION_SCPS_15096
int func_001306F0(void) {
    int done = 0;
    int frame = D_006A59F8->frame;
    if (frame >= D_006A59F8->frames - 1) {
        frame = D_006A59F8->frames - 1;
        done = 1;
    }
    func_001151C0(D_006A5AA0, frame);
    func_00116970(D_006A5AA4, frame);
    func_00116320(D_006A5AB0, frame);
    func_00131B04(D_006A5AA8, frame);
    frame++;
    D_006A59F8->frame = frame;
    D_006A59F8->step = (frame + 1) * 0.016666666f;
    return done;
}
#else
/* Both paths advance the same scene. Mode 1 samples a fractional position
 * and uses its integer part for the cast and event tracks. */
int func_001306F0(void) {
    int done = 0;
    if (D_00635480 == 1) {
        float pos = D_006A59F8->position;
        int frame;
        if (pos >= D_006A59F8->frames - 1) {
            pos = D_006A59F8->frames - 1;
            done = 1;
        }
        frame = (int)pos;
        func_001151E4(D_006A5AA0, pos);
        func_00116970(D_006A5AA4, frame);
        func_00116320(D_006A5AB0, frame);
        func_00131B04(D_006A5AA8, frame);
        pos += 1.19999993f;
        D_006A59F8->frame = (int)D_006A59F8->position;
        D_006A59F8->position = pos;
        D_006A59F8->step = (D_006A59F8->frame + 1) * 0.016666666f;
    } else {
        int frame = D_006A59F8->frame;
        if (frame >= D_006A59F8->frames - 1) {
            frame = D_006A59F8->frames - 1;
            done = 1;
        }
        func_001151C0(D_006A5AA0, frame);
        func_00116970(D_006A5AA4, frame);
        func_00116320(D_006A5AB0, frame);
        func_00131B04(D_006A5AA8, frame);
        frame++;
        D_006A59F8->frame = frame;
        D_006A59F8->step = (frame + 1) * 0.016666666f;
        D_006A59F8->position = frame;
    }
    return done;
}
#endif
