#ifndef GAME_MONKEYS_PROFILE_H
#define GAME_MONKEYS_PROFILE_H

#include "game/entity.h"

/*
 * The tables of the monkeys. Each struct is one row of a table (*.exdb on the disc) and its fields have the names of the
 * columns. The numbers behind the names are what the game takes if the table has no such column. Lengths are in the units of
 * the stage (a monkey is about 10 high), times in seconds, speeds in units per second, angles in degrees.
 */
namespace monkey {

/* monkeyprofile.exdb: one row for each monkey, and some for kinds of them. */
struct Profile {
    simd::Octaword name;
    simd::Octaword alternate;       /* 0x020 */
    simd::Octaword base_process;    /* 0x040: what it does (monkeyProcess_createBase) */
    simd::Octaword club_event;      /* 0x060: rows of monkeyevent.exdb: with the player's club in its hand */
    simd::Octaword config;          /* 0x080: row of monkeymotion.exdb, "default" */
    simd::Octaword esc_event0;      /* 0x0A0: what it does while it runs away */
    simd::Octaword esc_event1;
    simd::Octaword esc_event2;
    simd::Octaword guard_event;     /* 0x100: when the player strikes at it */
    simd::Octaword idle_anim0;      /* 0x120: motions while nothing happens */
    simd::Octaword idle_anim1;
    simd::Octaword low_model;       /* 0x160: the model for far away; else "ape_lod_<index>" */
    simd::Octaword mad_event0;      /* 0x180: when it is mad */
    simd::Octaword mad_event1;
    simd::Octaword net_event;       /* 0x1C0: with the player's net in its hand */
    simd::Octaword options;         /* 0x1E0: letters, see BodyOption */
    simd::Octaword parts[7];        /* 0x200: the parts of its model, parts0 to parts6 */
    simd::Octaword parts_eye;       /* 0x2E0 */
    simd::Octaword parts_rhand;     /* 0x300: what it holds in its right hand */
    simd::Octaword rhand_event;     /* 0x320: what it does with that */
    f32 alert_delay;                /* 0x340: 1 */
    f32 alert_dist;                 /* 0x344: 120 */
    f32 alert_look;                 /* 0x348: 0.33 */
    f32 idle_interval_max;          /* 0x34C: 10 */
    f32 idle_interval_min;          /* 0x350: 3 */
    f32 madness;                    /* 0x354: 12, how long it stays mad */
    f32 mentality;                  /* 0x358: 30, the hits it bears before it goes mad */
    f32 mentality_recover;          /* 0x35C: 2 */
    f32 parry_rate;                 /* 0x360: 0; no function of the monkeys reads it */
    f32 run_accel;                  /* 0x364: 6 */
    f32 run_vel;                    /* 0x368: 60 */
    f32 stamina;                    /* 0x36C: 10, the hits it bears before it is stunned */
    f32 stamina_recover;            /* 0x370: 2 */
    f32 swim_vel;                   /* 0x374: 30 */
    f32 vis_abs_dist;               /* 0x378: 20, nearer than this it notices everything */
    f32 vis_angle;                  /* 0x37C: 120, how wide it sees */
    f32 vis_displace;               /* 0x380: 0 */
    f32 vis_dist[10];               /* 0x384: 20, 40, ... 170, how far it notices each kind of movement of the player */
    f32 vis_esc_interval;           /* 0x3AC: 3 */
    f32 vis_height;                 /* 0x3B0: 20 */
    f32 walk_vel;                   /* 0x3B4: 12 */
    s32 index;                      /* 0x3B8: -1, its number in the list of all monkeys */
};

/* monkeymotion.exdb: names of motions and of rows of monkeyjump.exdb. */
struct MotionConfig {
    simd::Octaword name;
    simd::Octaword brake_anim;      /* 0x020 */
    simd::Octaword dmg_lb_anim;     /* 0x040: hit hard from behind */
    simd::Octaword dmg_lf_anim;     /* 0x060: hit hard from the front */
    simd::Octaword dmg_sb_anim;     /* 0x080: hit lightly */
    simd::Octaword dmg_sf_anim;     /* 0x0A0 */
    simd::Octaword jump_config;     /* 0x0C0 */
    simd::Octaword jump_run_config; /* 0x0E0 */
    simd::Octaword mecha_idle_anim; /* 0x100: with a gadget in its hand */
    simd::Octaword run_anim;        /* 0x120 */
    simd::Octaword run_mecha_anim;  /* 0x140 */
    simd::Octaword runturn_l_anim;  /* 0x160 */
    simd::Octaword runturn_r_anim;  /* 0x180 */
    simd::Octaword surprise_anim;   /* 0x1A0 */
    simd::Octaword swim_anim;       /* 0x1C0 */
    simd::Octaword turn_l_anim;     /* 0x1E0 */
    simd::Octaword turn_r_anim;     /* 0x200 */
    simd::Octaword walk_anim;       /* 0x220 */
    simd::Octaword walk_start_anim; /* 0x240 */
    simd::Octaword walk_stop_anim;  /* 0x260 */
    f32 shadow_radius;              /* 0x280: 10 */
};

/* monkeyattack.exdb: blows. */
struct AttackConfig {
    simd::Octaword name;
    simd::Octaword animation;       /* 0x20 */
    simd::Octaword attrib;          /* 0x40: the kind of the hit */
    simd::Octaword mark;            /* 0x60: the point of the model that hits */
    f32 animation_rate;             /* 0x80: 1 */
    f32 iteration;                  /* 0x84: 1 */
    f32 power;                      /* 0x88: 10 */
    f32 radius;                     /* 0x8C: 8 */
    f32 velocity;                   /* 0x90: 20 */
};

/* monkeyevent.exdb: something that a monkey does from time to time when the player is at the right distance. */
struct EventConfig {
    simd::Octaword name;
    simd::Octaword action_config;   /* 0x20: row of the table that belongs to event_type */
    simd::Octaword event_type;      /* 0x40: "melee", "shoot", "banana", ... (monkeyProcess_createAction) */
    f32 interval_max;               /* 0x60: 0 */
    f32 interval_min;               /* 0x64: 0 */
    f32 mad_accel;                  /* 0x68: 1, how much faster the time goes when it is mad */
    f32 prediction;                 /* 0x6C: 0.5 */
    f32 range_close;                /* 0x70: -1 */
    f32 range_max;                  /* 0x74: 100 */
    f32 range_min;                  /* 0x78: 0 */
    f32 suspension;                 /* 0x7C: 0, the wait before the first time */
};

/* monkeyguard.exdb */
struct GuardConfig {
    simd::Octaword name;
    simd::Octaword anim_guard;      /* 0x20 */
    simd::Octaword anim_hit;        /* 0x40 */
    simd::Octaword follow_event;    /* 0x60 */
    simd::Octaword shield_model;    /* 0x80 */
    f32 anim_rate;                  /* 0xA0: 1 */
    f32 guard_len;                  /* 0xA4: 1 */
};

/* monkeyjump.exdb */
struct JumpConfig {
    simd::Octaword name;
    simd::Octaword animation;       /* 0x20 */
    simd::Octaword options;         /* 0x40 */
    f32 gravity;                    /* 0x60: 250 */
    f32 hori_vel_scale;             /* 0x64: 1.5 */
    f32 length;                     /* 0x68: 1 */
    f32 vert_offs;                  /* 0x6C: 6 */
    f32 vert_vel_max;               /* 0x70: 100 */
};

/* monkeyweapon.exdb */
struct WeaponConfig {
    simd::Octaword name;
    simd::Octaword anim_begin;      /* 0x20 */
    simd::Octaword anim_end;        /* 0x40 */
    simd::Octaword anim_loop;       /* 0x60 */
    simd::Octaword anim_reload;     /* 0x80 */
    simd::Octaword weapon_mark;     /* 0xA0: the point of the model where the shot begins */
    simd::Octaword weapon_name;     /* 0xC0: the kind of the shot */
    f32 anim_rate;                  /* 0xE0: 1 */
    f32 iteration;                  /* 0xE4: 1 */
    f32 shoot_length;               /* 0xE8: 0 */
    f32 shoot_spread;               /* 0xEC: 0 */
    f32 swing_cycle;                /* 0xF0: 0 */
    f32 swing_width;                /* 0xF4: 0 */
    f32 trigger_freq;               /* 0xF8: 0 */
};

extern "C" {
/* The row with this name, or the first row of the table if there is none. */
const Profile *monkeyProfile_find(const simd::Octaword &name);
const MotionConfig *monkeyMotion_find(const simd::Octaword &name);
const AttackConfig *monkeyAttack_find(const simd::Octaword &name);
const EventConfig *monkeyEvent_find(const simd::Octaword &name);
const GuardConfig *monkeyGuard_find(const simd::Octaword &name);
const JumpConfig *monkeyJump_find(const simd::Octaword &name);
const WeaponConfig *monkeyWeapon_find(const simd::Octaword &name);
}

}

#endif
