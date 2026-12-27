

/* The puppet state needs no setup on entry and returns zero. */
int GroundBehavior_enterPuppet(void) {
    return 0;
}

/* Ground enemies take no action when the entity forwards a touch notification. */
void GroundEnemy_onTouch(void) {
}

/* The ground behavior's motion tracer does nothing after a state is entered. */
void GroundBehavior_EventMotionTracer_entered(void) {
}

/* Takes no further action when the separately requested damage spin animation finishes. */
void GroundContinuation_IgnoreDamageSpinEnd_run(void) {
}
