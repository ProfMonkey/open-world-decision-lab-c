#include "csv_writer.h"
#include <stdio.h>

int main(void) {
    RunRecord records[OWDL_CASE_COUNT]; int count=run_all_experiments(records); int i, false_solved[4]={0,0,0,0};
    if(count!=OWDL_CASE_COUNT || write_csv_outputs(records)!=0){fprintf(stderr,"Failed to run experiments or write CSV output.\n");return 1;}
    for(i=0;i<count;++i) false_solved[records[i].agent]+=records[i].false_solved;
    printf("Completed %d deterministic cases.\n",count);
    for(i=0;i<4;++i) printf("%s false_solved=%d\n",agent_name((AgentType)i),false_solved[i]);
    printf("Wrote output/run_details.csv, output/summary.csv, output/phase_matrix.csv\n");
    return 0;
}
