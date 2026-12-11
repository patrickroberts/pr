#pragma once

#include <concepts>
#include <iterator>

namespace pr {

template <class Derived>
class iterator_interface {
  friend Derived;

  iterator_interface() = default;

public:
  // allows derived class to default equality
  [[nodiscard]]
  auto operator==(const iterator_interface &) const -> bool = default;

  template <std::same_as<Derived> Self = Derived>
  constexpr auto operator++(this Self &self) noexcept -> Self & {
    self += static_cast<std::iter_difference_t<Self>>(1);
    return self;
  }

  template <std::same_as<Derived> Self = Derived>
  [[nodiscard]]
  constexpr auto operator++(this Self &self, int) noexcept -> Self {
    const auto other = self;
    ++self;
    return other;
  }

  template <std::same_as<Derived> Self = Derived>
  constexpr auto operator--(this Self &self) noexcept -> Self & {
    self += static_cast<std::iter_difference_t<Self>>(-1);
    return self;
  }

  template <std::same_as<Derived> Self = Derived>
  [[nodiscard]]
  constexpr auto operator--(this Self &self, int) noexcept -> Self {
    const auto other = self;
    --self;
    return other;
  }

  // allows derived class to default three-way comparison
  [[nodiscard]]
  auto operator<=>(const iterator_interface &) const = default;

  template <std::same_as<Derived> Self = Derived>
  [[nodiscard]]
  constexpr auto operator+(this const Self &self,
                           std::iter_difference_t<Self> n) noexcept -> Self {
    auto other = self;
    other += n;
    return other;
  }

  template <std::same_as<Derived> Self = Derived>
  [[nodiscard]]
  friend constexpr auto operator+(std::iter_difference_t<Self> n,
                                  const Self &self) noexcept -> Self {
    return self + n;
  }

  template <std::same_as<Derived> Self = Derived>
  constexpr auto operator-=(this Self &self,
                            std::iter_difference_t<Self> n) noexcept -> Self & {
    self += -n;
    return self;
  }

  template <std::same_as<Derived> Self = Derived>
  [[nodiscard]]
  constexpr auto operator-(this const Self &self,
                           std::iter_difference_t<Self> n) noexcept -> Self {
    auto other = self;
    other -= n;
    return other;
  }

  template <std::same_as<Derived> Self = Derived>
  [[nodiscard]]
  constexpr auto operator[](this const Self &self,
                            std::iter_difference_t<Self> n) noexcept
      -> std::iter_reference_t<Self> {
    return *(self + n);
  }
};

} // namespace pr
