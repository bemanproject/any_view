// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include "detail/tracing_iterator.hpp"

#include <beman/any_view/any_view.hpp>

#include <gtest/gtest.h>

#include <algorithm>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <vector>

using beman::any_view::any_view;
using enum beman::any_view::any_view_options;

template <class RefT>
using any_random_access_view = any_view<RefT, random_access, RefT>;

TEST(IteratorTest, input_map_entries) {
    using entry = std::map<int, int>::value_type;

    auto entries = std::views::iota(1, 4) | std::views::transform([](int n) { return entry{n, n * n}; });
    auto squares = std::map<int, int>{};

    std::ranges::copy(any_view<entry, input, entry>{entries}, std::inserter(squares, squares.end()));
    EXPECT_EQ(squares, (std::map<int, int>{{1, 1}, {2, 4}, {3, 9}}));
}

TEST(IteratorTest, bidirectional_set_keys) {
    auto keys = std::set{1, 4, 9};
    auto view = any_view<const int, bidirectional, const int>{keys};

    auto it = std::ranges::max_element(view);
    EXPECT_EQ(*it, 9);
    --it;
    EXPECT_EQ(*it, 4);
    it = view.begin();
    EXPECT_EQ(*it, 1);
}

TEST(IteratorTest, random_access_const_member) {
    struct non_assignable {
        const int value;
    };

    auto base = std::views::iota(1, 4) | std::views::transform([](int n) { return non_assignable{n}; });
    auto view = any_random_access_view<non_assignable>{base};

    auto it = view.begin();
    it += 2;
    EXPECT_EQ((*it).value, 3);
    it = view.begin();
    EXPECT_EQ(it[1].value, 2);
}

TEST(IteratorTest, random_access_operators) {
    auto transformed = std::views::iota(0) | std::views::transform([](int n) { return "val_" + std::to_string(n); });
    auto view        = any_random_access_view<std::string>{transformed};

    auto it1 = view.begin();
    auto it2 = view.begin();
    it2 += 5;

    EXPECT_EQ(*it1, "val_0");
    EXPECT_EQ(*it2, "val_5");

    ++it1;
    EXPECT_EQ(*it1, "val_1");

    it1 += 3;
    EXPECT_EQ(*it1, "val_4");

    EXPECT_EQ(it2 - it1, 1);
    EXPECT_TRUE(it1 < it2);

    --it2;
    EXPECT_EQ(*it2, "val_4");
    EXPECT_TRUE(it1 == it2);
}

TEST(IteratorTest, random_access_optimization) {
    auto transformed = std::views::iota(0) | std::views::transform([](int n) { return "val_" + std::to_string(n); });
    auto offset      = std::ptrdiff_t{};
    auto begin       = tracing_iterator{transformed.begin(), &offset};
    auto end         = transformed.end();
    auto subrange    = std::ranges::subrange{begin, end};
    auto view        = any_random_access_view<std::string>{subrange};
    auto it          = std::ranges::begin(view);

    // incrementing optimized random access iterator does not increment underlying iterator
    ++it;
    EXPECT_EQ(offset, 0);

    // dereferencing it advances underlying iterator
    EXPECT_EQ(*it, "val_1");
    EXPECT_EQ(offset, 1);

    // advancing optimized random access iterator does not advance underlying iterator
    offset = 0;
    it += 2;
    EXPECT_EQ(offset, 0);

    // dereferencing it advances the underlying iterator by the total offset from begin
    EXPECT_EQ(*it, "val_3");
    EXPECT_EQ(offset, 3);
}

TEST(IteratorTest, random_access_end) {
    auto words = std::vector<std::string>{"a", "b"};
    auto view  = any_random_access_view<std::string>{words};
    auto it    = view.begin();

    EXPECT_FALSE(it == view.end());
    ++it;
    EXPECT_FALSE(it == view.end());
    ++it;
    EXPECT_TRUE(it == view.end());
    EXPECT_TRUE(view.begin() + 2 == view.end());

    auto empty      = std::vector<std::string>{};
    auto empty_view = any_random_access_view<std::string>{empty};
    EXPECT_TRUE(empty_view.begin() == empty_view.end());
}

TEST(IteratorTest, random_access_loop_ends) {
    auto transformed =
        std::views::iota(0, 3) | std::views::transform([](int n) { return "val_" + std::to_string(n); });
    auto view = any_random_access_view<std::string>{transformed};
    EXPECT_EQ(std::ranges::next(view.begin(), 10, view.end()) - view.begin(), 3);
}

TEST(IteratorTest, end_without_equality) {
    struct point {
        int x;
        int y;
    };

    auto base = std::views::iota(0, 2) | std::views::transform([](int n) { return point{n, n}; });
    auto view = any_view<point, forward, point>{base};

    EXPECT_FALSE(view.begin() == view.end());
    EXPECT_TRUE(std::ranges::next(view.begin(), 2) == view.end());
    EXPECT_EQ(std::ranges::distance(view), 2);
}
