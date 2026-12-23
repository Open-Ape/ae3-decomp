#include "common.h"

/* Inferred from the 32-byte key, the stream calls and the final member store. */
typedef struct { s128 a, b; } Name;
typedef struct { void *impl; u8 pad[12]; } Stream;
typedef struct { u8 pad[8]; void *object; } Owner;

void *_Znwj(u32);
void func_001E825C(s32, s32, const char *, s32);
void func_001EA018(Name *, s32, s32);
void func_0024DA28(Stream *);
void func_0024DAC0(Stream *);
s32 func_0024DC84(Stream *, const char *);
s32 func_0024DC9C(Stream *, const char *);
s32 func_00252B3C(void *, const char *, s32, s32);
s32 func_00252BC4(void **, Stream *, const char *, const char *);
s32 func_00252C18(void *);
void **func_00252E1C(void);
void func_00254094(s32, f32);
void func_00255718(const char *);
void func_00255B34(void);
void func_0027CE10(void *);
void *func_00281870(void);
void *func_002818B8(void *, Name *);
void Octaword_fromText(Name *, const char *);
void func_003648AC(Name *);
void func_0036EDFC(const char *);
void func_004D0600(void *);
extern s32 D_0064943C;
extern const Name D_006DC8D0;
extern const char D_006DC8F0[], D_006DC8F8[], D_006DC900[], D_006DC910[];
extern const char D_006DC938[], D_006DC940[], D_006DC950[];

void func_004D0268(Owner *self)
{
    Name name;
    Stream stream;
    s32 handle = D_0064943C;

    func_00254094(handle, 60.0f);
    Octaword_fromText(&name, D_006DC8F0);
    func_003648AC(&name);
    func_0036EDFC(D_006DC8F8);
    func_00255B34();
    func_00255718(D_006DC900);
    Octaword_fromText(&name, D_006DC8F0);
    func_001EA018(&name, 0, 0);

    void **files = func_00252E1C();
    func_00252B3C(files, D_006DC910, func_00252C18(files), 0);
    func_0024DA28(&stream);
    func_00252BC4(files, &stream, D_006DC940, D_006DC938);
    s32 first = func_0024DC84(&stream, D_006DC950);
    func_001E825C(first, func_0024DC9C(&stream, D_006DC950), D_006DC950, 2);

    void *group = func_00281870();
    name = D_006DC8D0;
    func_0027CE10(func_002818B8(group, &name));
    void *object = _Znwj(0x330);
    func_004D0600(object);
    self->object = object;
    func_0024DAC0(&stream);
}
