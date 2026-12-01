#ifndef BF_CHAIN_H
#define BF_CHAIN_H
#include "allocation.h"
/* Counts a complete chain; rejects invalid links and cycles. Output unchanged on failure. */
bf_status bf_chain_length(const bf_geometry *g, const uint8_t *fat, size_t n, uint32_t first, uint64_t *count);
#endif
