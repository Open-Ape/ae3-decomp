#define REBASE_FIELD(name) \
void name(unsigned *field) { \
    if (*field) \
        *field += (unsigned)field; \
}

REBASE_FIELD(I3dNode_OffsetsToPointers_type51)
REBASE_FIELD(I3dNode_OffsetsToPointers_type71)
REBASE_FIELD(I3dNode_OffsetsToPointers_type49)
REBASE_FIELD(I3dNode_OffsetsToPointers_type86)
REBASE_FIELD(I3dNode_OffsetsToPointers_type85)
REBASE_FIELD(I3dNode_OffsetsToPointers_type73)
REBASE_FIELD(I3dNode_OffsetsToPointers_skinnedGeometryPart)
REBASE_FIELD(I3dNode_OffsetsToPointers_modelNodePart)
REBASE_FIELD(I3dNode_OffsetsToPointers_type83)
REBASE_FIELD(I3dNode_OffsetsToPointers_type84)
REBASE_FIELD(I3dNode_OffsetsToPointers_type13)
REBASE_FIELD(I3dNode_OffsetsToPointers_type30)
