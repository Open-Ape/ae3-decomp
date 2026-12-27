/*
 * Belongs to model.cpp: the destructor of PlayerModel as the classes of the gadgets call it at the end of theirs. The one of complete objects
 * (ModelHolder_destruct) calls a function for the two chains; here the compiler has put that function inside.
 */
#include "game/player/player.h"

void operator delete(void *) throw();

extern "C" {
void _ZdlPv(void *);
void ModelChain_destruct(ModelChain *) throw();
void ModelNode_destruct(ModelNode *) throw();
extern void *const ModelHolder_vtable[];                        /* the methods of PlayerModel */
}

/* The same places as in PlayerModel, but with destructors. */
struct DerivedModel {
    struct Node {
        u8 parts[0x34];
        ~Node() { ModelNode_destruct((ModelNode *)this); }
    };
    struct Chain {
        u8 parts[0x80];
        ~Chain() { ModelChain_destruct((ModelChain *)this); }
    };
    struct Chains {
        u8 pad00[0x20];
        struct Two {
            Chain *items[2];
            /* matching device: always_inline; the compiler makes a function of it otherwise. */
            __attribute__((always_inline)) ~Two()
            {
                for (u32 left = 2; left != 0; --left) {
                    u32 i = left - 1;
                    if (items[i]) {
                        delete items[i];
                        items[i] = 0;
                    }
                }
            }
        } chains;
    };
    struct OwnedNode {
        Node *node;
        ~OwnedNode() { delete node; }
    };

    void *const *methods;
    OwnedNode node;
    void *mover;
    Chains *chains;
    void *poser;

    ~DerivedModel();
};

DerivedModel::~DerivedModel()
{
    methods = ModelHolder_vtable;
    _ZdlPv(poser);
    delete chains;
    ModelHolder_removeMover((PlayerModel *)this);
}
