// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <beman/any_view/any_view.hpp>

#include <gtest/gtest.h>

#include <algorithm>

using beman::any_view::any_view;
using enum beman::any_view::any_view_options;

template <class ValueT>
using proxy_any_view = any_view<ValueT, input, ValueT>;

constexpr auto sum(proxy_any_view<proxy_any_view<int>> views) {
    auto result = 0;

    for (auto view : views) {
        for (const auto value : view) {
            result += value;
        }
    }

    return result;
}

TEST(ConstexprTest, sum_vector_of_vector) {
#ifndef _MSC_VER
    // error C2131: expression did not evaluate to a constant
    static_assert(10 == sum(std::vector{std::vector{1, 2}, std::vector{3, 4}}));
#endif
    EXPECT_EQ(10, sum(std::vector{std::vector{1, 2}, std::vector{3, 4}}));
}

constexpr auto iota(int n) { return std::views::iota(1) | std::views::take(n); };

TEST(ConstexprTest, sum_transform_view_of_iota_view) {
    constexpr auto view = iota(5) | std::views::transform(iota);

#ifndef _MSC_VER
    // error C2131: expression did not evaluate to a constant
    static_assert(35 == sum(view));
#endif
    EXPECT_EQ(35, sum(view));
}

TEST(ConstexprTest, sum_vector_of_iota_view) {
#ifndef _MSC_VER
    // error C2131: expression did not evaluate to a constant
    static_assert(22 == sum(std::vector{iota(1), iota(3), iota(5)}));
#endif
    EXPECT_EQ(22, sum(std::vector{iota(1), iota(3), iota(5)}));
}

constexpr auto sort(any_view<int, random_access> view) {
    std::ranges::sort(view);
    return std::ranges::is_sorted(view);
}

TEST(ConstexprTest, sort_vector) {
#ifndef _MSC_VER
    // error C2131: expression did not evaluate to a constant
    static_assert(sort(std::vector{6, 8, 7, 5, 3, 0, 9}));
#endif
    EXPECT_TRUE(sort(std::vector{6, 8, 7, 5, 3, 0, 9}));
}

template <class T>
struct non_trivially_copyable {
    T value;

    non_trivially_copyable(const non_trivially_copyable&);
};

template <class T>
non_trivially_copyable<T>::non_trivially_copyable(const non_trivially_copyable&) = default;

constexpr auto set_front(any_view<int, forward> view, int value) {
    // lvalue reference uses cache object to fuse virtual dispatches
    static_assert(sizeof(std::ranges::iterator_t<any_view<int>>) ==
                  sizeof(std::ranges::iterator_t<proxy_any_view<non_trivially_copyable<int>>>) + sizeof(int*));

    auto& ref = view.front();
    // even with cache object, lifetime of reference is not tied to lifetime of iterator
    ref = value;

    return view.front() == value;
}

TEST(ConstexprTest, reference_lifetime) {
#ifndef _MSC_VER
    // error C2131: expression did not evaluate to a constant
    static_assert(set_front(std::vector{7}, 42));
#endif
    EXPECT_TRUE(set_front(std::vector{7}, 42));
}

constexpr auto is_empty(any_view<int, forward> view) { return view.empty(); }

TEST(ConstexprTest, default_construct) {
#ifndef _MSC_VER
    // error C2131: expression did not evaluate to a constant
    static_assert(is_empty({}));
#endif
    EXPECT_TRUE(is_empty({}));
}

TEST(ConstexprTest, moved_from) {
    const auto make_moved_from = [] {
        any_view<int, forward> view  = std::vector<int>{42};
        auto                   other = std::move(view);
        return view;
    };

#ifndef _MSC_VER
    // error C2131: expression did not evaluate to a constant
    static_assert(is_empty(make_moved_from()));
#endif
    EXPECT_TRUE(is_empty(make_moved_from()));
}

TEST(ConstexprTest, upcast) {
    static_assert(std::is_nothrow_constructible_v<any_view<int, forward>, any_view<int, contiguous | sized>>);
#ifndef _MSC_VER
    // error C2131: expression did not evaluate to a constant
    static_assert(set_front(any_view<int, contiguous | sized>{std::vector<int>{7}}, 42));
#endif
    EXPECT_TRUE(set_front(any_view<int, contiguous | sized>{std::vector<int>{7}}, 42));
}

TEST(ConstexprTest, add_const) {
    constexpr auto make_add_const = [] {
        any_view<const int, forward> view = any_view<int, forward>{std::vector<int>{7}};
        return view;
    };

    static_assert(std::is_nothrow_constructible_v<any_view<const int>, any_view<int>>);
#ifndef _MSC_VER
    // error C2131: expression did not evaluate to a constant
    static_assert(make_add_const().front() == 7);
#endif
    EXPECT_EQ(make_add_const().front(), 7);
}

TEST(ConstexprTest, copy_convert) {
    constexpr auto make_copy_convert = [] {
        any_view<int, forward | copyable, int> copyable_view  = std::views::iota(1, 5);
        any_view<int, forward, int>            move_only_view = copyable_view;
        return move_only_view;
    };

    static_assert(not std::is_nothrow_constructible_v<any_view<int, forward>, any_view<int, forward | copyable>&>);
#ifndef _MSC_VER
    // error C2131: expression did not evaluate to a constant
    static_assert(make_copy_convert().front() == 1);
#endif
    EXPECT_EQ(make_copy_convert().front(), 1);
}

struct non_assignable {
    const int value;
};

constexpr auto non_assignable_values =
    std::views::iota(1, 4) | std::views::transform([](int n) { return non_assignable{n}; });

TEST(ConstexprTest, const_member_it_assign_end) {
    constexpr auto it_assign_end = [](any_view<non_assignable, forward, non_assignable> view) {
        auto pos = view.begin();
        pos      = std::ranges::next(view.begin(), 3);
        return pos == view.end();
    };

#if !defined(_MSC_VER) && !(defined(__clang__) && defined(_GLIBCXX_RELEASE) && _GLIBCXX_RELEASE < 16)
    // MSVC: error C2131: expression did not evaluate to a constant
    // Clang with libstdc++ before 16: subobject '_M_value' is not initialized (GCC PR 124910)
    static_assert(it_assign_end(non_assignable_values));
#endif
    EXPECT_TRUE(it_assign_end(non_assignable_values));
}

TEST(ConstexprTest, const_member_it_assign_begin) {
    constexpr auto it_assign_begin = [](any_view<non_assignable, forward, non_assignable> view) {
        auto pos = std::ranges::next(view.begin(), 3);
        pos      = view.begin();
        return (*pos).value == (*view.begin()).value;
    };

#if !defined(_MSC_VER) && !(defined(__clang__) && defined(_GLIBCXX_RELEASE) && _GLIBCXX_RELEASE < 16)
    // MSVC: error C2131: expression did not evaluate to a constant
    // Clang with libstdc++ before 16: subobject '_M_value' is not initialized (GCC PR 124910)
    static_assert(it_assign_begin(non_assignable_values));
#endif
    EXPECT_TRUE(it_assign_begin(non_assignable_values));
}

TEST(ConstexprTest, const_member_it_assign_self) {
    constexpr auto it_assign_self = [](any_view<non_assignable, forward, non_assignable> view) {
        auto        pos    = view.begin();
        const auto  before = *pos;
        const auto& self   = pos;
        pos                = self;
        return (*pos).value == before.value;
    };

#ifndef _MSC_VER
    // error C2131: expression did not evaluate to a constant
    static_assert(it_assign_self(non_assignable_values));
#endif
    EXPECT_TRUE(it_assign_self(non_assignable_values));
}
