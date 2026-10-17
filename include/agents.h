#ifndef OWDL_AGENTS_H
#define OWDL_AGENTS_H

#include "planner.h"
#include "probe.h"

typedef struct {
    Decision decision;
    int probes_used;
    Mechanism identified;
    int has_identified_model;
    DrivePlan plan;
} AgentResult;

/* Diagnose one real mechanism using the selected V0 agent. */
AgentResult run_agent(AgentType agent, const Mechanism *real_mechanism, int budget);

#endif
