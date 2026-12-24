#pragma once

#include <veer/core/core.h>

namespace veer
{
    // Those are stupid but my syntax highlighting works better with these than writing requires(A >= B)
    template <size_t A, size_t B>
    concept GreaterEqual = A >= B;

    template <size_t A, size_t B>
    concept Greater = A > B;

    template <size_t A, size_t B>
    concept LessEqual = A <= B;

    template <size_t A, size_t B>
    concept Less = A < B;

    template <size_t A, size_t B>
    concept Equal = A == B;

    // Basically a pass through but keeps the std contained
    template <class DERIVED, class BASE>
    concept Derives = std::is_base_of_v<BASE, DERIVED>;

    template <typename T>
    concept Character = std::is_same_v<T, char> || std::is_same_v<T, wchar_t> || std::is_same_v<T, char8_t> || std::is_same_v<T, char16_t> || std::is_same_v<T, char32_t>;

    template <typename T>
    concept Arithmetic = std::is_arithmetic_v<T>;

    template <typename T>
    concept Integral = std::is_integral_v<T>;

    template <typename T>
    concept FloatingPoint = std::is_floating_point_v<T>;

    template <typename T>
    concept ConvertibleChar = std::is_same_v<T, char> || std::is_same_v<T, wchar_t>;

    // concept for an allocator class that will allocate some raw bytes from the OS
    template <typename T>
    concept SystemAllocator = requires(T a, T::size_type n, T::pointer p) {
        { a.allocate(n) } -> std::same_as<typename T::pointer>;
        { a.deallocate(p) };
    };

    template<typename T>
    struct less
    {
        constexpr bool operator()(const T& _lhs, const T& _rhs) const
        {
            return _lhs < _rhs;
        }
    };
} // namespace veer