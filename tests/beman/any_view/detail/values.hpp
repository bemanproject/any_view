// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

#include <beman/any_view/any_view.hpp>

#include <string>
#include <vector>

namespace values {

template <class ValueT>
using values_t = beman::any_view::any_view<ValueT, beman::any_view::any_view_options::input, ValueT>;

template <class ValueT>
values_t<ValueT> get_values(const std::vector<ValueT>&);

using strings_t = beman::any_view::any_view<const std::string>;

strings_t get_strings(const std::vector<std::string>&);

} // namespace values
