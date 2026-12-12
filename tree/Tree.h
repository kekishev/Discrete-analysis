#pragma once
#include <memory>
#include <utility>
#include <vector>
#include <optional>

template<typename K, typename V>
class Tree {
    protected:
        class Node : public std::enable_shared_from_this<Node> {
            private:
                explicit Node(K key, V value) : key(std::move(key)), value(std::move(value)) {}

                bool is_self_or_ancestor(std::shared_ptr<Node> node_to_check, Node* impossible_node);

            public:
                K key;
                const V value;
                std::weak_ptr<Node> parent;
                std::vector<std::shared_ptr<Node>> children;

                static std::shared_ptr<Node> create(K key, V value= {}, std::weak_ptr<Node> parent = {}, std::size_t parent_pos = 0, std::vector<std::shared_ptr<Node>> children = {});

                virtual void set_parent(std::weak_ptr<Node> parent);

                virtual bool set_children(std::vector<std::shared_ptr<Node>> children);

                virtual ~Node() noexcept = default;
        };

        std::shared_ptr<Node> root;

        void remove_child_from_children(std::vector<std::shared_ptr<Node>>& children_to_delete_from, std::shared_ptr<Node> child);

        /*
         * purely replaces
         */
        void replace_child(std::vector<std::shared_ptr<Node>>& children, std::shared_ptr<Node> child_to_replace, std::shared_ptr<Node> new_child);

        virtual std::optional<std::shared_ptr<Node>> find_node(K key) = 0;

    public:
        struct Pair final {
            K key;
            V value;

            explicit Pair(K key, V value) : key(key), value(value) {}
        };

        explicit Tree(const Pair& pair) {
            this->root = Node::create(pair.key, pair.value);
        }

        virtual bool insert(Pair& pair) = 0;

        virtual bool remove(K key) = 0;

        virtual std::optional<Pair> search(K key) = 0; 

        virtual ~Tree() noexcept = default;
};

#include "Tree.tpp"