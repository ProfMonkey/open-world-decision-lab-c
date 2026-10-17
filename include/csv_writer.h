#ifndef OWDL_CSV_WRITER_H
#define OWDL_CSV_WRITER_H

#include "metrics.h"

/* Create output and write all three CSV files. Returns zero on success. */
int write_csv_outputs(const RunRecord records[OWDL_CASE_COUNT]);

#endif
