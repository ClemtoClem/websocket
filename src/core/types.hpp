#ifndef CORE_TYPE_HPP
#define CORE_TYPE_HPP

/* ========================================================================= */

#include "coroutine.hpp"

/* ========================================================================= */

namespace core {
namespace type {

    /**
     * @struct false_type
     * @brief Represents a false type.
     */
    struct false_type { static constexpr bool value = false; using type = false_type; };

    /**
     * @struct true_type
     * @brief Represents a true type.
     */
    struct true_type  { static constexpr bool value = true;  using type = true_type;  };

    /* --------------------------------------------------------------------- */

    /**
     * @struct conditional
     * @brief Selects one of two types based on a boolean condition.
     * @tparam B The boolean condition.
     * @tparam T The type to select if B is true.
     * @tparam F The type to select if B is false.
     */
    template <bool B, typename T, typename F> struct conditional { using type = T; };

    /**
     * @struct conditional<false, T, F>
     * @brief Specialization of conditional for false.
     */
    template <typename T, typename F> struct conditional<false, T, F> { using type = F; };

    /* --------------------------------------------------------------------- */

    /**
     * @struct enable_if
     * @brief Enables a type if a boolean condition is true.
     * @tparam B The boolean condition.
     * @tparam T The type to enable.
     */
    template <bool B, typename T = void> struct enable_if {};

    /**
     * @struct enable_if<true, T>
     * @brief Specialization of enable_if for true.
     */
    template <typename T> struct enable_if<true, T> { using type = T; };

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_array
     * @brief Checks if a type is an array.
     * @tparam T The type to check.
     */
    template <typename T> struct is_array_t : false_type {};

    /**
     * @struct is_array<T[]>
     * @brief Specialization of is_array for arrays of unknown bound.
     */
    template <typename T> struct is_array_t<T[]> : true_type {};

    /**
     * @struct is_array<T[N]>
     * @brief Specialization of is_array for arrays of known bound.
     * @tparam T The type of elements in the array.
     * @tparam N The size of the array.
     */
    template <typename T, u64 N> struct is_array_t<T[N]> : true_type {};

    /**
     * @brief Compile-time check to see if T is an array type.
     * @tparam T The type to check.
     * @return true if T is an array, false otherwise.
     */
    template <typename T>
    inline constexpr bool is_array() {
        return is_array_t<T>::value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_same
     * @brief Checks if two types are the same.
     * @tparam T The first type.
     * @tparam U The second type.
     */
    template <typename T, typename U> struct is_same_t : false_type {};

    /**
     * @struct is_same<T, T>
     * @brief Specialization of is_same for identical types.
     */
    template <typename T> struct is_same_t<T, T> : true_type {};

    template <typename T, typename U>
    inline constexpr bool is_same() {
        return is_same_t<T, U>::value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_different
     * @brief Checks if two types are different.
     * @tparam T The first type.
     * @tparam U The second type.
     */
    template <typename T, typename U> struct is_different_t : true_type {};

    /**
     * @struct is_different<T, T>
     * @brief Specialization of is_different for identical types.
     */
    template <typename T> struct is_different_t<T, T> : false_type {};

    template <typename T, typename U>
    inline constexpr bool is_different() {
        return is_different_t<T, U>::value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_ptr_t
     * @brief Checks if a type is a pointer.
     * @tparam T The type to check.
     */
    template <typename T> struct is_ptr_t : false_type {};

    /**
     * @struct is_ptr_t<T*>
     * @brief Specialization of is_ptr for pointer types.
     */
    template <typename T> struct is_ptr_t<T*> : true_type {};

    template <typename T>
    inline constexpr bool is_ptr() {
        return is_ptr_t<T>::value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_void_t
     * @brief Checks if a type is void.
     * @tparam T The type to check.
     */
    template <typename T> struct is_void_t : false_type {};

    /**
     * @struct is_void_t<const volatile void>
     * @brief Specialization of is_void_t for const volatile void.
     */
    template <> struct is_void_t<const volatile void> : true_type {};

    /**
     * @struct is_void_t<volatile void>
     * @brief Specialization of is_void_t for volatile void.
     */
    template <> struct is_void_t<volatile void> : true_type {};

    /**
     * @struct is_void_t<const void>
     * @brief Specialization of is_void_t for const void.
     */
    template <> struct is_void_t<const void> : true_type {};

    /**
     * @struct is_void_t<void>
     * @brief Specialization of is_void_t for void.
     */
    template <> struct is_void_t<void> : true_type {};

    template <typename T>
    inline constexpr bool is_void() {
        return is_void_t<T>::value;
    }


    /* --------------------------------------------------------------------- */

    /**
     * @struct integral_constant
     * @brief Represents a constant of a specified type and value.
     * @tparam T The type of the constant.
     * @tparam v The value of the constant.
     */
    template <typename T, T v> struct integral_constant {
        static constexpr T value = v;

        using value_type = T;
        using type = integral_constant<T, v>;

        constexpr operator value_type()   const noexcept { return value; }
        constexpr value_type operator()() const noexcept { return value; }
    };

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_character_t
     * @brief Checks if a type is a character type.
     * @tparam T The type to check.
     */
    template <typename T> struct is_character_t : false_type {};

    /**
     * @struct is_character_t<char>
     * @brief Specialization of is_character_t for char.
     */
    template <> struct is_character_t<char> : true_type {};

    /**
     * @struct is_character_t<uchar>
     * @brief Specialization of is_character_t for uchar.
     */
    template <> struct is_character_t<uchar> : true_type {};

    /**
     * @struct is_character_t<uchar16>
     * @brief Specialization of is_character_t for uchar16.
     */
    template <> struct is_character_t<uchar16> : true_type {};

    /**
     * @struct is_character_t<uchar32>
     * @brief Specialization of is_character_t for uchar32.
     */
    template <> struct is_character_t<uchar32> : true_type {};

    /**
     * @struct is_character_t<schar>
     * @brief Specialization of is_character_t for schar.
     */
    template <> struct is_character_t<schar> : true_type {};

    /**
     * @struct is_character_t<schar16>
     * @brief Specialization of is_character_t for schar16.
     */
    template <> struct is_character_t<schar16> : true_type {};

    /**
     * @struct is_character_t<schar32>
     * @brief Specialization of is_character_t for schar32.
     */
    template <> struct is_character_t<schar32> : true_type {};

    template <typename T>
    inline constexpr bool is_character() {
        return is_character_t<T>::value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_integral
     * @brief Checks if a type is an integral type.
     * @tparam T The type to check.
     */
    template <typename T> struct is_integral_t : false_type {};

    /**
     * @struct is_integral<bool>
     * @brief Specialization of is_integral for bool.
     */
    template <> struct is_integral_t<bool> : true_type {};

    /**
     * @struct is_integral<char>
     * @brief Specialization of is_integral for char.
     */
    template <> struct is_integral_t<char> : true_type {};

    /**
     * @struct is_integral<s8>
     * @brief Specialization of is_integral for s8.
     */
    template <> struct is_integral_t<s8> : true_type {};

    /**
     * @struct is_integral<s16>
     * @brief Specialization of is_integral for s16.
     */
    template <> struct is_integral_t<s16> : true_type {};

    /**
     * @struct is_integral<s32>
     * @brief Specialization of is_integral for s32.
     */
    template <> struct is_integral_t<s32> : true_type {};

    /**
     * @struct is_integral<s64>
     * @brief Specialization of is_integral for s64.
     */
    template <> struct is_integral_t<s64> : true_type {};

    /**
     * @struct is_integral<wchar>
     * @brief Specialization of is_integral for wchar.
     */
    template <> struct is_integral_t<wchar> : true_type {};

    /**
     * @struct is_integral<u8>
     * @brief Specialization of is_integral for u8.
     */
    template <> struct is_integral_t<u8> : true_type {};

    /**
     * @struct is_integral<u16>
     * @brief Specialization of is_integral for u16.
     */
    template <> struct is_integral_t<u16> : true_type {};

    /**
     * @struct is_integral<u32>
     * @brief Specialization of is_integral for u32.
     */
    template <> struct is_integral_t<u32> : true_type {};

    /**
     * @struct is_integral<u64>
     * @brief Specialization of is_integral for u64.
     */
    template <> struct is_integral_t<u64> : true_type {};

    template <typename T>
    inline constexpr bool is_integral() {
        return is_integral_t<T>::value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_unsigned_t
     * @brief Checks if a type is unsigned.
     * @tparam T The type to check.
     */
    template <typename T> struct is_unsigned_t : false_type {};

    /**
     * @struct is_unsigned_t<u8>
     * @brief Specialization of is_unsigned_t for u8.
     */
    template <> struct is_unsigned_t<u8> : true_type {};

    /**
     * @struct is_unsigned_t<u16>
     * @brief Specialization of is_unsigned_t for u16.
     */
    template <> struct is_unsigned_t<u16> : true_type {};

    /**
     * @struct is_unsigned<u32>
     * @brief Specialization of is_unsigned for u32.
     */
    template <> struct is_unsigned_t<u32> : true_type {};

    /**
     * @struct is_unsigned_t<u64>
     * @brief Specialization of is_unsigned_t for u64.
     */
    template <> struct is_unsigned_t<u64> : true_type {};

    template <typename T>
    inline constexpr bool is_unsigned() {
        return is_unsigned_t<T>::value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_signed_t
     * @brief Checks if a type is signed.
     * @tparam T The type to check.
     */
    template <typename T> struct is_signed_t : false_type {};

    /**
     * @struct is_signed_t<s8>
     * @brief Specialization of is_signed_t for s8.
     */
    template <> struct is_signed_t<s8> : true_type {};

    /**
     * @struct is_signed_t<s16>
     * @brief Specialization of is_signed_t for s16.
     */
    template <> struct is_signed_t<s16> : true_type {};

    /**
     * @struct is_signed<s32>
     * @brief Specialization of is_signed for s32.
     */
    template <> struct is_signed_t<s32> : true_type {};

    /**
     * @struct is_signed_t<s64>
     * @brief Specialization of is_signed_t for s64.
     */
    template <> struct is_signed_t<s64> : true_type {};

    template <typename T>
    inline constexpr bool is_signed() {
        return is_signed_t<T>::value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_floating_point
     * @brief Checks if a type is a floating-point type.
     * @tparam T The type to check.
     */
    template <typename T> struct is_floating_point_t : false_type {};

    /**
     * @struct is_floating_point<f32>
     * @brief Specialization of is_floating_point for f32.
     */
    template <> struct is_floating_point_t<f32> : true_type {};

    /**
     * @struct is_floating_point<f64>
     * @brief Specialization of is_floating_point for f64.
     */
    template <> struct is_floating_point_t<f64> : true_type {};

    /**
     * @struct is_floating_point<ld>
     * @brief Specialization of is_floating_point for ld.
     */
    template <> struct is_floating_point_t<ld> : true_type {};

    template < typename T >
    inline bool is_floating_point() {
        return is_floating_point_t<T>().value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_const_reference_t
     * @brief Checks if a type is a const reference.
     * @tparam T The type to check.
     */
    template <typename T> struct is_const_reference_t : false_type {};

    /**
     * @struct is_const_reference_t<const T&>
     * @brief Specialization of is_const_reference_t for const lvalue references.
     */
    template <typename T> struct is_const_reference_t<const T&> : true_type {};

    /**
     * @struct is_const_reference_t<const T&&>
     * @brief Specialization of is_const_reference_t for const rvalue references.
     */
    template <typename T> struct is_const_reference_t<const T&&> : true_type {};

    template <typename T>
    inline constexpr bool is_const_reference() {
        return is_const_reference_t<T>::value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_const_t
     * @brief Checks if a type is const.
     * @tparam T The type to check.
     */
    template <typename T> struct is_const_t : false_type {};

    /**
     * @struct is_const_t<const T>
     * @brief Specialization of is_const_t for const types.
     */
    template <typename T> struct is_const_t<const T> : true_type {};

    template <typename T>
    inline constexpr bool is_const() {
        return is_const_t<T>::value;
    }

    /* ========================================================================= */

    /**
     * @struct is_volatile_t
     * @brief Checks if a type is volatile.
     * @tparam T The type to check.
     */
    template <typename T> struct is_volatile_t : false_type {};

    /**
     * @struct is_volatile_t<volatile T>
     * @brief Specialization of is_volatile_t for volatile types.
     */
    template <typename T> struct is_volatile_t<volatile T> : true_type {};

    template <typename T>
    inline constexpr bool is_volatile() {
        return is_volatile_t<T>::value;
    }

    /* ========================================================================= */

    /**
     * @struct is_reference_t
     * @brief Checks if a type is a reference.
     * @tparam T The type to check.
     */
    template <typename T> struct is_reference_t : false_type {};

    /**
     * @struct is_reference_t<T&>
     * @brief Specialization of is_reference_t for lvalue references.
     */
    template <typename T> struct is_reference_t<T&> : true_type {};

    /**
     * @struct is_reference_t<T&&>
     * @brief Specialization of is_reference_t for rvalue references.
     */
    template <typename T> struct is_reference_t<T&&> : true_type {};

    template <typename T>
    inline constexpr bool is_reference() {
        return is_reference_t<T>::value;
    }

    /* ========================================================================= */

    /**
     * @struct is_lvalue_reference_t
     * @brief Checks if a type is an lvalue reference.
     * @tparam T The type to check.
     */
    template <typename T> struct is_lvalue_reference_t : false_type {};

    /**
     * @struct is_lvalue_reference_t<T&>
     * @brief Specialization of is_lvalue_reference_t for lvalue references.
     */
    template <typename T> struct is_lvalue_reference_t<T&> : true_type {};

    template <typename T>
    inline constexpr bool is_lvalue_reference() {
        return is_lvalue_reference_t<T>::value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_rvalue_reference_t
     * @brief Checks if a type is an rvalue reference.
     * @tparam T The type to check.
     */
    template <typename T> struct is_rvalue_reference_t : false_type {};

    /**
     * @struct is_rvalue_reference_t<T&&>
     * @brief Specialization of is_rvalue_reference_t for rvalue references.
     */
    template <typename T> struct is_rvalue_reference_t<T&&> : true_type {};

    template <typename T>
    inline constexpr bool is_rvalue_reference() {
        return is_rvalue_reference_t<T>::value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct add_extent
     * @brief Adds an extent to an array type.
     * @tparam T The type to add the extent to.
     * @tparam N The size of the extent.
     */
    template <typename T, u64 N = 0> struct add_extent { typedef T type[N]; };

    /**
     * @struct add_extent<T[], 0>
     * @brief Specialization of add_extent for arrays of unknown bound.
     */
    template <typename T> struct add_extent<T[], 0> { typedef T type[]; };

    /**
     * @struct add_extent<T[], N>
     * @brief Specialization of add_extent for arrays of known bound.
     * @tparam T The type of elements in the array.
     * @tparam N The size of the array.
     */
    template <typename T, u64 N> struct add_extent<T[], N> { typedef T type[N]; };

    /* --------------------------------------------------------------------- */

    /**
     * @struct remove_extent
     * @brief Removes an extent from an array type.
     * @tparam T The type to remove the extent from.
     */
    template <typename T> struct remove_extent { typedef T type; };

    /**
     * @struct remove_extent<T[N]>
     * @brief Specialization of remove_extent for arrays of known bound.
     * @tparam T The type of elements in the array.
     * @tparam N The size of the array.
     */
    template <typename T, u64 N> struct remove_extent<T[N]> { typedef T type; };

    /* --------------------------------------------------------------------- */

    /**
     * @struct add_const
     * @brief Adds const qualifier to a type.
     * @tparam T The type to add const to.
     */
    template<typename T> struct add_const { using type = const T; };

    /**
     * @struct remove_const
     * @brief Removes const qualifier from a type.
     * @tparam T The type to remove const from.
     */
    template<typename T> struct remove_const { using type = T; };

    /**
     * @struct remove_const<const T>
     * @brief Specialization of remove_const for const types.
     */
    template<typename T> struct remove_const<const T> { using type = T; };

    /* --------------------------------------------------------------------- */

    /**
     * @struct add_volatile
     * @brief Adds volatile qualifier to a type.
     * @tparam T The type to add volatile to.
     */
    template<typename T> struct add_volatile { using type = volatile T; };

    /**
     * @struct remove_volatile
     * @brief Removes volatile qualifier from a type.
     * @tparam T The type to remove volatile from.
     */
    template<typename T> struct remove_volatile { using type = T; };

    /**
     * @struct remove_volatile<volatile T>
     * @brief Specialization of remove_volatile for volatile types.
     */
    template<typename T> struct remove_volatile<volatile T> { using type = T; };

    /* --------------------------------------------------------------------- */

    /**
     * @struct remove_reference
     * @brief Removes reference qualifier from a type.
     * @tparam T The type to remove reference from.
     */
    template<typename T> struct remove_reference { using type = T; };

    /**
     * @struct remove_reference<T&>
     * @brief Specialization of remove_reference for lvalue references.
     */
    template<typename T> struct remove_reference<T&> { using type = T; };

    /**
     * @struct remove_reference<T&&>
     * @brief Specialization of remove_reference for rvalue references.
     */
    template<typename T> struct remove_reference<T&&> { using type = T; };

    /* --------------------------------------------------------------------- */

    /**
     * @brief Moves a value by removing its reference.
     * @tparam T The type of the value.
     * @param arg The value to move.
     * @return The moved value.
     */
    template<typename T> typename remove_reference<T>::type&& move(T&& arg) {
        return static_cast<typename remove_reference<T>::type&&>(arg);
    }

    /**
     * @brief Copies a value by removing its reference.
     * @tparam T The type of the value.
     * @param arg The value to copy.
     * @return The copied value.
     */
    template<typename T> typename remove_reference<T>::type& copy(T& arg) {
        return static_cast<typename remove_reference<T>::type&>(arg);
    }

    /**
     * @brief Forwards a value by removing its reference.
     * @tparam T The type of the value.
     * @param arg The value to forward.
     * @return The forwarded value.
     */
    template<typename T> typename remove_reference<T>::type&& forward(T&& arg) { return move(arg); }

    /**
     * @brief Forwards a value by removing its reference.
     * @tparam T The type of the value.
     * @param arg The value to forward.
     * @return The forwarded value.
     */
    template<typename T> typename remove_reference<T>::type& forward(T& arg) { return copy(arg); }

    /* --------------------------------------------------------------------- */

    /**
     * @struct add_pointer
     * @brief Adds pointer qualifier to a type.
     * @tparam T The type to add pointer to.
     */
    template<typename T> struct add_pointer { using type = T*; };

    /**
     * @struct remove_pointer
     * @brief Removes pointer qualifier from a type.
     * @tparam T The type to remove pointer from.
     */
    template<typename T> struct remove_pointer { using type = T; };

    /**
     * @struct remove_pointer<T*>
     * @brief Specialization of remove_pointer for pointer types.
     */
    template<typename T> struct remove_pointer<T*> { using type = T; };

    /**
     * @struct remove_pointer<T* const>
     * @brief Specialization of remove_pointer for const pointer types.
     */
    template<typename T> struct remove_pointer<T* const> { using type = T; };

    /**
     * @struct remove_pointer<T* volatile>
     * @brief Specialization of remove_pointer for volatile pointer types.
     */
    template<typename T> struct remove_pointer<T* volatile> { using type = T; };

    /**
     * @struct remove_pointer<T* const volatile>
     * @brief Specialization of remove_pointer for const volatile pointer types.
     */
    template<typename T> struct remove_pointer<T* const volatile> { using type = T; };

    /* --------------------------------------------------------------------- */

    /**
     * @struct add_cv
     * @brief Adds const and volatile qualifiers to a type.
     * @tparam T The type to add cv to.
     */
    template<typename T> struct add_cv { using type = const volatile T; };

    /**
     * @struct remove_cv
     * @brief Removes const and volatile qualifiers from a type.
     * @tparam T The type to remove cv from.
     */
    template<typename T> struct remove_cv { using type = typename remove_volatile<typename remove_const<T>::type>::type; };

    /* --------------------------------------------------------------------- */

    /**
     * @struct add_lvalue_reference
     * @brief Adds lvalue reference qualifier to a type.
     * @tparam T The type to add lvalue reference to.
     */
    template<typename T> struct add_lvalue_reference { using type = T&; };

    /**
     * @struct add_rvalue_reference
     * @brief Adds rvalue reference qualifier to a type.
     * @tparam T The type to add rvalue reference to.
     */
    template<typename T> struct add_rvalue_reference { using type = T&&; };

    /**
     * @brief Adds rvalue reference to a value.
     * @tparam T The type of the value.
     * @param t The value to add rvalue reference to.
     * @return The value with rvalue reference.
     */
    template<typename T> typename add_rvalue_reference<T>::type add_rvalue_reference_fn(T&& t) { return static_cast<typename add_rvalue_reference<T>::type>(t); };

    /**
     * @struct add_reference
     * @brief Adds reference qualifier to a type.
     * @tparam T The type to add reference to.
     */
    template<typename T> struct add_reference : public conditional<is_lvalue_reference_t<T>::value, add_lvalue_reference<typename remove_reference<T>::type>, add_rvalue_reference<typename remove_reference<T>::type>>::type {};

    /* --------------------------------------------------------------------- */

    /**
     * @brief Swaps two values.
     * @tparam T The type of the values.
     * @param a The first value.
     * @param b The second value.
     */
    template<typename T> void swap(T& a, T& b) noexcept { T temp = a; a = b; b = temp; }

    /* --------------------------------------------------------------------- */

    /**
     * @struct make_unsigned
     * @brief Makes a type unsigned.
     * @tparam T The type to make unsigned.
     */
    template <typename T> struct make_unsigned { using type = T; };

    /**
     * @struct make_unsigned<char>
     * @brief Specialization of make_unsigned for char.
     */
    template <> struct make_unsigned<char> { using type = unsigned char; };

    /**
     * @struct make_unsigned<s8>
     * @brief Specialization of make_unsigned for s8.
     */
    template <> struct make_unsigned<s8> { using type = u8; };

    /**
     * @struct make_unsigned<s16>
     * @brief Specialization of make_unsigned for s16.
     */
    template <> struct make_unsigned<s16> { using type = u16; };

    /**
     * @struct make_unsigned<s32>
     * @brief Specialization of make_unsigned for s32.
     */
    template <> struct make_unsigned<s32> { using type = u32; };

    /**
     * @struct make_unsigned<s64>
     * @brief Specialization of make_unsigned for s64.
     */
    template <> struct make_unsigned<s64> { using type = u64; };

    /* --------------------------------------------------------------------- */

    /**
     * @struct max
     * @brief Finds the largest type among multiple types.
     * @tparam T1 The first type.
     * @tparam T2 The second type.
     * @tparam Ts The remaining types.
     */
    template<typename T1, typename T2, typename... Ts> struct max {
        using larger_type = typename conditional<(sizeof(T1) > sizeof(T2)), T1, T2>::type;
        using type = typename max<larger_type, Ts...>::type;
    };

    /**
     * @struct max<T1, T2>
     * @brief Specialization of max for two types.
     */
    template<typename T1, typename T2> struct max<T1, T2> {
        static constexpr bool t1_greater = sizeof(T1) > sizeof(T2);
        using type = typename conditional<t1_greater, T1, T2>::type;
    };

    /* --------------------------------------------------------------------- */

    /**
     * @struct min
     * @brief Finds the smallest type among multiple types.
     * @tparam T1 The first type.
     * @tparam T2 The second type.
     * @tparam Ts The remaining types.
     */
    template<typename T1, typename T2, typename... Ts> struct min {
        using smaller_type = typename conditional<sizeof(T1) < sizeof(T2), T1, T2>::type;
        using type = typename min<smaller_type, Ts...>::type;
    };

    /**
     * @struct min<T1, T2>
     * @brief Specialization of min for two types.
     */
    template<typename T1, typename T2> struct min<T1, T2> {
        static constexpr bool t1_greater = sizeof(T1) < sizeof(T2);
        using type = typename conditional<t1_greater, T1, T2>::type;
    };

    /* --------------------------------------------------------------------- */

    /**
     * @struct get_size
     * @brief Gets the size of a parameter pack.
     * @tparam Ts The types in the parameter pack.
     */
    template< typename... Ts > struct get_size {
        static constexpr u64 value = sizeof...(Ts);
    };

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_member_ptr_t
     * @brief Checks if a type is a member pointer.
     * @tparam T The type to check.
     */
    template <typename T> struct is_member_ptr_t : false_type {};

    /**
     * @struct is_member_ptr_t<T U::*>
     * @brief Specialization of is_member_ptr for member pointers.
     */
    template <typename T, typename U>
    struct is_member_ptr_t<T U::*> : true_type {};

    /**
     * @struct is_member_ptr_t<T (U::*)()>
     * @brief Specialization of is_member_ptr for member function pointers.
     */
    template <typename T, typename U>
    struct is_member_ptr_t<T (U::*)()> : true_type {};

    template <typename T>
    inline constexpr bool is_member_ptr() {
        return is_member_ptr_t<T>::value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_greater_than
     * @brief Checks if the size of a parameter pack is greater than a value.
     * @tparam V The value to compare with.
     * @tparam Ts The types in the parameter pack.
     */
    template< s32 V, typename... Ts > struct is_greater_than {
        static constexpr bool value = sizeof...(Ts) > V;
    };

    /**
     * @struct is_lower_than
     * @brief Checks if the size of a parameter pack is less than a value.
     * @tparam V The value to compare with.
     * @tparam Ts The types in the parameter pack.
     */
    template< s32 V, typename... Ts > struct is_lower_than {
        static constexpr bool value = sizeof...(Ts) < V;
    };

    /**
     * @struct is_equal_to
     * @brief Checks if the size of a parameter pack is equal to a value.
     * @tparam V The value to compare with.
     * @tparam Ts The types in the parameter pack.
     */
    template< s32 V, typename... Ts > struct is_equal_to {
        static constexpr bool value = sizeof...(Ts) == V;
    };

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_trivially_constructible
     * @brief Checks if a type is trivially constructible.
     * @tparam T The type to check.
     */
    template<typename T> struct is_trivially_constructible {
        static constexpr bool value = __is_trivially_constructible(T);
    };

    /**
     * @struct is_trivially_destructible
     * @brief Checks if a type is trivially destructible.
     * @tparam T The type to check.
     */
    template<typename T> struct is_trivially_destructible {
        static constexpr bool value = __has_trivial_destructor(T);
    };

    /**
     * @struct is_virtually_destructible
     * @brief Checks if a type is virtually destructible.
     * @tparam T The type to check.
     */
    template<typename T> struct is_virtually_destructible {
        static constexpr bool value = __has_virtual_destructor(T);
    };

    /**
     * @struct is_trivially_copiable
     * @brief Checks if a type is trivially copyable.
     * @tparam T The type to check.
     */
    template<typename T> struct is_trivially_copiable {
        static constexpr bool value = __is_trivially_copyable(T);
    };

    /**
     * @struct is_trivially_assigned
     * @brief Checks if a type is trivially assignable.
     * @tparam T The type to check.
     */
    template<typename T> struct is_trivially_assigned {
        static constexpr bool value = __has_trivial_assign(T);
    };

    /**
     * @struct is_trivially_assignable
     * @brief Checks if a type is trivially assignable from another type.
     * @tparam T The type to check.
     * @tparam V The type to assign from.
     */
    template<typename T, typename V> struct is_trivially_assignable {
        static constexpr bool value = __is_trivially_assignable(T,V);
    };

    /* --------------------------------------------------------------------- */

    /**
     * @struct is_base_of_t
     * @brief Checks if a type is a base of another type.
     * @tparam T The base type.
     * @tparam V The derived type.
     */
    template< typename T, typename V > struct is_base_of_t {
        static constexpr bool value = __is_base_of(T, V);
    };

    template<typename T, typename V>
    inline constexpr bool is_base_of() {
        return is_base_of_t<T, V>::value;
    }

    /**
     * @struct is_polymorphic_t
     * @brief Checks if a type is polymorphic.
     * @tparam T The type to check.
     */
    template<typename T> struct is_polymorphic_t {
        static constexpr bool value = __is_polymorphic(T);
    };

    template<typename T>
    inline constexpr bool is_polymorphic() {
        return is_polymorphic_t<T>::value;
    }

    /**
     * @struct is_abstract_t
     * @brief Checks if a type is abstract.
     * @tparam T The type to check.
     */
    template<typename T> struct is_abstract_t {
        static constexpr bool value = __is_abstract(T);
    };

    template<typename T>
    inline constexpr bool is_abstract() {
        return is_abstract_t<T>::value;
    }

    /**
     * @struct is_class_t
     * @brief Checks if a type is a class.
     * @tparam T The type to check.
     */
    template<typename T> struct is_class_t {
        static constexpr bool value = __is_class(T);
    };

    template<typename T>
    inline constexpr bool is_class() {
        return is_class_t<T>::value;
    }

    /**
     * @struct is_empty_t
     * @brief Checks if a type is empty.
     * @tparam T The type to check.
     */
    template<typename T> struct is_empty_t {
        static constexpr bool value = __is_empty(T);
    };

    template<typename T>
    inline constexpr bool is_empty() {
        return is_empty_t<T>::value;
    }

    /**
     * @struct is_union_t
     * @brief Checks if a type is a union.
     * @tparam T The type to check.
     */
    template<typename T> struct is_union_t {
        static constexpr bool value = __is_union(T);
    };

    template<typename T>
    inline constexpr bool is_union() {
        return is_union_t<T>::value;
    }

    /**
     * @struct is_enum_t
     * @brief Checks if a type is an enum.
     * @tparam T The type to check.
     */
    template<typename T> struct is_enum_t {
        static constexpr bool value = __is_enum(T);
    };

    template<typename T>
    inline constexpr bool is_enum() {
        return is_enum_t<T>::value;
    }

    /**
     * @struct is_pod_t
     * @brief Checks if a type is a POD (Plain Old Data).
     * @tparam T The type to check.
     */
    template<typename T> struct is_pod_t {
        static constexpr bool value = __is_pod(T);
    };

    template<typename T>
    inline constexpr bool is_pod() {
        return is_pod_t<T>::value;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @struct pair
     * @brief Represents a pair of values.
     * @tparam T1 The type of the first value.
     * @tparam T2 The type of the second value.
     */
    template<typename T1, typename T2>
    struct pair { T1 first; T2 second; };

    /* --------------------------------------------------------------------- */

    /**
     * @struct list
     * @brief Represents a list of values.
     * @tparam T The type of elements in the list.
     * @tparam N The size of the list.
     */
    template< typename T, u64 N >
    struct list {
        T buffer[N];

        /**
         * @brief Array index operator.
         * @param i The index.
         * @return Reference to the element at the specified index.
         */
        const T operator [](u64 i) const noexcept { return buffer[i%N]; }

        /**
         * @brief Boolean conversion operator.
         * @return True if the buffer is not null.
         */
        explicit operator bool() const noexcept { return (bool)buffer; }

        /**
         * @brief Address-of operator.
         * @return The address of the buffer.
         */
        const T* operator &() const noexcept { return buffer; }

        /* --------------------------------------------------------------------- */

        /**
         * @brief Gets the begin iterator of the list.
         * @return The begin iterator.
         */
        T* begin() const noexcept { return buffer + 0; }

        /**
         * @brief Gets the end iterator of the list.
         * @return The end iterator.
         */
        T* end() const noexcept { return buffer + N; }

        /* --------------------------------------------------------------------- */

        /**
         * @brief Gets the size of the list.
         * @return The size of the list.
         */
        u64 size() const noexcept { return N; }

    };
}
}
/* ========================================================================= */

#include "ptr.hpp"

/* ========================================================================= */
namespace core {
namespace type {
    /**
     * @brief Casts a ptr to a different type.
     * @tparam T The type to cast to.
     * @tparam V The type of the ptr.
     * @param object The ptr to cast.
     * @return The casted ptr.
     */
    template< class T, class V > T* cast(Pointer<V>& object) { if(object==nullptr) { return nullptr; } return (T*)(object); }

    /**
     * @brief Casts a pointer to a different type.
     * @tparam T The type to cast to.
     * @tparam V The type of the pointer.
     * @param object The pointer to cast.
     * @return The casted pointer.
     */
    template< class T, class V > T* cast(V* object) { if(object==nullptr) { return nullptr; } return (T*)(object); }

    /**
     * @brief Casts a value to a different type.
     * @tparam T The type to cast to.
     * @tparam V The type of the value.
     * @param object The value to cast.
     * @return The casted value.
     */
    template< class T, class V > T cast(V object) { return (T)(object); }

    /**
     * @brief Binds a ptr to a new ptr.
     * @tparam T The type of the ptr.
     * @param object The ptr to bind.
     * @return The bound ptr.
     */
    template<class T> Pointer<T> bind(Pointer<T>& object) { if(object==nullptr) { return nullptr; } return object.copy(); }

    /**
     * @brief Binds a pointer to a new ptr.
     * @tparam T The type of the pointer.
     * @param object The pointer to bind.
     * @return The bound ptr.
     */
    template<class T> Pointer<T> bind(T* object) { if(object==nullptr) { return nullptr; } return new T(*object); }

    /**
     * @brief Binds a value to a new ptr.
     * @tparam T The type of the value.
     * @param object The value to bind.
     * @return The bound ptr.
     */
    template<class T> Pointer<T> bind(T object) { return new T(object); }

} /* namespace type */
} /* namespace core */

/* ========================================================================= */

#endif /* CORE_TYPE_HPP */
