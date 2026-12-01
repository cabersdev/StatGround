#ifndef STATGROUND_SOURCE_H
#define STATGROUND_SOURCE_H

#include <math.h>
#include <stddef.h>

#include "util.h"

/* Metadata attached to every sample. All fields optional (NAN / 0 = unset). */
typedef struct {
    double timestamp;      /* seconds since epoch, or NAN */
    double ground_truth;   /* true underlying value, or NAN */
    int    quality;        /* 0 = ok, 1 = degraded, 2 = bad */
} sg_meta;

typedef struct sg_source sg_source;

struct sg_source {
    /* Produce next sample. Returns 1 if produced, 0 if exhausted, <0 on error. */
    int  (*next)(sg_source *self, double *sample);

    /* Variant with metadata. Default implementations may return NANs in meta. */
    int  (*next_meta)(sg_source *self, double *sample, sg_meta *meta);

    /* Reset to initial state. The RNG state must be restored to the seed. */
    void (*reset)(sg_source *self);

    void (*destroy)(sg_source *self);

    const char *name;
};

/* Concrete sources  */

/* Gaussian: X ~ N(mu, sigma^2), n_samples maximum (0 = infinite). */
sg_source *sg_source_gaussian_new(double mu, double sigma,
                                  size_t n_samples, uint64_t seed);

/* Step: X ~ N(mu0, sigma^2) for t < change_at, then N(mu1, sigma^2). */
sg_source *sg_source_step_new(double mu0, double mu1, double sigma,
                              size_t change_at, size_t n_samples,
                              uint64_t seed);

#endif /* STATGROUND_SOURCE_H */