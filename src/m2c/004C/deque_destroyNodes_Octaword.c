void free(void *);




/* Frees the blocks between two places in the table of blocks of a deque of names. */
void deque_destroyNodes_Octaword(void *d, void **first, void **last) {
    for (; first < last; first++)
        free(*first);
}
