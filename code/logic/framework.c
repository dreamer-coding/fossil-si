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
#include "fossil/si/framework.h"

const char *fossil_si_framework_version(void)
{
    return "0.1.0";
}

const char *fossil_si_framework_status_str(fossil_si_status_t status)
{
    switch (status) {
        case FOSSIL_SI_OK:            return "ok";
        case FOSSIL_SI_ERR_NULL:      return "null pointer";
        case FOSSIL_SI_ERR_RANGE:     return "out of range";
        case FOSSIL_SI_ERR_NOMEM:     return "out of memory";
        case FOSSIL_SI_ERR_IO:        return "i/o error";
        case FOSSIL_SI_ERR_PARSE:     return "parse error";
        case FOSSIL_SI_ERR_NOTFOUND:  return "not found";
        case FOSSIL_SI_ERR_STATE:     return "invalid state";
        case FOSSIL_SI_ERR_UNSUPPORTED: return "unsupported";
        default:                      return "unknown";
    }
}
