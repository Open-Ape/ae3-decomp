/* matching device: -mno-check-zero-division */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <deque>

// Each deque block contains sixteen 32-byte elements.
struct Record004C6D58 { unsigned words[8]; };

// This deque advances its element pointer by four bytes.
struct Record005D77EC { unsigned word; };

namespace std {
template void deque<Record004C6D58>::clear();
template void deque<Record005D77EC>::clear();
}
