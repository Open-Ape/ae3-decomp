/* matching device: -fno-exceptions */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <map>
#include <string>

// The mapped value occupies one word. Its type is unknown.
struct Word0053C7D4 { unsigned word; };

namespace std {
typedef pair<const string, Word0053C7D4> WordEntry;
typedef _Rb_tree<string, WordEntry, _Select1st<WordEntry>, less<string> > WordTree;

/* matching device: retail calls the string comparison instead of expanding it. The name stands for
   string::compare(const string&) const, with the object as its first argument. */
extern int compareStrings(const string&, const string&) __asm__("_ZNKSs7compareERKSs");
template<> inline bool less<string>::operator()(const string& a, const string& b) const
{
    return compareStrings(a, b) < 0;
}

/* matching device: defined in another source, so the insertion calls it. */
template<> WordTree::_Link_type WordTree::_M_create_node(const WordEntry&);

template WordTree::iterator WordTree::_M_insert(_Rb_tree_node_base*, _Rb_tree_node_base*, const WordEntry&);
}
