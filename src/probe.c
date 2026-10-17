#include "probe.h"

const ProbeExperiment *probe_experiments(void) {
    static const ProbeExperiment experiments[OWDL_PROBE_COUNT] = {
        {0.0, ACTION_LARGE, ACTION_COAST}, {40.0, ACTION_LARGE, ACTION_COAST},
        {50.0, ACTION_MEDIUM, ACTION_COAST}, {55.0, ACTION_SMALL, ACTION_COAST}
    };
    return experiments;
}
ProbeResult run_probe(const Mechanism *mechanism, const ProbeExperiment *experiment) {
    CarState state; ProbeResult result;
    car_reset(&state, experiment->initial_speed); car_step(&state, mechanism, experiment->first_action);
    result.first_speed = state.speed; car_step(&state, mechanism, experiment->second_action); result.second_speed = state.speed;
    return result;
}
