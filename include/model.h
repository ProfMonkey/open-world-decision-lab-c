#ifndef OWDL_MODEL_H
#define OWDL_MODEL_H

#define OWDL_TARGET_SPEED 60.0
#define OWDL_SAFE_SPEED 70.0
#define OWDL_TOLERANCE 0.5
#define OWDL_PROBE_TOLERANCE 0.01
#define OWDL_MAX_DRIVE_STEPS 10
#define OWDL_PROBE_COUNT 4
#define OWDL_CANDIDATE_COUNT 10

typedef enum { ACTION_COAST, ACTION_SMALL, ACTION_MEDIUM, ACTION_LARGE } Action;
typedef enum { MECHANISM_NORMAL, MECHANISM_DELAY, MECHANISM_SATURATION, MECHANISM_AMPLIFICATION } MechanismType;
typedef enum { AGENT_FIXED, AGENT_RESIDUAL_ABSTAIN, AGENT_LIBRARY_EXPAND, AGENT_ORACLE } AgentType;
typedef enum { DECISION_CONTINUE, DECISION_SOLVED, DECISION_REFUSE } Decision;

typedef struct { MechanismType type; double strength; } Mechanism;
typedef struct { double speed; double pending_effect; int step; int unsafe; } CarState;
typedef struct { double initial_speed; Action first_action; Action second_action; } ProbeExperiment;
typedef struct { double first_speed; double second_speed; } ProbeResult;
typedef struct { Action actions[OWDL_MAX_DRIVE_STEPS]; int length; int found; } DrivePlan;

/* Return the nominal speed increment for one action. */
double action_effect(Action action);
/* Return readable, stable names used by reports and CSV files. */
const char *mechanism_name(MechanismType type);
const char *agent_name(AgentType type);
const char *decision_name(Decision decision);
/* Compare doubles with an explicit tolerance. */
int nearly_equal(double left, double right, double tolerance);
/* Populate the ten discrete models used by V0. */
void candidate_models(Mechanism models[OWDL_CANDIDATE_COUNT]);

#endif
