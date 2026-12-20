#include "common.h"

/* Ten rows of 32 bytes are followed by a count and selected row indices. */
struct Row { u8 pad[16]; int id; u8 pad14[12]; };
struct Part { Row rows[10]; int selected[10]; };
struct Self { u8 pad[0x140]; int count; int selected[10]; };

static inline Part *part(Self *self) { return (Part *)((u8 *)self + 4); }

extern "C" {
void *_Znwj(unsigned);
void func_0038ADB4(void *);
float func_0038BB7C(void *, int, float);
extern void *D_006A5B08;
void func_001534E8(void *, f32);
void func_00153C7C(void *, f32);
void func_001549D0(void *, f32);
void func_001556C8(void *, f32);
void func_0015623C(void *, f32);
void func_00156D5C(void *, f32);
void func_001575BC(void *, f32);
void func_00157DB4(void *, f32);
void func_00158548(void *, f32);
void func_00158D04(void *, f32);
}

static inline void *manager()
{
    if (!D_006A5B08) {
        void *p = _Znwj(4096);
        func_0038ADB4(p);
        D_006A5B08 = p;
    }
    return D_006A5B08;
}

extern "C" void func_00152E34(Self *self)
{
    void *mgr = manager();
    for (int i = 0; i < self->count; ++i) {
        int index = part(self)->selected[i];
        func_0038BB7C(mgr, part(self)->rows[index].id, 0.0f);
    }
    func_001534E8(self, 0.0f);
    func_00153C7C(self, 0.0f);
    func_001549D0(self, 0.0f);
    func_001556C8(self, 0.0f);
    func_0015623C(self, 0.0f);
    func_00156D5C(self, 0.0f);
    func_001575BC(self, 0.0f);
    func_00157DB4(self, 0.0f);
    func_00158548(self, 0.0f);
    func_00158D04(self, 0.0f);
}
