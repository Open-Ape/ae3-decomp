#ifndef GAME_COLLISION_TABLE_VISITOR_H
#define GAME_COLLISION_TABLE_VISITOR_H

/*
 * The base class of the objects that go through all entries of a table by names (NameMap_forEach calls the first function of
 * NameMapVisitor_vtable for each entry; the classes below it do the work there). It has nothing but the table of virtual
 * functions: call for an entry (pure), destructor, deleting destructor.
 */
typedef struct TableVisitor {
    const void *vtable;
} TableVisitor;

#endif
