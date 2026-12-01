#ifndef STATGROUND_ENGINE_H
#define STATGROUND_ENGINE_H

#include <stddef.h>
#include <stdio.h>

#include "alarm_rule.h"
#include "detector.h"
#include "metric.h"
#include "source.h"
#include "util.h"

typedef struct {
    sg_source      *source;
    sg_detector    *detector;
    sg_alarm_rule  *alarm_rule;
    sg_metric     **metrics;
    size_t          n_metrics;
    FILE           *trace;          /* optional CSV trace, may be NULL */
    size_t          max_samples;    /* 0 = until source exhausted */
} sg_engine_config;

typedef struct {
    size_t samples_processed;
    size_t alarms_raised;
    size_t transitions;
    int    completed;   /* 1 if source exhausted or max_samples reached */
} sg_engine_result;

sg_status sg_engine_run(const sg_engine_config *cfg, sg_engine_result *result);

#endif /* STATGROUND_ENGINE_H */