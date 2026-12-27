/*
 * What happens when somebody is hit: reads the file "damageconfig" at the start of the program and answers questions about it.
 * include/game/game/damage_config.h explains the file.
 */
#include "game/game/damage_config.h"
#include "name_compare.h"

struct FileChunks;

extern "C" {
s32 strcmp(const char *, const char *);
s32 atoi(const char *);
f32 atoff(const char *);
s128 quadword_fromText(const char *text);                   /* a name of 16 letters */

/* files that were loaded in one piece */
void *fileReader();                                  /* the owner of the files */
s32 FileReader_listDirectory(void *files, FileChunks *result, const char *folder, const char *kind); /* loads a folder */
void FileList_construct(FileChunks *self);                   /* constructor */
void FileList_destruct(FileChunks *self);                   /* destructor */
const char *FileList_findData(FileChunks *self, const char *name); /* contents of a file */
s32 FileList_findSize(FileChunks *self, const char *name);  /* its size */

s32 DamageConfig_findHitKind(DamageConfig *self, s128 name);
s32 DamageConfig_findReceiver(DamageConfig *self, s128 name);
void DamageConfigReader_readHitKind(DamageConfigReader *self, const char **attributes);
void DamageConfigReader_storeHitKinds(DamageConfigReader *self);
void DamageConfigReader_makeReceivers(DamageConfigReader *self, const char **attributes);
void DamageConfigReader_readReceiver(DamageConfigReader *self, const char **attributes);
void DamageConfigReader_readReaction(DamageConfigReader *self, const char **attributes);
}

/* A folder of files in memory. */
struct FileChunks {
    u128 unknown_00;

    FileChunks() { FileList_construct(this); }
    ~FileChunks() { FileList_destruct(this); }
};

DamageReceiver::~DamageReceiver()
{
    delete[] reactions;
}

extern "C" {

const Reaction *DamageReceiver_getReaction(const DamageReceiver *self, const HitWithKind *hit)
{
    return &self->reactions[DamageConfig_findHitKind(&DamageConfig::instance(), hit->kind)];
}

void damageConfig_load()
{
    DamageConfig::instance();
    FileChunks startup;
    FileReader_listDirectory(fileReader(), &startup, "/startup", "xml");
    const char *text = FileList_findData(&startup, "damageconfig");
    DamageConfigReader reader;
    reader.parse(text, FileList_findSize(&startup, "damageconfig"), true);
}

void damageConfig_unload()
{
    DamageConfig *config = &DamageConfig::instance();
    if (config->hitKinds) {
        delete[] config->hitKinds;
        config->hitKinds = 0;
    }
    if (config->receivers) {
        delete[] config->receivers;
        config->receivers = 0;
    }
}

HitKind *findHitKind(s128 name)
{
    DamageConfig &config = DamageConfig::instance();
    s32 number = DamageConfig_findHitKind(&config, name);
    return &config.hitKinds[number];
}

DamageReceiver *findDamageReceiver(const s128 *name)
{
    DamageConfig &config = DamageConfig::instance();
    s32 number = DamageConfig_findReceiver(&config, *name);
    return &config.receivers[number];
}

}

/* What the original had inside the classes. */

/* A reader that does not care for the text between the elements. This file is the first one that uses it. */
void XmlReader::characterData(const char *, s32)
{
}

extern "C" {

s32 DamageConfig_findHitKind(DamageConfig *self, s128 name)
{
    if (emptyNameAsm4(name))
        return 0;
    s32 count = self->hitKindCount;
    for (s32 i = 0; i < count; ++i) {
        const HitKind &kind = self->hitKinds[i];
        if (sameName(kind.name, name))
            return i;
    }
    return 0;
}

s32 DamageConfig_findReceiver(DamageConfig *self, s128 name)
{
    s32 count = self->receiverCount;
    for (s32 i = 0; i < count; ++i) {
        const DamageReceiver &receiver = self->receivers[i];
        if (sameName(receiver.name, name))
            return i;
    }
    return 0;
}

}

DamageConfigReader::DamageConfigReader()
{
    hitKindCount = 0;
    receiver = 0;
}

void DamageConfigReader::startElement(const char *element, const char **attributes)
{
    if (strcmp(element, "attr") == 0)
        DamageConfigReader_readHitKind(this, attributes);
    else if (strcmp(element, "recv_list") == 0)
        DamageConfigReader_makeReceivers(this, attributes);
    else if (strcmp(element, "recv") == 0)
        DamageConfigReader_readReceiver(this, attributes);
    else if (strcmp(element, "res") == 0)
        DamageConfigReader_readReaction(this, attributes);
}

void DamageConfigReader::endElement(const char *element)
{
    if (strcmp(element, "attr_list") == 0)
        DamageConfigReader_storeHitKinds(this);
    else if (strcmp(element, "recv") == 0)
        receiver++;
}

extern "C" {

void DamageConfigReader_readHitKind(DamageConfigReader *self, const char **attributes)
{
    HitKind &kind = self->hitKinds[self->hitKindCount++];
    for (; *attributes; attributes += 2) {
        if (!strcmp(attributes[0], "name"))
            kind.name = quadword_fromText(attributes[1]);
        else if (!strcmp(attributes[0], "guard"))
            kind.guard = 1;
        else if (!strcmp(attributes[0], "drop"))
            kind.drop = atoff(attributes[1]);
        else if (!strcmp(attributes[0], "down"))
            kind.down = atoff(attributes[1]);
    }
}

void DamageConfigReader_storeHitKinds(DamageConfigReader *self)
{
    DamageConfig *config = &DamageConfig::instance();
    config->hitKindCount = self->hitKindCount;
    config->hitKinds = new HitKind[self->hitKindCount];
    s32 i, count = self->hitKindCount;
    for (i = 0; i < count; i++) {
        /* matching device: both addresses are made from the number for each entry. */
        asm("" : "+r"(i));
        config->hitKinds[i] = self->hitKinds[i];
    }
}

void DamageConfigReader_makeReceivers(DamageConfigReader *, const char **attributes)
{
    DamageConfig &config = DamageConfig::instance();
    for (; *attributes; attributes += 2) {
        if (!strcmp(attributes[0], "num")) {
            s32 count = atoi(attributes[1]);
            config.receiverCount = count;
            /* matching device: the address of the field is kept while the receivers are made. */
            register DamageReceiver **receivers asm("$18") = &config.receivers;
            asm("" : "+r"(receivers));
            *receivers = new DamageReceiver[count];
            break;
        }
    }
}

/* A reaction without a name for each kind of hit; readReaction fills in those of the file. */
void DamageConfigReader_readReceiver(DamageConfigReader *self, const char **attributes)
{
    DamageConfig &config = DamageConfig::instance();
    DamageReceiver &receiver = config.receivers[self->receiver];
    for (; *attributes; attributes += 2) {
        if (!strcmp(attributes[0], "name"))
            receiver.name = quadword_fromText(attributes[1]);
    }
    /* matching device: the address of the field is kept while the reactions are made. */
    Reaction **reactions = &receiver.reactions;
    asm("" : "+r"(reactions));
    *reactions = new Reaction[config.hitKindCount];
}

void DamageConfigReader_readReaction(DamageConfigReader *self, const char **attributes)
{
    DamageConfig &config = DamageConfig::instance();
    s32 kind = -1;
    s128 reaction = 0;
    for (; *attributes; attributes += 2) {
        if (!strcmp(attributes[0], "attr"))
            kind = DamageConfig_findHitKind(&config, quadword_fromText(attributes[1]));
        else if (!strcmp(attributes[0], "react"))
            reaction = quadword_fromText(attributes[1]);
    }
    config.receivers[self->receiver].reactions[kind].name = reaction;
}

}
