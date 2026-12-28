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
#include <eve/module/core/regular/any.hpp>
#include <eve/module/core/regular/logical_not.hpp>

EVE_NAMESPACE::_
{
  template<callable_options O, scalar_value T, width_type N>
   bool all_(EVE_REQUIRES(rvv_), O const& opts, logical<wide<T, N>> v) noexcept
    requires (rvv_abi<abi_t<T, N>> && !O::contains(splat))
  {
    return !any[opts](!v);
  }

  template<callable_options O, scalar_value T, width_type N>
   bool all_(EVE_REQUIRES(rvv_), O const& opts, top_bits<logical<wide<T, N>>> v) noexcept
    requires rvv_abi<abi_t<T, N>>
  {
    return all[opts](to_logical(v));
  }
}
