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
#ifndef FOSSIL_SI_FRAMEWORK_H
#define FOSSIL_SI_FRAMEWORK_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* Version                                                                    */
/* -------------------------------------------------------------------------- */

#define FOSSIL_SI_VERSION_MAJOR 0
#define FOSSIL_SI_VERSION_MINOR 1
#define FOSSIL_SI_VERSION_PATCH 0

/**
 * Return a static string of the form "major.minor.patch".
 */
const char *fossil_si_framework_version(void);

/* -------------------------------------------------------------------------- */
/* Status codes                                                               */
/* -------------------------------------------------------------------------- */

typedef enum fossil_si_status {
    FOSSIL_SI_OK            =  0,
    FOSSIL_SI_ERR_NULL      = -1,
    FOSSIL_SI_ERR_RANGE     = -2,
    FOSSIL_SI_ERR_NOMEM     = -3,
    FOSSIL_SI_ERR_IO        = -4,
    FOSSIL_SI_ERR_PARSE     = -5,
    FOSSIL_SI_ERR_NOTFOUND  = -6,
    FOSSIL_SI_ERR_STATE     = -7,
    FOSSIL_SI_ERR_UNSUPPORTED = -8
} fossil_si_status_t;

/**
 * Human-readable description of a status code.
 */
const char *fossil_si_framework_status_str(fossil_si_status_t status);

/* -------------------------------------------------------------------------- */
/* Simple opaque context helpers (optional shared pattern)                    */
/* -------------------------------------------------------------------------- */

typedef void *fossil_si_handle_t;

#ifdef __cplusplus
}
#endif

/* -------------------------------------------------------------------------- */
/* C++ wrapper                                                                */
/* -------------------------------------------------------------------------- */
#ifdef __cplusplus

namespace fossil {
namespace si {

class Framework {
public:
    static const char *version() {
        return fossil_si_framework_version();
    }

    static const char *status_str(fossil_si_status_t status) {
        return fossil_si_framework_status_str(status);
    }
};

} // namespace si
} // namespace fossil

#endif /* __cplusplus */

/* -------------------------------------------------------------------------- */
/* Umbrella: pull in all sub-library headers                                  */
/* -------------------------------------------------------------------------- */
#include "nlp.h"
#include "chat.h"
#include "anomaly.h"
#include "search.h"
#include "prompt.h"
#include "agent.h"

#endif /* FOSSIL_SI_FRAMEWORK_H */
