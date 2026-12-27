#include "quadword_pair.h"

extern const QuadwordPair D_0071F540;
void *sound_play(QuadwordPair);
extern const QuadwordPair D_0071F560;
extern const QuadwordPair D_0071F580;
extern const QuadwordPair D_0071F5A0;

/* Plays the sound once when the robot begins to move forward or backward and notes that it is moving. */
void VehicleEntity_robot_playWalkSound(u8 *object) {
    object[0x992] = 1;
    sound_play(COPY_QUADWORD_PAIR(D_0071F540));
}

/* Plays the sound once when the robot begins to move sideways and notes that it is moving. */
void VehicleEntity_robot_playSidestepSound(u8 *object) {
    object[0x992] = 1;
    sound_play(COPY_QUADWORD_PAIR(D_0071F560));
}

/* Plays the sound once when the robot begins to turn on the spot and notes that it is moving. */
void VehicleEntity_robot_playTurnSound(u8 *object) {
    object[0x992] = 1;
    sound_play(COPY_QUADWORD_PAIR(D_0071F580));
}

/* Plays the sound for the start of the boosted attack and notes that the robot is moving. */
void VehicleEntity_robot_playBoostAttackSound(u8 *object) {
    object[0x992] = 1;
    sound_play(COPY_QUADWORD_PAIR(D_0071F5A0));
}
