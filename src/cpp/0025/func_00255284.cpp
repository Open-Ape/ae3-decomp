#include "common.h"
#include "m2c_ee_packed.h"

/* Points a file slot at a new file. Nothing happens when the slot already
 * holds that file; otherwise the old file is released, the 32-byte name is
 * stored, the path is built and the file is requested. `now` asks for it
 * right away instead of in the background. */

/* matching device: a 16-byte aggregate has its own alias class, so the store
 * of the first name half is not ordered against the u128 stores. */
struct NameHalf {
    u64 d[2];
} __attribute__((aligned(16)));

struct Name {
    u128 a;
    u128 b;
};

static inline s32 SameHalf(u128 a, u128 b)
{
    u64 differs = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 same;
    /* matching device: keeps the zero test as a 32-bit result. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(differs));
    return same;
}

struct Slot {
    s32 state; /* 0 empty, 1 requested now, 2 in background, 3 busy */
    s32 unk4;
    u8 buffer[0x18];
    char *dir;
    u8 pad24[0xC];
    Name name;
    char path[64];

    bool Holds(const Name &other) const
    {
        return SameHalf(other.a, name.a) && SameHalf(other.b, name.b);
    }
    inline void Release();
};

struct SlotRef {
    Slot *slot;
};

extern "C" {
extern const char D_006EB7E0[];
void func_0024D3F8(void *buffer);
s32 func_00252B70(void *files, char *path, void *buffer, s32 now);
s32 func_00252BA8(void *files, char *path);
void *func_00252E1C();
void func_0050C374(Slot *slot);
void func_0050C42C(Slot *slot);
s32 snprintf(char *out, u32 size, const char *format, ...);
}

inline void Slot::Release()
{
    func_00252BA8(func_00252E1C(), path);
    func_0024D3F8(buffer);
    state = 0;
}

static inline void Request(Slot *&ref, const Name &name, u8 now)
{
    Name copy;
    u128 b = name.b;
    copy.b = b;
    u128 a = name.a;
    *(NameHalf *)&copy.a = *(const NameHalf *)&name.a;

    Slot *slot = ref;
    const char *dir = slot->dir;
    slot->name.a = a;
    slot->name.b = b;
    snprintf(slot->path, 64, D_006EB7E0, dir, (const char *)&slot->name);
    func_00252B70(func_00252E1C(), slot->path, slot->buffer, now != 0);
    slot->state = now ? 1 : 2;
}

extern "C" void func_00255284(SlotRef *self, const Name &name, u8 now)
{
    Slot *slot = self->slot;

    if (slot->state == 3) {
        if (slot->Holds(name)) {
            return;
        }
        func_0050C42C(self->slot);
        self->slot->Release();
    } else if (slot->state == 2) {
        if (slot->Holds(name)) {
            if (now) {
                slot->state = 1;
            } else {
                func_0050C374(slot);
            }
            return;
        }
        self->slot->Release();
    }
    Request(self->slot, name, now);
    if (!now) {
        func_0050C374(self->slot);
    }
}
