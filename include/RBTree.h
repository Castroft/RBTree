//
// Created by 35850 on 4/14/2025.
//

#ifndef RBTREE_RBTREE_H
#define RBTREE_RBTREE_H
#include <iostream>
#include "RBNode.h"

template<typename T>
class RBTree
{
    typedef RBNode<T> node;
public:
    RBTree() = default;
    RBTree(const RBTree<T>& t);
    ~RBTree();
    bool insert(const T& key);
    bool remove(const T& key);
    node* find(const T& key);
    void inorder();
    bool isVaildRBTree();
    void printTree();
private:
    node* _root = nullptr;
protected:
    void delete_tree(node* n); //递归的删除树，不对红黑树做调整
    void left_rotate(node* n);
    void right_rotate(node* n);
    void insert_fixup(node* n);
    void delete_fixup(node* n);
    void transplant(node* u, node* v);
    node* find_minium(node* n);
    void inorder_helper(node *n);
    bool isVaild_helper(node* n, int &bh);
    void delete_node(node* n); // 删除这个节点，并将引用设置成为null
};


#endif //RBTREE_RBTREE_H
