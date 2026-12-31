#ifndef DSF_ZLIBCORELEAVES_H
#define DSF_ZLIBCORELEAVES_H

#include "common/dsf_base.h"

// =========================================================================
// ZLib 1.2.5 Data Structures (PC 1.04 verified offsets)
// =========================================================================

struct ZLibCode {
    uint8_t  op;   // +0x00
    uint8_t  bits; // +0x01
    uint16_t val;  // +0x02
};

DSF_LAYOUT_ASSERT(sizeof(ZLibCode) == 0x04, zlib_code_size);

struct ZLibInflateState {
    int32_t         mode;        // +0x0000
    int32_t         last;        // +0x0004
    int32_t         wrap;        // +0x0008
    int32_t         havedict;    // +0x000C
    int32_t         flags;       // +0x0010
    uint32_t        dmax;        // +0x0014
    uint32_t        check;       // +0x0018
    uint32_t        total;       // +0x001C
    void           *head;        // +0x0020
    uint32_t        wbits;       // +0x0024
    uint32_t        wsize;       // +0x0028
    uint32_t        whave;       // +0x002C
    uint32_t        wnext;       // +0x0030
    uint8_t        *window;      // +0x0034
    uint32_t        hold;        // +0x0038
    uint32_t        bits;        // +0x003C
    uint32_t        length;      // +0x0040
    uint32_t        offset;      // +0x0044
    uint32_t        extra;       // +0x0048
    const ZLibCode *lencode;     // +0x004C
    const ZLibCode *distcode;    // +0x0050
    uint32_t        lenbits;     // +0x0054
    uint32_t        distbits;    // +0x0058
    uint32_t        ncode;       // +0x005C
    uint32_t        nlen;        // +0x0060
    uint32_t        ndist;       // +0x0064
    uint32_t        have;        // +0x0068
    ZLibCode       *next;        // +0x006C
    uint16_t        lens[320];   // +0x0070..+0x02EF
    uint16_t        work[288];   // +0x02F0..+0x052F
    ZLibCode        codes[1444]; // +0x0530..+0x1BBF
    int32_t         sane;        // +0x1BC0
    int32_t         back;        // +0x1BC4
    uint32_t        was;         // +0x1BC8
};

DSF_LAYOUT_ASSERT(offsetof(ZLibInflateState, dmax) == 0x0014, zlib_inf_dmax);
DSF_LAYOUT_ASSERT(offsetof(ZLibInflateState, total) == 0x001C, zlib_inf_total);
DSF_LAYOUT_ASSERT(offsetof(ZLibInflateState, lencode) == 0x004C, zlib_inf_lencode);
DSF_LAYOUT_ASSERT(offsetof(ZLibInflateState, distcode) == 0x0050, zlib_inf_distcode);
DSF_LAYOUT_ASSERT(offsetof(ZLibInflateState, lenbits) == 0x0054, zlib_inf_lenbits);
DSF_LAYOUT_ASSERT(offsetof(ZLibInflateState, distbits) == 0x0058, zlib_inf_distbits);
DSF_LAYOUT_ASSERT(offsetof(ZLibInflateState, next) == 0x006C, zlib_inf_next);
DSF_LAYOUT_ASSERT(offsetof(ZLibInflateState, codes) == 0x0530, zlib_inf_codes);
DSF_LAYOUT_ASSERT(offsetof(ZLibInflateState, sane) == 0x1BC0, zlib_inf_sane);
DSF_LAYOUT_ASSERT(offsetof(ZLibInflateState, back) == 0x1BC4, zlib_inf_back);

struct ZLibStream {
    uint8_t          *next_in;   // +0x00
    uint32_t          avail_in;  // +0x04
    uint32_t          total_in;  // +0x08
    uint8_t          *next_out;  // +0x0C
    uint32_t          avail_out; // +0x10
    uint32_t          total_out; // +0x14
    const char       *msg;       // +0x18
    ZLibInflateState *state;     // +0x1C
    void             *zalloc;    // +0x20
    void             *zfree;     // +0x24
    void             *opaque;    // +0x28
    int32_t           data_type; // +0x2C
    uint32_t          adler;     // +0x30
    uint32_t          reserved;  // +0x34
};

DSF_LAYOUT_ASSERT(offsetof(ZLibStream, total_in) == 0x08, zlib_strm_total_in);
DSF_LAYOUT_ASSERT(offsetof(ZLibStream, total_out) == 0x14, zlib_strm_total_out);
DSF_LAYOUT_ASSERT(offsetof(ZLibStream, msg) == 0x18, zlib_strm_msg);
DSF_LAYOUT_ASSERT(offsetof(ZLibStream, state) == 0x1C, zlib_strm_state);
DSF_LAYOUT_ASSERT(offsetof(ZLibStream, adler) == 0x30, zlib_strm_adler);
DSF_LAYOUT_ASSERT(sizeof(ZLibStream) == 0x38, zlib_strm_size);

struct ZLibCtData {
    union {
        uint16_t freq;
        uint16_t code;
    } fc; // +0x00
    union {
        uint16_t dad;
        uint16_t len;
    } dl; // +0x02
};

DSF_LAYOUT_ASSERT(sizeof(ZLibCtData) == 0x04, zlib_ctdata_size);

struct ZLibStaticTreeDesc {
    const ZLibCtData *static_tree; // +0x00
    const int32_t    *extra_bits;  // +0x04
    int32_t           extra_base;  // +0x08
    int32_t           elems;       // +0x0C
    int32_t           max_length;  // +0x10
};

DSF_LAYOUT_ASSERT(offsetof(ZLibStaticTreeDesc, max_length) == 0x10, zlib_stree_maxlen);
DSF_LAYOUT_ASSERT(sizeof(ZLibStaticTreeDesc) == 0x14, zlib_stree_size);

struct ZLibTreeDesc {
    ZLibCtData               *dyn_tree;  // +0x00
    int32_t                   max_code;  // +0x04
    const ZLibStaticTreeDesc *stat_desc; // +0x08
};

DSF_LAYOUT_ASSERT(sizeof(ZLibTreeDesc) == 0x0C, zlib_tdesc_size);

struct ZLibDeflateState {
    ZLibStream   *strm;              // +0x0000
    int32_t       status;            // +0x0004
    uint8_t      *pending_buf;       // +0x0008
    uint32_t      pending_buf_size;  // +0x000C
    uint8_t      *pending_out;       // +0x0010
    uint32_t      pending;           // +0x0014
    int32_t       wrap;              // +0x0018
    void         *gzhead;            // +0x001C
    uint32_t      gzindex;           // +0x0020
    uint8_t       method;            // +0x0024
    uint8_t       pad_25[3];         // +0x0025
    int32_t       last_flush;        // +0x0028
    uint32_t      w_size;            // +0x002C
    uint32_t      w_bits;            // +0x0030
    uint32_t      w_mask;            // +0x0034
    uint8_t      *window;            // +0x0038
    uint32_t      window_size;       // +0x003C
    uint16_t     *prev;              // +0x0040
    uint16_t     *head;              // +0x0044
    uint32_t      ins_h;             // +0x0048
    uint32_t      hash_size;         // +0x004C
    uint32_t      hash_bits;         // +0x0050
    uint32_t      hash_mask;         // +0x0054
    uint32_t      hash_shift;        // +0x0058
    int32_t       block_start;       // +0x005C
    uint32_t      match_length;      // +0x0060
    uint32_t      prev_match;        // +0x0064
    int32_t       match_available;   // +0x0068
    uint32_t      strstart;          // +0x006C
    uint32_t      match_start;       // +0x0070
    uint32_t      lookahead;         // +0x0074
    uint32_t      prev_length;       // +0x0078
    uint32_t      max_chain_length;  // +0x007C
    uint32_t      max_lazy_match;    // +0x0080
    int32_t       level;             // +0x0084
    int32_t       strategy;          // +0x0088
    uint32_t      good_match;        // +0x008C
    int32_t       nice_match;        // +0x0090
    ZLibCtData    dyn_ltree[573];    // +0x0094..+0x0987
    ZLibCtData    dyn_dtree[61];     // +0x0988..+0x0A7B
    ZLibCtData    bl_tree[39];       // +0x0A7C..+0x0B17
    ZLibTreeDesc  l_desc;            // +0x0B18..+0x0B23
    ZLibTreeDesc  d_desc;            // +0x0B24..+0x0B2F
    ZLibTreeDesc  bl_desc;           // +0x0B30..+0x0B3B
    uint16_t      bl_count[16];      // +0x0B3C..+0x0B5B
    int32_t       heap[573];         // +0x0B5C..+0x144F
    int32_t       heap_len;          // +0x1450
    int32_t       heap_max;          // +0x1454
    uint8_t       depth[573];        // +0x1458..+0x1694
    uint8_t       pad_1695[3];       // +0x1695..+0x1697
    uint8_t      *l_buf;             // +0x1698
    uint32_t      lit_bufsize;       // +0x169C
    uint32_t      last_lit;          // +0x16A0
    uint16_t     *d_buf;             // +0x16A4
    uint32_t      opt_len;           // +0x16A8
    uint32_t      static_len;        // +0x16AC
    uint32_t      matches;           // +0x16B0
    int32_t       last_eob_len;      // +0x16B4
    uint16_t      bi_buf;            // +0x16B8
    uint16_t      pad_16BA;          // +0x16BA
    int32_t       bi_valid;          // +0x16BC
};

DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, pending_buf) == 0x0008, zlib_def_pending_buf);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, pending) == 0x0014, zlib_def_pending);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, w_size) == 0x002C, zlib_def_w_size);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, w_mask) == 0x0034, zlib_def_w_mask);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, window) == 0x0038, zlib_def_window);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, prev) == 0x0040, zlib_def_prev);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, strstart) == 0x006C, zlib_def_strstart);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, match_start) == 0x0070, zlib_def_match_start);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, lookahead) == 0x0074, zlib_def_lookahead);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, prev_length) == 0x0078, zlib_def_prev_length);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, max_chain_length) == 0x007C, zlib_def_max_chain);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, good_match) == 0x008C, zlib_def_good_match);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, nice_match) == 0x0090, zlib_def_nice_match);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, dyn_ltree) == 0x0094, zlib_def_dyn_ltree);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, dyn_dtree) == 0x0988, zlib_def_dyn_dtree);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, bl_tree) == 0x0A7C, zlib_def_bl_tree);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, bl_count) == 0x0B3C, zlib_def_bl_count);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, heap) == 0x0B5C, zlib_def_heap);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, heap_len) == 0x1450, zlib_def_heap_len);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, heap_max) == 0x1454, zlib_def_heap_max);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, depth) == 0x1458, zlib_def_depth);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, last_lit) == 0x16A0, zlib_def_last_lit);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, opt_len) == 0x16A8, zlib_def_opt_len);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, static_len) == 0x16AC, zlib_def_static_len);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, matches) == 0x16B0, zlib_def_matches);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, bi_buf) == 0x16B8, zlib_def_bi_buf);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateState, bi_valid) == 0x16BC, zlib_def_bi_valid);
DSF_LAYOUT_ASSERT(sizeof(ZLibDeflateState) == 0x16C0, zlib_def_size);

struct ZLibDeflateStream {
    uint8_t          *next_in;   // +0x00
    uint32_t          avail_in;  // +0x04
    uint32_t          total_in;  // +0x08
    uint8_t          *next_out;  // +0x0C
    uint32_t          avail_out; // +0x10
    uint32_t          total_out; // +0x14
    const char       *msg;       // +0x18
    ZLibDeflateState *state;     // +0x1C
    void             *zalloc;    // +0x20
    void             *zfree;     // +0x24
    void             *opaque;    // +0x28
    int32_t           data_type; // +0x2C
    uint32_t          adler;     // +0x30
    uint32_t          reserved;  // +0x34
};
DSF_LAYOUT_ASSERT(sizeof(ZLibDeflateStream) == sizeof(ZLibStream), zlib_deflate_stream_size);
DSF_LAYOUT_ASSERT(offsetof(ZLibDeflateStream, state) == 0x1C, zlib_deflate_stream_state);

void __cdecl ZLib_AnchorFlushPending(ZLibDeflateStream *strm);

// 0x008FE0E0: exported zlib inflateReset (__cdecl)
int32_t __cdecl ZLib_InflateReset(ZLibStream *strm);

#endif // DSF_ZLIBCORELEAVES_H
