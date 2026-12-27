/*
 * Two functions of std::string that first appear in the game behind those of debug_menu_window.cpp. The menu does not use
 * them; many other files do.
 */
#include <bits/c++config.h>
#define __USE_MALLOC 1          /* containers take their memory from malloc */
#include <string>

/* Puts the characters from first to last in the place of a part of the string. */
template std::string &std::string::_M_replace_safe(std::string::iterator, std::string::iterator, const char *first,
                                                   const char *last);

namespace std {
template string operator+(const string &, const string &);
}
