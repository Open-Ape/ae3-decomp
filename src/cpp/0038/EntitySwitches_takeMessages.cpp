#include "common.h"
#include "game/entity/parts.h"

/* Inferred from the three pairs of on and off keys. */
struct Name {
    s128 a, b;
    Name(const Name &n) : a(n.a), b(n.b) {}
};
struct State {
    s32 count;
    u8 first, second, third;
    Entity *target;
};
extern "C" {
extern s128 D_0071AD90; /* "MessagePipe" */
extern const Name D_0071ADA0, D_0071ADC0, D_0071ADE0, D_0071AE00, D_0071AE20, D_0071AE40;
s32 MessagePipe_take(MessagePipePart *, const Name &);

/* Reads the messages that switch touch, display and collision of an object; called before each picture. */
void EntitySwitches_takeMessages(State **self)
{
    ++(*self)->count;
    Entity *target = (*self)->target;
    MessagePipePart *messages = (MessagePipePart *)target->query(D_0071AD90);
    if (!messages)
        return;
    if (MessagePipe_take(messages, Name(D_0071ADA0)))
        (*self)->first = 1;
    else if (MessagePipe_take(messages, Name(D_0071ADC0)))
        (*self)->first = 0;
    if (MessagePipe_take(messages, Name(D_0071ADE0)))
        (*self)->third = 1;
    else if (MessagePipe_take(messages, Name(D_0071AE00)))
        (*self)->third = 0;
    if (MessagePipe_take(messages, Name(D_0071AE20)))
        (*self)->second = 1;
    else if (MessagePipe_take(messages, Name(D_0071AE40)))
        (*self)->second = 0;
}
}
