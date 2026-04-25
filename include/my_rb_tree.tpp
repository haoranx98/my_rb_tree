#include "my_rb_tree.hpp"
template <typename T>
void MyRBTree<T>::LeftRotate(RBTreeNode<T> *node) {
    RBTreeNode<T> *right = node->right_;
    node->right_ = right->left_;
    if (right->left_ != nullptr) {
        right->left_->parent_ = node;
    }

    right->parent_ = node->parent_;

    if (node->parent_ == nullptr) {
        root_ = right;
    } else {
        if (node == node->parent_->left_) {
            node->parent_->left_ = right;
        } else {
            node->parent_->right_ = right;
        }
    }

    right->left_ = node;
    node->parent_ = right;
}

template <typename T>
void MyRBTree<T>::RightRotate(RBTreeNode<T>* node) {
    RBTreeNode<T>* left = node->left_;
    node->left_ = left->right_;
    if (left->right_ != nullptr) {
        left->right_->parent_ = node;
    }
    
    left->parent_ = node->parent_;

    if(node->parent_ == nullptr){
        root_ = left;
    }else{
        if(node == node->parent_->left_){
            node->parent_->left_ = left;
        }else{
            node->parent_->right_ = left;
        }
    }

    left->right_ = node;
    node->parent_ = left;
}


template <typename T>
bool MyRBTree<T>::IsRed(RBTreeNode<T>* node) const {
    return node != nullptr && node->color_ == Color::RED;
}

template <typename T>
bool MyRBTree<T>::IsBlack(RBTreeNode<T> *node) const {
    return node == nullptr || node->color_ == Color::BLACK;
}

template <typename T>
RBTreeNode<T>* MyRBTree<T>::Find(T data) const {

    RBTreeNode<T>* node = root_;
    RBTreeNode<T>* result = nullptr;

    while (node != nullptr)
    {
        if(node->data_ == data){
            result = node;
        }else if(node->data_ > data){
            node = node->left_;
        }else{
            node = node->right_;
        }
    }
    
    return result;
}


template <typename T>
void MyRBTree<T>::Insert(T data) {
    RBTreeNode<T>* node = BSTInsert(data);

}


template <typename T>
void MyRBTree<T>::BSTInsert(T data) {
    
    RBTreeNode<T>* parent = nullptr;
    RBTreeNode<T>* current = root_;

    while (current != nullptr)
    {
        parent = current;
        if(current->data_ > data){
            current = current->left_;
        }else if(current->data_ < data){
            current = current->right_;
        }else{
            delete node;
            return;
        }
    }

    RBTreeNode<T>* node = new RBTreeNode<T>(data);
    node->parent_ = parent;

    if(parent == nullptr){
        root_ = node;
    }else if(parent->data_ > data){
        parent->left_ = node;
    }else{
        parent->right_ = node;
    }
    return node;
}

template <typename T>
void MyRBTree<T>::FixUpInsert(RBTreeNode<T>* node) {
    
}

