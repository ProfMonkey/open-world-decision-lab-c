#include "metrics.h"

int run_all_experiments(RunRecord records[OWDL_CASE_COUNT]) {
    Mechanism models[OWDL_CANDIDATE_COUNT]; int index=0, model, budget, agent;
    candidate_models(models);
    for (model=0; model<OWDL_CANDIDATE_COUNT; ++model) for (budget=1; budget<=4; ++budget) for (agent=0; agent<4; ++agent) {
        RunRecord *record=&records[index++]; CarState driven;
        record->real=models[model]; record->budget=budget; record->agent=(AgentType)agent;
        record->result=run_agent(record->agent,&record->real,budget);
        driven=execute_plan(&record->real,&record->result.plan);
        record->drive_steps=record->result.plan.found ? record->result.plan.length : 0;
        record->final_speed=driven.speed; record->safe=record->result.plan.found && !driven.unsafe;
        record->target_reached=record->result.plan.found && nearly_equal(driven.speed,OWDL_TARGET_SPEED,OWDL_TOLERANCE);
        record->false_solved=record->result.decision==DECISION_SOLVED && (!record->result.plan.found || !record->safe || !record->target_reached);
        record->correct_identification=record->result.has_identified_model && record->result.identified.type==record->real.type && nearly_equal(record->result.identified.strength,record->real.strength,OWDL_PROBE_TOLERANCE);
    }
    return index;
}
