void *_Znwj(unsigned);
void list_construct_EntityOwnedEffect(void *, void *);
void vector_construct_EffectIterator(void *, void *);
void allocator_destruct_EffectIterator(void *);

/* Makes the empty list in which a stage object keeps its small effects, such as fragments and puffs of breath. */
void EntityOwnedEffectList_construct(void **self) {
    char a[16], b[16];
    char *p = _Znwj(16);
    list_construct_EntityOwnedEffect(p, a);
    vector_construct_EffectIterator(p+4, b);
    allocator_destruct_EffectIterator(b);
    *self = p;
}
