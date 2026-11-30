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
#include "fossil/si/chat.h"
#include "fossil/si/framework.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

const char *fossil_si_chat_role_str(fossil_si_chat_role_t role)
{
    switch (role) {
        case FOSSIL_SI_CHAT_ROLE_SYSTEM:    return "system";
        case FOSSIL_SI_CHAT_ROLE_USER:      return "user";
        case FOSSIL_SI_CHAT_ROLE_ASSISTANT: return "assistant";
        case FOSSIL_SI_CHAT_ROLE_TOOL:      return "tool";
        default:                            return "unknown";
    }
}

fossil_si_status_t fossil_si_chat_message_create(fossil_si_chat_role_t role,
                                                 const char *text,
                                                 fossil_si_chat_message_t *out)
{
    if (!text || !out) return FOSSIL_SI_ERR_NULL;

    size_t len = strlen(text);
    char *copy = (char *)malloc(len + 1);
    if (!copy) return FOSSIL_SI_ERR_NOMEM;

    memcpy(copy, text, len + 1);
    out->role   = role;
    out->text   = copy;
    out->length = len;
    return FOSSIL_SI_OK;
}

void fossil_si_chat_message_free(fossil_si_chat_message_t *msg)
{
    if (!msg) return;
    free(msg->text);
    msg->text   = NULL;
    msg->length = 0;
}

fossil_si_status_t fossil_si_chat_history_init(fossil_si_chat_history_t *hist,
                                               size_t initial_capacity)
{
    if (!hist) return FOSSIL_SI_ERR_NULL;
    hist->messages = NULL;
    hist->count    = 0;
    hist->capacity = 0;

    if (initial_capacity == 0) initial_capacity = 8;

    hist->messages = (fossil_si_chat_message_t *)calloc(initial_capacity,
                                                        sizeof(fossil_si_chat_message_t));
    if (!hist->messages) return FOSSIL_SI_ERR_NOMEM;
    hist->capacity = initial_capacity;
    return FOSSIL_SI_OK;
}

fossil_si_status_t fossil_si_chat_history_append(fossil_si_chat_history_t *hist,
                                                 fossil_si_chat_role_t role,
                                                 const char *text)
{
    if (!hist || !text) return FOSSIL_SI_ERR_NULL;

    if (hist->count >= hist->capacity) {
        size_t new_cap = hist->capacity ? hist->capacity * 2 : 8;
        fossil_si_chat_message_t *n = (fossil_si_chat_message_t *)realloc(
            hist->messages, new_cap * sizeof(fossil_si_chat_message_t));
        if (!n) return FOSSIL_SI_ERR_NOMEM;
        hist->messages = n;
        hist->capacity = new_cap;
    }

    fossil_si_status_t st = fossil_si_chat_message_create(role, text,
                                                          &hist->messages[hist->count]);
    if (st != FOSSIL_SI_OK) return st;
    hist->count++;
    return FOSSIL_SI_OK;
}

void fossil_si_chat_history_clear(fossil_si_chat_history_t *hist)
{
    if (!hist) return;
    for (size_t i = 0; i < hist->count; i++) {
        fossil_si_chat_message_free(&hist->messages[i]);
    }
    hist->count = 0;
}

void fossil_si_chat_history_free(fossil_si_chat_history_t *hist)
{
    if (!hist) return;
    fossil_si_chat_history_clear(hist);
    free(hist->messages);
    hist->messages = NULL;
    hist->capacity = 0;
}

fossil_si_status_t fossil_si_chat_history_format(const fossil_si_chat_history_t *hist,
                                                 char *buf, size_t buf_size,
                                                 size_t *out_needed)
{
    if (!hist) return FOSSIL_SI_ERR_NULL;

    size_t needed = 0;
    for (size_t i = 0; i < hist->count; i++) {
        const fossil_si_chat_message_t *m = &hist->messages[i];
        /* "role: text\n" */
        needed += strlen(fossil_si_chat_role_str(m->role)) + 2 + m->length + 1;
    }
    needed += 1; /* null terminator */

    if (out_needed) *out_needed = needed;

    if (!buf || buf_size < needed) {
        return FOSSIL_SI_ERR_RANGE;
    }

    char *p = buf;
    size_t remaining = buf_size;
    for (size_t i = 0; i < hist->count; i++) {
        const fossil_si_chat_message_t *m = &hist->messages[i];
        int n = snprintf(p, remaining, "%s: %s\n",
                         fossil_si_chat_role_str(m->role),
                         m->text ? m->text : "");
        if (n < 0 || (size_t)n >= remaining) {
            return FOSSIL_SI_ERR_RANGE;
        }
        p += n;
        remaining -= (size_t)n;
    }
    *p = '\0';
    return FOSSIL_SI_OK;
}
