/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic
 *
 * This file is part of the Fossil Logic project, which aims to develop
 * high-performance, cross-platform applications and libraries. The code
 * contained herein is licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License. You may obtain
 * a copy of the License at:
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the
 * License for the specific language governing permissions and limitations
 * under the License.
 *
 * Author: Michael Gene Brockus (Dreamer)
 * Date: 04/05/2013
 *
 * Copyright (C) 2013-Current Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#ifndef FOSSIL_SI_ANOMALY_H
#define FOSSIL_SI_ANOMALY_H

#include "framework.h"
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* Online mean / variance (Welford) for streaming numeric series              */
/* -------------------------------------------------------------------------- */

typedef struct fossil_si_anomaly_welford {
    uint64_t count;
    double   mean;
    double   m2;   /* sum of squares of differences from the current mean */
} fossil_si_anomaly_welford_t;

void fossil_si_anomaly_welford_init(fossil_si_anomaly_welford_t *w);

void fossil_si_anomaly_welford_update(fossil_si_anomaly_welford_t *w, double value);

double fossil_si_anomaly_welford_mean(const fossil_si_anomaly_welford_t *w);

double fossil_si_anomaly_welford_variance(const fossil_si_anomaly_welford_t *w);

double fossil_si_anomaly_welford_stddev(const fossil_si_anomaly_welford_t *w);

/**
 * Z-score of a new value against the current statistics.
 * Returns 0.0 if insufficient samples (count < 2).
 */
double fossil_si_anomaly_welford_zscore(const fossil_si_anomaly_welford_t *w, double value);

/**
 * Simple threshold check: |z| > threshold → anomalous.
 */
bool fossil_si_anomaly_is_outlier_z(const fossil_si_anomaly_welford_t *w,
                                   double value, double threshold);

/* -------------------------------------------------------------------------- */
/* Sliding window max/min (ring buffer of fixed capacity)                     */
/* -------------------------------------------------------------------------- */

typedef struct fossil_si_anomaly_window {
    double  *values;
    size_t   capacity;
    size_t   count;
    size_t   head;
} fossil_si_anomaly_window_t;

fossil_si_status_t fossil_si_anomaly_window_init(fossil_si_anomaly_window_t *win,
                                                 size_t capacity);

void fossil_si_anomaly_window_push(fossil_si_anomaly_window_t *win, double value);

double fossil_si_anomaly_window_max(const fossil_si_anomaly_window_t *win);

double fossil_si_anomaly_window_min(const fossil_si_anomaly_window_t *win);

void fossil_si_anomaly_window_free(fossil_si_anomaly_window_t *win);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

namespace fossil {
namespace si {

class Anomaly {
public:
    static void welford_init(fossil_si_anomaly_welford_t *w) {
        fossil_si_anomaly_welford_init(w);
    }
    static void welford_update(fossil_si_anomaly_welford_t *w, double value) {
        fossil_si_anomaly_welford_update(w, value);
    }
    static double welford_mean(const fossil_si_anomaly_welford_t *w) {
        return fossil_si_anomaly_welford_mean(w);
    }
    static double welford_variance(const fossil_si_anomaly_welford_t *w) {
        return fossil_si_anomaly_welford_variance(w);
    }
    static double welford_stddev(const fossil_si_anomaly_welford_t *w) {
        return fossil_si_anomaly_welford_stddev(w);
    }
    static double welford_zscore(const fossil_si_anomaly_welford_t *w, double value) {
        return fossil_si_anomaly_welford_zscore(w, value);
    }
    static bool is_outlier_z(const fossil_si_anomaly_welford_t *w,
                             double value, double threshold) {
        return fossil_si_anomaly_is_outlier_z(w, value, threshold);
    }

    static fossil_si_status_t window_init(fossil_si_anomaly_window_t *win, size_t capacity) {
        return fossil_si_anomaly_window_init(win, capacity);
    }
    static void window_push(fossil_si_anomaly_window_t *win, double value) {
        fossil_si_anomaly_window_push(win, value);
    }
    static double window_max(const fossil_si_anomaly_window_t *win) {
        return fossil_si_anomaly_window_max(win);
    }
    static double window_min(const fossil_si_anomaly_window_t *win) {
        return fossil_si_anomaly_window_min(win);
    }
    static void window_free(fossil_si_anomaly_window_t *win) {
        fossil_si_anomaly_window_free(win);
    }
};

} // namespace si
} // namespace fossil

#endif /* __cplusplus */

#endif /* FOSSIL_SI_ANOMALY_H */
