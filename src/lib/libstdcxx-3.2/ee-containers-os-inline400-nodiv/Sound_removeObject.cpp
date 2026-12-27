/* matching device: -finline-limit=400 leaves the later iterator copies as calls, -fforce-addr keeps the deque address
   in the loop header, and -mno-check-zero-division drops the check on the constant element size. */
// Sound_removeObject: looks an object up by its 32-byte name, drops the name from the table, then deletes the object and
// removes its entry from the queue.
#include <deque>
#include "common.h"

struct Name { s128 low, high; };

// Each queue entry points to one object. Its type is unknown.
struct QueueObject00360804;
typedef std::deque<QueueObject00360804 *> ObjectQueue;

struct NameTable { void *buckets; };

struct ObjectOwner {
    char pad0[8];
    NameTable names;
    ObjectQueue queue;
};

extern "C" {
QueueObject00360804 *NameMap_find(NameTable *, const Name &);
void NameMap_remove(NameTable *, const Name &);

void Sound_removeObject(ObjectOwner *self, const Name &source)
{
    Name name = source;
    QueueObject00360804 *object = NameMap_find(&self->names, name);
    if (object) {
        NameMap_remove(&self->names, name);
        ObjectQueue::iterator it;
        for (it = self->queue.begin(); it != self->queue.end(); ++it) {
            if (*it == object) {
                ::operator delete(object);
                self->queue.erase(it);
                return;
            }
        }
    }
}
}
