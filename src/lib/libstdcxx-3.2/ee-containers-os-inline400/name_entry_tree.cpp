/* matching device: -fno-exceptions -fforce-addr -finline-limit=400 */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <map>
#include <string>

namespace std {
/* matching device: the copy constructor and destructor of the entry are defined in another source, so the tree calls
   them. The members are those of std::pair. */
template<> struct pair<const unsigned, string>
{
    typedef const unsigned first_type;
    typedef string second_type;
    const unsigned first;
    string second;
    pair(const pair&);
    ~pair();
};

typedef pair<const unsigned, string> NameEntry;
typedef _Rb_tree_node<NameEntry> NameNode;
typedef _Rb_tree<unsigned, NameEntry, _Select1st<NameEntry>, less<unsigned> > NameTree;

/* matching device: defined in another source, so erase calls it. */
template<> void __simple_alloc<NameNode, __malloc_alloc_template<0> >::deallocate(NameNode*, size_t);

template NameTree::size_type NameTree::erase(const unsigned&);
template void NameTree::erase(NameTree::iterator, NameTree::iterator);
template NameTree::iterator NameTree::_M_insert(_Rb_tree_node_base*, _Rb_tree_node_base*, const NameEntry&);
}
