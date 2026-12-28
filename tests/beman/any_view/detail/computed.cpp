// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include "computed.hpp"

#include <ranges>

template <class ValueT>
auto computed::get_values(const std::vector<ValueT>& source) -> values_t<ValueT> {
    return source | std::views::transform([](ValueT value) { return value; });
}

template auto computed::get_values(const std::vector<int>&) -> values_t<int>;
template auto computed::get_values(const std::vector<double>&) -> values_t<double>;

auto computed::get_iota(int size) -> values_t<int> { return std::views::iota(0, size); }
