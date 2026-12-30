// The file that includes this defines SortItem, the type of the entries.
typedef s32 (*SortCmp)(s32 a, s32 b, SortItem** items);
typedef void (*SortSwap)(s32 a, s32 b, SortItem** items);

static void SwapS32(s32* a, s32* b) {
    s32 t = *a;

    *a = *b;
    *b = t;
}

// Sorts count entries with the two callbacks. The bounds of the parts still to
// be sorted are on a stack; the smaller part is done first. Returns 0 if the
// stack overflows.
static s32 Quicksort(SortItem* items, u32 count, SortCmp cmp, SortSwap swap) {
    u32 lows[64];
    u32 highs[64];
    u32 lo;
    u32 i;
    u32 j;
    u32 depth;

    if (count < 2) {
        return 1;
    }
    depth = 0;
    lows[0] = 0;
    highs[0] = count - 1;
    while (depth != -1) {
        lo = lows[depth];
        i = lo + 1;
        j = highs[depth];
        count = j;
        while (i < j) {
            while (cmp(i, lo, &items) <= 0) {
                i++;
                if (i >= j) {
                    break;
                }
            }
            while (j >= i && cmp(lo, j, &items) <= 0) {
                j--;
            }
            if (i < j) {
                swap(i++, j--, &items);
            }
        }
        if (cmp(lo, j, &items) > 0) {
            swap(lo, j, &items);
        }
        if (j > lo) {
            j--;
        }
        if (lo < j && i < count && j - lo < count - i) {
            SwapS32(&j, &count);
            SwapS32(&lo, &i);
        }
        if (j > lo) {
            lows[depth] = lo;
            highs[depth] = j;
            depth++;
        }
        if (count > i) {
            lows[depth] = i;
            highs[depth] = count;
            depth++;
        }
        if (depth >= 64) {
            return 0;
        }
        depth--;
    }
    return 1;
}
