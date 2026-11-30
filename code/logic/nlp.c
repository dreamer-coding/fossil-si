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
#include "fossil/si/nlp.h"
#include "fossil/si/framework.h"
#include <ctype.h>
#include <string.h>

static int is_token_char(unsigned char c)
{
    /* Keep alnum and a few common intra-word characters for CLI text */
    return (c >= '0' && c <= '9') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
           c == '_' || c == '-' || c == '\'';
}

fossil_si_status_t fossil_si_nlp_tokenize(const char *text,
                                          fossil_si_nlp_token_t *tokens,
                                          size_t max_tokens,
                                          size_t *out_count)
{
    if (!text || !tokens) {
        return FOSSIL_SI_ERR_NULL;
    }
    if (max_tokens == 0) {
        if (out_count) *out_count = 0;
        return FOSSIL_SI_OK;
    }

    size_t count = 0;
    const char *p = text;

    while (*p && count < max_tokens) {
        /* skip non-token characters */
        while (*p && !is_token_char((unsigned char)*p)) {
            p++;
        }
        if (!*p) break;

        const char *start = p;
        while (*p && is_token_char((unsigned char)*p)) {
            p++;
        }

        tokens[count].start  = start;
        tokens[count].length = (size_t)(p - start);
        count++;
    }

    if (out_count) *out_count = count;
    return FOSSIL_SI_OK;
}

fossil_si_status_t fossil_si_nlp_tolower_ascii(char *buf, size_t len)
{
    if (!buf) return FOSSIL_SI_ERR_NULL;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)buf[i];
        if (c >= 'A' && c <= 'Z') {
            buf[i] = (char)(c + 32);
        }
    }
    return FOSSIL_SI_OK;
}

fossil_si_status_t fossil_si_nlp_char_histogram(const char *text, uint32_t hist[256])
{
    if (!text || !hist) return FOSSIL_SI_ERR_NULL;
    memset(hist, 0, 256 * sizeof(uint32_t));
    for (const unsigned char *p = (const unsigned char *)text; *p; p++) {
        hist[*p]++;
    }
    return FOSSIL_SI_OK;
}

/* Very small exact-match Jaccard for auditability.
 * For larger sets a hash table would be preferable; this is intentionally
 * O(n*m) and suitable only for modest token counts.
 */
double fossil_si_nlp_jaccard(const fossil_si_nlp_token_t *a, size_t a_count,
                             const fossil_si_nlp_token_t *b, size_t b_count)
{
    if ((!a && a_count) || (!b && b_count)) return 0.0;
    if (a_count == 0 && b_count == 0) return 1.0;
    if (a_count == 0 || b_count == 0) return 0.0;

    size_t intersection = 0;

    for (size_t i = 0; i < a_count; i++) {
        for (size_t j = 0; j < b_count; j++) {
            if (a[i].length == b[j].length &&
                memcmp(a[i].start, b[j].start, a[i].length) == 0) {
                intersection++;
                break;
            }
        }
    }

    size_t union_size = a_count + b_count - intersection;
    if (union_size == 0) return 0.0;
    return (double)intersection / (double)union_size;
}
