#ifndef STATGROUND_METRIC_H
#define STATGROUND_METRIC_H

#include <stdio.h>

#include "util.h"

/* One processed step, passed to every metric on each iteration. */
typedef struct {
    size_t index;
    double sample;
    double statistic;
    int    detector_flag;
    int    alarm_state;
} sg_step;

typedef struct sg_metric sg_metric;

struct sg_metric {
    void (*update)(sg_metric *self, const sg_step *step);
    void (*report)(const sg_metric *self, FILE *out);
    void (*reset)(sg_metric *self);
    void (*destroy)(sg_metric *self);

    const char *name;
};

/* ARL: measures samples-to-first-ON. If no ON occurred, records "censored"
   with the number of samples processed. Reports per-run data; the caller
   aggregates over many runs. */
sg_metric *sg_metric_arl_new(void);

#endif /* STATGROUND_METRIC_H */