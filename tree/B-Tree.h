#pragma once

#include "Tree.h"

template<typename K, typename V>
class BTree final : public Tree<K, V> {
    const int minimum_number_of_children;
};