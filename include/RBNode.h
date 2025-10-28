//
// Created by 35850 on 4/14/2025.
//

#ifndef RBTREE_RBNODE_H
#define RBTREE_RBNODE_H

#include <utility>

typedef enum{
    red = 0,
    black = 1,
    doubleBlack = 2
}Color;

//模板申明，T代表红黑树节点的类型
template<typename T>
struct RBNode{
    T _key;
    RBNode* _left;
    RBNode* _right;
    RBNode* _parent;
    Color _col;

    RBNode(const T& key)
        :_key(key)
        ,_left(nullptr)
        ,_right(nullptr)
        ,_parent(nullptr)
        ,_col(red)
    {
    }
};

#endif //RBTREE_RBNODE_H
