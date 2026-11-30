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
#ifndef FOSSIL_SI_SEARCH_H
#define FOSSIL_SI_SEARCH_H

#include "nlp.h"
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* Dense vector helpers (caller-owned float arrays)                           */
/* -------------------------------------------------------------------------- */

/**
 * Dot product of two vectors of equal dimension.
 */
double fossil_si_search_dot(const float *a, const float *b, size_t dim);

/**
 * Cosine similarity. Returns 0.0 if either vector has zero magnitude.
 */
double fossil_si_search_cosine(const float *a, const float *b, size_t dim);

/**
 * L2 (Euclidean) distance.
 */
double fossil_si_search_l2(const float *a, const float *b, size_t dim);

/* -------------------------------------------------------------------------- */
/* Minimal inverted index (term → document id list)                           */
/* Intentionally simple and readable for auditability.                        */
/* -------------------------------------------------------------------------- */

typedef struct fossil_si_search_posting {
    uint32_t doc_id;
    uint32_t tf;       /* term frequency in the document */
} fossil_si_search_posting_t;

typedef struct fossil_si_search_term {
    char                       *owned_term;     /* owned */
    fossil_si_search_posting_t *postings;
    size_t                      posting_count;
    size_t                      posting_capacity;
} fossil_si_search_term_t;

typedef struct fossil_si_search_index {
    fossil_si_search_term_t *own_terms;
    size_t                   term_count;
    size_t                   term_capacity;
    uint32_t                 next_doc_id;
} fossil_si_search_index_t;

fossil_si_status_t fossil_si_search_index_init(fossil_si_search_index_t *idx,
                                               size_t initial_terms);

/**
 * Add a document. Tokens are taken from the provided array (already tokenized).
 * Returns the assigned document id via out_doc_id (may be NULL).
 */
fossil_si_status_t fossil_si_search_index_add(fossil_si_search_index_t *idx,
                                              const fossil_si_nlp_token_t *tokens,
                                              size_t token_count,
                                              uint32_t *out_doc_id);

/**
 * Retrieve postings for an exact term (case-sensitive on the stored form).
 * out_postings points into the index; do not free.
 */
fossil_si_status_t fossil_si_search_index_get(const fossil_si_search_index_t *idx,
                                              const char *search_term,
                                              const fossil_si_search_posting_t **out_postings,
                                              size_t *out_count);

void fossil_si_search_index_free(fossil_si_search_index_t *idx);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

namespace fossil {
namespace si {

class Search {
public:
    static double dot(const float *a, const float *b, size_t dim) {
        return fossil_si_search_dot(a, b, dim);
    }
    static double cosine(const float *a, const float *b, size_t dim) {
        return fossil_si_search_cosine(a, b, dim);
    }
    static double l2(const float *a, const float *b, size_t dim) {
        return fossil_si_search_l2(a, b, dim);
    }

    static fossil_si_status_t index_init(fossil_si_search_index_t *idx, size_t initial_terms) {
        return fossil_si_search_index_init(idx, initial_terms);
    }
    static fossil_si_status_t index_add(fossil_si_search_index_t *idx,
                                        const fossil_si_nlp_token_t *tokens,
                                        size_t token_count,
                                        uint32_t *out_doc_id) {
        return fossil_si_search_index_add(idx, tokens, token_count, out_doc_id);
    }
    static fossil_si_status_t index_get(const fossil_si_search_index_t *idx,
                                        const char *search_term,
                                        const fossil_si_search_posting_t **out_postings,
                                        size_t *out_count) {
        return fossil_si_search_index_get(idx, search_term, out_postings, out_count);
    }
    static void index_free(fossil_si_search_index_t *idx) {
        fossil_si_search_index_free(idx);
    }
};

} // namespace si
} // namespace fossil

#endif /* __cplusplus */

#endif /* FOSSIL_SI_SEARCH_H */
