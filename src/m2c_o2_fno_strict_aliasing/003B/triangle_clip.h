/* Included once for a segment and once for a ray. The low bits of the reported
 * ID distinguish the face, a vertex and the interior of an edge. */
s32 QUERY(const Sweep *sweep, const u16 *indices, const Vector *vertices, Contact *contact, u32 id, u8 twoSided)
{
    Vector normal, edges[3], point;
    f32 near, along;
    f32 start, end, time, facing, length;
    s32 i;

    loadTriangle(normal, edges, vertices[indices[0]], vertices[indices[1]], vertices[indices[2]]);
#if SEGMENT
    alongNormal(&start, sweep->delta);
    if (!twoSided && start < 0.0f)
        return 0;
    /* matching device: keep the returned component in its own register. */
    __asm__("" : "=f"(facing) : "0"(start));
    planeDistances(edges, sweep->origin, &start, &end);
    time = 0.0f;
    if (start - end != 0.0f)
        time = start / (start - end);
#else
    startDistance(&start, sweep->origin);
    if (!twoSided && start > 0.0f)
        return 0;
    facing = -start;
    endDistance(&end, edges, sweep->delta);
    if (end < start) {
        time = 0.0f;
    } else {
        time = 0.0f;
        if (start - end != 0.0f)
            time = start / (start - end);
    }
#endif
    i = insideFace(normal, point, time);
    if (i == 3) {
        id = (id << 16) + 3;
    } else {
        f32 radius2 = sweep->origin[3] * sweep->origin[3];
        for (i = 0; i < 3; i++) {
            crossLength(&length, edges[i]);
            if (length < D_0069A4B0)
                continue;
            if (EDGE_DISTANCE(sweep->origin, sweep->delta, vertices[indices[i]], edges[i], &near, &along) <= radius2) {
                s32 feature = i;
                if (along != 0.0f && along != 1.0f)
                    feature = i | 0x10;
                pointOnEdge(point, edges[i], vertices[indices[i]], along);
                id = (id << 16) + feature;
                goto report;
            }
        }
        return 0;
    }
report:
    if (contact->report) {
        point[3] = time;
        normal[3] = facing;
        if (!contact->report(contact, id, indices, vertices, normal, point))
            return -1;
    }
    return 1;
}
