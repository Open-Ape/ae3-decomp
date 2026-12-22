#include "common.h"

/* A 32-byte name copied as a block of words. */
struct Name {
    s32 word[8];
} __attribute__((aligned(16)));

struct Attributes {
    s32 value[8];
};
struct Record : Attributes {
    s32 extra;
    s32 total;
};

/* Layouts inferred from the four-entry loop and the index at 0x7C. func_002B81CC uses the same row. */
struct Row {
    u8 pad00[0x34];
    Record record;
    s32 pad5C;
    void *entries[4];
};
struct Settings {
    u8 pad00[0xC];
    Row row;
    s32 selected;
};

struct Panel {
    u8 pad000[0x148];
    s32 mode;
    u8 pad14C[0x20];
    f32 step;
    u8 pad170[8];
    s32 selected;
    void *current;
    void *entries[4];
    u8 changed;
    u8 pad191[7];
    Record record;
};

extern "C" {
extern Settings D_00649910;
extern const Name D_006F7820;
s32 func_00362178(const Name &name);
}

static inline void setCurrent(Panel *panel, void *entry, s32 v0, s32 v1, s32 v2, s32 v3, s32 v4, s32 v5, s32 v6,
                              s32 v7, s32 extra, s32 total)
{
    panel->record.total = total;
    panel->current = entry;
    panel->record.value[0] = v0;
    panel->record.value[1] = v1;
    panel->record.value[2] = v2;
    panel->record.value[3] = v3;
    panel->record.value[4] = v4;
    panel->record.value[5] = v5;
    panel->record.value[6] = v6;
    panel->record.value[7] = v7;
    panel->record.extra = extra;
}

/* Copies the saved selection into the panel and passes the effect name to func_00362178. */
extern "C" void func_002B8044(Panel *panel)
{
    const Settings *settings = &D_00649910;

    panel->mode = 1;
    panel->step = 0.03f;
    for (s32 i = 0; i < 4; i++) {
        panel->entries[i] = settings->row.entries[i];
    }

    s32 selected = settings->selected;
    const Record &saved = settings->row.record;
    setCurrent(panel, settings->row.entries[selected], saved.value[0], saved.value[1], saved.value[2], saved.value[3],
               saved.value[4], saved.value[5], saved.value[6], saved.value[7], saved.extra, saved.total);

    Name name(D_006F7820);
    panel->selected = selected;
    panel->changed = 0;
    func_00362178(name);
}
