//! PSYQ=3.3 CC1=2.7.2 G=8 COMM=true
#include <common.h>

// Largely copied from unzip.c, inflate.c and (the CRC) util.c of version 1.2.4 of gzip.
// FF7's implementation stores hufts in a buffer of its own instead of heap memory: 16k on
// the stack, in SAMPLER 8k in the bss. Comments in /* */ are from gzip.

#define GZIP_MAGIC "\037\213" // Magic header for gzip files, 1F 8B.
#define DEFLATED 8            // Only compression method used in FF7.
#ifndef INFLATE_MEM_SIZE
#define INFLATE_MEM_SIZE 8192 // words, twice as many as on the PS1: the entries of the tables have a wider pointer
#endif

#define NEXTBYTE()                                                                                                     \
    (inbuf[inptr++]) // FF7's implementation stores the entire file in memory so
                     // logic for filling inbuf from file is removed.

#define NEEDBITS(n)                                                                                                    \
    {                                                                                                                  \
        while (k < (n)) {                                                                                              \
            b |= ((u32)NEXTBYTE()) << k;                                                                               \
            k += 8;                                                                                                    \
        }                                                                                                              \
    }

#define DUMPBITS(n)                                                                                                    \
    {                                                                                                                  \
        b >>= (n);                                                                                                     \
        k -= (n);                                                                                                      \
    }

typedef struct huft huft;

struct huft {
    u8 e; // Number of extra bits or operation.
    u8 b; // Number of bits in this code or subcode.
    union {
        u16 n;   // Literal, length base, or distance base.
        huft* t; // Pointer to next level of table.
    } v;
};

static s32 huft_free(huft* t);

/* If BMAX needs to be larger than 16, then h and x[] should be ulg. */
#define BMAX 16   /* maximum bit length of any code (16 for explode) */
#define N_MAX 288 /* maximum number of codes in any set */

#ifdef VERSION_SAMPLER
u32 crc_32_tab[256] = {
    0, 0x77073096, 0xEE0E612C, 0x990951BA, 0x76DC419, 0x706AF48F, 0xE963A535, 0x9E6495A3, 0xEDB8832, 0x79DCB8A4,
    0xE0D5E91E, 0x97D2D988, 0x9B64C2B, 0x7EB17CBD, 0xE7B82D07, 0x90BF1D91, 0x1DB71064, 0x6AB020F2, 0xF3B97148,
    0x84BE41DE, 0x1ADAD47D, 0x6DDDE4EB, 0xF4D4B551, 0x83D385C7, 0x136C9856, 0x646BA8C0, 0xFD62F97A, 0x8A65C9EC,
    0x14015C4F, 0x63066CD9, 0xFA0F3D63, 0x8D080DF5, 0x3B6E20C8, 0x4C69105E, 0xD56041E4, 0xA2677172, 0x3C03E4D1,
    0x4B04D447, 0xD20D85FD, 0xA50AB56B, 0x35B5A8FA, 0x42B2986C, 0xDBBBC9D6, 0xACBCF940, 0x32D86CE3, 0x45DF5C75,
    0xDCD60DCF, 0xABD13D59, 0x26D930AC, 0x51DE003A, 0xC8D75180, 0xBFD06116, 0x21B4F4B5, 0x56B3C423, 0xCFBA9599,
    0xB8BDA50F, 0x2802B89E, 0x5F058808, 0xC60CD9B2, 0xB10BE924, 0x2F6F7C87, 0x58684C11, 0xC1611DAB, 0xB6662D3D,
    0x76DC4190, 0x1DB7106, 0x98D220BC, 0xEFD5102A, 0x71B18589, 0x6B6B51F, 0x9FBFE4A5, 0xE8B8D433, 0x7807C9A2,
    0xF00F934, 0x9609A88E, 0xE10E9818, 0x7F6A0DBB, 0x86D3D2D, 0x91646C97, 0xE6635C01, 0x6B6B51F4, 0x1C6C6162,
    0x856530D8, 0xF262004E, 0x6C0695ED, 0x1B01A57B, 0x8208F4C1, 0xF50FC457, 0x65B0D9C6, 0x12B7E950, 0x8BBEB8EA,
    0xFCB9887C, 0x62DD1DDF, 0x15DA2D49, 0x8CD37CF3, 0xFBD44C65, 0x4DB26158, 0x3AB551CE, 0xA3BC0074, 0xD4BB30E2,
    0x4ADFA541, 0x3DD895D7, 0xA4D1C46D, 0xD3D6F4FB, 0x4369E96A, 0x346ED9FC, 0xAD678846, 0xDA60B8D0, 0x44042D73,
    0x33031DE5, 0xAA0A4C5F, 0xDD0D7CC9, 0x5005713C, 0x270241AA, 0xBE0B1010, 0xC90C2086, 0x5768B525, 0x206F85B3,
    0xB966D409, 0xCE61E49F, 0x5EDEF90E, 0x29D9C998, 0xB0D09822, 0xC7D7A8B4, 0x59B33D17, 0x2EB40D81, 0xB7BD5C3B,
    0xC0BA6CAD, 0xEDB88320, 0x9ABFB3B6, 0x3B6E20C, 0x74B1D29A, 0xEAD54739, 0x9DD277AF, 0x4DB2615, 0x73DC1683,
    0xE3630B12, 0x94643B84, 0xD6D6A3E, 0x7A6A5AA8, 0xE40ECF0B, 0x9309FF9D, 0xA00AE27, 0x7D079EB1, 0xF00F9344,
    0x8708A3D2, 0x1E01F268, 0x6906C2FE, 0xF762575D, 0x806567CB, 0x196C3671, 0x6E6B06E7, 0xFED41B76, 0x89D32BE0,
    0x10DA7A5A, 0x67DD4ACC, 0xF9B9DF6F, 0x8EBEEFF9, 0x17B7BE43, 0x60B08ED5, 0xD6D6A3E8, 0xA1D1937E, 0x38D8C2C4,
    0x4FDFF252, 0xD1BB67F1, 0xA6BC5767, 0x3FB506DD, 0x48B2364B, 0xD80D2BDA, 0xAF0A1B4C, 0x36034AF6, 0x41047A60,
    0xDF60EFC3, 0xA867DF55, 0x316E8EEF, 0x4669BE79, 0xCB61B38C, 0xBC66831A, 0x256FD2A0, 0x5268E236, 0xCC0C7795,
    0xBB0B4703, 0x220216B9, 0x5505262F, 0xC5BA3BBE, 0xB2BD0B28, 0x2BB45A92, 0x5CB36A04, 0xC2D7FFA7, 0xB5D0CF31,
    0x2CD99E8B, 0x5BDEAE1D, 0x9B64C2B0, 0xEC63F226, 0x756AA39C, 0x26D930A, 0x9C0906A9, 0xEB0E363F, 0x72076785,
    0x5005713, 0x95BF4A82, 0xE2B87A14, 0x7BB12BAE, 0xCB61B38, 0x92D28E9B, 0xE5D5BE0D, 0x7CDCEFB7, 0xBDBDF21,
    0x86D3D2D4, 0xF1D4E242, 0x68DDB3F8, 0x1FDA836E, 0x81BE16CD, 0xF6B9265B, 0x6FB077E1, 0x18B74777, 0x88085AE6,
    0xFF0F6A70, 0x66063BCA, 0x11010B5C, 0x8F659EFF, 0xF862AE69, 0x616BFFD3, 0x166CCF45, 0xA00AE278, 0xD70DD2EE,
    0x4E048354, 0x3903B3C2, 0xA7672661, 0xD06016F7, 0x4969474D, 0x3E6E77DB, 0xAED16A4A, 0xD9D65ADC, 0x40DF0B66,
    0x37D83BF0, 0xA9BCAE53, 0xDEBB9EC5, 0x47B2CF7F, 0x30B5FFE9, 0xBDBDF21C, 0xCABAC28A, 0x53B39330, 0x24B4A3A6,
    0xBAD03605, 0xCDD70693, 0x54DE5729, 0x23D967BF, 0xB3667A2E, 0xC4614AB8, 0x5D681B02, 0x2A6F2B94, 0xB40BBE37,
    0xC30C8EA1, 0x5A05DF1B, 0x2D02EF8D,
};
#endif

u32 border[19] = {
    16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15,
};
u16 cplens[31] = {
    3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227,
    258, 0, 0,
};
u16 cplext[31] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0, 99, 99,
};
u16 cpdist[30] = {
    1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097,
    6145, 8193, 12289, 16385, 24577,
};
u16 cpdext[30] = {
    0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13,
};
u16 mask_bits[17] = {
    0, 1, 3, 7, 15, 31, 63, 127, 255, 511, 1023, 2047, 4095, 8191, 16383, 32767, 65535,
};
#ifdef VERSION_SAMPLER
u32 inflate_mem_used = 0;
u32 crc = 0xFFFFFFFF;
#else
u32 inflateMemAlloced = 0;
#endif
s32 lbits = 9;
s32 dbits = 6;

static u32 wp;
static u32 inptr;
static u8* inbuf;
static u8* slide;
#ifndef VERSION_SAMPLER
static s32* inflateMem;
#endif
static u32 bb;
static u32 bk;
static u32 hufts;
#ifdef VERSION_SAMPLER
static u8 inflate_mem[INFLATE_MEM_SIZE];

// Hands out pieces of one buffer; inflate_reset frees them all.
static void* inflate_malloc(u32 size) {
    void* mem = NULL;
    u32 used = inflate_mem_used;

    size += used;
    if (size <= INFLATE_MEM_SIZE) {
        mem = &inflate_mem[used];
        inflate_mem_used = size;
    }
    return mem;
}

static void inflate_reset(void) { inflate_mem_used = 0; }

/* Run a set of bytes through the crc shift register. If s is a NULL
   pointer, then initialize the crc shift register contents instead.
   Return the current crc in either case. */
static u32 updcrc(u8* s, u32 n) {
    u32 c;

    if (s == NULL) {
        c = 0xFFFFFFFF;
    } else {
        c = crc;
        if (n) {
            do {
                c = crc_32_tab[((s32)c ^ (*s++)) & 0xFF] ^ (c >> 8);
            } while (--n);
        }
    }
    crc = c;
    return c ^ 0xFFFFFFFF;
}
#else
// Hands out pieces of one buffer. When it is full it starts again at the beginning, over the oldest pieces,
// so it never returns NULL.
static void* inflate_malloc(u32 size) {
    u32 roundedSize;
    s32* mem;

    roundedSize = (size + 3) >> 2;
    if (inflateMemAlloced + roundedSize <= INFLATE_MEM_SIZE) {
        mem = &inflateMem[inflateMemAlloced];
        inflateMemAlloced += roundedSize;
    } else {
        inflateMemAlloced = 0;
        mem = inflate_malloc(size);
    }
    return mem;
}
#endif

static s32 huft_build(u32* b, u32 n, u32 s, u16* d, u16* e, huft** t, s32* m) {
    u32 a;           /* counter for codes of length k */
    u32 c[BMAX + 1]; /* bit length count table */
    s32 clear;       /* counter for clearing c[] */
    u32 f;           /* i repeats in table every f entries */
    s32 g;           /* maximum code length */
    s32 h;           /* table level */
    u32 i;           /* counter, current code */
    u32 j;           /* counter */
    s32 k;           /* number of bits in current code */
    s32 l;           /* bits per table (returned in m) */
    u32* p;          /* pointer into c[], b[], or v[] */
    huft* q;         /* points to current table */
    huft r;          /* table entry for structure assignment */
    huft* u[BMAX];   /* table stack */
    u32 v[N_MAX];    /* values in order of bit length */
    s32 w;           /* bits before this table == (l * h) */
    u32 x[BMAX + 1]; /* bit offsets, then code stack */
    u32* xp;         /* pointer into x */
    s32 y;           /* number of dummy codes added */
    u32 z;           /* number of entries in current table */

    /* Generate counts for each bit length */
    for (clear = BMAX; clear >= 0; clear--) {
        c[clear] = 0;
    }
    p = b;
    i = n;
    do {
        c[*p]++; /* assume all entries <= BMAX */
        p++;
    } while (--i);
    if (c[0] == n) { /* null input--all zero length codes */
        *t = NULL;
        *m = 0;
        return 0;
    }

    /* Find minimum and maximum length, bound *m by those */
    l = *m;
    for (j = 1; j <= BMAX; j++) {
        if (c[j] != 0) {
            break;
        }
    }
    k = j; /* minimum code length */
    if ((u32)l < j) {
        l = j;
    }
    for (i = BMAX; i != 0; i--) {
        if (c[i] != 0) {
            break;
        }
    }
    g = i; /* maximum code length */
    if ((u32)l > i) {
        l = i;
    }
    *m = l;

    /* Adjust last length count to fill out codes, if needed */
    for (y = 1 << j; j < i; j++, y <<= 1) {
        if ((y -= c[j]) < 0) {
            return 2; /* bad input: more codes than bits */
        }
    }
    if ((y -= c[i]) < 0) {
        return 2;
    }
    c[i] += y;

    /* Generate starting offsets into the value table for each length */
    x[1] = j = 0;
    p = c + 1;
    xp = x + 2;
    while (--i != 0) { /* note that i == g from above */
        *xp++ = (j += *p++);
    }

    /* Make a table of values in order of bit lengths */
    p = b;
    i = 0;
    do {
        if ((j = *p++) != 0) {
            v[x[j]++] = i;
        }
    } while (++i < n);

    /* Generate the Huffman codes and for each, make the table entries */
    x[0] = i = 0; /* first Huffman code is zero */
    p = v;        /* grab values in bit order */
    h = -1;       /* no tables yet--level -1 */
    w = -l;       /* bits decoded == (l * h) */
    u[0] = NULL;  /* just to keep compilers happy */
    q = NULL;     /* ditto */
    z = 0;        /* ditto */

    /* go through the bit lengths (k already is bits in shortest code) */
    for (; k <= g; k++) {
        a = c[k];
        while (a--) {
            /* here i is the Huffman code of length k bits for value *p */
            /* make tables up to required level */
            while (k > w + l) {
                h++;
                w += l; /* previous table always l bits */

                /* compute minimum size table less than or equal to l bits */
                z = (z = g - w) > (u32)l ? l : z;     /* upper limit on table size */
                if ((f = 1 << (j = k - w)) > a + 1) { /* try a k-w bit table */
                    /* too few codes for k-w bit table */
                    f -= a + 1; /* deduct codes from patterns left */
                    xp = c + k;
                    while (++j < z) { /* try smaller tables up to z bits */
                        if ((f <<= 1) <= *++xp) {
                            break; /* enough codes to use up j bits */
                        }
                        f -= *xp; /* else deduct codes from patterns */
                    }
                }
                z = 1 << j; /* table entries for j-bit table */

                /* allocate and link in new table */
                // FF7 uses own malloc replacement here.
                if ((q = (huft*)inflate_malloc((z + 1) * sizeof(huft))) == NULL) {
                    if (h != 0) {
                        huft_free(u[0]);
                    }
                    return 3; /* not enough memory */
                }
                hufts += z + 1; /* track memory usage */
                *t = q + 1;     /* link to list for huft_free() */
                *(t = &q->v.t) = NULL;
                u[h] = ++q; /* table starts after link */

                /* connect to last table, if there is one */
                if (h != 0) {
                    x[h] = i;           /* save pattern for backing up */
                    r.b = (u8)l;        /* bits to dump before this table */
                    r.e = (u8)(16 + j); /* bits in this table */
                    r.v.t = q;          /* pointer to this table */
                    j = i >> (w - l);   /* (get around Turbo C bug) */
                    u[h - 1][j] = r;    /* connect to last table */
                }
            }

            /* set up table entry in r */
            r.b = (u8)(k - w);
            if (p >= v + n) {
                r.e = 99; /* out of values--invalid code */
            } else if (*p < s) {
                r.e = (u8)(*p < 256 ? 16 : 15); /* 256 is end-of-block code */
                r.v.n = (u16)(*p);              /* simple code is just the value */
                p++;                            /* one compiler does not like *p++ */
            } else {
                r.e = (u8)e[*p - s]; /* non-simple--look up in lists */
                r.v.n = d[*p++ - s];
            }

            /* fill code-like entries with r */
            f = 1 << (k - w);
            for (j = i >> w; j < z; j += f) {
                q[j] = r;
            }

            /* backwards increment the k-bit code i */
            for (j = 1 << (k - 1); i & j; j >>= 1) {
                i ^= j;
            }
            i ^= j;

            /* backup over finished tables */
            while ((i & ((1 << w) - 1)) != x[h]) {
                h--; /* don't need to update q */
                w -= l;
            }
        }
    }

    /* Return true (1) if we were given an incomplete table */
    return y != 0 && g != 1;
}

// As FF7 stores hufts in a buffer of its own, there's nothing to free. We just
// iterate back through the linked list as is expected of the caller.
static s32 huft_free(huft* t) {
    while (t != NULL) {
        t = (--t)->v.t;
    }
    return 0;
}

static s32 inflate_codes(huft* tl, huft* td, s32 bl, s32 bd) {
    /* inflate (decompress) the codes in a deflated (compressed) block.
    Return an error code or zero if it all goes ok. */
    // FF7's version lacks code to flush the window: slide is the output itself.

    u32 e;      /* table entry flag/number of extra bits */
    u32 n, d;   /* length and index for copy */
    u32 w;      /* current window position */
    huft* t;    /* pointer to table entry */
    u32 ml, md; /* masks for bl and bd bits */
    u32 b;      /* bit buffer */
    u32 k;      /* number of bits in bit buffer */

    /* make local copies of globals */
    b = bb; /* initialize bit buffer */
    k = bk;
    w = wp; /* initialize window position */

    /* inflate the coded data */
    ml = mask_bits[bl]; /* precompute masks for speed */
    md = mask_bits[bd];

    for (;;) { /* do until end of block */
        NEEDBITS((u32)bl);
        if ((e = (t = tl + (b & ml))->e) > 16) {
            do {
                if (e == 99) {
                    return 1;
                }
                DUMPBITS(t->b);
                e -= 16;
                NEEDBITS(e);
            } while ((e = (t = t->v.t + (b & mask_bits[e]))->e) > 16);
        }
        DUMPBITS(t->b);
        if (e == 16) { /* then it's a literal */
            slide[w++] = (u8)t->v.n;
        } else { /* it's an EOB or a length */
            /* exit if end of block */
            if (e == 15) {
                break;
            }

            /* get length of block to copy */
            NEEDBITS(e);
            n = t->v.n + (b & mask_bits[e]);
            DUMPBITS(e);

            /* decode distance of block to copy */
            NEEDBITS((u32)bd);
            if ((e = (t = td + (b & md))->e) > 16) {
                do {
                    if (e == 99) {
                        return 1;
                    }
                    DUMPBITS(t->b);
                    e -= 16;
                    NEEDBITS(e);
                } while ((e = (t = t->v.t + (b & mask_bits[e]))->e) > 16);
            }
            DUMPBITS(t->b);
            NEEDBITS(e);
            d = w - t->v.n - (b & mask_bits[e]);
            DUMPBITS(e);

            /* do the copy */
            e = n;
            if (e != 0) {
                do {
                    slide[w++] = slide[d++];
                } while (--e);
            }
            n = 0;
        }
    }

    /* restore the globals from the locals */
    wp = w; /* restore global window pointer */
    bb = b; /* restore global bit buffer */
    bk = k;

    /* done */
    return 0;
}

static s32 inflate_stored() {
    /* "decompress" an inflated type 0 (stored) block. */
    u32 n; /* number of bytes in block */
    u32 w; /* current window position */
    u32 b; /* bit buffer */
    u32 k; /* number of bits in bit buffer */

    /* make local copies of globals */
    b = bb; /* initialize bit buffer */
    k = bk;
    w = wp; /* initialize window position */

    /* go to byte boundary */
    n = k & 7;
    DUMPBITS(n);

    /* get the length and its complement */
    NEEDBITS(16);
    n = (b & 0xFFFF);
    DUMPBITS(16);
    NEEDBITS(16);
    if (n != (u32)((~b) & 0xFFFF)) {
        return 1; /* error in compressed data */
    }
    DUMPBITS(16);

    /* read and output the compressed data */
    while (n--) {
        NEEDBITS(8);
        slide[w++] = (u8)b;
        DUMPBITS(8);
    }

    /* restore the globals from the locals */
    wp = w; /* restore global window pointer */
    bb = b; /* restore global bit buffer */
    bk = k;
    return 0;
}

static s32 inflate_fixed() {
    /* decompress an inflated type 1 (fixed Huffman codes) block.  We should
       either replace this with a custom decoder, or at least precompute the
       Huffman tables. */
    int i;           /* temporary variable */
    struct huft* tl; /* literal/length code table */
    struct huft* td; /* distance code table */
    int bl;          /* lookup bits for tl */
    int bd;          /* lookup bits for td */
    unsigned l[288]; /* length list for huft_build */

    /* set up literal table */
    for (i = 0; i < 144; i++) {
        l[i] = 8;
    }
    for (; i < 256; i++) {
        l[i] = 9;
    }
    for (; i < 280; i++) {
        l[i] = 7;
    }
    for (; i < 288; i++) { /* make a complete, but wrong code set */
        l[i] = 8;
    }
    bl = 7;
    if ((i = huft_build(l, 288, 257, cplens, cplext, &tl, &bl)) != 0) {
        return i;
    }

    /* set up distance table */
    for (i = 0; i < 30; i++) { /* make an incomplete code set */
        l[i] = 5;
    }
    bd = 5;
    if ((i = huft_build(l, 30, 0, cpdist, cpdext, &td, &bd)) > 1) {
        huft_free(tl);
        return i;
    }

    /* decompress until an end-of-block code */
    if (inflate_codes(tl, td, bl, bd) != 0) {
        return 1;
    }

    /* free the decoding tables, return */
    huft_free(tl);
    huft_free(td);
    return 0;
}

static s32 inflate_dynamic() {
    /* decompress an inflated type 2 (dynamic Huffman codes) block. */
    // The code for dealing with errors from huft_build() is different than the
    // implementation from gzip.
    s32 i; /* temporary variables */
    u32 j;
    u32 l;            /* last length */
    u32 m;            /* mask for bit lengths table */
    u32 n;            /* number of lengths to get */
    huft* tl;         /* literal/length code table */
    huft* td;         /* distance code table */
    s32 bl;           /* lookup bits for tl */
    s32 bd;           /* lookup bits for td */
    u32 nb;           /* number of bit length codes */
    u32 nl;           /* number of literal/length codes */
    u32 nd;           /* number of distance codes */
    u32 ll[286 + 30]; /* literal/length and distance code lengths */
    u32 b;            /* bit buffer */
    u32 k;            /* number of bits in bit buffer */

    /* make local bit buffer */
    b = bb;
    k = bk;

    /* read in table lengths */
    NEEDBITS(5);
    nl = 257 + (b & 0x1F); /* number of literal/length codes */
    DUMPBITS(5);
    NEEDBITS(5);
    nd = 1 + (b & 0x1F); /* number of distance codes */
    DUMPBITS(5);
    NEEDBITS(4);
    nb = 4 + (b & 0xF); /* number of bit length codes */
    DUMPBITS(4);

    if (nl > 286 || nd > 30) {
        return 1; /* bad lengths */
    }

    /* read in bit-length-code lengths */
    for (j = 0; j < nb; j++) {
        NEEDBITS(3);
        ll[border[j]] = b & 7;
        DUMPBITS(3);
    }
    for (; j < 19; j++) {
        ll[border[j]] = 0;
    }

    /* build decoding table for trees--single level, 7 bit lookup */
    bl = 7;
    if ((i = huft_build(ll, 19, 19, NULL, NULL, &tl, &bl)) != 0) {
        if (i == 1) {
            huft_free(tl);
        }
        return i; /* incomplete code set */
    }

    /* read in literal and distance code lengths */
    n = nl + nd;
    m = mask_bits[bl];
    i = l = 0;
    while ((u32)i < n) {
        NEEDBITS((u32)bl);
        j = (td = tl + (b & m))->b;
        DUMPBITS(j);
        j = td->v.n;
        if (j < 16) {         /* length of code in bits (0..15) */
            ll[i++] = l = j;  /* save last length in l */
        } else if (j == 16) { /* repeat last length 3 to 6 times */
            NEEDBITS(2);
            j = 3 + (b & 3);
            DUMPBITS(2);
            if ((u32)i + j > n) {
                return 1;
            }
            while (j--) {
                ll[i++] = l;
            }
        } else if (j == 17) { /* 3 to 10 zero length codes */
            NEEDBITS(3);
            j = 3 + (b & 7);
            DUMPBITS(3);
            if ((u32)i + j > n) {
                return 1;
            }
            while (j--) {
                ll[i++] = 0;
            }
            l = 0;
        } else { /* j == 18: 11 to 138 zero length codes */
            NEEDBITS(7);
            j = 11 + (b & 0x7F);
            DUMPBITS(7);
            if ((u32)i + j > n) {
                return 1;
            }
            while (j--) {
                ll[i++] = 0;
            }
            l = 0;
        }
    }

    /* free decoding table for trees */
    huft_free(tl);

    /* restore the global bit buffer */
    bb = b;
    bk = k;

    /* build the decoding tables for literal/length and distance codes */
    bl = lbits;
    if ((i = huft_build(ll, nl, 257, cplens, cplext, &tl, &bl)) != 0) {
        if (i == 1) { // incomplete literal tree
            return -1;
        }
        return i; /* incomplete code set */
    }
    bd = dbits;
    if ((i = huft_build(ll + nl, nd, 0, cpdist, cpdext, &td, &bd)) != 0) {
        if (i == 1) { // incomplete distance tree
            return -1;
        }
        huft_free(tl);
        return i; /* incomplete code set */
    }

    /* decompress until an end-of-block code */
    if (inflate_codes(tl, td, bl, bd) != 0) {
        return 1;
    }

    /* free the decoding tables, return */
    huft_free(tl);
    huft_free(td);
    return 0;
}

static s32 inflate_block(s32* e) {
    u32 t; /* block type */
    u32 b; /* bit buffer */
    u32 k; /* number of bits in bit buffer */

    /* make local bit buffer */
    b = bb;
    k = bk;

    /* read in last block bit */
    NEEDBITS(1);
    *e = (s32)b & 1;
    DUMPBITS(1);

    /* read in block type */
    NEEDBITS(2);
    t = b & 3;
    DUMPBITS(2);

    /* restore the global bit buffer */
    bb = b;
    bk = k;

    /* inflate that block type */
    if (t == 2) { // Dynamic Huffman compressed block.
        return inflate_dynamic();
    }
    if (t == 0) { // A stored block, no compression.
        return inflate_stored();
    }
    if (t == 1) { // Static huffman compressed block.
        return inflate_fixed();
    }

    /* bad block type */
    return 2;
}

static s32 inflate() {
    s32 e; /* last block flag */
    s32 r; /* result code */

    /* initialize window, bit buffer */
    wp = 0;
    bk = 0;
    bb = 0;

    /* decompress until the last block */
    do {
        hufts = 0;
#ifdef VERSION_SAMPLER
        inflate_reset();
#endif
        if ((r = inflate_block(&e)) != 0) {
            return r;
        }
    } while (e == 0);

#ifdef VERSION_SAMPLER
    // BUG: gzip gives back the whole bytes left in the bit buffer here. Without that Unzip can read
    // the CRC and the size too late.
    /* flush out slide */
    updcrc(slide, wp);
#else
    /* Undo too much lookahead. The next read will be byte aligned so we
     * can discard unused bits in the last meaningful byte.
     */
    while (bk >= 8) {
        bk -= 8;
        inptr--;
    }
#endif

    return 0;
}

s32 Unzip(u8* src, u8* dst) {
    u8 buf[8];
#ifndef VERSION_SAMPLER
    _Alignas(huft) s32 cache[INFLATE_MEM_SIZE];
#endif
    s32 badMagic1;
    s32 badMagic2;
    u8 compMethod;
    s32 res;
    s32 i;
    u32 crc1 = 0;
    u32 size = 0;

    inbuf = src;
    slide = dst;
    inptr = 0;
    wp = 0;
#ifndef VERSION_SAMPLER
    inflateMem = cache;
#endif

    badMagic1 = NEXTBYTE() != GZIP_MAGIC[0];
    badMagic2 = NEXTBYTE() != GZIP_MAGIC[1];
    if (badMagic1 | badMagic2) {
        return -1;
    }

    compMethod = NEXTBYTE();
    if (compMethod != DEFLATED) {
        return -1;
    }

    // Flags, check that none are set as they're not supported.
    if (NEXTBYTE() != 0) {
        return -1;
    }

    // Move position beyond 10 byte gzip header to start of compressed data.
    NEXTBYTE();
    NEXTBYTE();
    NEXTBYTE();
    NEXTBYTE();
    NEXTBYTE();
    NEXTBYTE();

#ifdef VERSION_SAMPLER
    updcrc(NULL, 0);
#endif
    res = inflate();
    if (res == 3) { // Out of memory.
        return -1;
    }
    if (res != 0) { // Invalid compressed data--format violated.
        return -1;
    }

    // Read CRC32 and size of uncompressed data. Only the size is checked, crc1 is not used.
    for (i = 0; i < 8; i++) {
        buf[i] = NEXTBYTE();
    }

    crc1 = buf[0] | (buf[1] << 8);
    crc1 |= (buf[2] | (buf[3] << 8)) << 16;
    size = buf[4];
    size |= buf[5] << 8;
    size |= (buf[6] | (buf[7] << 8)) << 16;
    if (size != wp) {
        return -1;
    }
    // Return size if unzip is successful. Negative if size is larger than 2^31 - 1.
    return size;
}
