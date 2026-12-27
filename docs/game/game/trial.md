# Time attack

Sources: [trial.h](../../../include/game/game/trial.h), [trial.cpp](../../../src/game/game/trial.cpp). The game calls it "trial".

- **Best times** are values with a name in `getGameValues`: `trial_` and the name of the stage, in hundredths of a second. So they go into the save. 0 means that
  there is none. `timeAttack_setBestTime` does not compare; its caller does.
- **Medals**: `timeAttack_getMedal` compares a time with `trial_gold`, `trial_silver` and `trial_bronze` of the stage. They come from the file of the stages
  ([world_info](world_info.md)); to change them needs no code.
- **The end of a stage**: `TimeAttackEnd` is one of three things that can follow a finished stage. The player stops at once, after 12 frames everything stops except
  the player, the stage, its items and the cameras, and the music fades; 3 seconds later the game goes on. The time and the medal are shown by the scene after it.
