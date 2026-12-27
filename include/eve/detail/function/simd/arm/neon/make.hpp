//==================================================================================================
/*
  EVE - Expressive Vector Engine
  Copyright : EVE Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

#include <eve/as.hpp>
#include <eve/detail/abi.hpp>
#include <eve/detail/function/make.hpp>

EVE_NAMESPACE::_
{
  template<callable_options O, arithmetic_scalar_value T, width_type N, typename V>
  auto make_(EVE_REQUIRES(neon128_), O const&, as<logical<wide<T, N>>>, V v) noexcept
  requires(arm_abi<abi_t<T, N>> && N * sizeof(T) >= 8)
  {
    using u8_t = wide<std::uint8_t, N * sizeof(T)>;
    return bit_cast(make(as<u8_t> {}, logical<std::uint8_t>(v).mask()), as<logical<wide<T, N>>> {});
  }
}
