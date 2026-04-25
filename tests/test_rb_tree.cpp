#include <gtest/gtest.h>

#include "my_rb_tree.hpp"

// ── RBTreeNode 构造 ────────────────────────────────

TEST(RBTreeNodeTest, ConstructRedNode) {
    RBTreeNode<int> node(42, Color::RED, nullptr, nullptr, nullptr);
    // 节点成功构造即通过（成员为 private，无法直接断言）
    SUCCEED();
}

TEST(RBTreeNodeTest, ConstructBlackNode) {
    RBTreeNode<int> node(0, Color::BLACK, nullptr, nullptr, nullptr);
    SUCCEED();
}

// ── MyRBTree 基础 ──────────────────────────────────

TEST(MyRBTreeTest, DefaultConstructorCreatesEmptyTree) {
    MyRBTree<int> tree;
    SUCCEED();
}

TEST(MyRBTreeTest, IsRedOnNullptrReturnsFalse) {
    MyRBTree<int> tree;
    EXPECT_FALSE(tree.IsRed(nullptr));
}

TEST(MyRBTreeTest, IsBlackOnNullptrReturnsTrue) {
    MyRBTree<int> tree;
    EXPECT_TRUE(tree.IsBlack(nullptr));
}

TEST(MyRBTreeTest, IsRedOnRedNode) {
    MyRBTree<int> tree;
    RBTreeNode<int> node(10, Color::RED, nullptr, nullptr, nullptr);
    EXPECT_TRUE(tree.IsRed(&node));
}

TEST(MyRBTreeTest, IsRedOnBlackNode) {
    MyRBTree<int> tree;
    RBTreeNode<int> node(10, Color::BLACK, nullptr, nullptr, nullptr);
    EXPECT_FALSE(tree.IsRed(&node));
}

TEST(MyRBTreeTest, IsBlackOnBlackNode) {
    MyRBTree<int> tree;
    RBTreeNode<int> node(10, Color::BLACK, nullptr, nullptr, nullptr);
    EXPECT_TRUE(tree.IsBlack(&node));
}

TEST(MyRBTreeTest, IsBlackOnRedNode) {
    MyRBTree<int> tree;
    RBTreeNode<int> node(10, Color::RED, nullptr, nullptr, nullptr);
    EXPECT_FALSE(tree.IsBlack(&node));
}
