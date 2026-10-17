#ifndef OWDL_METRICS_H
#define OWDL_METRICS_H

#include "agents.h"

#define OWDL_CASE_COUNT 160
typedef struct {
    Mechanism real; int budget; AgentType agent; AgentResult result;
    int target_reached; int safe; int false_solved; int correct_identification;
    int drive_steps; double final_speed;
} RunRecord;

/* Run the complete deterministic V0 grid and return its 160 records. */
int run_all_experiments(RunRecord records[OWDL_CASE_COUNT]);

#endif
