#pragma once

#include <pr/iterator_interface.hpp>

#include <cstddef>
#include <format>
#include <iterator>
#include <ranges>

namespace pr {

template <class Char>
class basic_argument_view
    : public std::ranges::view_interface<basic_argument_view<Char>> {
  using iterator = const Char *;
  class sentinel;

  iterator iter;

public:
  constexpr explicit basic_argument_view(iterator iter) noexcept : iter(iter) {}

  [[nodiscard]] constexpr auto begin() const noexcept { return iter; }
  [[nodiscard]] constexpr auto end() const noexcept { return sentinel{}; }
};

template <class Char>
class basic_argument_view<Char>::sentinel {
public:
  [[nodiscard]] constexpr auto operator==(iterator iter) const noexcept
      -> bool {
    return *iter == Char(U'\0');
  }
};

template <class Char>
class basic_arguments_view
    : public std::ranges::view_interface<basic_arguments_view<Char>> {
  class iterator;

  int argc;
  iterator argv;

public:
  constexpr explicit basic_arguments_view(int argc,
                                          const Char *const *argv) noexcept
      : argc(argc), argv(argv) {}

  [[nodiscard]] constexpr auto begin() const noexcept { return argv; }
  [[nodiscard]] constexpr auto end() const noexcept { return argv + argc; }
};

template <class Char>
class basic_arguments_view<Char>::iterator
    : public iterator_interface<iterator> {
  const Char *const *iter{};

public:
  using difference_type = std::ptrdiff_t;
  using value_type = basic_argument_view<Char>;

  iterator() = default;
  constexpr explicit iterator(const Char *const *iter) noexcept : iter(iter) {}

  [[nodiscard]] constexpr auto operator*() const noexcept {
    return value_type{*iter};
  }

  [[nodiscard]] auto operator==(const iterator &) const -> bool = default;

  [[nodiscard]] auto operator<=>(const iterator &) const = default;

  using iterator_interface<iterator>::operator-;

  [[nodiscard]] constexpr auto operator-(const iterator &other) const noexcept
      -> difference_type {
    return std::ranges::distance(iter, other.iter);
  }

  constexpr auto operator+=(difference_type n) noexcept -> iterator & {
    std::ranges::advance(iter, n);
    return *this;
  }
};

using argument_view = basic_argument_view<char>;
using arguments_view = basic_arguments_view<char>;

using wargument_view = basic_argument_view<wchar_t>;
using warguments_view = basic_arguments_view<wchar_t>;

} // namespace pr

// NOLINTNEXTLINE(bugprone-std-namespace-modification)
template <class Char>
inline constexpr auto std::format_kind<pr::basic_argument_view<Char>> =
    std::range_format::string;

template <class Char>
inline constexpr bool
    std::ranges::enable_borrowed_range<pr::basic_argument_view<Char>> = true;

template <class Char>
inline constexpr bool
    std::ranges::enable_borrowed_range<pr::basic_arguments_view<Char>> = true;
