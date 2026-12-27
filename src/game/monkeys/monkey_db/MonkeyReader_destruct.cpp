/*
 * The destructor of the object that reads the list of monkeys: the compiler writes it, with that of the std::deque in it. The
 * options are explained in MonkeyDB_construct.cpp.
 */
#include <deque>

#define MONKEY_LIST_IS_DEQUE
#include "game/monkeys/monkey_db.h"

MonkeyReader::~MonkeyReader()
{
}
