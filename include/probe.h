#ifndef OWDL_PROBE_H
#define OWDL_PROBE_H

#include "environment.h"

/* Return the four fixed diagnostic experiments in their deterministic order. */
const ProbeExperiment *probe_experiments(void);
/* Run a two-action reset experiment in a supplied model. */
ProbeResult run_probe(const Mechanism *mechanism, const ProbeExperiment *experiment);

#endif
