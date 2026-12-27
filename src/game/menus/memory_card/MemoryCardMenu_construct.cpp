/* matching device: a file of its own for options that give the order of the stores at the beginning. */
#include "game/menus/memory_card_internal.h"

/* Makes a menu that is not active yet. The owner keeps the two flags; they tell it what happened. */
extern "C" void MemoryCardMenu_construct(MemoryCardMenu *self, s32 purpose, bool *loaded, bool *saved)
{
    self->wasActive = false;
    *(const void ***)self = MemoryCardMenu_vtable;
    /* matching device: the table is stored before the registers are saved. */
    asm("" : "+m"(*(const void ***)self));
    self->isNewState = true;
    self->purpose = purpose;
    self->loaded = loaded;
    TextMessage *message = &self->message;
    self->saved = saved;
    self->isActive = false;
    self->isOpen = false;
    self->state = MemoryCardMenu::OPENING;
    self->unknown_1C = 0;
    self->ownsLayer = false;
    TextMessage_construct(message);

    TextMessage_construct(&self->warning);
    self->methods.message = message;
    self->methods.isOpen = false;
    self->methods.method = MethodSelect::RETURN;
    self->slots.isOpen = false;

    TextMessage_construct(&self->slots.playerName);
    self->prompt.message = message;
    self->card.unknown_08 = -1;
    self->card.loaded = loaded;
    self->card.saved = saved;
    self->card.endsStage = purpose == MemoryCardMenu::IN_STAGE;
    self->slots.slot = 0;
    self->slots.percent = 0;
#ifndef VERSION_SCPS_15096
    self->slots.isSurvival = false;
#endif
    self->prompt.window = 0;
    self->prompt.isYes = false;
    self->card.step = McAccess::IDLE;
    self->card.files = 0;

    NamedLayout_construct(&self->base);
    NamedLayout_construct(&self->main);
    NamedLayout_construct(&self->survival);
    NamedLayout_construct(&self->window);
    NamedLayout_construct(&self->help);
    NamedLayout_construct(&self->yesNo);
    NamedLayout_construct(&self->returnSave);
    MenuPointer_construct(&self->pointer);
    YesNoAnswers_construct(self->unknown_530);
}
