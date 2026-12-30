#pragma once

#include "BST-Tree.h"

#include <memory>

template<typename K, typename V>
bool BSTTree<K, V>::insert(Pair& pair) {
    auto current = this->root;
    int side = 0;
    std::shared_ptr<Node> parent; 

    while (current) {
        parent = current;

        if (pair.key >= current->key) {
            side = 1;
        } else {
            side = 0;
        }

        current = current->children[side];
    }

    std::shared_ptr<Node> new_node = Node::create(pair.key, pair.value, parent, side);
    new_node->children.resize(2);

    return true;
}

template<typename K, typename V>
bool BSTTree<K, V>::remove(K key) {
    std::optional<std::shared_ptr<Node>> found_node = find_node(key);

    auto& node_to_remove = found_node.value();
    if (!node_to_remove) {
        return false;
    }

    auto& children = node_to_remove->children;
    if (!children[0]) {
        if (!children[1]) {
            this->remove_child_from_children(node_to_remove->parent.lock()->children, node_to_remove);
            return true;
        }

        std::shared_ptr<Node> sub_tree = node_to_remove->children[1];

        auto parent = node_to_remove->parent.lock();
        if (!parent) {
            this->root = sub_tree;
            return true;
        }

        this->replace_child(parent->children, node_to_remove, sub_tree);
        sub_tree->parent = std::weak_ptr(parent);

        return true;
    } else {
        if (!children[1]) {
            std::shared_ptr<Node> sub_tree = node_to_remove->children[0];

            auto parent = node_to_remove->parent.lock();
            if (!parent) {
                this->root = sub_tree;
                return true;
            }

            this->replace_child(parent->children, node_to_remove, sub_tree);
            sub_tree->parent = std::weak_ptr(parent);

            return true;
        } else {
            std::shared_ptr<Node> sub_tree = node_to_remove->children[1];
            std::shared_ptr<Node> min_child = find_min_node(sub_tree);

            min_child->parent.lock()->children[0] = nullptr;

            auto parent = node_to_remove->parent;
            this->replace_child(parent.lock()->children, node_to_remove, min_child);

            if (min_child != sub_tree) {
                sub_tree->parent = parent;
            } else {
                min_child->parent = parent;
            }

            return true;
        }
    }

    return false;
}

template<typename K, typename V>
std::optional<typename BSTTree<K,V>::Pair> BSTTree<K,V>::search(K key) {
    std::optional<std::shared_ptr<Node>> node = find_node(key);
    return std::make_optional(Pair(node.value()->key, node.value()->value));
}

template<typename K, typename V>
std::optional<std::shared_ptr<typename BSTTree<K,V>::Node>> BSTTree<K, V>::find_node(K key) {
    std::shared_ptr<Node> current = this->root;
    while (current) {
        if (current->key == key) {
            return std::make_optional(std::move(current)); 
        }

        int side;

        if (key > current->key) {
            side = 1;
        } else {
            side = 0;
        }

        current = current->children[side];
    }

    return std::nullopt;
}

template<typename K, typename V>
std::shared_ptr<typename BSTTree<K, V>::Node> BSTTree<K, V>::find_min_node(std::shared_ptr<typename BSTTree<K, V>::Node> sub_tree) {
    using Node = typename BSTTree<K, V>::Node;

    std::shared_ptr<Node> current = sub_tree;
    std::shared_ptr<Node> min_child = current;

    for (std::shared_ptr<Node> next_min_child = current; next_min_child; current = current->children[0]) {
        min_child = current;
    }

    return min_child;
}
