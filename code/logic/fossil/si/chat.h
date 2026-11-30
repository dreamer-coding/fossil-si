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
#ifndef FOSSIL_SI_CHAT_H
#define FOSSIL_SI_CHAT_H

#include "framework.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* Message roles                                                              */
/* -------------------------------------------------------------------------- */

typedef enum fossil_si_chat_role {
    FOSSIL_SI_CHAT_ROLE_SYSTEM = 0,
    FOSSIL_SI_CHAT_ROLE_USER,
    FOSSIL_SI_CHAT_ROLE_ASSISTANT,
    FOSSIL_SI_CHAT_ROLE_TOOL,
    FOSSIL_SI_CHAT_ROLE_UNKNOWN
} fossil_si_chat_role_t;

const char *fossil_si_chat_role_str(fossil_si_chat_role_t role);

/* -------------------------------------------------------------------------- */
/* Single message (caller owns the text buffer)                               */
/* -------------------------------------------------------------------------- */

typedef struct fossil_si_chat_message {
    fossil_si_chat_role_t role;
    char                 *text;   /* owned by this message when created via helpers */
    size_t                length;
} fossil_si_chat_message_t;

/**
 * Create a message (allocates a copy of text). Caller must free with
 * fossil_si_chat_message_free.
 */
fossil_si_status_t fossil_si_chat_message_create(fossil_si_chat_role_t role,
                                                 const char *text,
                                                 fossil_si_chat_message_t *out);

/**
 * Free a message created by fossil_si_chat_message_create.
 */
void fossil_si_chat_message_free(fossil_si_chat_message_t *msg);

/* -------------------------------------------------------------------------- */
/* Conversation history (dynamic array of messages)                           */
/* -------------------------------------------------------------------------- */

typedef struct fossil_si_chat_history {
    fossil_si_chat_message_t *messages;
    size_t                    count;
    size_t                    capacity;
} fossil_si_chat_history_t;

fossil_si_status_t fossil_si_chat_history_init(fossil_si_chat_history_t *hist,
                                               size_t initial_capacity);

fossil_si_status_t fossil_si_chat_history_append(fossil_si_chat_history_t *hist,
                                                 fossil_si_chat_role_t role,
                                                 const char *text);

void fossil_si_chat_history_clear(fossil_si_chat_history_t *hist);

void fossil_si_chat_history_free(fossil_si_chat_history_t *hist);

/**
 * Simple linear dump of the conversation into a single buffer for prompt
 * construction. Returns required size if buf is NULL or too small.
 */
fossil_si_status_t fossil_si_chat_history_format(const fossil_si_chat_history_t *hist,
                                                 char *buf, size_t buf_size,
                                                 size_t *out_needed);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

namespace fossil {
namespace si {

class Chat {
public:
    static const char *role_str(fossil_si_chat_role_t role) {
        return fossil_si_chat_role_str(role);
    }

    static fossil_si_status_t message_create(fossil_si_chat_role_t role,
                                             const char *text,
                                             fossil_si_chat_message_t *out) {
        return fossil_si_chat_message_create(role, text, out);
    }

    static void message_free(fossil_si_chat_message_t *msg) {
        fossil_si_chat_message_free(msg);
    }

    static fossil_si_status_t history_init(fossil_si_chat_history_t *hist,
                                           size_t initial_capacity) {
        return fossil_si_chat_history_init(hist, initial_capacity);
    }

    static fossil_si_status_t history_append(fossil_si_chat_history_t *hist,
                                             fossil_si_chat_role_t role,
                                             const char *text) {
        return fossil_si_chat_history_append(hist, role, text);
    }

    static void history_clear(fossil_si_chat_history_t *hist) {
        fossil_si_chat_history_clear(hist);
    }

    static void history_free(fossil_si_chat_history_t *hist) {
        fossil_si_chat_history_free(hist);
    }

    static fossil_si_status_t history_format(const fossil_si_chat_history_t *hist,
                                             char *buf, size_t buf_size,
                                             size_t *out_needed) {
        return fossil_si_chat_history_format(hist, buf, buf_size, out_needed);
    }
};

} // namespace si
} // namespace fossil

#endif /* __cplusplus */

#endif /* FOSSIL_SI_CHAT_H */
