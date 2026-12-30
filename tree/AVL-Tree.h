/* 
 * Tree is called AVL-Tree if height of any left node doesn't differ more from a height of a right node more than +-1
 */

#pragma once

#include "BST-Tree.h"

template<typename K, typename V>
class AVLTree : public BSTTree<K, V> {
    protected:
        using Node = typename Tree<K, V>::Node;

        class NodeHeighted : public Node {
            public:
                int h;

                static std::shared_ptr<NodeHeighted> create(
                    K key,
                    V value= {}, 
                    std::weak_ptr<NodeHeighted> parent = {}, 
                    std::size_t parent_pos = 0,
                    std::vector<std::shared_ptr<NodeHeighted>> children = {}
                );

            protected:
                NodeHeighted(K key, V value, int height) : Node(key, value), h(height) {}

                static void add_to_height_of_all_parents(std::shared_ptr<NodeHeighted> node);

                static NodeHeighted& return_when_height_difference_breaks(NodeHeighted& node);
        };

    public:
        using Pair = typename Tree<K, V>::Pair;

        AVLTree(Pair pair) : BSTTree<K, V>(pair) {
            // every node of an AVL tree, including the root, must be NodeHeighted
            this->root = NodeHeighted::create(pair.key, pair.value);
            this->root->children.resize(2);
        }

        int count_h();

        virtual bool insert(Pair& pair) override;

        virtual bool remove(K key) override;

        void balance();
};

#include "AVL-Tree.tpp"
