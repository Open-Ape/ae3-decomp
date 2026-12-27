void free(void *);




void monkeyList_destroyNodes(void *d, void **first, void **last) {
    for (; first < last; first++)
        free(*first);
}
