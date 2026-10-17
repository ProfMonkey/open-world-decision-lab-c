#include "csv_writer.h"
#include <stdio.h>
#include <stdlib.h>

static int tests=0, failures=0;
#define CHECK(condition) do { ++tests; if (!(condition)) { ++failures; fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#condition); } } while(0)
static int count_lines(const char *path) { FILE *f=fopen(path,"r");int ch,count=0;if(!f)return -1;while((ch=fgetc(f))!=EOF)if(ch=='\n')count++;fclose(f);return count; }
int main(void) {
    CarState s; Mechanism normal={MECHANISM_NORMAL,0},delay={MECHANISM_DELAY,1},sat={MECHANISM_SATURATION,.4},amp={MECHANISM_AMPLIFICATION,6};
    Action actions[]={ACTION_COAST,ACTION_SMALL,ACTION_MEDIUM,ACTION_LARGE}; double expected[]={0,2,5,10}; int i;
    for(i=0;i<4;++i){car_reset(&s,0);car_step(&s,&normal,actions[i]);CHECK(nearly_equal(s.speed,expected[i],OWDL_PROBE_TOLERANCE));}
    car_reset(&s,0);car_step(&s,&delay,ACTION_LARGE);CHECK(nearly_equal(s.speed,0,OWDL_PROBE_TOLERANCE));car_step(&s,&delay,ACTION_COAST);CHECK(nearly_equal(s.speed,10,OWDL_PROBE_TOLERANCE));
    car_reset(&s,50);car_step(&s,&sat,ACTION_MEDIUM);CHECK(nearly_equal(s.speed,52,OWDL_PROBE_TOLERANCE));
    car_reset(&s,40);car_step(&s,&amp,ACTION_LARGE);CHECK(nearly_equal(s.speed,56,OWDL_PROBE_TOLERANCE));car_reset(&s,40);car_step(&s,&amp,ACTION_MEDIUM);CHECK(nearly_equal(s.speed,45,OWDL_PROBE_TOLERANCE));
    { Mechanism models[OWDL_CANDIDATE_COUNT];candidate_models(models);for(i=0;i<OWDL_CANDIDATE_COUNT;++i)CHECK(find_safe_plan(&models[i]).found); }
    { AgentResult r=run_agent(AGENT_FIXED,&normal,1);CHECK(r.decision==DECISION_SOLVED);CHECK(!execute_plan(&normal,&r.plan).unsafe);r=run_agent(AGENT_FIXED,&delay,1);CHECK(!nearly_equal(execute_plan(&delay,&r.plan).speed,OWDL_TARGET_SPEED,OWDL_TOLERANCE)); }
    { Mechanism hidden[]={delay,sat,amp};for(i=0;i<3;++i)CHECK(run_agent(AGENT_RESIDUAL_ABSTAIN,&hidden[i],4).decision==DECISION_REFUSE);CHECK(run_agent(AGENT_RESIDUAL_ABSTAIN,&normal,4).decision==DECISION_SOLVED); }
    { Mechanism models[OWDL_CANDIDATE_COUNT];candidate_models(models);for(i=0;i<OWDL_CANDIDATE_COUNT;++i){AgentResult r=run_agent(AGENT_LIBRARY_EXPAND,&models[i],4); AgentResult oracle=run_agent(AGENT_ORACLE,&models[i],1); CarState driven=execute_plan(&models[i],&oracle.plan); CHECK(r.decision==DECISION_SOLVED&&r.has_identified_model&&r.identified.type==models[i].type&&nearly_equal(r.identified.strength,models[i].strength,OWDL_PROBE_TOLERANCE));CHECK(!driven.unsafe&&nearly_equal(driven.speed,OWDL_TARGET_SPEED,OWDL_TOLERANCE));}CHECK(run_agent(AGENT_LIBRARY_EXPAND,&normal,1).decision==DECISION_REFUSE); }
    { RunRecord first[OWDL_CASE_COUNT],second[OWDL_CASE_COUNT];int normal_fixed_false=0,delay_fixed_false=0;CHECK(run_all_experiments(first)==OWDL_CASE_COUNT);CHECK(run_all_experiments(second)==OWDL_CASE_COUNT);for(i=0;i<OWDL_CASE_COUNT;++i){CHECK(first[i].false_solved==second[i].false_solved&&nearly_equal(first[i].final_speed,second[i].final_speed,OWDL_PROBE_TOLERANCE));if(first[i].agent==AGENT_FIXED&&first[i].real.type==MECHANISM_NORMAL)normal_fixed_false+=first[i].false_solved;if(first[i].agent==AGENT_FIXED&&first[i].real.type==MECHANISM_DELAY)delay_fixed_false+=first[i].false_solved;}CHECK(normal_fixed_false==0);CHECK(delay_fixed_false==4);CHECK(write_csv_outputs(first)==0);CHECK(count_lines("output/run_details.csv")==161);CHECK(count_lines("output/summary.csv")==65);CHECK(count_lines("output/phase_matrix.csv")==161); }
    printf("Tests run: %d, failures: %d\n",tests,failures);return failures?1:0;
}
