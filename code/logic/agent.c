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
#include "fossil/si/agent.h"
#include "fossil/si/chat.h"
#include "fossil/si/search.h"

#include <stdlib.h>


fossil_si_status_t fossil_si_agent_init(fossil_si_agent_t *agent,
                                        const char *system_prompt,
                                        fossil_si_agent_step_fn step,
                                        void *user_data,
                                        size_t max_steps)
{
    if (!agent) return FOSSIL_SI_ERR_NULL;

    agent->history = calloc(1, sizeof(*agent->history));
    if (!agent->history) return FOSSIL_SI_ERR_NULL;

    fossil_si_status_t st = fossil_si_chat_history_init(agent->history, 16);
    if (st != FOSSIL_SI_OK) {
        free(agent->history);
        agent->history = NULL;
        return st;
    }

    if (system_prompt && system_prompt[0]) {
        st = fossil_si_chat_history_append(agent->history,
                                           FOSSIL_SI_CHAT_ROLE_SYSTEM,
                                           system_prompt);
        if (st != FOSSIL_SI_OK) {
            fossil_si_chat_history_free(agent->history);
            free(agent->history);
            agent->history = NULL;
            return st;
        }
    }

    agent->step      = step;
    agent->user_data = user_data;
    agent->max_steps = max_steps ? max_steps : 8;
    return FOSSIL_SI_OK;
}

fossil_si_status_t fossil_si_agent_run(fossil_si_agent_t *agent,
                                       const char *user_message)
{
    if (!agent || !user_message) return FOSSIL_SI_ERR_NULL;
    if (!agent->step) return FOSSIL_SI_ERR_STATE;

    fossil_si_status_t st = fossil_si_chat_history_append(agent->history,
                                                          FOSSIL_SI_CHAT_ROLE_USER,
                                                          user_message);
    if (st != FOSSIL_SI_OK) return st;

    for (size_t i = 0; i < agent->max_steps; i++) {
        st = agent->step(agent->history, agent->user_data);
        if (st != FOSSIL_SI_OK) {
            return st; /* stop on any non-OK, including intentional termination */
        }
    }
    return FOSSIL_SI_OK;
}

void fossil_si_agent_free(fossil_si_agent_t *agent)
{
    if (!agent) return;
    fossil_si_chat_history_free(agent->history);
    free(agent->history);
    agent->history = NULL;
    agent->step      = NULL;
    agent->user_data = NULL;
}
