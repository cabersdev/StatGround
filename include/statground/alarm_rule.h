#ifndef STATGROUND_ALARM_RULE_H
#define STATGROUND_ALARM_RULE_H

#include <stddef.h>

#include "util.h"

typedef struct sg_alarm_rule sg_alarm_rule;

struct sg_alarm_rule {
    /* Update with detector flag and current sample/statistic.
       Returns new state: 0 = OFF, 1 = ON. */
    int  (*update)(sg_alarm_rule *self, int detector_flagged,
                   double sample, double statistic);

    void (*reset)(sg_alarm_rule *self);
    void (*destroy)(sg_alarm_rule *self);

    const char *name;
};

/* Persistence: change state only after `n` consecutive agreeing samples.
   Turn-on when streak of flags >= n. Turn-off when streak of non-flags >= n. */
sg_alarm_rule *sg_alarm_persistence_new(size_t n);

#endif /* STATGROUND_ALARM_RULE_H */