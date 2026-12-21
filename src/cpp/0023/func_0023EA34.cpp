#include "common.h"

namespace {
/* Inferred from the string length before the data and the three vector pointers. */
struct Rep { u32 length, capacity; s32 refs; };
struct Str;
extern "C" {
extern const char D_0072BFB4;
s32 func_00627EB0(const Str *, const char *) throw();
void func_004C59CC(Str *, Str *, s32) throw();
void func_004C5AFC(Str *, s32) throw();
}

struct Str {
    char *data;
    const char *c_str() const {
        data[((Rep *)data)[-1].length] = D_0072BFB4;
        return data;
    }
    bool operator==(const char *s) const { return func_00627EB0(this, s) == 0; }
};

struct Parts {
    Str *first, *last, *limit;
    u32 size() const { return last - first; }
    Str &operator[](u32 i) { return first[i]; }
    ~Parts() {
        func_004C59CC(first, last, 0);
        func_004C5AFC(first, limit - first);
    }
};
}

extern "C" {
extern const char D_006EA3A0[], D_006EA3A8[], D_006EA3B8[], D_006EA3C0[];
extern const char D_006EA3C8[], D_006EA3D0[], D_006EA3D8[], D_006EA3E0[];
void *func_0041B800(u32) throw();
s32 strncmp(const char *, const char *, u32) throw();
Parts func_0023E8BC(const char *) throw();
void func_0023D104(void *, void *) throw();
void func_004FC1A8(void *, void *, const void *, const void *, s32) throw();
void func_004FC498(void *, void *, const void *, const void *, s32) throw();
void func_004FC534(void *, void *, const void *, const void *, s8) throw();
}

extern "C" void *func_0023EA34(void *owner, const char *key)
{
    void *node = 0;
    if (strncmp(key, D_006EA3A0, 4) == 0) {
        if (strncmp(key, D_006EA3A8, 8) == 0)
            return 0;
        Parts parts = func_0023E8BC(key);
        if (parts.size() < 4)
            return 0;

        bool mode = parts[2] == D_006EA3B8;
        if (parts[1] == D_006EA3C0) {
            void *p = func_0041B800(0xD0);
            func_004FC1A8(p, owner, key, parts[3].c_str(), mode);
            node = p;
            func_0023D104(owner, node);
        }
        if (parts[1] == D_006EA3C8) {
            void *p = func_0041B800(0x40);
            func_004FC498(p, owner, key, parts[3].c_str(), mode);
            node = p;
            func_0023D104(owner, node);
        }
        if (parts[1] == D_006EA3D0) {
            if (parts[4] == D_006EA3D8) {
                void *p = func_0041B800(0x50);
                func_004FC534(p, owner, key, parts[3].c_str(), 0);
                node = p;
            }
            if (parts[4] == D_006EA3E0) {
                void *p = func_0041B800(0x50);
                func_004FC534(p, owner, key, parts[3].c_str(), 1);
                node = p;
            }
            func_0023D104(owner, node);
        }
    }
    return node;
}
