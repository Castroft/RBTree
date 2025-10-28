//
// Created by 35850 on 4/14/2025.
//
#include "RBTree.h"
#include <queue>

template<typename T>
RBTree<T>::RBTree(const RBTree<T>& t) {
    //实现深拷贝
    if(t._root)
    {
        _root = t._root;
    }
}


template<typename T>
RBTree<T>::~RBTree(){
    // 递归删除节点释放内存
    delete_tree(_root);
}

template<typename T>
void RBTree<T>::delete_tree(RBTree::node *n) {
    if(n == nullptr)
        return;
    delete_tree(n->_left);
    delete_tree(n->_right);
    delete n;
}

// 左旋：将父节点P向左下进行旋转，将父节点的right节点变成原来的父节点的位置
template<typename T>
void RBTree<T>::left_rotate(RBTree::node *n) {
    node* y = n->_right;
    n->_right = y->_left;
    if(y->_left != nullptr){
        y->_left->_parent = n;
    }

    y->_parent = n->_parent;
    if(n->_parent == nullptr){
        _root = y;
    }else if(n->_parent->_left == n){
        n->_parent->_left = y;
    }else{
        n->_parent->_right = y;
    }

    y->_left = n;
    n->_parent = y;
}

// 右旋： 将父节点P向右下旋转，将P的left节点变成原来的父节点的位置
template<typename T>
void RBTree<T>::right_rotate(RBTree::node *n) {
    node* x = n->_left;
    n->_left = x->_right;
    if(n->_left != nullptr){
        n->_left->_parent = n;
    }

    x->_parent = n->_parent;
    if(n->_parent == nullptr){
        _root = x;
    }else if(n->_parent->_left == n){
        n->_parent->_left = x;
    }else{
        n->_parent->_right = x;
    }
    x ->_right = n;
    n->_parent = x;
}

// 插入节点修复
template<typename T>
void RBTree<T>::insert_fixup(RBTree::node *n) {
    while(n->_parent && n->_parent->_col == Color::red){
        node* p = n->_parent;
        node* gp = p->_parent;
        node* s = nullptr;
        if(gp->_left == p){
            // n的父节点p在n的爷爷节点gp的左边
             s = gp->_right;
            if(s && s->_col == Color::red) {
                // 兄弟节点s存在且为红色
                s->_col = Color::black;
                p->_col = Color::black;
                gp->_col = Color::red;
                n = gp;
            }
            else {
                // 兄弟节点不存在或者说是黑色的NIL
                if(p->_left == n){
//                    对应这种情况
//                        gp
//                      p
//                   n
                    right_rotate(gp);
                    gp->_col = Color ::red;
                    p->_col = Color ::black;
                }
                else
                {
//                    对应这种情况
//                          gp
//                      p
//                         n
                    left_rotate(p);
                    right_rotate(gp);
                    gp->_col = Color ::red;
                    n->_col = Color ::black;
                }
            }
        }
        else{
            // n的父节点p在n的爷爷节点gp的右边
            s= gp->_left;
            if(s && s->_col == Color::red) {
                // 兄弟节点s存在且为红色
                s->_col = Color::black;
                p->_col = Color::black;
                gp->_col = Color::red;
                n = gp;
            }
            else {
                // 兄弟节点不存在或者说是黑色的NIL
                if(p->_right == n){
//                    对应这种情况
//                        gp
//                           p
//                              n
                    left_rotate(gp);
                    gp->_col = Color ::red;
                    p->_col = Color ::black;
                }
                else
                {
//                    对应这种情况
//                          gp
//                              p
//                            n
                    right_rotate(p);
                    left_rotate(gp);
                    gp->_col = Color ::red;
                    n->_col = Color ::black;
                }
            }

        }
    }
    _root->_col = Color ::black;
}

template<typename T>
typename RBTree<T>::node* RBTree<T>::find(const T &key) {
    node* n = _root;
    node* p = nullptr;
    while(n != nullptr)
    {
        if(n->_key == key)
        {
            return n;
        }else
        {
            p = n;
            if(key > n->_key) n = n->_right;
            else n = n->_left;
        }
    }
    return nullptr;
}

//插入节点
template<typename T>
bool RBTree<T>::insert(const T &key) {
    node* n = _root;
    node* p = nullptr;
    while(n != nullptr)
    {
        if(n->_key == key)
        {
            return true;
        }else
        {
            p = n;
            if(key > n->_key) n = n->_right;
            else n = n->_left;
        }
    }
    n = new node(key);
    if(p != nullptr){
        if (p->_key > n->_key) {
            p->_left = n;
            n->_parent = p;
        } else {
            p->_right = n;
            n->_parent = p;
        }
    }
    else{
        _root = n;
    }
    insert_fixup(n);
    return true;
}

template<typename T>
typename RBTree<T>::node* RBTree<T>::find_minium(RBTree::node *n) {
    // 前置条件是n不是空节点
    while(n->_left != nullptr)
    {
        n = n->_left;
    }
    return n;
}

// 替换节点，使用v节点将u节点替换掉，u节点不存在了
template<typename T>
void RBTree<T>::transplant(RBTree::node *u, RBTree::node *v) {
    if(u->_parent == nullptr){
        _root = v;
    }else if(u == u->_parent->_left) {
        u->_parent->_left = v;
    }else {
        u->_parent->_right = v;
    }
    if(v != nullptr)
    {
        v->_parent = u->_parent;
    }
}


// 删除这个节点，将引用设置成为null
template<typename T>
void RBTree<T>::delete_node(RBTree::node *n) {
    if(n == nullptr)
        return;
    node* p = n->_parent;
    if(p == nullptr) {
        _root = nullptr;
    }else {
        if(p->_left == n) {
            p->_left = nullptr;
        }else {
            p->_right = nullptr;
        }
    }
    delete(n);
}

//删除节点之后的调整红黑树
 template<typename T>
 void RBTree<T>::delete_fixup(RBTree::node *n) {
     if(n == nullptr) return;
     node* d = n;
     while(n != _root && n->_col == Color::doubleBlack) {
         node* p = n->_parent;
         node* s = nullptr;
         if(p->_left == n) {
             // 父节点P的左子树是要删除的节点n，P的右子树的是S
             s = p->_right;
             if(s != nullptr && s->_col == Color::red) {
                 s->_col = Color ::black;
                 p->_col = Color ::red;
                 left_rotate(p);
             }else {
                 // s 为黑色节点
                 node* r = nullptr;
                 if(s->_right != nullptr) {
                     r = s->_right;
                     // 这种形式是RR
                     r->_col = s->_col;
                     s->_col = p->_col;
                     p->_col = Color ::black;
                     left_rotate(p);
                     n->_col = Color ::black;
                     delete_node(d);
                     return;
                 }else if(s->_left != nullptr) {
                     // 这种形式是RL
                     r = s->_left;
                     r->_col = p->_col;
                     p->_col = Color ::black;
                     right_rotate(s);
                     left_rotate(p);
                     n->_col = Color ::black;
                     delete_node(d);
                     return;
                 }else {
                    // 这种形式下S没有子节点
                     s->_col = Color ::red;
                     if(p->_col == Color:: red){
                         p->_col = Color ::black;
                         n->_col = Color ::black;
                         delete_node(d);
                         return;
                     }else{
                         p->_col = Color ::doubleBlack;
                         n = p;
                     }
                 }
             }


         }else {
             // 父节点 P 的右子树是要删除的节点n，P的左子树是s
             s = p->_left;
             if(s!= nullptr && s->_col == Color::red) {
                 // 如果S存在且S为红色节点，那么父节点一定是黑色节点
                 s->_col = Color ::black;
                 p->_col = Color ::red;
                 right_rotate(p);
             }else {
              // 兄弟节点S是黑色节点，父节点的颜色不确定
              node* r = nullptr;
              if(s->_left != nullptr) {
                  // 这种是LL的模型
                  r = s->_left;
                  r->_col = s->_col;
                  s->_col = p->_col;
                  p->_col = Color ::black;
                  right_rotate(p);
                  n->_col = Color ::black;
                  delete_node(d);
                  return;
              }else if(s->_right != nullptr){
                  // 这种是LR模型
                  r = s->_right;
                  r->_col = p->_col;
                  p->_col = Color ::black;
                  left_rotate(s);
                  right_rotate(p);
                  n->_col = Color ::black;
                  delete_node(d);
                  return;
              }else {
                  // 这种是S没有子节点
                  s->_col = Color ::red;
                  if(p->_col == Color:: red){
                      p->_col = Color ::black;
                      n->_col = Color ::black;
                      delete_node(d);
                      return;
                  }else{
                      p->_col = Color ::doubleBlack;
                      n = p;
                  }
              }
             }
         }
     }
    if(_root != d) {
        _root->_col = Color ::black;
    }
    delete_node(d);

 }

 //找到key值对应的节点并进行删除
template<typename T>
bool RBTree<T>::remove(const T &key) {
    node *d = find(key);
    if(d == nullptr){
        return true;
    }
    node* x = nullptr;  //    x 代表要调整的节点
    node* y = d;        //    y 代表要被删除的节点
    Color yCol = y->_col;
    if(d->_left != nullptr && d->_right != nullptr) {
        // 左右子树都不为空，进行调整
        y = find_minium(d->_right);
        d->_key = y->_key;
        d = y;
        yCol = y->_col;
    }


    if(d->_left == nullptr && d->_right == nullptr) {
        // 左右子树都为空
        if(yCol == Color::red){
            // d节点没有子节点，且是红节点，直接删除
            delete_node(d);
            return true;
        } else
        {
            // d节点没有孩子，且是黑节点
            d->_col = Color ::doubleBlack;
            delete_fixup(d);
            return true;
        }
    }
    else if(d ->_left == nullptr && d->_right != nullptr) {
        // 被删除节点的左子树为空
        x = d->_right;
        transplant(d, d->_right);
        x->_col = Color ::black;
        delete(d);
        return true;
    }else {
        // 被删除节点的右子树为空
        x = d->_left;
        transplant(d, d->_left);
        x->_col = Color ::black;
        delete(d);
        return true;
    }
}

template<typename T>
void RBTree<T>::inorder(){
    inorder_helper(_root);
}


template<typename T>
void RBTree<T>::inorder_helper(RBTree::node *n) {
    if(n == nullptr)
        return;

    inorder_helper(n->_left);
    std::cout << n->_key << ":" << n->_col << std::endl;
    inorder_helper(n->_right);
}

template<typename T>
bool RBTree<T>::isVaildRBTree() {
    if(_root == nullptr)
        return true;

    if(_root->_col == Color::red) {
        return false;
    }
    int bh;
    return isVaild_helper(_root, bh);
}

template<typename T>
bool RBTree<T>::isVaild_helper(RBTree::node *n, int &bh) {
    if(n == nullptr)
    {
        // 代表是黑色的NIL节点
        bh = 1;
        return true;
    }

    int left_bh, right_bh;
    if(!isVaild_helper(n->_left, left_bh) || !isVaild_helper(n->_right, right_bh)) {
        return false;
    }
    if(left_bh != right_bh) {
        return false;
    }
    bh = left_bh;
    if(n->_col == Color::black) {
        bh = left_bh + 1;
    }else {
        if((n->_left != nullptr && n->_left->_col == Color::red) || ( n->_right != nullptr && n->_right->_col == Color::red)) {
            return false;
        }
    }

    return true;
}

template<typename T>
void RBTree<T>::printTree() {
    if(_root == nullptr)
        return;

    std::queue<node *> q;
    q.push(_root);

    while(!q.empty()) {
        int t = q.size();
        for(int i = 0 ; i < t; i ++) {
            node* n = q.front();
            q.pop();
            std::cout << n->_key << "(";
            if(n->_col == Color ::red) {
                std::cout << "R)|";
            } else{
                std::cout << "B)|";
            }
            if(n->_left) q.push(n->_left);
            if(n->_right) q.push(n->_right);
        }
        std:: cout << std::endl;
    }

}


template class RBTree<int>;