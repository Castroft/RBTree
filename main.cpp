#include <iostream>
#include "RBTree.h"

int main() {
    RBTree<int> tree;
    int a[12] = {1, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    for(int x : a){
        tree.insert(x);
    }
//    std::cout << "inorder_traversal - 1(insert):" << std::endl;
//    tree.inorder();
//
//    if(tree.isVaildRBTree())
//    {
//        std::cout << "1- insert is vaild RBTree" << std::endl;
//    }
    tree.printTree();

    std:: cout << std :: endl;
    int b[3] = {14, 9, 5};
    for(int x : b){
        tree.remove(x);
    }
    tree.printTree();
//    std::cout << "inorder_traversal -2 (delete):" << std::endl;
//    tree.inorder();
//
//    if(tree.isVaildRBTree())
//    {
//        std::cout << "2- delete is vaild RBTree" << std::endl;
//    }

    return 0;
}
