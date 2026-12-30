#pragma once

#include "Tree.h"

#include <unordered_set>
#include <algorithm>

template<typename K, typename V>
    bool Tree<K, V>::Node::is_self_or_ancestor(std::shared_ptr<Node> node_to_check, Node* impossible_node) {
    for (Node* node = node_to_check.get(); node; node = node->parent.lock().get()) {
        if (node == impossible_node) {
            return true; // add throw later
        }
    }

    return false;
}

template<typename K, typename V>
std::shared_ptr<typename Tree<K, V>::Node> Tree<K, V>::Node::create(K key, V value, std::weak_ptr<Node> parent, std::size_t parent_pos, std::vector<std::shared_ptr<Node>> children) {
    std::shared_ptr<Node> new_node(new Node(std::move(key), std::move(value)));
    std::shared_ptr<Node> owner = parent.lock();

    if (owner) {
        new_node->parent = parent;

        if (parent_pos >= owner->children.size()) {
            owner->children.resize(parent_pos + 1);
        }

        owner->children[parent_pos] = new_node;
    }

    if (!new_node->set_children(std::move(children))) {
        if (owner) {
            std::replace(owner->children.begin(), owner->children.end(), new_node, std::shared_ptr<Node>{});
        }

        return nullptr; // change on throw later
    }

    return new_node;
}  

template<typename K, typename V>
void Tree<K, V>::Node::set_parent(std::weak_ptr<Node> parent) {
    if (this->is_self_or_ancestor(parent.lock(), this)) {
        return;
    }

    std::shared_ptr<Node> node(this->shared_from_this());

    if (this->parent.lock()) {
        auto& siblings = this->parent.lock()->children;
        std::replace(siblings.begin(), siblings.end(), node, std::shared_ptr<Node>{});
    }

    this->parent = parent;

    if (this->parent.lock()) {
        this->parent.lock()->children.push_back(node); // fix
    }
}

template<typename K, typename V>
bool Tree<K, V>::Node::set_children(std::vector<std::shared_ptr<Node>> children) {
    std::unordered_set<std::shared_ptr<Node>> unique;

    for (auto& child : children) {
        if (!child) {
            continue;
        }

        if (!unique.insert(child).second) {
            return false;
        }

        if (this->is_self_or_ancestor(this->shared_from_this(), child.get())) {
            return false;
        }
    }

    // reset current parent
    for (const auto& child : this->children) {
        if (child) {
            child->parent.reset();
        }
    }

    // reset old parents and connect this
    for (const auto& child : children) {
        auto old_parent = child->parent.lock();
        if (old_parent) {
            auto& old_siblings = old_parent->children;
            std::replace(old_siblings.begin(), old_siblings.end(), child, std::shared_ptr<Node>{});
        }

        child->parent = this->weak_from_this();
    }

    this->children = std::move(children);

    return true;
}

template<typename K, typename V>
void Tree<K, V>::remove_child_from_children(std::vector<std::shared_ptr<Node>>& children_to_delete_from, std::shared_ptr<Node> child) {
    for (std::size_t i = 0; i < children_to_delete_from.size(); i++) {
        if (children_to_delete_from[i]->key == child->key) {
            children_to_delete_from[i] = nullptr;
            break;
        }
    }
}

template<typename K, typename V>
void Tree<K, V>::replace_child(std::vector<std::shared_ptr<Node>>& children, std::shared_ptr<Node> child_to_replace, std::shared_ptr<Node> new_child) {
    for (std::size_t i = 0; i < children.size(); i++) {
        if (children[i]->key == child_to_replace->key) {
            children[i] = new_child;
            return;
        }
    }
}