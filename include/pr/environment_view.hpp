#pragma once

#include <pr/iterator_interface.hpp>

#include <algorithm>
#include <cstddef>
#include <format>
#include <iterator>
#include <ranges>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

namespace pr {

template <class Char>
class basic_sized_sentinel {
  using iterator = const Char *;

  iterator *cache{};
  Char bound{};

public:
  basic_sized_sentinel() = default;
  constexpr basic_sized_sentinel(iterator &cache, Char bound) noexcept
      : cache(&cache), bound(bound) {}

  [[nodiscard]]
  constexpr auto operator==(iterator other) const noexcept -> bool {
    if (*other != bound) {
      return false;
    }

    if (*cache == nullptr) {
      *cache = std::ranges::next(other);
    }

    return true;
  }

  [[nodiscard]] constexpr auto operator-(iterator other) const noexcept {
    if (*cache == nullptr) {
      const auto *const delimiter =
          std::ranges::find(other, std::unreachable_sentinel, bound);
      *cache = std::ranges::next(delimiter);
    }

    return *cache - other - 1;
  }

  [[nodiscard]] friend constexpr auto
  operator-(iterator other, const basic_sized_sentinel &sentinel) noexcept {
    return -(sentinel - other);
  }
};

template <class Char>
class basic_environment_entry_view;

template <class Char>
class basic_environment_element_view
    : public std::ranges::view_interface<basic_environment_element_view<Char>> {
  using iterator = const Char *;
  using sentinel = basic_sized_sentinel<Char>;

  friend basic_environment_entry_view<Char>;

  iterator *iterator_cache;
  Char bound;

  constexpr explicit basic_environment_element_view(iterator &iterator_cache,
                                                    Char bound) noexcept
      : iterator_cache(&iterator_cache), bound(bound) {}

public:
  [[nodiscard]] constexpr auto begin() const noexcept {
    if (*iterator_cache == nullptr) {
      const auto *const delimiter = std::ranges::find(
          *iterator_cache, std::unreachable_sentinel, Char(U'='));
      *iterator_cache = std::ranges::next(delimiter);
    }

    return *iterator_cache;
  }

  [[nodiscard]] constexpr auto end() const noexcept {
    const auto sentinel_cache = std::ranges::next(iterator_cache);
    return sentinel{*sentinel_cache, bound};
  }
};

template <class Char>
class basic_environment_entry_view
    : public std::ranges::view_interface<basic_environment_entry_view<Char>> {
  using iterator = const Char *;
  using sentinel = basic_sized_sentinel<Char>;
  using element_type = basic_environment_element_view<Char>;

  friend element_type;

  mutable std::array<iterator, 3> caches{};

public:
  constexpr explicit basic_environment_entry_view(iterator iter) noexcept
      : caches{iter} {}

  [[nodiscard]] constexpr auto begin() const noexcept { return caches[0]; }

  [[nodiscard]] constexpr auto end() const noexcept {
    return sentinel{caches[2], Char(U'\0')};
  }

  [[nodiscard]] constexpr auto name() const & noexcept {
    return element_type{caches[0], Char(U'=')};
  }

  [[nodiscard]] constexpr auto value() const & noexcept {
    return element_type{caches[1], Char(U'\0')};
  }

  [[nodiscard]] constexpr auto split() const noexcept {
    return std::tuple{
        std::basic_string_view{name()},
        std::basic_string_view{value()},
    };
  }

  [[nodiscard]] constexpr auto lazy_split() const & noexcept {
    return std::tuple{name(), value()};
  }

  void name() const && = delete;
  void value() const && = delete;
  void lazy_split() const && = delete;
};

template <std::size_t Index, class Char>
  requires(Index == 0)
[[nodiscard]]
constexpr auto get(const basic_environment_entry_view<Char> &entry) noexcept {
  return entry.name();
}

template <std::size_t Index, class Char>
  requires(Index == 1)
[[nodiscard]]
constexpr auto get(const basic_environment_entry_view<Char> &entry) noexcept {
  return entry.value();
}

template <std::size_t Index, class Char>
void get(const basic_environment_entry_view<Char> &&) = delete;

template <class Char>
class basic_environment_view
    : public std::ranges::view_interface<basic_environment_view<Char>> {
  class iterator;
  class sentinel;

  iterator envp;

public:
  constexpr explicit basic_environment_view(const Char *const *envp) noexcept
      : envp(envp) {}

  [[nodiscard]] constexpr auto begin() const noexcept { return envp; }
  [[nodiscard]] constexpr auto end() const noexcept { return sentinel{}; }
};

template <class Char>
class basic_environment_view<Char>::iterator
    : public iterator_interface<iterator> {
  const Char *const *iter;

public:
  using difference_type = std::ptrdiff_t;
  using value_type = basic_environment_entry_view<Char>;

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

template <class Char>
class basic_environment_view<Char>::sentinel {
public:
  [[nodiscard]]
  constexpr auto operator==(iterator other) const noexcept -> bool {
    return (*other).begin() == nullptr;
  }
};

using environment_element_view = basic_environment_element_view<char>;
using environment_entry_view = basic_environment_entry_view<char>;
using environment_view = basic_environment_view<char>;

using wenvironment_element_view = basic_environment_element_view<wchar_t>;
using wenvironment_entry_view = basic_environment_entry_view<wchar_t>;
using wenvironment_view = basic_environment_view<wchar_t>;

} // namespace pr

// NOLINTNEXTLINE(bugprone-std-namespace-modification)
template <class Char>
inline constexpr auto
    std::format_kind<pr::basic_environment_element_view<Char>> =
        std::range_format::string;

// NOLINTNEXTLINE(bugprone-std-namespace-modification)
template <class Char>
inline constexpr auto std::format_kind<pr::basic_environment_entry_view<Char>> =
    std::range_format::string;

template <class Char>
inline constexpr bool std::ranges::enable_borrowed_range<
    pr::basic_environment_element_view<Char>> = true;

template <class Char>
inline constexpr bool
    std::ranges::enable_borrowed_range<pr::basic_environment_view<Char>> = true;

template <class Char>
struct std::tuple_size<pr::basic_environment_entry_view<Char>>
    : std::integral_constant<std::size_t, 2> {};

template <std::size_t Index, class Char>
struct std::tuple_element<Index, pr::basic_environment_entry_view<Char>>
    : std::type_identity<pr::basic_environment_element_view<Char>> {};
