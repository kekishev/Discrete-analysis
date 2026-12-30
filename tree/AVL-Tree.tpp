#pragma once

#include "AVL-Tree.h"
#include <cstddef>
#include <memory>

template<typename K, typename V>
std::shared_ptr<typename AVLTree<K, V>::NodeHeighted> AVLTree<K, V>::NodeHeighted::create(
    K key,
    V value,
    std::weak_ptr<NodeHeighted> parent,
    std::size_t parent_pos,
    std::vector<std::shared_ptr<NodeHeighted>> children
) {
    std::shared_ptr<NodeHeighted> owner = parent.lock();
    int height = owner == nullptr ? 1 : owner->h + 1; // TODO: clear later
    std::shared_ptr<NodeHeighted> new_node(new NodeHeighted(std::move(key), std::move(value), height));

    if (owner) {
        new_node->parent = parent;

        if (parent_pos >= owner->children.size()) {
            owner->children.resize(parent_pos + 1);
        }

        owner->children[parent_pos] = new_node;
    }

    if (!new_node->set_children({children.begin(), children.end()})) {
        if (owner) {
            std::replace(owner->children.begin(), owner->children.end(), std::shared_ptr<Node>(new_node), std::shared_ptr<Node>{});
        }

        return nullptr; // change on throw later
    }

    return new_node;
}

// TODO: make separate method for max_height_between_children;
template<typename K, typename V>
void AVLTree<K, V>::NodeHeighted::add_to_height_of_all_parents(std::shared_ptr<NodeHeighted> node) {
    int max_height_between_children = 0;
    if (node->childen[0]) {
        if (node->children[1]) {
            max_height_between_children = node->children[0]->h >= node->children[1]->h ? node->children[0]->h : node->children[1]->h;
        } else {
            max_height_between_children = node->children[0]->h;
        }
    } else {
        if (node->children[1]) {
            max_height_between_children = node->children[1]->h;
        } else {
            max_height_between_children = -1;
        }
    }

    node->h = max_height_between_children + 1;
    std::shared_ptr<NodeHeighted> ch = node->parent.lock();

    while (ch) {
        if (ch->childen[0]) {
            if (ch->children[1]) {
                max_height_between_children = ch->children[0]->h >= ch->children[1]->h ? ch->children[0]->h : ch->children[1]->h;
            } else {
                max_height_between_children = ch->children[0]->h;
            }
        } else {
            if (ch->children[1]) {
                max_height_between_children = ch->children[1]->h;
            } else {
                max_height_between_children = -1;
            }
        }

        ch->h = max_height_between_children + 1;
        ch = ch->parent.lock();
    }
}

template<typename K, typename V>
AVLTree<K, V>::NodeHeighted& AVLTree<K, V>::NodeHeighted::return_when_height_difference_breaks(NodeHeighted& node) {
    int height_difference = 0;

    if (node.children[0] && node.children[1]) {
        height_difference = node.children[1]->h - node.children[0]->h;
    } else if (node.children[0]) {
        height_difference = node.children[0]->h;
    } else if (node.children[1]) {
        height_difference = node.children[1]->h;
    } else {
        height_difference = 0;
    }

    if (height_difference > 1 || height_difference < -1) {
        return node;
    }

    auto p = node.parent.lock();
    while (p) {
        if (p->children[0] && p->children[1]) {
            height_difference = p->children[1]->h - p->children[0]->h;
        } else if (p->children[0]) {
            height_difference = p->children[0]->h;
        } else if (p->children[1]) {
            height_difference = p->children[1]->h;
        } else {
            height_difference = 0;
        }

        if (height_difference > 1 || height_difference < -1) {
            return *p.get();
        }

        p = p->parent.lock();
    }

    return NULL;
}

template<typename K, typename V>
bool AVLTree<K, V>::insert(Pair& pair) {
    auto current = this->root;
    int side = 0;
    std::shared_ptr<NodeHeighted> parent; 

    while (current) {
        parent = current;

        if (pair.key >= current->key) {
            side = 1;
        } else {
            side = 0;
        }

        current = current->children[side];
    }

    std::shared_ptr<NodeHeighted> new_node = NodeHeighted::create(pair.key, pair.value, std::static_pointer_cast<NodeHeighted>(parent), side);
    new_node->children.resize(2);

    new_node->h = 0;
    parent->children[side] = new_node;

    NodeHeighted::add_to_height_of_all_parents(parent);
    NodeHeighted& node_to_rebalance = NodeHeighted::return_when_height_difference_breaks(*parent.get());

    if (!node_to_rebalance) {
        return true;
    }

    int difference = 0;
    if (node_to_rebalance.children[0] && node_to_rebalance.children[1]) {
        difference = node_to_rebalance.children[1]->h - node_to_rebalance.children[0]->h;
    } else if (node_to_rebalance[1]) {
        difference = node_to_rebalance[1]->h;
    } else {
        difference = -node_to_rebalance[0]->h;
    }

    if (difference == 2) {
        auto B = node_to_rebalance->children[1];

        auto X = B->children[0];
        auto delta = B->children[1];
        
        int d = delta->h - X->h;
        if (d == 1) {
            B->children[0] = node_to_rebalance;
            B->parent = node_to_rebalance->parent;
            if (!B->parent.lock()) {
                this->root = B;
            }

            node_to_rebalance->parent(B);
            node_to_rebalance[1] = X;
            X->parent(node_to_rebalance);
        } else {
            auto beta = X->children[0];
            auto gamma = X->children[1];

            X->children[0] = node_to_rebalance;
            X->parent = node_to_rebalance->parent;
            if (!node_to_rebalance->parent.lock()) {
                this->root = X;
            }            

            X->children[1] = B;

            node_to_rebalance->children[1] = beta;
            B->children[0] = gamma;
        }
    } else {
        auto B = node_to_rebalance->children[0];

        auto X = B->children[1];
        auto delta = B->children[0];

        if (!node_to_rebalance->parent.lock()) {
                this->root = B;
        }

        int d = X->h - delta->h;

        if (d == -1) {
            B->children[1] = node_to_rebalance;
            node_to_rebalance[0] = X;
        } else {
            auto beta = X->children[1];
            auto gamma = X->children[0];

            X->children[1] = node_to_rebalance;
            X->children[0] = B;

            if (!node_to_rebalance->parent.lock()) {
                this->root = X;
            }

            node_to_rebalance->children[0] = beta;
            B->children[1] = gamma;
        }
    }

    return true;
}

