#include "common.h"
#include "game/entity/CounterSwitchEntity.h"

void CounterSwitchEntity_onTouch(CounterSwitchEntity *self) {
    self->touched = 1;
}
