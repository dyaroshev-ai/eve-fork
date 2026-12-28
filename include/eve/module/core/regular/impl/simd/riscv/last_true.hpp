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
#include <eve/module/core/constant/iota.hpp>
#include <eve/module/core/regular/any.hpp>
#include <eve/module/core/regular/logical_and.hpp>

EVE_NAMESPACE::_
{
  template<callable_options O, scalar_value T, width_type N>
   std::optional<std::ptrdiff_t> last_true_(EVE_REQUIRES(rvv_), O const& opts, logical<wide<T, N>> v) noexcept
    requires rvv_abi<abi_t<T, N>>
  {
    using C = rbr::result::fetch_t<condition_key, O>;

    if constexpr (C::is_complete && !C::is_inverted) return std::nullopt;
    else
    {
      if constexpr (!C::is_complete) v = v && opts[condition_key].mask(as<wide<T, N>>{});
      if (!any(v)) return std::nullopt;

      using it     = make_integer_t<sizeof(T), unsigned>;
      const auto i = eve::iota(as<wide<it, N>>{});

      if      constexpr (sizeof(T) == 1) return __riscv_vmv_x(__riscv_vredmaxu(v, i, __riscv_vmv_s_x_u8m1(0, 1), N));
      else if constexpr (sizeof(T) == 2) return __riscv_vmv_x(__riscv_vredmaxu(v, i, __riscv_vmv_s_x_u16m1(0, 1), N));
      else if constexpr (sizeof(T) == 4) return __riscv_vmv_x(__riscv_vredmaxu(v, i, __riscv_vmv_s_x_u32m1(0, 1), N));
      else                               return __riscv_vmv_x(__riscv_vredmaxu(v, i, __riscv_vmv_s_x_u64m1(0, 1), N));
    }
  }

  template<callable_options O, scalar_value T, width_type N>
   std::optional<std::ptrdiff_t> last_true_(EVE_REQUIRES(rvv_), O const& opts, top_bits<logical<wide<T, N>>> v) noexcept
    requires rvv_abi<abi_t<T, N>>
  {
    return last_true[opts](to_logical(v));
  }
}
