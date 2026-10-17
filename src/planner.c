#include "planner.h"

static const Action ORDER[] = {ACTION_LARGE, ACTION_MEDIUM, ACTION_SMALL, ACTION_COAST};
static int search_depth(const Mechanism *mechanism, CarState state, DrivePlan *plan, int depth, int target_depth) {
    int i;
    if (depth == target_depth) return !state.unsafe && nearly_equal(state.speed, OWDL_TARGET_SPEED, OWDL_TOLERANCE);
    for (i = 0; i < 4; ++i) {
        CarState next = state; car_step(&next, mechanism, ORDER[i]);
        if (!next.unsafe && search_depth(mechanism, next, plan, depth + 1, target_depth)) { plan->actions[depth] = ORDER[i]; return 1; }
    }
    return 0;
}
DrivePlan find_safe_plan(const Mechanism *mechanism) {
    DrivePlan plan = {{ACTION_COAST}, 0, 0}; int length;
    for (length = 1; length <= OWDL_MAX_DRIVE_STEPS; ++length) {
        CarState state; car_reset(&state, 0.0);
        if (search_depth(mechanism, state, &plan, 0, length)) { plan.length = length; plan.found = 1; return plan; }
    }
    return plan;
}
CarState execute_plan(const Mechanism *real_mechanism, const DrivePlan *plan) {
    CarState state; int i; car_reset(&state, 0.0);
    if (!plan->found) { state.unsafe = 1; return state; }
    for (i = 0; i < plan->length; ++i) car_step(&state, real_mechanism, plan->actions[i]);
    return state;
}
