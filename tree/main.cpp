#include <iostream>
#include "BST-Tree.h"


int main() {
    std::cout << "epsilon" << std::endl;

    BSTTree<int, std::string> tree(BSTTree<int, std::string>::Pair(10, "epsilon"));

    return 0;
}