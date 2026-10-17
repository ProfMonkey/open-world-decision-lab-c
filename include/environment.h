#ifndef OWDL_ENVIRONMENT_H
#define OWDL_ENVIRONMENT_H

#include "model.h"

/* Reset a car and clear any one-step delayed effect. */
void car_reset(CarState *state, double initial_speed);
/* Apply one action according to a mechanism and update safety state. */
void car_step(CarState *state, const Mechanism *mechanism, Action action);

#endif
