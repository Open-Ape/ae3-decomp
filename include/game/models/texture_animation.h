#ifndef GAME_MODELS_TEXTURE_ANIMATION_H
#define GAME_MODELS_TEXTURE_ANIMATION_H

/*
 * The two kinds of files that hold many resources in one, and the two controllers. (The file has its name from the options
 * "anim_tex_..." of a model, the first texts in it.)
 *
 * Package (.pck): a table of entries, each with a name, a kind with options, and data. The kind is a text such as "i3r static
 * bg" or "tm2"; an option may have a value: "prio=3". Models, textures, motions and collision go to their managers with
 * PackageReader_addResources; everything else is found with PackageReader_getSection.
 *
 *     PackageReader package;  PackageReader_construct(&package, file);  PackageReader_addResources(&package);  ..._destruct
 *
 * Archive: an older and simpler form, records one after the other, each with a tag of three letters. The same way of use with
 * ArchiveReader. Small packages of the menus and the galleries are made like this.
 *
 * Both readers only point into the file: it must stay in memory as long as its models and textures are used.
 *
 * Controllers: pads_update reads both once in a frame into pads_states.
 */

#include "game/types.h"

struct PackageEntry {
    const char *name;
    const char *kind;           /* 0x04: and the options after it */
    void *data;                 /* 0x08 */
    s32 size;                   /* 0x0C */

    PackageEntry() {}
    PackageEntry(const char *name, const char *kind, void *data, s32 size) : name(name), kind(kind), data(data), size(size) {}
};

struct PackageEntryList {
    PackageEntry *start, *finish, *endOfStorage;
};

/* The entries of one kind. */
struct PackageSection {
    PackageEntryList *entries;
};

/* A package in memory. */
struct Package {
    /* How an entry stands in the file: places of its texts and its data. */
    struct Record {
        s32 name, kind, data, size;
    };

    u8 *data;                   /* 0x00: the file; the places of the data count from here */
    u8 *header;                 /* 0x04: the same */
    char *texts;                /* 0x08: the same; the places of the texts count from here */
    s32 count;                  /* 0x0C */
    Record *records;            /* 0x10 */

    char *getText(s32 place) { return texts + place; }
};

struct PackageReader {
    Package *package;
};

struct ArchiveEntry {
    simd::Octaword name;
    void *data;                 /* 0x20 */
    s32 size;                   /* 0x24 */

    ArchiveEntry(const simd::Octaword &name, void *data, s32 size) : name(name), data(data), size(size) {}
};                              /* 0x30 */

struct ArchiveEntryList {
    ArchiveEntry *start, *finish, *endOfStorage;
};

/* The entries of an archive, sorted by their tags. */
struct Archive {
    ArchiveEntryList models;    /* 0x00: "pts" */
    ArchiveEntryList textures;  /* 0x0C: "tm2" */
    ArchiveEntryList motions;   /* 0x18: "anm" */
    ArchiveEntryList screens;   /* 0x24: "uis" */
    ArchiveEntryList binaries;  /* 0x30: "bin" */
    ArchiveEntryList ipcs;      /* 0x3C: "ipc", pictures for the IPU */
    ArchiveEntryList xmls;      /* 0x48: "xml" */
};

struct ArchiveReader {
    Archive *archive;
};

/* What a controller does in this frame. */
struct PadState {
    s32 buttons;                /* 0x00: one bit for each button that is down, in the order of pads_buttonNumbers */
    s32 pressed;                /* 0x04: only those that went down in this frame */
    f32 leftX, leftY;           /* 0x08: the left stick, -1 to 1 */
    f32 rightX, rightY;         /* 0x10 */
};

extern "C" {
void PackageReader_construct(PackageReader *self, const void *file);
void PackageReader_destruct(PackageReader *self);
/* Collects the entries of a kind; the result is their number. */
s32 PackageReader_getSection(PackageReader *self, const char *kind, PackageSection *out);
void PackageReader_addResources(PackageReader *self);
void PackageReader_removeResources(PackageReader *self);

void PackageSection_construct(PackageSection *self);
void PackageSection_destruct(PackageSection *self);
s32 PackageSection_getCount(PackageSection *self) throw();
PackageEntry *PackageSection_getEntry(PackageSection *self, s32 index);

/* The place of an option in the text of the entry, or its value if it has one ("prio=3"), or 0. */
const char *PackageEntry_findOption(PackageEntry *self, const char *option) throw();
/* The value of an option, at most 31 letters; empty if there is none. */
simd::Octaword PackageEntry_getOption(PackageEntry *self, const char *option) throw();

void ArchiveReader_construct(ArchiveReader *self, void *file);
void ArchiveReader_destruct(ArchiveReader *self);
void ArchiveReader_addResources(ArchiveReader *self);
void ArchiveReader_removeResources(ArchiveReader *self);
s32 ArchiveReader_getModelCount(ArchiveReader *self);
ArchiveEntry *ArchiveReader_getModel(ArchiveReader *self, s32 index);
s32 ArchiveReader_getTextureCount(ArchiveReader *self);
ArchiveEntry *ArchiveReader_getTexture(ArchiveReader *self, s32 index);
void *ArchiveReader_getTextureData(ArchiveReader *self, s32 index);
s32 ArchiveReader_getMotionCount(ArchiveReader *self);
ArchiveEntry *ArchiveReader_getMotion(ArchiveReader *self, s32 index);
s32 ArchiveReader_getScreenCount(ArchiveReader *self);
ArchiveEntry *ArchiveReader_getScreen(ArchiveReader *self, s32 index);
void *ArchiveReader_getScreenData(ArchiveReader *self, s32 index);
s32 ArchiveReader_getBinaryCount(ArchiveReader *self);
ArchiveEntry *ArchiveReader_getBinary(ArchiveReader *self, s32 index);
void *ArchiveReader_getBinaryData(ArchiveReader *self, s32 index);
s32 ArchiveReader_getBinarySize(ArchiveReader *self, s32 index);
ArchiveEntry *ArchiveReader_getIpc(ArchiveReader *self, s32 index);
void *ArchiveReader_getIpcData(ArchiveReader *self, s32 index);
void *ArchiveReader_getXmlData(ArchiveReader *self, s32 index);
s32 ArchiveReader_getXmlSize(ArchiveReader *self, s32 index);

/* ---- Controllers ---- */

extern PadState pads_states[2];

void pads_open();
void pads_close();
void pads_update();
/* Asks for vibration in this frame: small: the weak motor; big: strength of the other one, 0 to 1. The strongest request counts. */
void pads_vibrate(s32 pad, bool small, f32 big);
void pads_stopVibration();
/* Keeps what the first controller does, up to two minutes, and writes it to a file at the end. For development. */
void pads_startRecording(const char *file);
void pads_stopRecording();
/* From now on a recording takes the place of the first controller. */
void pads_startPlayback(const char *file);
void pads_stopPlayback();
}

#endif
