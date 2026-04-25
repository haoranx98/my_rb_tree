#include <benchmark/benchmark.h>

#include "my_rb_tree.hpp"

static void BM_IsRed_Nullptr(benchmark::State& state) {
    MyRBTree<int> tree;
    for (auto _ : state) {
        benchmark::DoNotOptimize(tree.IsRed(nullptr));
    }
}
BENCHMARK(BM_IsRed_Nullptr);

static void BM_IsBlack_Nullptr(benchmark::State& state) {
    MyRBTree<int> tree;
    for (auto _ : state) {
        benchmark::DoNotOptimize(tree.IsBlack(nullptr));
    }
}
BENCHMARK(BM_IsBlack_Nullptr);

static void BM_IsRed_Node(benchmark::State& state) {
    MyRBTree<int> tree;
    RBTreeNode<int> node(42, Color::RED, nullptr, nullptr, nullptr);
    for (auto _ : state) {
        benchmark::DoNotOptimize(tree.IsRed(&node));
    }
}
BENCHMARK(BM_IsRed_Node);

static void BM_IsBlack_Node(benchmark::State& state) {
    MyRBTree<int> tree;
    RBTreeNode<int> node(42, Color::BLACK, nullptr, nullptr, nullptr);
    for (auto _ : state) {
        benchmark::DoNotOptimize(tree.IsBlack(&node));
    }
}
BENCHMARK(BM_IsBlack_Node);

BENCHMARK_MAIN();
