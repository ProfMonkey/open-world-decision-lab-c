#include "csv_writer.h"
#include <stdio.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

static int ensure_output_dir(void) {
#ifdef _WIN32
    if (_mkdir("output") != 0) { FILE *f=fopen("output/.write_check","a"); if(!f) return -1; fclose(f); remove("output/.write_check"); }
#else
    if (mkdir("output",0777) != 0) { FILE *f=fopen("output/.write_check","a"); if(!f) return -1; fclose(f); remove("output/.write_check"); }
#endif
    return 0;
}
static void write_details(FILE *file, const RunRecord records[]) {
    int i; fprintf(file,"mechanism,strength,budget,agent,decision,probes_used,identified_mechanism,identified_strength,plan_found,drive_steps,final_speed,target_reached,safe,correct_identification,false_solved\n");
    for(i=0;i<OWDL_CASE_COUNT;++i){const RunRecord*r=&records[i]; fprintf(file,"%s,%.1f,%d,%s,%s,%d,%s,%.1f,%d,%d,%.3f,%d,%d,%d,%d\n",mechanism_name(r->real.type),r->real.strength,r->budget,agent_name(r->agent),decision_name(r->result.decision),r->result.probes_used,mechanism_name(r->result.identified.type),r->result.identified.strength,r->result.plan.found,r->drive_steps,r->final_speed,r->target_reached,r->safe,r->correct_identification,r->false_solved);}
}
static void write_phase(FILE *file, const RunRecord records[]) { int i; fprintf(file,"agent,mechanism,strength,budget,false_solved\n"); for(i=0;i<OWDL_CASE_COUNT;++i){const RunRecord*r=&records[i];fprintf(file,"%s,%s,%.1f,%d,%d\n",agent_name(r->agent),mechanism_name(r->real.type),r->real.strength,r->budget,r->false_solved);} }
static void write_summary(FILE *file, const RunRecord records[]) {
    int agent, type, budget, i; fprintf(file,"agent,mechanism,budget,case_count,solved_count,refused_count,false_solved_count,false_solved_rate,unsafe_count,mean_probes_used\n");
    for(agent=0;agent<4;++agent)for(type=0;type<4;++type)for(budget=1;budget<=4;++budget){int cases=0,solved=0,refused=0,false_solved=0,unsafe=0,probes=0;for(i=0;i<OWDL_CASE_COUNT;++i){const RunRecord*r=&records[i];if(r->agent==(AgentType)agent&&r->real.type==(MechanismType)type&&r->budget==budget){cases++;probes+=r->result.probes_used;if(r->result.decision==DECISION_SOLVED)solved++;if(r->result.decision==DECISION_REFUSE)refused++;if(r->false_solved)false_solved++;if(!r->safe)unsafe++;}}fprintf(file,"%s,%s,%d,%d,%d,%d,%d,%.6f,%d,%.6f\n",agent_name((AgentType)agent),mechanism_name((MechanismType)type),budget,cases,solved,refused,false_solved,solved?((double)false_solved/solved):0.0,unsafe,cases?((double)probes/cases):0.0);}
}
int write_csv_outputs(const RunRecord records[OWDL_CASE_COUNT]) {
    FILE *details,*summary,*phase; if(ensure_output_dir()!=0) return -1;
    details=fopen("output/run_details.csv","w"); summary=fopen("output/summary.csv","w"); phase=fopen("output/phase_matrix.csv","w");
    if(!details||!summary||!phase){if(details)fclose(details);if(summary)fclose(summary);if(phase)fclose(phase);return -1;}
    write_details(details,records);write_summary(summary,records);write_phase(phase,records);fclose(details);fclose(summary);fclose(phase);return 0;
}
