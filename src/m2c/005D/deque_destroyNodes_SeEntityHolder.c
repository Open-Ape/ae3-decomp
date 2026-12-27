void free(void *);




/* Frees a range of blocks of the list of sound holders. */
void deque_destroyNodes_SeEntityHolder(void *d, void **first, void **last) {
    for (; first < last; first++)
        free(*first);
}
