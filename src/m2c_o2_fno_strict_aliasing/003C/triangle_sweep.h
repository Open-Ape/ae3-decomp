/* Included once for a segment and once for a ray. The low bits of the
 * reported ID distinguish the face, a vertex and the interior of an edge. */
s32 QUERY(const Sweep *sweep, const u16 *indices, const Vector *vertices, Contact *contact, u32 id)
{
    Vector normal, edges[3], point, end, base, shift, offset, center, side, diff;
    f32 along, time;
    s32 i;
    f32 radius, plane, startDist, endDist;
    const f32 *a = vertices[indices[0]];
    const f32 *b = vertices[indices[1]];
    const f32 *c = vertices[indices[2]];

    sub(edges[0], b, a);
    sub(edges[1], c, b);
    cross(normal, edges[0], edges[1]);
    if (dot(normal, sweep->delta) < 0.0f)
        return 0;
    normalize(normal);
    radius = sweep->origin[3];
    sub(offset, sweep->origin, a);
    if (dot(normal, offset) > 0.0f)
        return 0;
    scale(shift, normal, -radius);
    add(base, shift, a);
    plane = dot(normal, base);
    sub(edges[2], a, c);
    add(end, sweep->origin, sweep->delta);
    startDist = dot(normal, sweep->origin) - plane;
    endDist = dot(normal, end) - plane;
#if SEGMENT
    if (startDist * endDist >= 0.0f) {
        if (startDist > radius) {
            if (endDist > radius)
                return 0;
        } else if (startDist < -radius && endDist < -radius) {
            return 0;
        }
    }
#endif
    time = startDist / (startDist - endDist);
    if (time < 0.0f)
        time = 0.0f;
    scale(center, sweep->delta, time);
    add(center, sweep->origin, center);
    for (i = 0; i < 3; i++) {
        cross(side, edges[i], normal);
        sub(diff, center, vertices[indices[i]]);
        if (dot(side, diff) > 0.0f)
            break;
    }

    /* All three half-space tests passed. Project onto the face. */
    if (i == 3) {
        vu0_subtractVectors(side, center, a);
        vu0_scaleVector(side, normal, vu0_dotProduct(normal, side));
        vu0_subtractVectors(point, center, side);
        id = (id << 16) + 3;
    } else {
        /* Search the remaining edges, starting at the first failed test. */
        f32 radius2 = radius * radius;
        for (; i < 3; i++) {
            if (EDGE_DISTANCE(sweep->origin, sweep->delta, vertices[indices[i]],
                              edges[i], NULL, &along) < radius2)
                break;
        }
        if (i == 3)
            return 0;
        if (along <= 0.0f) {
            id = (id << 16) | i;
            copy(point, vertices[indices[i]]);
        } else if (along >= 1.0f) {
            s32 next = (i + 1) % 3;
            id = (id << 16) | next;
            copy(point, vertices[indices[next]]);
        } else {
            id = (id << 16) | i | 0x10;
            scale(point, edges[i], along);
            add(point, point, vertices[indices[i]]);
        }
        copy(base, vertices[indices[i]]);
        base[3] = radius;
        if (!(EDGE_HITS(sweep->origin, sweep->delta, base, edges[i], &time, NULL) & 1))
            time = 0.0f;
    }

    if (contact->report) {
        /* matching device: finish the normal before reloading the contact time. */
        *(volatile f32 *)&normal[3] = 1.0f;
        point[3] = *(volatile f32 *)&time;
        if (!contact->report(contact, id, indices, vertices, normal, point))
            return -1;
    }
    return 1;
}
