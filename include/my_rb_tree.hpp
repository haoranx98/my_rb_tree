#pragma once

/**
 * @brief 节点颜色枚举
 */
enum class Color { RED, BLACK };

template <typename T>
class MyRBTree;

/**
 * @brief 红黑树节点
 * @tparam T 存储的数据类型
 */
template <typename T>
class RBTreeNode {
    friend class MyRBTree<T>;

private:
    T data_;
    Color color_;
    RBTreeNode *left_;
    RBTreeNode *right_;
    RBTreeNode *parent_;

public:
    /**
     * @brief 构造节点
     * @param data   数据
     * @param color  颜色
     * @param left   左子节点
     * @param right  右子节点
     * @param parent 父节点
     */
    RBTreeNode(T data, Color color, RBTreeNode *left, RBTreeNode *right, RBTreeNode *parent)
        : data_(data), color_(color), left_(left), right_(right), parent_(parent) {}
};

/**
 * @brief 红黑树
 * @tparam T 存储的数据类型
 */
template <typename T>
class MyRBTree {
private:
    RBTreeNode<T> *root_;

    /**
     * @brief 左旋
     * @param node 旋转支点
     */
    void LeftRotate(RBTreeNode<T> *node);

    /**
     * @brief 右旋
     * @param node 旋转支点
     */
     void RightRotate(RBTreeNode<T> *node);

public:
    MyRBTree() : root_(nullptr) {}

    /**
     * @brief 判断节点是否为红色
     * @return nullptr 视为黑色，返回 false
     */
    bool IsRed(RBTreeNode<T> *node) const;

    /**
     * @brief 判断节点是否为黑色
     * @return nullptr 视为黑色，返回 true
     */
    bool IsBlack(RBTreeNode<T> *node) const;

    /**
     * @brief 查找节点
     * @param data 查找的数据
     * @return 节点指针
     * @note 节点指针可能为 nullptr
     */
    RBTreeNode<T> *Find(T data) const;


     /**
     * @brief 插入节点
     * @param data 插入的数据
     */
     void Insert(T data);

    /**
     * @brief 二叉搜索树插入节点
     * @param data 插入的数据
     */
    void BSTInsert(T data);

    /**
     * @brief 修复节点
     * @param node 节点指针
     */

     void FixUpInsert(RBTreeNode<T> *node);


};

#include "my_rb_tree.tpp"
