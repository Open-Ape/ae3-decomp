/* matching device: -finline-limit=400 leaves the later iterator copies as calls, -fforce-addr keeps the deque address
   in the loop header, and -mno-check-zero-division drops the check on the constant element size. */
// seEntityHolders_remove: removes the first entry equal to the argument from the global queue at D_007450B0.
#include <deque>

// Each entry occupies one word. Its pointee type is unknown.
struct QueueEntry007450B0;
typedef std::deque<QueueEntry007450B0 *> EntryQueue;

extern "C" {
extern EntryQueue D_007450B0;

void seEntityHolders_remove(QueueEntry007450B0 *entry)
{
    EntryQueue::iterator it;
    for (it = D_007450B0.begin(); it != D_007450B0.end(); ++it) {
        if (*it == entry) {
            D_007450B0.erase(it);
            return;
        }
    }
}
}
