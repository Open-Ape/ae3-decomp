void free(void *);




/* Frees a row of blocks of the list of last matrices of a platform. */
void deque_destroyNodes_PlatformMatrix(void *d, void **first, void **last) {
    for (; first < last; first++)
        free(*first);
}
