void free(void *);




/* Frees a range of blocks of the queue of requests. */
void deque_destroyNodes_SoundBdRequest(void *d, void **first, void **last) {
    for (; first < last; first++)
        free(*first);
}
