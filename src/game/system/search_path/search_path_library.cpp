/*
 * Functions of the C++ library that the constructor and the destructor of effectErrors call (search_path_objects.cpp). In the
 * executable they stand among those of search_path.cpp. They have a source of their own, because the compiler would use them there
 * where it now puts the same code inline.
 */
#include <bits/c++config.h>
#define __USE_MALLOC 1          /* containers take their memory from malloc */
#include <deque>
#include <string>

typedef std::_Deque_base<std::string, std::allocator<std::string> > ErrorList;
typedef std::_Deque_iterator<std::string, std::string &, std::string *> ErrorPlace;
typedef std::string *ErrorNode;

template void ErrorPlace::_M_set_node(ErrorNode *);
template ErrorPlace::_Deque_iterator();
template ErrorPlace::_Deque_iterator(const ErrorPlace &);
template ErrorList::~_Deque_base();
template void ErrorList::_M_initialize_map(size_t);
template void ErrorList::_M_create_nodes(ErrorNode *, ErrorNode *);
template void ErrorList::_M_destroy_nodes(ErrorNode *, ErrorNode *);
