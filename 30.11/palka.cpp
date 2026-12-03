#include <cstddef>
#include <cassert>

namespace nosov {

struct p_t {
    int x, y;
};

bool operator==(p_t lhs, p_t rhs) {
    return lhs.x == rhs.x && lhs.y == rhs.y;
}

bool operator!=(p_t lhs, p_t rhs) {
    return !(lhs == rhs);
}

struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
};

template<class T>
T* extend(const T* a, std::size_t sz, std::size_t d) {
    T* r = new T[sz + d];

    try {
        for (std::size_t i = 0; i < sz; ++i) {
            r[i] = a[i];
        }
    } catch (...) {
        delete[] r;
        throw;
    }

    return r;
}

void points(const IDraw& shp, p_t** pts, std::size_t& sz) {
    assert(pts != nullptr);

    const p_t first = shp.begin();
    p_t current = first;

    std::size_t capacity = 1;
    std::size_t count = 0;
    p_t* res = new p_t[capacity];

    try {
        while (current != first || count == 0) {
            if (count == capacity) {
                p_t* tmp = extend(res, count, capacity);
                delete[] res;
                res = tmp;
                capacity *= 2;
            }

            res[count++] = current;
            current = shp.next(current);
        }
    } catch (...) {
        delete[] res;
        throw;
    }

    *pts = res;
    sz = count;
}

struct Pt : IDraw {
    explicit Pt(p_t t) : a{t} {}

    p_t begin() const override {
        return a;
    }

    p_t next(p_t) const override {
        return a;
    }

private:
    p_t a;
};

struct Segment : IDraw {
    Segment(int x1, int x2, int y)
        : a{x1, y}, b{x2, y} {}

    p_t begin() const override {
        return a;
    }

    p_t next(p_t current) const override {
        if (current == b) {
            return a;
        }

        const int step = (a.x < b.x) ? 1 : -1;
        return p_t{current.x + step, current.y};
    }

private:
    p_t a, b;
};

}

int main() {
    using namespace nosov;

    p_t* dots = nullptr;
    std::size_t sz = 0;

    try {
        Pt point(p_t{1, 2});
        points(point, &dots, sz);

        assert(sz == 1);
        assert((dots[0] == p_t{1, 2}));

        delete[] dots;
        dots = nullptr;

        Segment segment(1, 4, 2);
        points(segment, &dots, sz);

        assert(sz == 4);
        for (std::size_t i = 0; i < sz; ++i) {
            assert((dots[i] == p_t{1 + static_cast<int>(i), 2}));
        }

        delete[] dots;
        dots = nullptr;

        Segment reverse(4, 1, 2);
        points(reverse, &dots, sz);

        assert(sz == 4);
        assert((dots[0] == p_t{4, 2}));
        assert((dots[3] == p_t{1, 2}));
    } catch (...) {
        delete[] dots;
        return 1;
    }

    delete[] dots;
}
