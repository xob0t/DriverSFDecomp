#ifndef DSF_GRID_CELL_PAIR_H
#define DSF_GRID_CELL_PAIR_H

#include "common/dsf_base.h"
#include <stddef.h>
#include <iterator>

struct GridCellPair {
    int32_t x;
    int32_t y;

    GridCellPair &operator=(const GridCellPair &rhs) {
        x = rhs.x;
        y = rhs.y;
        return *this;
    }
};

struct GridCellPairIter {
    typedef std::random_access_iterator_tag iterator_category;
    typedef GridCellPair value_type;
    typedef ptrdiff_t difference_type;
    typedef GridCellPair *pointer;
    typedef GridCellPair &reference;

    GridCellPair *m_ptr;

    GridCellPair &operator*() const { return *m_ptr; }
    GridCellPair *operator->() const { return m_ptr; }
    GridCellPair &operator[](ptrdiff_t n) const { return m_ptr[n]; }

    GridCellPairIter &operator++() { ++m_ptr; return *this; }
    GridCellPairIter &operator--() { --m_ptr; return *this; }
    GridCellPairIter &operator+=(ptrdiff_t n) { m_ptr += n; return *this; }
    GridCellPairIter operator+(ptrdiff_t n) const {
        GridCellPairIter tmp = *this;
        return (tmp += n);
    }
    GridCellPairIter &operator-=(ptrdiff_t n) { m_ptr -= n; return *this; }
    GridCellPairIter operator-(ptrdiff_t n) const {
        GridCellPairIter tmp = *this;
        return (tmp -= n);
    }
    ptrdiff_t operator-(const GridCellPairIter &rhs) const {
        return m_ptr - rhs.m_ptr;
    }

    bool operator==(const GridCellPairIter &rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const GridCellPairIter &rhs) const { return m_ptr != rhs.m_ptr; }
    bool operator<(const GridCellPairIter &rhs) const { return m_ptr < rhs.m_ptr; }
};

struct GridCellDistSqPred {
    int32_t cx;
    int32_t cy;

    int32_t DistSq(const GridCellPair &p) const {
        int32_t dx = p.x - cx;
        int32_t dy = p.y - cy;
        return dy * dy + dx * dx;
    }

    bool operator()(const GridCellPair &a, const GridCellPair &b) const {
        return DistSq(a) < DistSq(b);
    }
};

DSF_LAYOUT_ASSERT(sizeof(GridCellPair) == 8, grid_cell_pair_size);
DSF_LAYOUT_ASSERT(offsetof(GridCellPair, y) == 4, grid_cell_pair_y);
DSF_LAYOUT_ASSERT(sizeof(GridCellPairIter) == 4, grid_cell_iter_size);
DSF_LAYOUT_ASSERT(sizeof(GridCellDistSqPred) == 8, grid_cell_distance_size);
#endif
