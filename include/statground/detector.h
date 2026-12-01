#ifndef STATGROUND_DETECTOR_H
#define STATGROUND_DETECTOR_H

#include <stddef.h>

#include "util.h"

typedef struct sg_detector sg_detector;

struct sg_detector {
    /* Update with a new sample. Returns 1 if flagged, 0 otherwise, <0 on error.
       Writes the current statistic to *stat (may be NULL if caller doesn't care). */
    int  (*update)(sg_detector *self, double sample, double *stat);

    /* Nominal control limit (for plotting). NAN if not applicable. */
    double (*threshold)(const sg_detector *self);

    void (*reset)(sg_detector *self);
    void (*destroy)(sg_detector *self);

    const char *name;
};

/* Concrete detectors  */

/* Shewhart X-bar chart on a window of size `window_size`.
   Flags when the window mean exceeds mu0 + k * sigma / sqrt(n).
   If sigma <= 0, estimates it from the window (classic R-bar, simplified).
   One-sided (upper tail) by default. */
sg_detector *sg_detector_shewhart_new(double mu0, double sigma,
                                      size_t window_size, double k);

#endif /* STATGROUND_DETECTOR_H */