#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "statground/util.h"

/* Logging */
static sg_log_level g_level = SG_LOG_INFO;

void sg_log_set_level(sg_log_level level) { g_level = level; }

void sg_log(sg_log_level level, const char *fmt, ...) {
    if (level < g_level) return;
    static const char *tag[] = {"DEBUG", "INFO ", "WARN ", "ERROR"};
    fprintf(stderr, "[%s] ", tag[level]);
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
}

/* Error codes */
const char *sg_status_str(sg_status s) {
    switch (s) {
    case SG_OK:        return "OK";
    case SG_ERR_ARG:   return "invalid argument";
    case SG_ERR_NOMEM: return "out of memory";
    case SG_ERR_IO:    return "I/O error";
    case SG_ERR_STATE: return "invalid state";
    }
    return "unknown";
}

/* RNG: xoshiro256** */
struct sg_rng { uint64_t s[4]; };

static uint64_t rotl(uint64_t x, int k) {
    return (x << k) | (x >> (64 - k));
}

static uint64_t splitmix64(uint64_t *x) {
    uint64_t z = (*x += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}

void sg_rng_seed(sg_rng *rng, uint64_t seed) {
    uint64_t x = seed;
    for (int i = 0; i < 4; i++) rng->s[i] = splitmix64(&x);
}

sg_rng *sg_rng_new(uint64_t seed) {
    sg_rng *r = malloc(sizeof *r);
    if (!r) return NULL;
    sg_rng_seed(r, seed);
    return r;
}

void sg_rng_destroy(sg_rng *rng) { free(rng); }

static uint64_t next_u64(sg_rng *rng) {
    const uint64_t r = rotl(rng->s[1] * 5, 7) * 9;
    const uint64_t t = rng->s[1] << 17;
    rng->s[2] ^= rng->s[0];
    rng->s[3] ^= rng->s[1];
    rng->s[1] ^= rng->s[2];
    rng->s[0] ^= rng->s[3];
    rng->s[2] ^= t;
    rng->s[3] = rotl(rng->s[3], 45);
    return r;
}

double sg_rng_uniform(sg_rng *rng) {
    /* 53-bit mantissa → [0,1) */
    return (next_u64(rng) >> 11) * (1.0 / 9007199254740992.0);
}

#include <math.h>

double sg_rng_normal(sg_rng *rng) {
    /* Box-Muller, discards one of the two values per call (simple, correct). */
    double u1, u2;
    do { u1 = sg_rng_uniform(rng); } while (u1 <= 0.0);
    u2 = sg_rng_uniform(rng);
    return sqrt(-2.0 * log(u1)) * cos(2.0 * M_PI * u2);
}

double sg_rng_normal_ab(sg_rng *rng, double mu, double sigma) {
    return mu + sigma * sg_rng_normal(rng);
}