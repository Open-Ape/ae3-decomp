/* matching device: -O2 -fno-optimize-sibling-calls */
#include <string>

typedef std::string::iterator StringIterator;
typedef std::string::allocator_type StringAllocator;

extern char *constructRange(StringIterator first, StringIterator last,
                            const StringAllocator& allocator, std::forward_iterator_tag)
    __asm__("string_S_construct_iterator");
extern void constructStorage(std::string* destination, char* data, const StringAllocator& allocator)
    __asm__("_ZNSs12_Alloc_hiderC1EPcRKSaIcE");

extern "C" void constructString(std::string* destination, StringIterator first, StringIterator last,
                                const StringAllocator& allocator)
    __asm__("_ZNSsC1ISt17__normal_iteratorIPcSsEEET_S3_RKSaIcE");

extern "C" void constructString(std::string* destination, StringIterator first, StringIterator last,
                                const StringAllocator& allocator)
{
    char* data = constructRange(first, last, allocator, std::forward_iterator_tag());
    // The allocator holder is the first subobject of the EE string.
    constructStorage(destination, data, allocator);
}
