// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include "values.hpp"

#include <string_view>

template <class ValueT>
auto values::get_values(const std::vector<ValueT>& source) -> values_t<ValueT> {
    return source;
}

template auto values::get_values(const std::vector<int>&) -> values_t<int>;
template auto values::get_values(const std::vector<double>&) -> values_t<double>;
template auto values::get_values(const std::vector<std::string_view>&) -> values_t<std::string_view>;

auto values::get_strings(const std::vector<std::string>& source) -> strings_t { return source; }
