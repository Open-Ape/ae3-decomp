#include "common.h"

/* Finds the colour of a track at a given time. The keys sit in a time-ordered std::list; names are inferred. */
struct ColorKey {
    union {
        u8 channel[4];
        u32 bits;
    };
    f32 time;
};

struct Node {
    Node *next, *previous;
    ColorKey key;
};

struct Iter {
    Node *node;
    explicit Iter(Node *n) : node(n) {}
    Iter &operator++()
    {
        node = node->next;
        return *this;
    }
    Node *operator->() const { return node; }
    bool operator!=(const Iter &o) const { return node != o.node; }
};

struct ColorTrack {
    Node *root;
    Iter begin() { return Iter(root->next); }
    Iter end() { return Iter(root); }
};

/* `stepped` takes the next key as it is instead of blending the colours of the two keys around `time`. */
extern "C" s32 func_00260374(ColorTrack *track, ColorKey *out, bool stepped, f32 time)
{
    Node *root = track->root;
    if (root->next == root)
        return 0;
    if (time <= root->next->key.time) {
        *out = root->next->key;
        return 1;
    }
    if (root->previous->key.time <= time) {
        *out = root->previous->key;
        return 1;
    }
    Iter next = track->begin();
    Iter previous = next;
    while (++next != track->end()) {
        if (time <= next->key.time) {
            if (stepped) {
                *out = next->key;
            } else {
                f32 weight = (time - previous->key.time) / (next->key.time - previous->key.time);
                f32 rest = 1.0f - weight;
                for (s32 i = 0; i < 4; i++)
                    out->channel[i] = (s32)(previous->key.channel[i] * rest + next->key.channel[i] * weight + 0.5f);
            }
            return 1;
        }
        previous = next;
    }
    return 0;
}
