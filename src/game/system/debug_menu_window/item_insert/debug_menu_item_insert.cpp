/*
 * The member function of std::vector that DebugMenuItems_add calls when the list is full: it makes a list with twice the space.
 * It matches with -finline-limit=480, while debug_menu_window.cpp needs 400.
 */
#include <bits/c++config.h>
#define __USE_MALLOC 1          /* containers take their memory from malloc */
#include <vector>

struct DebugMenuItem;

template void std::vector<DebugMenuItem *>::_M_insert_aux(std::vector<DebugMenuItem *>::iterator, DebugMenuItem *const &);
