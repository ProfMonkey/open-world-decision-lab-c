#include "agents.h"

static int same_result(ProbeResult a, ProbeResult b) {
    return nearly_equal(a.first_speed, b.first_speed, OWDL_PROBE_TOLERANCE) && nearly_equal(a.second_speed, b.second_speed, OWDL_PROBE_TOLERANCE);
}
static double disagreement_score(const Mechanism candidates[], const int alive[], const ProbeExperiment *experiment) {
    int i, any = 0; double min1 = 0, max1 = 0, min2 = 0, max2 = 0;
    for (i = 0; i < OWDL_CANDIDATE_COUNT; ++i) if (alive[i]) { ProbeResult r = run_probe(&candidates[i], experiment);
        if (!any) { min1=max1=r.first_speed; min2=max2=r.second_speed; any=1; }
        else { if(r.first_speed<min1)min1=r.first_speed; if(r.first_speed>max1)max1=r.first_speed; if(r.second_speed<min2)min2=r.second_speed; if(r.second_speed>max2)max2=r.second_speed; }
    }
    return (max1-min1)+(max2-min2);
}
static AgentResult base_result(void) { AgentResult r; r.decision=DECISION_REFUSE; r.probes_used=0; r.identified=(Mechanism){MECHANISM_NORMAL,0}; r.has_identified_model=0; r.plan=(DrivePlan){{ACTION_COAST},0,0}; return r; }
AgentResult run_agent(AgentType agent, const Mechanism *real, int budget) {
    AgentResult result = base_result(); Mechanism normal={MECHANISM_NORMAL,0.0};
    if (agent == AGENT_FIXED) { result.decision=DECISION_SOLVED; result.identified=normal; result.has_identified_model=1; result.plan=find_safe_plan(&normal); return result; }
    if (agent == AGENT_ORACLE) { result.decision=DECISION_SOLVED; result.identified=*real; result.has_identified_model=1; result.plan=find_safe_plan(real); return result; }
    if (agent == AGENT_RESIDUAL_ABSTAIN) { int i; const ProbeExperiment *experiments=probe_experiments();
        for (i=0; i<budget && i<OWDL_PROBE_COUNT; ++i) { result.probes_used++; if (!same_result(run_probe(real,&experiments[i]),run_probe(&normal,&experiments[i]))) return result; }
        result.decision=DECISION_SOLVED; result.identified=normal; result.has_identified_model=1; result.plan=find_safe_plan(&normal); return result;
    }
    { Mechanism candidates[OWDL_CANDIDATE_COUNT]; int alive[OWDL_CANDIDATE_COUNT]={1,1,1,1,1,1,1,1,1,1}; int used[OWDL_PROBE_COUNT]={0,0,0,0}; int remaining=OWDL_CANDIDATE_COUNT, round;
      candidate_models(candidates);
      for (round=0; round<budget && remaining>1; ++round) { int i, best=-1; double best_score=-1.0; const ProbeExperiment *experiments=probe_experiments();
        for(i=0;i<OWDL_PROBE_COUNT;++i) if(!used[i]) { double score=disagreement_score(candidates,alive,&experiments[i]); if(score>best_score){best_score=score;best=i;} }
        if (best < 0) break;
        used[best] = 1;
        result.probes_used++;
        { ProbeResult observed=run_probe(real,&experiments[best]);
          for(i=0;i<OWDL_CANDIDATE_COUNT;++i) if(alive[i]&&!same_result(run_probe(&candidates[i],&experiments[best]),observed)){alive[i]=0;remaining--;}
        }
      }
      if(remaining==1) { int i; for(i=0;i<OWDL_CANDIDATE_COUNT;++i)if(alive[i]){result.identified=candidates[i];break;} result.has_identified_model=1; result.decision=DECISION_SOLVED; result.plan=find_safe_plan(&result.identified); }
    }
    return result;
}
