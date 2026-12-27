// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

#include <beman/any_view/any_view.hpp>

#include <vector>

namespace computed {

template <class ValueT>
using values_t = beman::any_view::any_view<ValueT, beman::any_view::any_view_options::input, ValueT>;

template <class ValueT>
values_t<ValueT> get_values(const std::vector<ValueT>&);

values_t<int> get_iota(int);

} // namespace computed
