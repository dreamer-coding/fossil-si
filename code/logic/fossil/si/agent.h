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
#ifndef FOSSIL_SI_AGENT_H
#define FOSSIL_SI_AGENT_H

#include "framework.h"
#include <stddef.h>

/* Keep this header usable when included by framework.h while chat.h is
 * still being parsed. */
typedef struct fossil_si_chat_history fossil_si_chat_history_t;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Simple step callback used by the agent loop.
 * Receives the current history and an opaque user context.
 * Should append an assistant (or tool) message and return FOSSIL_SI_OK
 * to continue, or any other status to stop.
 */
typedef fossil_si_status_t (*fossil_si_agent_step_fn)(
    fossil_si_chat_history_t *history,
    void *user_data);

typedef struct fossil_si_agent {
    fossil_si_chat_history_t *history;
    fossil_si_agent_step_fn  step;
    void                    *user_data;
    size_t                   max_steps;
} fossil_si_agent_t;

/**
 * Initialize an agent with an optional system prompt and step function.
 */
fossil_si_status_t fossil_si_agent_init(fossil_si_agent_t *agent,
                                        const char *system_prompt,
                                        fossil_si_agent_step_fn step,
                                        void *user_data,
                                        size_t max_steps);

/**
 * Append a user message and run the step loop until the step returns
 * non-OK or max_steps is reached.
 */
fossil_si_status_t fossil_si_agent_run(fossil_si_agent_t *agent,
                                       const char *user_message);

void fossil_si_agent_free(fossil_si_agent_t *agent);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

namespace fossil {
namespace si {

class Agent {
public:
    static fossil_si_status_t init(fossil_si_agent_t *agent,
                                   const char *system_prompt,
                                   fossil_si_agent_step_fn step,
                                   void *user_data,
                                   size_t max_steps) {
        return fossil_si_agent_init(agent, system_prompt, step, user_data, max_steps);
    }

    static fossil_si_status_t run(fossil_si_agent_t *agent, const char *user_message) {
        return fossil_si_agent_run(agent, user_message);
    }

    static void free(fossil_si_agent_t *agent) {
        fossil_si_agent_free(agent);
    }
};

} // namespace si
} // namespace fossil

#endif /* __cplusplus */

#endif /* FOSSIL_SI_AGENT_H */
