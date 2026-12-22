#include "common.h"

typedef unsigned int size_t;

union Name {
    char text[32];
    s128 halves[2];
};

struct Entry {
    s32 offset, unk4;
};
/* The entry list owns its array. */
struct EntryList {
    Entry *entries;
    s32 count;
    EntryList(const Name &name);
    ~EntryList() { delete[] entries; }
};

struct Tally { s32 count, done, result; };
struct Times { s32 current, previous; };

extern "C" {
int strcmp(const char *, const char *) throw();
void func_0036EDFC(const char *) throw();
void *func_00281870() throw();
void func_002818B8(void *, const Name &) throw();
void func_00255718(const char *) throw();
s32 func_00236928() throw();
void func_00254E68(void *, const char *) throw();
void func_0026706C(void *) throw();
s32 func_00236878() throw();
s32 func_0022E2E4() throw();
s32 func_002358C4(const Name *, s32) throw();
s32 func_00235824(const Name *) throw();
void func_0023586C(const Name *, s32) throw();
void func_0025CC5C(EntryList *, const Name *) throw();
void *func_002716BC() throw();
s32 func_003713F8(void *, const Name &) throw();
void func_00371424(void *, const Name &, s32) throw();
void func_00288498(s32, s32, s32) throw();
void func_004EECC0(void *, const Name &) throw();
void func_0022C498() throw();
void func_0038BE4C(void *, void (*)()) throw();
s32 func_00362A4C(const char *, s32) throw();
void func_00362C94(s32) throw();

extern const Name D_006E6120, D_006E6180, D_006E61A0, D_006E61C0;
extern const char D_006E61E0[], D_006E5D90[], D_006E61E8[], D_006E61F0[], D_006E6270[];
extern const char D_006E6208[], D_006E6210[], D_006E6218[], D_006E6220[], D_006E6228[];
extern const char D_006E6230[], D_006E6238[], D_006E6240[], D_006E6248[], D_006E6258[], D_006E6268[];
extern u8 D_00649910[];
extern Tally D_00647C48;
extern Times D_00647C58;
extern s32 D_00647C40[];
extern struct Background *D_00647C64;
extern s32 D_0073B658, D_0073B65C, D_0073B660;
extern bool D_0073B654, D_0073B66C;
}
Name getName(void *, const Name &) throw() __asm__("func_003714A0");
inline EntryList::EntryList(const Name &name) { func_0025CC5C(this, &name); }

struct Archive {
    u8 data[0x40];
    Archive(const char *path) { func_00254E68(this, path); }
};
struct Background {
    u8 data[0x80];
    Background(Name name) { func_004EECC0(this, name); }
};

/* Partial layout: the stage name and its archive. */
struct StageClear {
    u8 pad0[0x10];
    Name name;
    Archive *archive;
};

extern "C" void func_004EE0A0(StageClear *self)
{
    func_0036EDFC(D_006E61E0);
    {
        Name key = D_006E6120;
        func_002818B8(func_00281870(), key);
    }
    func_00255718(D_006E5D90);
    if (func_00236928() == 0 && strcmp(D_006E61E8, self->name.text) == 0)
        self->archive = new Archive(D_006E61F0);
    else
        self->archive = new Archive(D_006E6270);
    func_0026706C(self->archive);
    D_0073B65C = 0;
    D_00647C48.count = 0;
    D_00647C48.done = 0;
    D_00647C58.current = 0;
    D_00647C58.previous = 0;
    if (func_00236878()) {
        D_0073B65C = 1;
        D_00647C58.current = func_0022E2E4();
        D_00647C58.previous = func_002358C4(&self->name, D_00647C58.current);
        s32 best = func_00235824(&self->name);
        D_0073B66C = false;
        if (best == 0 || D_00647C58.current < best) {
            func_0023586C(&self->name, D_00647C58.current);
            D_0073B66C = true;
        }
    } else {
        D_0073B65C = 0;
        EntryList list(self->name);
        D_00647C48.done = 0;
        D_00647C48.count = list.count;
        for (s32 i = 0; i < D_00647C48.count; ++i) {
            if (D_00649910[list.entries[i].offset + 0xCC])
                ++D_00647C48.done;
        }
        s32 value = func_003713F8(func_002716BC(), Name(D_006E6180));
        ++value;
        func_00371424(func_002716BC(), Name(D_006E61A0), value);
        Name last;
        last = getName(func_002716BC(), Name(D_006E61C0));
        if (strcmp(D_006E6218, self->name.text) == 0)
            D_0073B660 = 1;
        else if (strcmp(D_006E6220, self->name.text) == 0)
            D_0073B660 = 2;
        else if (strcmp(D_006E6228, self->name.text) == 0)
            D_0073B660 = 3;
        else if (strcmp(D_006E6230, self->name.text) == 0)
            D_0073B660 = 4;
        else if (strcmp(D_006E6238, self->name.text) == 0)
            D_0073B660 = 5;
        else if (strcmp(D_006E6240, self->name.text) != 0 &&
                 (strcmp(D_006E6248, self->name.text) == 0 || strcmp(D_006E6258, self->name.text) == 0))
            D_0073B660 = 6;
        else
            D_0073B660 = 0;
        if (func_00236928())
            D_00647C48.result = 4;
        else if (strcmp(D_006E61E8, self->name.text) == 0)
            D_00647C48.result = 3;
        else {
            Tally *tally;
            s32 outcome;
            if (strcmp(D_006E6268, last.text) != 0) {
                if (strcmp(self->name.text, last.text) != 0) {
                    D_00647C48.result = 4;
                    goto finished;
                }
                tally = &D_00647C48;
                if (tally->done >= tally->count) {
                    outcome = 1;
                    tally->result = outcome;
                } else
                    tally->result = 0;
            } else {
                tally = &D_00647C48;
                /* matching device: the address is complete before the constant is loaded. */
                asm("" : : "r"(tally));
                outcome = 2;
                tally->result = outcome;
            }
        }
    finished:;
    }
    func_00288498(17, 64, 64);
    D_00647C64 = new Background(self->name);
    func_0038BE4C(D_00647C40, func_0022C498);
    D_0073B654 = false;
    if (D_00647C48.result == 2)
        D_0073B658 = func_00362A4C(D_006E6210, 1);
    else
        D_0073B658 = func_00362A4C(D_006E6208, 1);
    func_00362C94(D_0073B658);
}
