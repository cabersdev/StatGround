#ifndef STATGROUND_UTIL_H
#define STATGROUND_UTIL_H

#include <stddef.h>
#include <stdint.h>

/*  Logging */
typedef enum {
    SG_LOG_DEBUG = 0,
    SG_LOG_INFO  = 1,
    SG_LOG_WARN  = 2,
    SG_LOG_ERROR = 3,
} sg_log_level;

void sg_log_set_level(sg_log_level level);
void sg_log(sg_log_level level, const char *fmt, ...);

#define SG_DEBUG(...) sg_log(SG_LOG_DEBUG, __VA_ARGS__)
#define SG_INFO(...)  sg_log(SG_LOG_INFO,  __VA_ARGS__)
#define SG_WARN(...)  sg_log(SG_LOG_WARN,  __VA_ARGS__)
#define SG_ERROR(...) sg_log(SG_LOG_ERROR, __VA_ARGS__)

/* Error codes */
typedef enum {
    SG_OK        =  0,
    SG_ERR_ARG   = -1,   /* invalid argument */
    SG_ERR_NOMEM = -2,   /* out of memory */
    SG_ERR_IO    = -3,   /* I/O failure */
    SG_ERR_STATE = -4,   /* invalid state transition */
} sg_status;

const char *sg_status_str(sg_status s);

/* Deterministic RNG (xoshiro256**) */
typedef struct sg_rng sg_rng;

sg_rng *sg_rng_new(uint64_t seed);
void    sg_rng_destroy(sg_rng *rng);
void    sg_rng_seed(sg_rng *rng, uint64_t seed);

/* Uniform in [0, 1) */
double  sg_rng_uniform(sg_rng *rng);

/* Standard normal via Box-Muller (uses two uniforms, caches one) */
double  sg_rng_normal(sg_rng *rng);

/* Normal with mean mu, std sigma */
double  sg_rng_normal_ab(sg_rng *rng, double mu, double sigma);

#endif /* STATGROUND_UTIL_H */