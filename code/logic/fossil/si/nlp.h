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
#ifndef FOSSIL_SI_NLP_H
#define FOSSIL_SI_NLP_H

#include "framework.h"
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* Tokenization (simple whitespace + punctuation splitter)                    */
/* -------------------------------------------------------------------------- */

/**
 * Maximum number of tokens returned by the simple tokenizer.
 * Caller can request fewer via max_tokens.
 */
#define FOSSIL_SI_NLP_MAX_TOKENS 4096

/**
 * A single token view into the original text (no allocation of token strings).
 */
typedef struct fossil_si_nlp_token {
    const char *start;   /* pointer into original text */
    size_t      length;  /* byte length */
} fossil_si_nlp_token_t;

/**
 * Tokenize text in-place (no heap allocation of token data).
 *
 * @param text        Null-terminated input (must remain valid while tokens are used).
 * @param tokens      Output array (caller-owned).
 * @param max_tokens  Capacity of tokens array.
 * @param out_count   Number of tokens written (may be NULL).
 * @return FOSSIL_SI_OK or an error code.
 */
fossil_si_status_t fossil_si_nlp_tokenize(const char *text,
                                          fossil_si_nlp_token_t *tokens,
                                          size_t max_tokens,
                                          size_t *out_count);

/**
 * Lowercase a buffer in place (ASCII only, for portability and auditability).
 */
fossil_si_status_t fossil_si_nlp_tolower_ascii(char *buf, size_t len);

/**
 * Simple bag-of-characters histogram (256 bins). Useful for quick fingerprinting.
 */
fossil_si_status_t fossil_si_nlp_char_histogram(const char *text,
                                                uint32_t hist[256]);

/**
 * Jaccard similarity between two token sets (order-insensitive, based on
 * exact string matches of the token views). Returns value in [0.0, 1.0].
 */
double fossil_si_nlp_jaccard(const fossil_si_nlp_token_t *a, size_t a_count,
                             const fossil_si_nlp_token_t *b, size_t b_count);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

namespace fossil {
namespace si {

class Nlp {
public:
    static fossil_si_status_t tokenize(const char *text,
                                       fossil_si_nlp_token_t *tokens,
                                       size_t max_tokens,
                                       size_t *out_count) {
        return fossil_si_nlp_tokenize(text, tokens, max_tokens, out_count);
    }

    static fossil_si_status_t tolower_ascii(char *buf, size_t len) {
        return fossil_si_nlp_tolower_ascii(buf, len);
    }

    static fossil_si_status_t char_histogram(const char *text, uint32_t hist[256]) {
        return fossil_si_nlp_char_histogram(text, hist);
    }

    static double jaccard(const fossil_si_nlp_token_t *a, size_t a_count,
                          const fossil_si_nlp_token_t *b, size_t b_count) {
        return fossil_si_nlp_jaccard(a, a_count, b, b_count);
    }
};

} // namespace si
} // namespace fossil

#endif /* __cplusplus */

#endif /* FOSSIL_SI_NLP_H */
