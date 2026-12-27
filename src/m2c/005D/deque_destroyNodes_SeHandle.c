void free(void *);




/* Frees a range of blocks of a list of sound handles. */
void deque_destroyNodes_SeHandle(void *d, void **first, void **last) {
    for (; first < last; first++)
        free(*first);
}
