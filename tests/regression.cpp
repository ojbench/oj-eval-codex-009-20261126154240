#include "vector.hpp"
#include <cassert>
#include <vector>

struct Tracked {
    static int alive, copies;
    int value;
    explicit Tracked(int x) : value(x) { ++alive; }
    Tracked(const Tracked &x) : value(x.value) {
        if (copies == 0) throw 1;
        if (copies > 0) --copies;
        ++alive;
    }
    Tracked &operator=(const Tracked &x) { value = x.value; return *this; }
    ~Tracked() { --alive; }
};
int Tracked::alive = 0;
int Tracked::copies = -1;

int main() {
    sjtu::vector<int> actual, other;
    std::vector<int> expected;
    unsigned state = 12345;
    for (int step = 0; step < 20000; ++step) {
        state = state * 1664525u + 1013904223u;
        size_t pos = expected.empty() ? 0 : state % expected.size();
        switch (state % 5) {
        case 0:
            actual.insert(pos, step); expected.insert(expected.begin() + pos, step); break;
        case 1:
            if (!expected.empty()) { actual.erase(pos); expected.erase(expected.begin() + pos); }
            break;
        case 2:
            if (!expected.empty()) {
                int saved = expected[pos];
                actual.insert(actual.begin(), actual[pos]); expected.insert(expected.begin(), saved);
            }
            break;
        case 3:
            if (!expected.empty()) { actual.pop_back(); expected.pop_back(); }
            break;
        default: actual.push_back(step); expected.push_back(step);
        }
        assert(actual.size() == expected.size());
        for (size_t i = 0; i < expected.size(); ++i) assert(actual[i] == expected[i]);
    }
    sjtu::vector<int>::const_iterator ci = actual.begin();
    assert(ci == actual.begin() && actual.begin() == ci);
    assert(actual.cend() - ci == int(actual.size()));
    try { actual.erase(other.begin()); assert(false); } catch (const sjtu::invalid_iterator &) {}
    try { (void)(actual.begin() - other.begin()); assert(false); } catch (const sjtu::invalid_iterator &) {}
    try { (void)actual[actual.size()]; assert(false); } catch (const sjtu::index_out_of_bound &) {}
    try { other.pop_back(); assert(false); } catch (const sjtu::container_is_empty &) {}
    {
        sjtu::vector<Tracked> v;
        for (int i = 0; i < 8; ++i) v.push_back(Tracked(i));
        Tracked::copies = 3;
        try { v.push_back(v[0]); assert(false); } catch (int) {}
        assert(v.size() == 8 && Tracked::alive == 8);
        try { sjtu::vector<Tracked> copy(v); assert(false); } catch (int) {}
        assert(Tracked::alive == 8);
        Tracked::copies = -1;
        v.push_back(v[0]);
        assert(v.back().value == 0);
        v.insert(0, v[5]);
        assert(v.front().value == 5);
        sjtu::vector<Tracked> copy(v);
        copy[0].value = 42;
        assert(v[0].value == 5);
        copy = copy;
        copy.clear();
        v.clear();
        assert(Tracked::alive == 0);
    }
    assert(Tracked::alive == 0);
}
