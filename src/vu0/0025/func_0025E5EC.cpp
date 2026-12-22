#include "common.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));

/* True when the two quadwords are equal. */
static inline s32 sameQuad(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s64 differs;
    /* matching device: nor through asm keeps the packed mask at 128 bits. */
    asm("nor %0,$0,%1" : "=r"(differs) : "r"(packed));
    /* matching device: the 64-bit test and the 32-bit result share t7, so no narrowing move appears between them. */
    register s64 equal asm("t7") = differs == 0;
    register s32 result asm("t7");
    s32 same = result; /* matching device: the copy lets the first test branch past the final mask. */
    return same;
}

/* A 32-byte string compared as two quadwords. */
struct Name {
    u128 a, b;
    Name() {}
    /* matching device: the builtin copy may alias the word stores before it. */
    Name(const Name &other) { __builtin_memcpy(this, &other, sizeof(Name)); }
};

/* One attachment of a model: the joint it follows and an optional rotation, read from text. */
struct Attachment {
    u8 pad00[0x20];
    char joint[32];
    Name type;
    Name angles;     /* three angles in degrees, as text */
    char flagText[32];
    bool named;      /* A0: found through the joint table */
    s32 index;       /* A4 */
    s32 mode;        /* A8 */
    bool flagged;    /* AC */
    s128 rotation;   /* B0 */

    bool IsType(const Name &key) const { return sameQuad(type.a, key.a) && sameQuad(type.b, key.b); }
    bool NoAngles() const { return sameQuad(angles.a, 0) && sameQuad(angles.b, 0); }
};

struct Context {
    u8 pad00[0xFC];
    void *joints;
};

extern "C" {
extern const Name D_006EBE50;
extern const char D_006EBE70[];
s32 strncmp(const char *, const char *, u32);
char *strcpy(char *, const char *);
f32 atoff(const char *);
s32 atoi(const char *);
void *func_00268AA4(Context *);
s32 func_0023C168(void *, const char *);
s32 func_00256444(void *, const char *);
s32 func_0025E198(char *text, char **parts, s32 count); /* splits a text in place */
}

/* Resolves the texts of an attachment; true when its joint exists. */
extern "C" bool func_0025E5EC(Attachment *self, Context *context)
{
    self->named = strncmp(self->joint, D_006EBE70, 5) != 0;
    if (self->named)
        self->index = func_0023C168(context->joints, self->joint);
    else
        self->index = func_00256444(func_00268AA4(context), self->joint);

    self->mode = 1;
    {
        Name key = D_006EBE50;
        if (self->IsType(key))
            self->mode = 3;
    }

    register v4sf identity asm("vf0"); /* (0, 0, 0, 1) */
    self->rotation = (s128)identity;
    const char *angles = (const char *)&self->angles;
    if (!self->NoAngles()) {
        Name copy;
        char *text = (char *)&copy;
        char *parts[3];
        strcpy(text, angles);
        if (func_0025E198(text, parts, 3) == 3) {
            f32 x = atoff(parts[0]) * 0.01745329f;
            f32 y = atoff(parts[1]) * 0.01745329f;
            f32 z = atoff(parts[2]) * 0.01745329f;
            s128 xy = m2c_ee_ppacw_bits(y, x);
            s128 zw = m2c_ee_ppacw_bits(1.0f, z);
            self->rotation = m2c_ee_ppacw(zw, xy);
        }
    }
    self->flagged = atoi(self->flagText) != 0;
    return self->index >= 0;
}
