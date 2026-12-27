/*
 * Part of puppet.cpp: what a layer plays after the present clip.
 * matching device: -fforce-addr puts the addresses of the two fields for the next clip into registers.
 */
#include "game/models/puppet.h"
#include "game/models/animator.h"

extern "C" s32 clipText_sameLabel(const char *a, const char *b);

static inline const char *optionsOf(const PuppetLayer *layer, const PuppetClip *clip, const AnimClip *clipRef)
{
    return layer->usesRefs ? clipRef->options : clip->options;
}

/* Chooses the clip that follows the present one. Returns 1 if the listener is to learn that the clip has ended.
 *   jb, jf (jump back, jump forward): goes to the clip with this label; if the sequence has none, the present clip is played again
 *   e: this was the last clip; goes back to the first one (b)
 *   none of them: the next clip in the list */
extern "C" s32 PuppetLayer_endClip(PuppetLayer *self)
{
    AnimOptions *present = self->options;
    u32 flags = present->flags;
    if (flags & ANIM_OPTION_JUMP_BACK) {
        const PuppetClip *clip = self->clip;
        const AnimClip *clipRef = self->clipRef;
        AnimOptions options = *self->options;
        for (;;) {
            const char *text = optionsOf(self, clip, clipRef);
            s32 found = clipText_sameLabel(self->options->jumpLabel, text);
            if (found || (options.flags & ANIM_OPTION_BEGIN)) {
                self->nextClip = found ? clip : self->clip;
                self->nextClipRef = found ? clipRef : self->clipRef;
                return 0;
            }
            clip--;
            clipRef--;
            AnimOptions_parse(optionsOf(self, clip, clipRef), &options);
        }
    }
    if (flags & ANIM_OPTION_JUMP_FORWARD) {
        const PuppetClip *clip = self->clip;
        const AnimClip *clipRef = self->clipRef;
        AnimOptions options = *self->options;
        for (;;) {
            const char *text = optionsOf(self, clip, clipRef);
            s32 found = clipText_sameLabel(self->options->jumpLabel, text);
            if (found || (options.flags & ANIM_OPTION_END)) {
                self->nextClip = found ? clip : self->clip;
                self->nextClipRef = found ? clipRef : self->clipRef;
                return found && (options.flags & ANIM_OPTION_END);
            }
            clip++;
            clipRef++;
            AnimOptions_parse(optionsOf(self, clip, clipRef), &options);
        }
    }
    if (flags & ANIM_OPTION_END) {
        const PuppetClip *clip = self->clip;
        const AnimClip *clipRef = self->clipRef;
        AnimOptions options = *self->options;
        while (!(options.flags & ANIM_OPTION_BEGIN)) {
            clip--;
            clipRef--;
            AnimOptions_parse(optionsOf(self, clip, clipRef), &options);
        }
        self->nextClip = clip;
        self->nextClipRef = clipRef;
        return 1;
    }
    self->nextClip = self->clip + 1;
    self->nextClipRef = self->clipRef + 1;
    return 1;
}
