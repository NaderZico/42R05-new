#include "set.hpp"

set::~set() {}

void set::insert(int value) {
    if (!_bag.has(value)) {
        _bag.insert(value);
    }
}

void set::insert(int *arr, int size) {
    for (int i = 0; i < size; ++i) {
        this->insert(arr[i]);
    }
}

void set::print() const {
    _bag.print();
}

void set::clear() {
    _bag.clear();
}

bool set::has(int value) const {
    return _bag.has(value); 
}