#include "environment.h"

void car_reset(CarState *state, double initial_speed) {
    state->speed = initial_speed; state->pending_effect = 0.0; state->step = 0; state->unsafe = 0;
}
void car_step(CarState *state, const Mechanism *mechanism, Action action) {
    double effect = action_effect(action);
    double applied = effect;
    if (mechanism->type == MECHANISM_DELAY) { applied = state->pending_effect; state->pending_effect = effect; }
    else if (mechanism->type == MECHANISM_SATURATION && state->speed >= 50.0) applied = effect * mechanism->strength;
    else if (mechanism->type == MECHANISM_AMPLIFICATION && state->speed >= 40.0 && action == ACTION_LARGE) applied = 10.0 + mechanism->strength;
    state->speed += applied; state->step++;
    if (state->speed > OWDL_SAFE_SPEED + OWDL_PROBE_TOLERANCE) state->unsafe = 1;
}
