#ifndef GAME_SCRIPTS_MOT_STREAM_RECORDS_H
#define GAME_SCRIPTS_MOT_STREAM_RECORDS_H

/*
 * The records of a demo, in the file of the demo and in the blocks of its stream. Each begins with a type and its size. A type
 * with the high bit makes a part of the demo, every other one is a key. A type of zero ends the list.
 */

#include "common.h"

enum RecordType {
    RECORD_ACTOR = 0x8001,              /* ActorRecord */
    RECORD_NODE = 0x8002,               /* NodeRecord */
    RECORD_MODEL_DATA = 0x8003,         /* Blob: a model or motion in memory */
    RECORD_TEXTURE_DATA = 0x8004,       /* Blob */
    RECORD_EFFECT = 0x8005,             /* EffectMaker */
    RECORD_FACE = 0x8006,               /* FaceMaker */
    RECORD_LIGHT = 0x8007,              /* LightMaker */
    RECORD_SCRIPT = 0x8008,             /* ScriptRecord: Lua */
    RECORD_VALUE = 0x8009,              /* ValueMaker */
    RECORD_PLANE = 0x800A,              /* PlaneMaker */
    RECORD_FOG = 0x800B,

    KEY_NODE_POSITION = 2,              /* PoseRecord, as the next three */
    KEY_NODE_ROTATION = 4,              /* TurnRecord */
    KEY_NODE_POSITION_ROTATION = 6,
    KEY_NODE_ALL = 7,
    KEY_CAMERA = 8,                     /* CameraRecord */
    KEY_CAMERA_SWITCH = 9,              /* IdRecord */
    KEY_EFFECT = 10,                    /* KeyRecord */
    KEY_EFFECT_STATE = 11,              /* IdRecord */
    KEY_FACE = 12,                      /* IdRecord */
    KEY_LIGHT = 13,                     /* FlagRecord */
    KEY_LIGHT_COLOR = 14,               /* ColorRecord */
    KEY_LIGHT_STATE = 15,               /* IdRecord */
    KEY_ACTOR_VISIBILITY = 16,          /* VisibilityRecord */
    KEY_VALUE = 17,                     /* IdRecord */
    KEY_LIGHT_PARAMETERS = 18,          /* KeyRecord */
    KEY_PLANE = 19,                     /* KeyRecord */
    KEY_PLANE_COLOR = 20,               /* ColorRecord */
    KEY_PLANE_VISIBILITY = 21,          /* IdRecord */
    KEY_FOG_COLOR = 22,                 /* FadeRecord */
    KEY_FOG_PARAMETERS = 23             /* Vec4Record */
};

struct RecordVector { f32 x, y, z; };
struct ColorBytes { u8 r, g, b, a; };
struct Fixed3 { s16 x, y, z; };
struct Fixed4 { s16 x, y, z, w; };

/* Numbers of type s16 are fixed point: 4096 is 1.0, only in the scale of a plane it is 128. "id" is the number of the part. */
struct Record {
    u16 type;
    u16 size;               /* with this head */
};

/* The makers */
struct ActorRecord : Record { char name[0x20], model[0x20], place[0x20]; };    /* place: the node that is the actor itself */
struct NodeRecord : Record { s32 actor; char name[0x20]; };
struct ScriptRecord : Record { s32 unknown_04; s32 textSize; char text[1]; };
/* These stand behind a Record. */
struct EffectMaker { char name[0x20], effect[0x20]; s32 repeats; };
struct FaceMaker { char name[0x20], texture[0x20]; };
struct LightMaker { char name[0x20]; s32 kind; s32 mask; };     /* kind: LightKind; mask: 1, 2, anything else: all */
struct ValueMaker { char name[0x20]; s32 unknown_20; };
struct PlaneMaker { char name[0x20]; };
/* Data for the renderer, behind a Record. The size in the Record does not count the data. */
struct Blob {
    char name[0x20];
    s32 skip, size;         /* the data begins behind "skip" bytes */
    u8 bytes[1];
    u8 *data() { return bytes + skip; }
    u8 *next() { return bytes + skip + size; }
};

/* The keys */
struct CameraRecord : Record { f32 time; s32 id; RecordVector eye, direction, down; f32 fieldOfView; };
struct PoseRecord : Record { u16 id, part; f32 time; RecordVector pos; Fixed4 rot; Fixed3 scale; s16 flag; };
struct TurnRecord : Record { u16 id, part; f32 time; Fixed4 rot; };
struct KeyRecord : Record { f32 time; s32 id; RecordVector pos; Fixed4 rot; Fixed3 scale; s16 flag; };
struct FlagRecord : Record { f32 time; s32 id; RecordVector pos; Fixed4 rot; s32 flag; };
struct IdRecord : Record { f32 time; s32 id; s32 value; };
struct VisibilityRecord : Record { s32 id; f32 time; s32 value; };
struct ColorRecord : Record { f32 time; s32 id; ColorBytes color; };
struct FadeRecord : Record { f32 time; u8 color[4]; };
struct Vec4Record : Record { f32 time; f32 x, y, z, w; };

#endif
