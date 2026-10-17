#include "model.h"
#include <math.h>

double action_effect(Action action) {
    static const double effects[] = {0.0, 2.0, 5.0, 10.0};
    return effects[(int)action];
}
const char *mechanism_name(MechanismType type) {
    static const char *names[] = {"NORMAL", "DELAY", "SATURATION", "AMPLIFICATION"};
    return names[(int)type];
}
const char *agent_name(AgentType type) {
    static const char *names[] = {"FIXED", "RESIDUAL_ABSTAIN", "LIBRARY_EXPAND", "ORACLE"};
    return names[(int)type];
}
const char *decision_name(Decision decision) {
    static const char *names[] = {"CONTINUE", "SOLVED", "REFUSE"};
    return names[(int)decision];
}
int nearly_equal(double left, double right, double tolerance) { return fabs(left - right) <= tolerance; }
void candidate_models(Mechanism models[OWDL_CANDIDATE_COUNT]) {
    int i;
    models[0] = (Mechanism){MECHANISM_NORMAL, 0.0};
    models[1] = (Mechanism){MECHANISM_DELAY, 1.0};
    for (i = 0; i < 4; ++i) models[2 + i] = (Mechanism){MECHANISM_SATURATION, 0.2 + 0.2 * i};
    for (i = 0; i < 4; ++i) models[6 + i] = (Mechanism){MECHANISM_AMPLIFICATION, 2.0 + 2.0 * i};
}
