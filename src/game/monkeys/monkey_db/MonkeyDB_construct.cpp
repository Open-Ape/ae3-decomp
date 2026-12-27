/*
 * The constructor of MonkeyDB. It works with a std::deque and matches only with these options: -finline-limit=400 decides which
 * functions of the deque are built in, -fforce-addr keeps addresses in registers. The functions of the deque itself are in
 * src/lib/libstdcxx-3.2 and src/cpp/0050, src/m2c/0050.
 */
#include <deque>

#define MONKEY_LIST_IS_DEQUE
#define MONKEY_READER_IS_BUILT_IN
#include "game/monkeys/monkey_db.h"

extern "C" void *MemoryManager_allocate(u32 size, const char *what, const char *where);  /* memory from the heap of the game */

/* Reads the whole file into a list first, because the number of monkeys is not known. */
MonkeyDB::MonkeyDB(const void *data, unsigned int size, ModeID mode) : monkeys(0)
{
    if (data) {
        MonkeyReader reader(mode == TEXTS_FRONT);
        reader.read(data, size, 1);
        u32 found = reader.list.size();
        if (found) {
            count = found;
            monkeys = (MonkeyDescription *)MemoryManager_allocate(found * sizeof(MonkeyDescription), "MonkeyDescription",
                                                         "MonkeyDB::MonkeyDB(const void*, unsigned int, MonkeyDB::ModeID)");
            for (u32 i = 0; i < reader.list.size(); i++)
                monkeys[i] = reader.list[i];
        }
    }
}
