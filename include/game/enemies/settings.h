#ifndef GAME_ENEMIES_SETTINGS_H
#define GAME_ENEMIES_SETTINGS_H

/*
 * The settings of the enemies: rows of four tables on the disc. The tables are read by the names of their columns, and these names are the names
 * of the fields here, so they are the original ones. The readers are the table classes ExdbEnemyProfile (0x001C9DA0), ExdbEnemyConfig (0x001C8F44),
 * ExdbEnemyImpact (0x001C9744) and ExdbGeneratorProfile (0x001CB9A4). A column that is missing in the file gets the value in the comment; without one it
 * gets 0 or an empty name. Angles are in degrees, lengths in units of the world, times in seconds, chances in percent, where nothing else is said.
 */
#include "game/types.h"

/*
 * One row of enemyprof.exdb (class ExdbEnemyProfile): what kind of enemy it is. enemy_System_findProfileOrDefault(type name) finds it; a type without a row gets
 * the first one. All enemies have it: the models, motions and colours, how strong and how fast it is.
 */
typedef struct EnemyProfile {
    SimdOctaword name;                          /* 0x00: the type: "zak_gnd_nrm", else "noname" */
    SimdOctaword ambush_type;                   /* 0x20 */
    SimdOctaword animation_exdb;                /* 0x40 */
    SimdOctaword animation_sp_exdb;             /* 0x60 */
    SimdOctaword attack_method;                 /* 0x80 */
    SimdOctaword clutanim_exdb;                 /* 0xA0 */
    SimdOctaword clutanim_texture;              /* 0xC0 */
    SimdOctaword damage_type;                   /* 0xE0 */
    SimdOctaword idle_option;                   /* 0x100 */
    SimdOctaword mark_sensor;                   /* 0x120 */
    SimdOctaword model_exdb;                    /* 0x140 */
    SimdOctaword move_option;                   /* 0x160 */
    SimdOctaword running_effect;                /* 0x180 */
    SimdOctaword sequence;                      /* 0x1A0 */
    f32 alert_range;                            /* 0x1C0 */
    f32 alert_sustain_time;                     /* 0x1C4 */
    f32 attack_escape_range;                    /* 0x1C8 */
    f32 attack_offset;                          /* 0x1CC */
    f32 attack_range;                           /* 0x1D0 */
    f32 attack_velocity;                        /* 0x1D4 */
    f32 attack_yaw_velocity;                    /* 0x1D8 */
    f32 enter_stride;                           /* 0x1DC */
    f32 jump_height;                            /* 0x1E0 */
    f32 jump_stride;                            /* 0x1E4 */
    f32 jump_velocity;                          /* 0x1E8 */
    f32 radius;                                 /* 0x1EC */
    f32 roll_cycle;                             /* 0x1F0 */
    f32 roll_width;                             /* 0x1F4 */
    f32 run_acceleration;                       /* 0x1F8 */
    f32 run_deceleration;                       /* 0x1FC */
    f32 run_velocity;                           /* 0x200 */
    f32 run_yaw_acceleration;                   /* 0x204 */
    f32 run_yaw_velocity;                       /* 0x208 */
    f32 scale;                                  /* 0x20C: else 1 */
    f32 shadow_radius;                          /* 0x210 */
    f32 undulation_cycle;                       /* 0x214 */
    f32 undulation_width;                       /* 0x218 */
    f32 vis_angle;                              /* 0x21C */
    f32 vis_range;                              /* 0x220 */
    f32 walk_acceleration;                      /* 0x224 */
    f32 walk_deceleration;                      /* 0x228 */
    f32 walk_stride;                            /* 0x22C */
    f32 walk_velocity;                          /* 0x230 */
    f32 walk_yaw_acceleration;                  /* 0x234 */
    f32 walk_yaw_velocity;                      /* 0x238 */
    f32 weak_damage;                            /* 0x23C */
    f32 weight;                                 /* 0x240: else 1 */
    s32 attack_iteration;                       /* 0x244: else 1 */
    s32 attack_strength;                        /* 0x248: else 1 */
    s32 life;                                   /* 0x24C: else 1 */
    s32 life2;                                  /* 0x250 */
    s32 pd_table;                               /* 0x254 */
    s32 wall_collision;                         /* 0x258 */
    u8 pad25C[4];
} EnemyProfile;     /* 0x260 bytes */

/*
 * One row of enemyconf.exdb (class ExdbEnemyConfig), found by enemy_System_findConfigOrDefault: numbers that groups of enemies share.
 */
typedef struct EnemyConfig {
    SimdOctaword name;                          /* 0x00: else "noname" */
    f32 damage_dist;                            /* 0x20 */
    f32 damage_dist_attenuation;                /* 0x24 */
    f32 damage_dist_scale0;                     /* 0x28 */
    f32 damage_dist_scale1;                     /* 0x2C */
    f32 damage_dist_scale2;                     /* 0x30 */
    f32 damage_dist_scale3;                     /* 0x34 */
    f32 damage_ga_scale;                        /* 0x38 */
    f32 damage_height;                          /* 0x3C */
    f32 damage_height_attenuation;              /* 0x40 */
    f32 damage_rot_attenuation;                 /* 0x44 */
    f32 damage_rot_scale;                       /* 0x48 */
    f32 damage_threshold0;                      /* 0x4C */
    f32 damage_threshold1;                      /* 0x50 */
    f32 damage_threshold2;                      /* 0x54 */
    f32 damage_threshold3;                      /* 0x58 */
    f32 impact_offset_max;                      /* 0x5C */
    f32 impact_offset_min;                      /* 0x60 */
    f32 impact_stop_max;                        /* 0x64 */
    f32 impact_stop_min;                        /* 0x68 */
    u8 pad6C[4];
} EnemyConfig;     /* 0x70 bytes */

/*
 * One row of enemyimpact.exdb (class ExdbEnemyImpact), found by enemy_System_findImpact.
 */
typedef struct EnemyImpact {
    SimdOctaword name;                          /* 0x00: else "noname" */
    f32 radius;                                 /* 0x20 */
    s32 damage;                                 /* 0x24 */
    u8 pad28[8];
} EnemyImpact;     /* 0x30 bytes */

/*
 * One row of genprof.exdb (class ExdbGeneratorProfile), found by generatorProfile_find: what a producer of enemies sends out (zak_gen_nrm, zak_gen_sky, the
 * manager of enemies and the points where enemies appear).
 */
typedef struct GeneratorProfile {
    SimdOctaword name;                          /* 0x00: else "noname" */
    SimdOctaword generation_enemy;              /* 0x20: else "zak_gnd_nrm" */
    SimdOctaword generation_type;               /* 0x40 */
    f32 alert_range;                            /* 0x60 */
    f32 drop_range;                             /* 0x64 */
    f32 generation_cycle;                       /* 0x68: else 1 */
    f32 jump_stride;                            /* 0x6C */
    f32 landing_range;                          /* 0x70 */
    f32 lottery_cycle;                          /* 0x74: else 10 */
    s32 endless_flag;                           /* 0x78 */
    s32 enemy_max;                              /* 0x7C: else 5 */
    s32 enemy_min;                              /* 0x80 */
    s32 generation_probability;                 /* 0x84: else 100 */
    s32 plural_probability1;                    /* 0x88: else 100 */
    s32 plural_probability10;                   /* 0x8C */
    s32 plural_probability2;                    /* 0x90 */
    s32 plural_probability3;                    /* 0x94 */
    s32 plural_probability4;                    /* 0x98 */
    s32 plural_probability5;                    /* 0x9C */
    s32 plural_probability6;                    /* 0xA0 */
    s32 plural_probability7;                    /* 0xA4 */
    s32 plural_probability8;                    /* 0xA8 */
    s32 plural_probability9;                    /* 0xAC */
    s32 warp_flag;                              /* 0xB0 */
    u8 padB4[12];
} GeneratorProfile;     /* 0xC0 bytes */

#endif
