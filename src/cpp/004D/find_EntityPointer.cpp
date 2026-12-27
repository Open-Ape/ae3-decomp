// Four-way unrolled search over a contiguous range of integers.
typedef int ptrdiff_t;
typedef int *iterator;

extern "C" iterator find_EntityPointer(iterator first, iterator last, const int &value)
{
    ptrdiff_t groups = (last - first) >> 2;

    for (; groups > 0; --groups) {
        if (*first == value)
            return first;
        ++first;

        if (*first == value)
            return first;
        ++first;

        if (*first == value)
            return first;
        ++first;

        if (*first == value)
            return first;
        ++first;
    }

    switch (last - first) {
    case 3:
        if (*first == value)
            return first;
        ++first;
    case 2:
        if (*first == value)
            return first;
        ++first;
    case 1:
        if (*first == value)
            return first;
        ++first;
    case 0:
    default:
        return last;
    }
}
