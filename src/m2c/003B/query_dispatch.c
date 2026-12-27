typedef int (*Test)();
extern int i3d_queryModel(void *, void *, void *, Test, Test);
extern int i3d_testBoxSphere();
extern int i3d_queryTriangleSphere();
extern int i3d_testBoxLine();
extern int i3d_queryTriangleLine();
extern int i3d_testBoxRay();
extern int i3d_queryTriangleRay();
extern int i3d_testBoxSegment();
extern int i3d_queryTriangleSegment();
extern int i3d_testBoxSphereAlongLine();
extern int i3d_queryTriangleSphereAlongLine();
extern int i3d_testBoxSphereAlongRay();
extern int i3d_queryTriangleSphereAlongRay();
extern int i3d_testBoxSphereAlongSegment();
extern int i3d_queryTriangleSphereAlongSegment();
extern int i3d_queryTriangleFirstContactAlongSegment();
extern int i3d_queryTriangleFirstContactAlongRay();

/* Reports all triangles of a model that a sphere touches. */
int i3d_queryModelSphere(void *tree, void *query, void *handler) {
    return i3d_queryModel(tree, query, handler, i3d_testBoxSphere, i3d_queryTriangleSphere);
}

/* Reports all triangles of a model that an endless line goes through. */
int i3d_queryModelLine(void *tree, void *query, void *handler) {
    return i3d_queryModel(tree, query, handler, i3d_testBoxLine, i3d_queryTriangleLine);
}

/* Reports all triangles of a model that a ray hits. */
int i3d_queryModelRay(void *tree, void *query, void *handler) {
    return i3d_queryModel(tree, query, handler, i3d_testBoxRay, i3d_queryTriangleRay);
}

/* Reports all triangles of a model between two points; the game uses it for hits of lines against the ground and walls. */
int i3d_queryModelSegment(void *tree, void *query, void *handler) {
    return i3d_queryModel(tree, query, handler, i3d_testBoxSegment, i3d_queryTriangleSegment);
}

/* Reports all triangles of a model that a sphere touches when it moves along an endless line. */
int i3d_queryModelSphereAlongLine(void *tree, void *query, void *handler) {
    return i3d_queryModel(tree, query, handler, i3d_testBoxSphereAlongLine, i3d_queryTriangleSphereAlongLine);
}

/* Reports all triangles of a model that a sphere touches when it moves from a point on without an end. */
int i3d_queryModelSphereAlongRay(void *tree, void *query, void *handler) {
    return i3d_queryModel(tree, query, handler, i3d_testBoxSphereAlongRay, i3d_queryTriangleSphereAlongRay);
}

/* Reports all triangles of a model that a sphere touches on its way between two points. */
int i3d_queryModelSphereAlongSegment(void *tree, void *query, void *handler) {
    return i3d_queryModel(tree, query, handler, i3d_testBoxSphereAlongSegment, i3d_queryTriangleSphereAlongSegment);
}

/* Reports the triangles that a sphere meets between two points, each with the time of the contact instead of that of
 * passing the plane. */
int i3d_queryModelFirstContactAlongSegment(void *tree, void *query, void *handler) {
    return i3d_queryModel(tree, query, handler, i3d_testBoxSphereAlongSegment, i3d_queryTriangleFirstContactAlongSegment);
}

/* Reports the triangles that a sphere meets on a ray, each with the time of the contact instead of that of passing the
 * plane. */
int i3d_queryModelFirstContactAlongRay(void *tree, void *query, void *handler) {
    return i3d_queryModel(tree, query, handler, i3d_testBoxSphereAlongRay, i3d_queryTriangleFirstContactAlongRay);
}
