/* matching device: the only function of menu_parts.cpp that needs the option -fforce-addr. */
#include "game/screen/menu_parts.h"

static inline TaskHandler &handlerOf(Task *self, s32 i)
{
    return self->handlers[i];
}

/* Calls the present handler of a task: a function that gets the task, or a method of its owner. */
void Task_callHandler(Task *self)
{
    s32 i = self->handler;
    switch (self->kinds[i]) {
    case HANDLER_FUNCTION:
        handlerOf(self, i).function(self);
        break;
    case HANDLER_NONE:
        break;
    case HANDLER_METHOD: {
        TaskHandler *handler = &self->handlers[i];
        (handler->owner->*handler->method)(self);
        break;
    }
    }
}
