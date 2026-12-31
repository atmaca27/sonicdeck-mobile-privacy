/* SonicDeck Mobile, 2026-12-28. Included in LAME's psymodel.c.
   When USE_FAST_LOG is off, LAME truncates double log10(ratio)*16.
   In [1, ma_max_i1), precisely eight boundaries are reachable. Each
   constant is the first binary32 value >= 10^(k/16), rounded UP,
   not to nearest. The closest endpoint differs by >1e-8 in index
   units. check-mask.c verifies every float input, not just the edges. */
static inline int sonic_mask_index(float ratio)
{
    return (ratio >= 1.154782057f) + (ratio >= 1.333521485f) +
           (ratio >= 1.539926529f) + (ratio >= 1.778279424f) +
           (ratio >= 2.053525209f) + (ratio >= 2.371373892f) +
           (ratio >= 2.738419771f) + (ratio >= 3.162277699f);
}
