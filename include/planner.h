#ifndef OWDL_PLANNER_H
#define OWDL_PLANNER_H

#include "environment.h"

/* Find the shortest safe plan, with deterministic action order, up to ten steps. */
DrivePlan find_safe_plan(const Mechanism *mechanism);
/* Execute a plan in the real mechanism, recording final state. */
CarState execute_plan(const Mechanism *real_mechanism, const DrivePlan *plan);

#endif
