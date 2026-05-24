#include "searchable_tree_bag.hpp"

searchable_tree_bag::~searchable_tree_bag() {}

searchable_tree_bag& searchable_tree_bag::operator=(const searchable_tree_bag& other) {
    if(this != &other) {
        tree_bag::operator=(other);
    }
    return *this;
}

bool searchable_tree_bag::has(int value) const {
    node* curr = this->tree;
    while(curr) {
        if(value == curr->value) return true;
        curr = (value < curr->value) ? curr->l : curr->r;
    }
    return false;
}
