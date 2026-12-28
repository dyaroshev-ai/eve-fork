//==================================================================================================
/*
  EVE - Expressive Vector Engine
  Copyright : EVE Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

#include <eve/concept/value.hpp>
#include <eve/detail/implementation.hpp>
#include <eve/module/core/regular/count_true.hpp>

EVE_NAMESPACE::_
{
  template<callable_options O, scalar_value T, width_type N>
   bool any_(EVE_REQUIRES(rvv_), O const& opts, logical<wide<T, N>> v) noexcept
    requires (rvv_abi<abi_t<T, N>> && !O::contains(splat))
  {
    return count_true[opts](v) != 0;
  }

  template<callable_options O, scalar_value T, width_type N>
   bool any_(EVE_REQUIRES(rvv_), O const& opts, top_bits<logical<wide<T, N>>> v) noexcept
    requires rvv_abi<abi_t<T, N>>
  {
    return any[opts](to_logical(v));
  }
}
