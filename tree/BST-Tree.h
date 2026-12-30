#pragma once

#include "Tree.h"

template<typename K, typename V> 
class BSTTree : public Tree<K,V> {
    const int maximum_number_of_children_per_node;

    using Node = typename Tree<K, V>::Node;

    protected:
        virtual std::optional<std::shared_ptr<Node>> find_node(K key) override;
        
    public:
        using Pair = typename Tree<K, V>::Pair;
        
        BSTTree(Pair pair) : Tree<K, V>(pair), maximum_number_of_children_per_node(2) {
            this->root->children.resize(2);
        }

        virtual bool insert(Pair& pair) override;

        virtual bool remove(K key) override;

        virtual std::optional<Pair> search(K key) override;

        virtual std::shared_ptr<Node> find_min_node(std::shared_ptr<Node> sub_tree);
};

#include "BST-Tree.tpp"