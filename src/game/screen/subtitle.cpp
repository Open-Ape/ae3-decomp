/*
 * The subtitles of films and demos, and the credits. The owner says in every frame how many seconds of the film have passed; the
 * functions here find the texts for that time, make them and put them to their place.
 *
 * Credits_setTime and SubtitleTrack_findLine are in the folder subtitle/, because they match only with other options.
 */
#include "game/screen/subtitle.h"
#include "game/game/play_status.h"

/* The owner of all files, and the files that it has loaded from one folder. */
struct FileManager;

struct FileGroup {
    u8 unknown_00[16];

    FileGroup();
    ~FileGroup();
};

extern "C" {
extern f32 game_pictureTime;      /* seconds per frame */
extern u8 language_isEuropean;       /* not 0: one of the European languages */

s32 sprintf(char *out, const char *format, ...);
s32 snprintf(char *out, u32 size, const char *format, ...);
char *strncpy(char *out, const char *text, u32 size);
char *strncat(char *out, const char *text, u32 size);

simd::Octaword Octaword_fromText(const char *text);
const char *language_getCode();        /* the short name of the language */

/* Text files */
void text_addFile(s32 contents, s32 size, const char *name, s32 unknown);  /* makes a file in memory known by its name */
void text_removeFile(const char *name);                                       /* and forgets it */
s32 text_create(const char *file, const char *key, const simd::Octaword &style);  /* makes a label; the result is its handle */

FileManager *fileReader();
s32 FileReader_getDefaultAllocator(FileManager *self);
s32 FileReader_load(FileManager *self, const char *path, s32 unknown, s32 flags);    /* loads a file */
void FileReader_free(FileManager *self, const char *path);                    /* frees it */
s32 FileReader_listDirectory(FileManager *self, FileGroup *out, const char *folder, const char *extension);
s32 FileList_findData(FileGroup *self, const char *name);   /* address of the contents of a file */
s32 FileList_findSize(FileGroup *self, const char *name);   /* its size */
}

/* The name of a style in font_desc.exdb. */
union StyleName {
    char text[32];
    simd::Octaword name;
};

/* One number of a vector: { &v, 1 } is y. */
struct Lane {
    const simd::Vector *vector;
    s32 index;
};

static inline f32 read(const Lane &lane)
{
    u128 rotated;
    /* matching device: there is no builtin for this rotation; the hardware needs three instructions before mtsab. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(rotated) : "r"(lane.index * 4), "r"(lane.vector->quad));
    f32 number;
    /* matching device: read the low word as a float. */
    asm("sll %0,%1,0" : "=r"(number) : "r"(rotated));
    return number;
}

/*
 * matching device: the place in front of a line, so that the line is before[1]. The head of the table is as large as a line, and
 * retail adds its size only when it reads a field.
 */
static inline const SubtitleLine *beforeLine(const SubtitleTable *table, s32 index)
{
    return (const SubtitleLine *)table + index;
}

/* Makes "<folder>/<name><extension>". The extension is a reference to the text itself: with a pointer the code comes out differently. */
template <u32 SIZE>
static inline void makePath(char (&path)[0x80], const char *folder, const char *name, const char (&extension)[SIZE])
{
    strncpy(path, folder, sizeof(path));
    strncat(path, "/", sizeof(path));
    strncat(path, name, sizeof(path));
    strncat(path, extension, sizeof(path));
}

/* ----------------------------------------------------------------------------------------------------------- the subtitles */

Subtitles::Subtitles()
{
    track = 0;
}

static inline void deleteTrack(SubtitleTrack *track)
{
    if (track) {
        SubtitleTrack_destruct(track);
        delete track;
    }
}

Subtitles::~Subtitles()
{
    removeText(text);
    deleteTrack(track);
}

#ifndef VERSION_SCPS_15096
/* What the player has chosen in the options. */
static inline u8 areSubtitlesOn()
{
    ValueTable *values = getGameValues();
    return values->getNumber(Octaword_fromText("subtitle_flag"));
}
#endif

extern "C" {

#ifdef VERSION_SCES_53642
void Subtitles_open(Subtitles *self, const char *folder, const char *name, u8 always)
#else
void Subtitles_open(Subtitles *self, const char *folder, const char *name)
#endif
{
    deleteTrack(self->track);
    SubtitleTrack *track = new SubtitleTrack;
    SubtitleTrack_construct(track, folder, name);
    self->track = track;
    self->letterSize = makeVector(0.75f, 0.75f, 1.0f, 0.0f);
    self->time = 0.0f;
    self->place = makeVector(0.5f, 0.81f, 0.0f, 0.0f);
    self->line = NO_LINE;
#ifdef VERSION_SCPS_15096
    ValueTable *values = getGameValues();
    self->isShown = values->getNumber(Octaword_fromText("subtitle_flag"));
#elif defined(VERSION_SCES_53642)
    Subtitles_setShown(self, always || areSubtitlesOn());
#else
    Subtitles_setShown(self, areSubtitlesOn());
#endif
    self->endedEvent = self->begunEvent = 0;
}

#ifndef VERSION_SCPS_15096
void Subtitles_setShown(Subtitles *self, u8 shown)
{
    self->isShown = shown;
    showText(self->text, shown);
}
#endif

/*
 * When a line begins its text is made, and when it ends the text is removed. The time may jump: a new line is looked for from the
 * start of the track.
 */
bool Subtitles_setTime(Subtitles *self, f32 time)
{
#ifdef VERSION_SCPS_15096
    static const StyleName subtitleStyle = { "demo" };
#else
    static const StyleName subtitleStyle = { "subtitle" };
#endif
    char key[32];

    if (!self->track)
        return false;
    const SubtitleTable *table = self->track->table;
    self->endedEvent = self->begunEvent = 0;
    if (time > table->end) {
        removeText(self->text);
        self->line = NO_LINE;
        return false;
    }
    if (self->line != NO_LINE) {
        const SubtitleLine *before = beforeLine(table, self->line);
        if (time < before[1].begin || time > before[1].end) {
            self->endedEvent = before[1].event;
            removeText(self->text);
            self->line = NO_LINE;
        }
    }
    if (self->line == NO_LINE) {
        self->line = SubtitleTrack_findLine(self->track, time);
        if (self->line != NO_LINE) {
            const SubtitleLine *before = beforeLine(self->track->table, self->line);
            self->begunEvent = before[1].event;
#ifdef VERSION_SCPS_15096
            /* This version makes no text while the subtitles are off. */
            if (before[1].text != NO_TEXT && self->isShown) {
                sprintf(key, "subtitle_%d", before[1].text);
                removeText(self->text);
                self->text.id = text_create(self->track->name, key, simd::Octaword(subtitleStyle.name));
                TextLabel_setStays(labelOf(self->text), 1);
                TextLabel_setInstant(labelOf(self->text), 1);
                TextLabel_setFadesIn(labelOf(self->text), 0);
                TextLabel_setCentred(labelOf(self->text), 1);
                TextLabel_setScale(labelOf(self->text), self->letterSize);
                TextLabel_setScreenPlace(labelOf(self->text), self->place);
            }
#else
            if (before[1].text != NO_TEXT) {
                sprintf(key, "subtitle_%d", before[1].text);
                removeText(self->text);
                self->text.id = text_create(self->track->name, key, simd::Octaword(subtitleStyle.name));
                TextLabel_setStays(labelOf(self->text), 1);
                TextLabel_setInstant(labelOf(self->text), 1);
                TextLabel_setFadesIn(labelOf(self->text), 0);
                TextLabel_setScale(labelOf(self->text), makeVector(0.7f, 0.7f, 1.0f, 1.0f));
                TextLabel_setCentred(labelOf(self->text), 1);
                TextLabel_setScreenPlace(labelOf(self->text), self->place);
                showText(self->text, self->isShown);
            }
#endif
        }
    }
    return true;
}

bool Subtitles_advance(Subtitles *self)
{
    bool goesOn = false;
    if (self->track) {
        goesOn = Subtitles_setTime(self, self->time);
        if (goesOn)
            self->time += game_pictureTime;
    }
    return goesOn;
}

s32 Subtitles_getBegunEvent(Subtitles *self)
{
    return self->track ? self->begunEvent : 0;
}

s32 Subtitles_getEvent(Subtitles *self)
{
    if (self->track && self->line != NO_LINE)
        return beforeLine(self->track->table, self->line)[1].event;
    return 0;
}

s32 Subtitles_getEndedEvent(Subtitles *self)
{
    return self->track ? self->endedEvent : 0;
}

}

/* ------------------------------------------------------------------------------------------------------------- the credits */

Credits::Credits()
{
    name[0] = 0;
#ifndef VERSION_SCPS_15096
    Credits_setShown(this, true);
#endif
}

Credits::~Credits()
{
    char path[0x80];

    if (name[0]) {
        for (s32 i = 0; i < CREDITS_LINES; i++)
            removeText(lines[i]);
        FileManager *files = fileReader();
        text_removeFile(name);
        makePath(path, folder, name, ".bin");
        FileReader_free(files, path);
    }
}

extern "C" {

void Credits_open(Credits *self, const char *folder, const char *name, f32 duration)
{
    char path[0x80];
    Lane letterHeight;

    strncpy(self->folder, folder, sizeof(self->folder));
    strncpy(self->name, name, sizeof(self->name));
    makePath(path, self->folder, self->name, ".bin.sz");

    FileManager *files = fileReader();
    FileGroup group;
    FileReader_load(files, path, FileReader_getDefaultAllocator(files), 0);
    FileReader_listDirectory(files, &group, self->folder, "bin");
    s32 contents = FileList_findData(&group, self->name);
    text_addFile(contents, FileList_findSize(&group, self->name), self->name, 2);

    self->duration = duration;
    self->isCounted = false;
    simd::Vector letterSize;
    letterSize = makeVector(0.65f, 0.65f, 1.0f, 0.0f);
    self->letterSize = letterSize;
    self->place = makeVector(0.1f, 0.0f, 0.0f, 0.0f);
    letterHeight.vector = &letterSize;
    letterHeight.index = 1;
    self->lineHeight = read(letterHeight) * 36.0f;
    self->lastLine = -1;
    self->unknown_94 = 0;
    for (s32 i = 0; i < CREDITS_LINES; ++i)
        removeText(self->lines[i]);
}

#ifndef VERSION_SCPS_15096
void Credits_setShown(Credits *self, u8 shown)
{
    self->isShown = shown;
    if (shown) {
        for (s32 i = 0; i < CREDITS_LINES; i++) {
            if (exists(self->lines[i]))
                setVisibility(labelOf(self->lines[i]), 1.0f);
        }
    } else {
        for (s32 i = 0; i < CREDITS_LINES; i++) {
            if (exists(self->lines[i]))
                setVisibility(labelOf(self->lines[i]), 0.0f);
        }
    }
}
#endif

bool Credits_advance(Credits *self)
{
    bool goesOn = false;
    if (self->name[0]) {
        goesOn = Credits_setTime(self, self->time);
        if (goesOn)
            self->time += game_pictureTime;
    }
    return goesOn;
}

}

/* --------------------------------------------------------------------------------------------------------------- the track */

/* These two and SubtitleTrack_findLine were inline functions of a class in the original: the compiler has put them behind all others. */
extern "C" {

void SubtitleTrack_construct(SubtitleTrack *self, const char *folder, const char *name)
{
    char path[0x80];

    strncpy(self->folder, folder, sizeof(self->folder));
    strncpy(self->name, name, sizeof(self->name));
#ifndef VERSION_SCPS_15096
    if (language_isEuropean)
        snprintf(self->name, sizeof(self->name), "%s_%s", name, language_getCode());
#endif
    FileManager *files = fileReader();
    FileGroup group;
    makePath(path, self->folder, self->name, ".sbt");
    FileReader_load(files, path, FileReader_getDefaultAllocator(files), 0);
    FileReader_listDirectory(files, &group, self->folder, "sbt");
    self->table = (const SubtitleTable *)FileList_findData(&group, self->name);
    makePath(path, self->folder, self->name, ".bin");
    FileReader_load(files, path, FileReader_getDefaultAllocator(files), 0);
    FileReader_listDirectory(files, &group, self->folder, "bin");
    s32 contents = FileList_findData(&group, self->name);
    text_addFile(contents, FileList_findSize(&group, self->name), self->name, 2);
}

void SubtitleTrack_destruct(SubtitleTrack *self)
{
    char path[0x80];

    FileManager *files = fileReader();
    makePath(path, self->folder, self->name, ".sbt");
    FileReader_free(files, path);
    text_removeFile(self->name);
    makePath(path, self->folder, self->name, ".bin");
    FileReader_free(files, path);
}

}
