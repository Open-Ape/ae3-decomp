#include "common.h"

struct File { void *entries; u8 pad[12]; };
extern "C" {
void FileList_construct(File *);
void FileList_destruct(File *);
void **fileReader();
s32 FileReader_listDirectory(void **, File *, const char *, const char *);
s32 FileList_findData(File *, const char *);
s32 FileList_findSize(File *, const char *);
s32 FileReader_getDefaultAllocator(void **);
s32 FileReader_load(void **, const char *, s32, s32);
void FileReader_free(void **, const char *);
void text_addFile(s32, s32, const char *, s32);
}

struct Name { s128 lo, hi; };
struct Resource { u8 data[0xC8]; };
struct Archive { u8 data[8]; };

extern "C" {
void TaskList_construct_base(void *);
void MenuMusic_construct(void *);
void MonkeyPacks_construct(Resource *);
void MonkeyPacks_open(Resource *, s32, s32);
void MonkeyDB_construct(Archive *, s32, s32, s32);
void Octaword_fromText(Name *, const char *);
void *getGameValues();
/* matching device: the definition returns s32; the packed date is read as unsigned. */
u32 Variables_getNumber(void *, const Name *);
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
void FortuneReading_construct(void *);
void FortuneDate_construct(Date *);
void FortuneDate_setDate(Date *, s32, s32, s32);
/* matching device: the matched definitions take the object and the text as words. */
void Fortune_runRealTimeClock(Object *, s32);
void *Fortune_addTask(Object *, const char *, s64, s32);
extern Archive *D_0064968C;
extern u8 Fortune_vtable[];
extern const Pair D_006DC9F0, D_006DC9F8;
extern const char D_006DC8F8[], D_006DC940[], D_006DCA00[], D_006DCA10[];
extern const char D_006DCA30[], D_006DCA38[], D_006DCA58[], D_006DCA68[];
}

#ifdef VERSION_SCPS_15096
extern "C" {
s32 sceCdReadClock(void *);
void FortuneDate_setTime(Date *, s32, s32, s32);
}

static inline s32 decodeBcd(u8 v)
{
    return (v >> 4) * 10 + (v & 15);
}

/* The body of Fortune_runRealTimeClock is expanded in the constructor here. */
static inline void readClock(Object *self, u8 *clock)
{
    Date *date = &self->current;
    if (sceCdReadClock(clock) != 0) {
        s32 year = decodeBcd(clock[7]);
        s32 month = decodeBcd(clock[6]);
        s32 day = decodeBcd(clock[5]);
        FortuneDate_setDate(date, year + 2000, month, day);
        s32 hour = decodeBcd(clock[3]);
        s32 minute = decodeBcd(clock[2]);
        s32 second = decodeBcd(clock[1]);
        FortuneDate_setTime(date, hour, minute, second);
    }
}
#endif

/* Opens the monkey data base, reads the clock and the two saved birthdays (without them, today) and starts the tasks
 * "Fortune" and "RealTimeClock". */
extern "C" void Fortune_construct(Object *self)
{
#ifdef VERSION_SCPS_15096
    u8 clock[0x10] __attribute__((aligned(16)));
#endif
    char buf[32];
    Name key;
    File file;
    TaskList_construct_base(self);
    self->vptr = Fortune_vtable;
    FortuneReading_construct(self->a);
    MenuMusic_construct(self->b);
    FortuneDate_construct(&self->current);
    Resource *res = new Resource;
    MonkeyPacks_construct(res);
    self->resource = res;
    MonkeyPacks_open(res, 1, 2);

    void **mgr = fileReader();
    FileReader_load(mgr, D_006DCA10, FileReader_getDefaultAllocator(mgr), 0);
    FileList_construct(&file);
    FileReader_listDirectory(mgr, &file, D_006DC940, D_006DCA30);
    const char *name = D_006DCA00;
    s32 data = FileList_findData(&file, name);
    s32 size = FileList_findSize(&file, name);
    Archive *archive = new Archive;
    MonkeyDB_construct(archive, data, size, 2);
    D_0064968C = archive;
    FileReader_free(mgr, D_006DCA38);
    self->x = 0;
    self->y = 0;
    self->z = 0;
#ifdef VERSION_SCPS_15096
    readClock(self, clock);
#else
    Fortune_runRealTimeClock(self, 0);
#endif
    for (s32 i = 0; i < 2; ++i) {
        sprintf(buf, D_006DCA58, i + 1);
        void *table = getGameValues();
        Octaword_fromText(&key, buf);
        /* Packed date: day in bits 0-7, month in 8-15, year in 16-29, flag in bit 30. */
        u32 flag;
        s32 year, month, day;
        u32 date = Variables_getNumber(table, &key);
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
        FortuneDate_setDate(&self->dates[i], year, month, day);
    }
    self->state = 0;
    Fortune_addTask(self, D_006DC8F8, D_006DC9F0.value, 16);
    Fortune_addTask(self, D_006DCA68, D_006DC9F8.value, 16);
    FileList_destruct(&file);
}
