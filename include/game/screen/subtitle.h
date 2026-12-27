#ifndef GAME_SCREEN_SUBTITLE_H
#define GAME_SCREEN_SUBTITLE_H

#include "game/screen/text_handle.h"
#include "game/types.h"

/*
 * Texts that follow a film or a demo:
 *
 *     Subtitles   one line at a time, each with a begin and an end, from a table (SubtitleTrack)
 *     Credits     the staff roll: all texts of a file one below the other, which move upwards
 *
 * Both are used in the same way. The owner makes the object, opens it, and tells it in every frame how far the film is
 * (..._setTime, in seconds). They return false when there is nothing more to show. The texts themselves are TextLabels
 * (text_panel.h), known by a handle.
 */

/* One line of a track. */
struct SubtitleLine {
    s32 text;               /* 0x00: number n of the text "subtitle_<n>", or NO_TEXT */
    s32 event;              /* 0x04: a number for the owner, see Subtitles_getEvent; its meaning is not known */
    f32 begin, end;         /* 0x08: seconds */
};

/* sizeof is 0x10. */

enum {
    NO_LINE = -1,           /* index of a line: none is shown now */
    NO_TEXT = -1            /* SubtitleLine::text: the line has only an event */
};

/* What a file of the kind sbt contains. The lines are in the order of their time and do not overlap. */
struct SubtitleTable {
    s32 unknown_00;
    s32 lineCount;          /* 0x04 */
    f32 unknown_08;
    f32 end;                /* 0x0C: seconds; after this the track is over */
    SubtitleLine lines[1];  /* 0x10: lineCount of them */
};

/*
 * The two files of a film: <folder>/<name>.sbt says when a line is shown, and <folder>/<name>.bin is the text file with its words.
 * They are loaded while the track lives.
 */
struct SubtitleTrack {
    char folder[0x40];      /* 0x00: "/demo" or "/movie" */
    char name[0x40];        /* 0x40: of the film, in a European language followed by "_<language>"; also names the text file */
    const SubtitleTable *table; /* 0x80 */
};

/* sizeof is 0x84. */

/*
 * The subtitles of a film (MpegDemoScene_update) or of a demo (DemoPlayer in demo_player.h). The option for the subtitles only decides
 * whether the text can be seen; the lines come and go in any case.
 */
struct Subtitles {
    SubtitleTrack *track;   /* 0x04: 0 until Subtitles_open */
    TextHandle text;        /* 0x08: of the line that is shown */
    f32 time;               /* 0x0C: seconds, only for Subtitles_advance */
    s32 line;               /* 0x10: index of the present line, or NO_LINE */
    s32 begunEvent;         /* 0x14: event of the line that has begun in this frame, 0 if none has */
    s32 endedEvent;         /* 0x18: event of the line that has ended in this frame, 0 if none has */
    simd::Vector letterSize;    /* 0x20: x and y; only the Japanese version uses it, the later ones have 0.7 */
    simd::Vector place;     /* 0x30: of the text, in parts of the screen. The owners change it after Subtitles_open */
    u8 isShown;             /* 0x40 */

    Subtitles();
    virtual ~Subtitles();
};

/* sizeof is 0x50. */

struct TextKeyContainer;    /* a container of the C++ library with the names of texts, up to 31 letters each */

/* The names of all texts in a text file, in their order. The class belongs to the area text. */
struct TextKeyList {
    TextKeyContainer *keys;

    TextKeyList();
    ~TextKeyList();
};

enum { CREDITS_LINES = 22 };    /* handles for lines; about 20 of them are on the screen at the same time (448 pixels, 23.4 for a line) */

/* The staff roll. Its text file has one text for each line; an empty text is an empty line. */
struct Credits {
    f32 time;               /* 0x04: seconds, only for Credits_advance. Nothing sets it at the start */
    b8 isCounted;           /* 0x08: keys and height are known; the first Credits_setTime does it */
    TextKeyList keys;       /* 0x0C */
    char folder[0x40];      /* 0x10: "/etc/credit" */
    char name[0x40];        /* 0x50: "credit"; empty until Credits_open */
    f32 lineHeight;         /* 0x90: pixels */
    s32 unknown_94;         /* only set to 0 */
    u8 unknown_98[0xF0 - 0x98];
    TextHandle lines[CREDITS_LINES];    /* 0xF0: line n is in lines[n % CREDITS_LINES] */
    s32 lastLine;           /* 0x148: index of the newest line, -1 at the start */
    f32 duration;           /* 0x14C: seconds for the whole roll */
    f32 height;             /* 0x150: of all lines together, in pixels */
    simd::Vector letterSize;    /* 0x160 */
    simd::Vector place;     /* 0x170: added to the place of each line, in parts of the screen */
#ifndef VERSION_SCPS_15096
    u8 isShown;             /* 0x180 */
#endif

    Credits();
    virtual ~Credits();
};

/* sizeof is 0x190, in the Japanese version 0x180. */

extern "C" {

/* Loads and frees the two files of a track. */
void SubtitleTrack_construct(SubtitleTrack *self, const char *folder, const char *name);
void SubtitleTrack_destruct(SubtitleTrack *self);
/* The index of the line that is shown at this time in seconds, NO_LINE if none is. */
s32 SubtitleTrack_findLine(const SubtitleTrack *self, f32 time);

/* Loads the track of a film and reads the option "subtitle_flag". The object can be opened again for another film.
 * always: the subtitles are seen even if the option is off. */
#ifdef VERSION_SCES_53642
void Subtitles_open(Subtitles *self, const char *folder, const char *name, u8 always);
#else
void Subtitles_open(Subtitles *self, const char *folder, const char *name);
#endif
/* Shows or hides the present line and all that follow. Not in the Japanese version. */
#ifndef VERSION_SCPS_15096
void Subtitles_setShown(Subtitles *self, u8 shown);
#endif
/* Shows the line for this time, in seconds from the beginning of the film. False without a track and after its end. */
bool Subtitles_setTime(Subtitles *self, f32 time);
/* The same with a clock of its own, which goes on by one frame. No caller. */
bool Subtitles_advance(Subtitles *self);
/* The events of the track, 0 for none: of the line that has just begun, of the present line, of the line that has just ended. None
 * of the three has a caller, so the game does nothing with the events. */
s32 Subtitles_getBegunEvent(Subtitles *self);
s32 Subtitles_getEvent(Subtitles *self);
s32 Subtitles_getEndedEvent(Subtitles *self);

/* Loads the text file; duration: seconds for the whole roll. */
void Credits_open(Credits *self, const char *folder, const char *name, f32 duration);
/* Shows or hides all lines. While they are hidden no new ones are made. Not in the Japanese version. */
#ifndef VERSION_SCPS_15096
void Credits_setShown(Credits *self, u8 shown);
#endif
/* Moves the roll to the place that belongs to this time, in seconds. False at the start (time 0), at the end, and if nothing is
 * open. */
bool Credits_setTime(Credits *self, f32 time);
/* The same with a clock of its own, which goes on by one frame. No caller. */
bool Credits_advance(Credits *self);

}

#endif
