#include "common.h"

struct File { void *entries; u8 pad[12]; };
extern "C" {
void func_0024DA28(File *);
void func_0024DAC0(File *);
void **func_00252E1C();
s32 func_00252BC4(void **, File *, const char *, const char *);
s32 func_0024DC84(File *, const char *);
s32 func_0024DC9C(File *, const char *);
s32 func_00252C18(void **);
s32 func_00252B3C(void **, const char *, s32, s32);
void func_00252B8C(void **, const char *);
void func_001E825C(s32, s32, const char *, s32);
}

struct Name { s128 lo, hi; };
struct Resource { u8 data[0xC8]; };
struct Archive { u8 data[8]; };

extern "C" {
void func_0025B550(void *);
void func_0025A90C(void *);
void func_0025D4FC(Resource *);
void func_0025D55C(Resource *, s32, s32);
void MonkeyDB_construct(Archive *, s32, s32, s32);
void Octaword_fromText(Name *, const char *);
void *func_002716BC();
/* matching device: the definition returns s32; the packed date is read as unsigned. */
u32 func_003713F8(void *, const Name *);
s32 sprintf(char *, const char *, ...);
}

/* The callback pairs are read at word alignment, as one doubleword. */
struct __attribute__((packed)) Pair { s64 value; };
struct Date { s32 year, month, day, time[4]; };
struct Object {
    void *vptr;
    u8 pad[0x234];
    s32 state;
    Resource *resource;
    s32 x, y, z;
    u8 a[0x1C];
    Date dates[2];
    s32 flags[2];
    u8 pad2A8[0x18];
    u8 b[0x50];
    Date current;
};

extern "C" {
void func_001F6D5C(void *);
void func_001F792C(Date *);
void func_001F7A90(Date *, s32, s32, s32);
/* matching device: the matched definitions take the object and the text as words. */
void func_004D0AC4(Object *, s32);
void *func_004D0BC4(Object *, const char *, s64, s32);
extern Archive *D_0064968C;
extern u8 D_006AD898[];
extern const Pair D_006DC9F0, D_006DC9F8;
extern const char D_006DC8F8[], D_006DC940[], D_006DCA00[], D_006DCA10[];
extern const char D_006DCA30[], D_006DCA38[], D_006DCA58[], D_006DCA68[];
}

#ifdef VERSION_SCPS_15096
extern "C" {
s32 sceCdReadClock(void *);
void func_001F7B18(Date *, s32, s32, s32);
}

static inline s32 decodeBcd(u8 v)
{
    return (v >> 4) * 10 + (v & 15);
}

/* The body of func_004D0AC4 is expanded in the constructor here. */
static inline void readClock(Object *self, u8 *clock)
{
    Date *date = &self->current;
    if (sceCdReadClock(clock) != 0) {
        s32 year = decodeBcd(clock[7]);
        s32 month = decodeBcd(clock[6]);
        s32 day = decodeBcd(clock[5]);
        func_001F7A90(date, year + 2000, month, day);
        s32 hour = decodeBcd(clock[3]);
        s32 minute = decodeBcd(clock[2]);
        s32 second = decodeBcd(clock[1]);
        func_001F7B18(date, hour, minute, second);
    }
}
#endif

extern "C" void func_004D0600(Object *self)
{
#ifdef VERSION_SCPS_15096
    u8 clock[0x10] __attribute__((aligned(16)));
#endif
    char buf[32];
    Name key;
    File file;
    func_0025B550(self);
    self->vptr = D_006AD898;
    func_001F6D5C(self->a);
    func_0025A90C(self->b);
    func_001F792C(&self->current);
    Resource *res = new Resource;
    func_0025D4FC(res);
    self->resource = res;
    func_0025D55C(res, 1, 2);

    void **mgr = func_00252E1C();
    func_00252B3C(mgr, D_006DCA10, func_00252C18(mgr), 0);
    func_0024DA28(&file);
    func_00252BC4(mgr, &file, D_006DC940, D_006DCA30);
    const char *name = D_006DCA00;
    s32 data = func_0024DC84(&file, name);
    s32 size = func_0024DC9C(&file, name);
    Archive *archive = new Archive;
    MonkeyDB_construct(archive, data, size, 2);
    D_0064968C = archive;
    func_00252B8C(mgr, D_006DCA38);
    self->x = 0;
    self->y = 0;
    self->z = 0;
#ifdef VERSION_SCPS_15096
    readClock(self, clock);
#else
    func_004D0AC4(self, 0);
#endif
    for (s32 i = 0; i < 2; ++i) {
        sprintf(buf, D_006DCA58, i + 1);
        void *table = func_002716BC();
        Octaword_fromText(&key, buf);
        /* Packed date: day in bits 0-7, month in 8-15, year in 16-29, flag in bit 30. */
        u32 flag;
        s32 year, month, day;
        u32 date = func_003713F8(table, &key);
        if (!date) {
            flag = 1 - i;
            year = self->current.year;
            month = self->current.month;
            day = self->current.day;
            date = ((flag << 30) & 0x40000000) | (day & 0xFF) |
                (((month << 8) & 0xFF00) | ((year << 16) & 0x3FFF0000));
        }
        flag = (date >> 30) & 1;
        self->flags[i] = flag;
        year = (date >> 16) & 0x3FFF;
        month = (date & 0xFF00) >> 8;
        day = date & 0xFF;
        func_001F7A90(&self->dates[i], year, month, day);
    }
    self->state = 0;
    func_004D0BC4(self, D_006DC8F8, D_006DC9F0.value, 16);
    func_004D0BC4(self, D_006DCA68, D_006DC9F8.value, 16);
    func_0024DAC0(&file);
}
