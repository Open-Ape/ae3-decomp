/* Evaluates vertical displacement at a given distance along a parabolic path. */
float enemyAttack_evaluateParabola(float a, float b, float t) {
    return a*t*t + b*t;
}

/* Course of a movement that starts fast and slows down to its end, for a part of the time from 0 to 1. */
float easeOut(float t) {
    return (t+t) - t*t;
}
