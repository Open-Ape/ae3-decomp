void free(void *);

/* Frees the blocks of line pointers between two places of the table of blocks. */
void deque_destroyNodes_ConsoleLine(void *d, void **first, void **last) {
    for (; first < last; first++)
        free(*first);
}
