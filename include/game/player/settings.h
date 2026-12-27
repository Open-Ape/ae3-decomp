#ifndef GAME_PLAYER_SETTINGS_H
#define GAME_PLAYER_SETTINGS_H

/*
 * The numbers that decide how the player moves, and what the player has.
 *
 * PlayerSettings comes from the table at 0x00697658, which has 60 lines of 24 bytes: name, lowest value, highest value, step,
 * default and a pointer to the value in use. The table was made for a menu of the developers, so the original names of the
 * values are known; they stand in quotes below. The defaults are the same in all three versions.
 *
 * Speeds are in units per second, accelerations in the same per frame: the program was written for numbers per frame and has
 * them multiplied by 59.94, the frame rate. (The limits and steps in the table are still per frame.)
 */

#include "common.h"

/* One line of costumeconfig.exdb: the costume that is worn. */
struct CostumeConfig {
    simd::Octaword name;    /* the file of the model */
    f32 time;               /* 0x20: seconds until he takes it off */
    f32 damageCr1;          /* 0x24: lying */
    f32 damageHip1;         /* 0x28: the drop of the hip drop */
    f32 damageJp1, damageJp2;                       /* 0x2C: in the air */
    f32 damageSp1, damageSp2;                       /* 0x34 */
    f32 damageSp3;                                  /* 0x3C: the club during a somersault */
    f32 damageSp4;                                  /* 0x40: the club during a hip drop */
    f32 damageSp5, damageSp6;                       /* 0x44 */
    f32 damageStd1, damageStd2, damageStd3, damageStd4; /* 0x4C: standing, one swing after the other */
};

struct PlayerSettings {
    f32 runSpeed;           /* 0x00: "run.speed.XZ" 77.922: the fastest on the ground */
    f32 runAccel;           /* 0x04: "run.accel.XZ" 11.3886 */
    f32 runSpeedNinja;      /* 0x08: "run.speedNin.XZ" 106.693 */
    f32 runAccelNinja;      /* 0x0C: "run.accelNin.XZ" 14.985 */
    f32 runSpeedHero;       /* 0x10: "run.speedHro.XZ" 92.907: only with the stick pushed all the way */
    f32 runAccelHero;       /* 0x14: "run.accelHro.XZ" 11.988 */
    f32 runFriction;        /* 0x18: "run.frict.XZ" 1.0 */
    f32 walkFactor;         /* 0x1C: "wlk.fact .XZ" 0.42 */
    f32 sneakFactor;        /* 0x20: "swk.fact .XZ" 0.2: with the stick pushed only a part of the way */
    f32 crawlSpeed;         /* 0x24: "crp.speed.XZ" 24.935 */
    f32 crawlAccel;         /* 0x28: "crp.accel.XZ" 11.3886 */
    f32 jumpPower;          /* 0x2C: "jp1.power.Y" 131.868: the speed upwards at the start of a jump */
    f32 jumpRunFactor;      /* 0x30: "jp1.fact .XZrun" 0.7 */
    f32 jumpSpeed;          /* 0x34: "jp1.speed.XZ" 71.928: the fastest to the side in a jump */
    f32 jumpAccel;          /* 0x38: "jp1.accel.XZ" 1.4985 */
    f32 jumpGravity;        /* 0x3C: "jp1.grv  .Y" 11.3886 */
    f32 jump2Power;         /* 0x40: "jp2.power.Y" 131.868: the same for the second jump in the air */
    f32 jump2SpeedFactor;   /* 0x44: "jp2.power.XZ" 0.4 */
    f32 jump2Speed;         /* 0x48: "jp2.speed.XZ" 41.958 */
    f32 jump2Accel;         /* 0x4C: "jp2.accel.XZ" 1.1988 */
    f32 jump2BeginHeight;   /* 0x50: "jp2.begin.hi" 9.0: possible on the way up from this height above the take-off, */
    f32 jump2EndHeight;     /* 0x54: "jp2.end  .hi" 7.0: and on the way down until this one */
    f32 jump2Gravity;       /* 0x58: "jp2.grv  .Y" 9.5904 */
    f32 fallGravity;        /* 0x5C: "fal.grv  .Y" 5.994 */
    f32 swimSpeed;          /* 0x60: "swm.speed.XZ" 65.934 */
    f32 swimReverse;        /* 0x64: "swm.reverse" 1 */
    f32 swimHsfltSpeed;     /* 0x68: "swm.hsflt.VY" 0.8 */
    f32 bowRotThreshold;    /* 0x6C: "bow.rot  .thre" 1.5 */
    f32 flyerPower;         /* 0x70: "tmb.power.Y" 35.964: the Sky Flyer ("tmb") */
    f32 flyerRiseGravity;   /* 0x74: "tmb.Rgrv .Y" -4.7952 */
    f32 flyerFallGravity;   /* 0x78: "tmb.Fgrv .Y" 0.41958 */
    f32 flyerRunFactor;     /* 0x7C: "tmb.fact .XZrun" 0.1 */
    f32 flyerRiseSpeed;     /* 0x80: "tmb.Rspd .XZ" 17.982 */
    f32 flyerRiseAccel;     /* 0x84: "tmb.Racel.XZ" 2.997 */
    f32 flyerFallSpeed;     /* 0x88: "tmb.Fspd .XZ" 52.7472 */
    f32 flyerFallSpeed1;    /* 0x8C: "tmb.Fspd1.XZ" 39.5604 */
    f32 flyerFallSpeed2;    /* 0x90: "tmb.Fspd2.XZ" 29.97 */
    f32 flyerFallAccel;     /* 0x94: "tmb.Facel.XZ" 1.1988 */
    f32 flyerEndSpeed;      /* 0x98: "tmb.end  .VY" -155.844 */
    f32 flyerHeight;        /* 0x9C: "tmb.max  .hi" 52.0 */
    f32 flyerHeight2;       /* 0xA0: "tmb.max  .hi" 180.0: the second line of this name */
    f32 hoopSpeed;          /* 0xA4: "hop.speed.XZ" 119.88: the Dash Hoop ("hop") */
    f32 hoopAccel;          /* 0xA8: "hop.accel.XZ" 11.988 */
    f32 hoopTime;           /* 0xAC: "hop.max  .time" 2.5 seconds */
    f32 hoopExtraTime;      /* 0xB0: "hop.ext  .time" 2.5 */
    f32 hoopDisabledTime;   /* 0xB4: "hop.disab.time" 0.5 */
    f32 hoopPenaltyTime;    /* 0xB8: "hop.pnlty.time" 0.583333 */
    f32 slingReverseCrossX; /* 0xBC: "pac.rev_LR.crs" 1: directions when aiming with the Slingback Shooter ("pac"), */
    f32 slingReverseCrossY; /* 0xC0: "pac.rev_UD.crs" 0: with the cross */
    f32 slingReverseStickX; /* 0xC4: "pac.rev_LR.ana" 0: and with the stick */
    f32 slingReverseStickY; /* 0xC8: "pac.rev_UD.ana" 0 */
    f32 carReturnTime;      /* 0xCC: "wgn.auto .time" 90: the R.C. Car ("wgn"), frames */
    f32 cameraReverseX;     /* 0xD0: "cam.rev_LR.crs" 1 */
    f32 cameraReverseY;     /* 0xD4: "cam.rev_UD.crs" 0 */
    f32 cameraLock;         /* 0xD8: "cam.lock  .XZ" 10.0 */
    f32 cameraScopeTime;    /* 0xDC: "cam.scope.time" 600 frames */
    f32 superTime;          /* 0xE0: "sys.super.time" 90 frames: how long a hit makes the player untouchable */
    f32 hipThreshold;       /* 0xE4: "sys.hip  .thre" 0.5 */
    f32 idleTime;           /* 0xE8: "sys.idle .time" 600 frames */
    f32 stepOverTime;       /* 0xEC: "sys.stpov.time" 8 frames: pushing against a step as long as this puts the player on it */
    CostumeConfig *costume; /* 0xF0 */
};

enum PlayerCharacter {
    CHARACTER_BOY = 0,      /* Kei: files with "_b_" */
    CHARACTER_GIRL = 1      /* Yumi: files with "_g_" */
};

/* The costumes, with the letters that stand for them in the names of files (D_00697D08). */
enum PlayerCostumeKind {
    COSTUME_NORMAL = 0,     /* "nrm" */
    COSTUME_KNIGHT = 1,     /* "knt" */
    COSTUME_COWBOY = 2,     /* "cow" */
    COSTUME_NINJA = 3,      /* "nin" */
    COSTUME_MAGICIAN = 4,   /* "mgc": dances and has the genie */
    COSTUME_KUNGFU = 5,     /* "kfu" */
    COSTUME_HERO = 6,       /* "hro" */
    COSTUME_MONKEY = 7      /* "ape" */
};

/* The pellets of the Slingback Shooter. */
enum PelletKind {
    PELLET_NORMAL = 0,      /* never runs out */
    PELLET_EXPLOSIVE = 1,
    PELLET_GUIDED = 2
};

/* What the player has (playerStatus). It is kept from stage to stage and goes into the save. Functions that change it:
 * src/game/game/play_status.cpp. */
struct PlayerStatus {
    s32 character;          /* PlayerCharacter */
    s32 lives;              /* 0x04: 0 to 99 */
    f32 energy;             /* 0x08: 100 is the full row of biscuits: 20 for each one */
    s32 costume;            /* 0x0C: PlayerCostumeKind */
    f32 costumeTime;        /* 0x10: seconds that are left for it */
    f32 costumeEnergy;      /* 0x14: collected for the next change; */
    f32 costumeEnergyMax;   /* 0x18: 100 is one change */
    s32 costumes[8];        /* 0x1C */
    s32 gadgets[12];        /* 0x3C */
    s32 buttons[4];         /* 0x6C: the gadgets on the four buttons */
    s32 currentButton;      /* 0x7C */
    s32 pellet;             /* 0x80: PelletKind */
    s32 pellets[3];         /* 0x84 */
    s32 pelletsMax[3];      /* 0x90 */
    s32 car;                /* 0x9C: which of the R.C. Cars */
    s32 cars[4];            /* 0xA0 */
    s32 dance;              /* 0xB0: which dance of the magician */
    s32 dances[4];          /* 0xB4 */
    s32 chips;              /* 0xC4: 100 of them are one more life */
    s32 chipsMost;          /* 0xC8: the most he ever had */
};

extern "C" {
extern PlayerSettings *playerSettings;
extern PlayerStatus playerStatus;

s32 PlayerStatus_addLives(PlayerStatus *self, s32 change);          /* lives; the new number */
f32 PlayerStatus_addEnergy(PlayerStatus *self, f32 change);          /* energy; the new amount */
void PlayerStatus_setChips(PlayerStatus *self, s32 chips);          /* sets the number of chips */
s32 player_getCharacter();                                      /* the character, PlayerCharacter */
s32 player_getCostume();                                        /* the costume, PlayerCostumeKind */
}

#endif
