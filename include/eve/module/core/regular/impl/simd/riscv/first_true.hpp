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

EVE_NAMESPACE::_
{
  template<callable_options O, scalar_value T, width_type N>
   std::optional<std::ptrdiff_t> first_true_(EVE_REQUIRES(rvv_), O const& opts, logical<wide<T, N>> v) noexcept
    requires rvv_abi<abi_t<T, N>>
  {
    using C = rbr::result::fetch_t<condition_key, O>;

    if constexpr (C::is_complete && !C::is_inverted) return std::nullopt;
    else
    {
      std::ptrdiff_t res;
      if constexpr (C::is_complete) res = __riscv_vfirst(v, N);
      else                          res = __riscv_vfirst(opts[condition_key].mask(as<wide<T, N>>{}), v, N);

      if (res < 0) return std::nullopt;
      return res;
    }
  }

  template<callable_options O, scalar_value T, width_type N>
   std::optional<std::ptrdiff_t> first_true_(EVE_REQUIRES(rvv_), O const& opts, top_bits<logical<wide<T, N>>> v) noexcept
    requires rvv_abi<abi_t<T, N>>
  {
    return first_true[opts](to_logical(v));
  }
}
