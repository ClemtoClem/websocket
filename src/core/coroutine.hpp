#ifndef CORE_COROUTINE_HPP
#define CORE_COROUTINE_HPP

/* ========================================================================= */

/**
 * @def CHUNK_SIZE
 * @brief The size of a data chunk.
 */
#define CHUNK_SIZE 65536    // Taille d'un chunk de données

/**
 * @def BUFFER_SIZE
 * @brief The size of a buffer.
 */
#define BUFFER_SIZE 1024    // Taille d'un buffer de données

/* ========================================================================= */

/**
 * @def CORE_KERNEL_WINDOWS
 * @brief Kernel identifier for Windows.
 */
#define CORE_KERNEL_WINDOWS 4

/**
 * @def CORE_KERNEL_POSIX
 * @brief Kernel identifier for POSIX.
 */
#define CORE_KERNEL_POSIX 3

/**
 * @def CORE_KERNEL_ARDUINO
 * @brief Kernel identifier for Arduino.
 */
#define CORE_KERNEL_ARDUINO 2

/**
 * @def CORE_KERNEL_WASM
 * @brief Kernel identifier for WebAssembly.
 */
#define CORE_KERNEL_WASM 1

/**
 * @def CORE_KERNEL_UNKNOWN
 * @brief Kernel identifier for unknown kernels.
 */
#define CORE_KERNEL_UNKNOWN 0

#ifndef _KERNEL
#if defined(WINDOWS) || defined(_WIN32) || defined(_WIN64)
   /**
    * @def _KERNEL
    * @brief Detects the Windows kernel.
    */
   #define _KERNEL CORE_KERNEL_WINDOWS  // Détecte le noyau Windows
#elif defined(ARDUINO)
   /**
    * @def _KERNEL
    * @brief Detects the Arduino kernel.
    */
   #define _KERNEL CORE_KERNEL_ARDUINO  // Détecte le noyau Arduino
#elif defined(__EMSCRIPTEN__)
   /**
    * @def _KERNEL
    * @brief Detects the WebAssembly kernel.
    */
   #define _KERNEL CORE_KERNEL_WASM     // Détecte le noyau WebAssembly
#elif defined(__FreeBSD__)
   /**
    * @def _KERNEL
    * @brief Detects the FreeBSD kernel.
    */
   #define _KERNEL CORE_KERNEL_POSIX     // Détecte le noyau FreeBSD
#elif defined(__APPLE__)
   /**
    * @def _KERNEL
    * @brief Detects the Apple kernel.
    */
   #define _KERNEL CORE_KERNEL_POSIX     // Détecte le noyau Apple
#elif defined(__linux__)
   /**
    * @def _KERNEL
    * @brief Detects the Linux kernel.
    */
   #define _KERNEL CORE_KERNEL_POSIX     // Détecte le noyau Linux
#elif defined(__unix__)
   /**
    * @def _KERNEL
    * @brief Detects the Unix kernel.
    */
   #define _KERNEL CORE_KERNEL_POSIX     // Détecte le noyau Unix
#else
   /**
    * @def _KERNEL
    * @brief Unknown kernel.
    */
   #define _KERNEL CORE_KERNEL_UNKNOWN    // Noyau inconnu
#endif
#endif

/* ========================================================================= */

/**
 * @def CORE_OS_WINDOWS
 * @brief OS identifier for Windows.
 */
#define CORE_OS_WINDOWS 9

/**
 * @def CORE_OS_ANDROID
 * @brief OS identifier for Android.
 */
#define CORE_OS_ANDROID 8

/**
 * @def CORE_OS_IOS
 * @brief OS identifier for iOS.
 */
#define CORE_OS_IOS 7

/**
 * @def CORE_OS_TIZEN
 * @brief OS identifier for Tizen.
 */
#define CORE_OS_TIZEN 6

/**
 * @def CORE_OS_APPLE
 * @brief OS identifier for Apple.
 */
#define CORE_OS_APPLE 5

/**
 * @def CORE_OS_FRBSD
 * @brief OS identifier for FreeBSD.
 */
#define CORE_OS_FRBSD 4

/**
 * @def CORE_OS_LINUX
 * @brief OS identifier for Linux.
 */
#define CORE_OS_LINUX 3

/**
 * @def CORE_OS_UNIX
 * @brief OS identifier for Unix.
 */
#define CORE_OS_UNIX 2

/**
 * @def CORE_OS_ARDUINO
 * @brief OS identifier for Arduino.
 */
#define CORE_OS_ARDUINO 1

/**
 * @def CORE_OS_UNKNOWN
 * @brief OS identifier for unknown OS.
 */
#define CORE_OS_UNKNOWN 0

#ifndef _OS
#if defined(WINDOWS) || defined(_WIN32) || defined(_WIN64)
   /**
    * @def _OS
    * @brief Detects the Windows OS.
    */
   #define _OS CORE_OS_WINDOWS  // Détecte le système d'exploitation Windows
#elif defined(__APPLE__) && defined(__MACH__)
   /**
    * @def _OS
    * @brief Detects the iOS OS.
    */
   #define _OS CORE_OS_IOS      // Détecte le système d'exploitation iOS
#elif defined(__TIZEN__)
   /**
    * @def _OS
    * @brief Detects the Tizen OS.
    */
   #define _OS CORE_OS_TIZEN    // Détecte le système d'exploitation Tizen
#elif defined(__ANDROID__)
   /**
    * @def _OS
    * @brief Detects the Android OS.
    */
   #define _OS CORE_OS_ANDROID   // Détecte le système d'exploitation Android
#elif defined(__FreeBSD__)
   /**
    * @def _OS
    * @brief Detects the FreeBSD OS.
    */
   #define _OS CORE_OS_FRBSD    // Détecte le système d'exploitation FreeBSD
#elif defined(__APPLE__)
   /**
    * @def _OS
    * @brief Detects the Apple OS.
    */
   #define _OS CORE_OS_APPLE    // Détecte le système d'exploitation Apple
#elif defined(__linux__)
   /**
    * @def _OS
    * @brief Detects the Linux OS.
    */
   #define _OS CORE_OS_LINUX    // Détecte le système d'exploitation Linux
#elif defined(__unix__)
   /**
    * @def _OS
    * @brief Detects the Unix OS.
    */
   #define _OS CORE_OS_UNIX     // Détecte le système d'exploitation Unix
#elif defined(ARDUINO)
   /**
    * @def _OS
    * @brief Detects the Arduino OS.
    */
   #define _OS CORE_OS_ARDUINO  // Détecte le système d'exploitation Arduino
#else
   /**
    * @def _OS
    * @brief Unknown OS.
    */
   #define _OS CORE_OS_UNKNOWN   // Système d'exploitation inconnu
#endif
#endif

/* ========================================================================= */

/**
 * @def CORE_ARCH_CPU_64
 * @brief Architecture identifier for 64-bit CPU.
 */
#define CORE_ARCH_CPU_64 4

/**
 * @def CORE_ARCH_CPU_32
 * @brief Architecture identifier for 32-bit CPU.
 */
#define CORE_ARCH_CPU_32 3

/**
 * @def CORE_ARCH_ARM_64
 * @brief Architecture identifier for 64-bit ARM.
 */
#define CORE_ARCH_ARM_64 2

/**
 * @def CORE_ARCH_ARM_32
 * @brief Architecture identifier for 32-bit ARM.
 */
#define CORE_ARCH_ARM_32 1

/**
 * @def CORE_ARCH_UNKNOWN
 * @brief Architecture identifier for unknown architectures.
 */
#define CORE_ARCH_UNKNOWN 0

#ifndef _ARCH
#if defined(__GNUC__)
   #if defined(__x86_64__)
      /**
       * @def _ARCH
       * @brief Detects the 64-bit CPU architecture.
       */
      #define _ARCH CORE_ARCH_CPU_64  // Détecte l'architecture CPU 64 bits
   #elif defined(__aarch64__)
      /**
       * @def _ARCH
       * @brief Detects the 64-bit ARM architecture.
       */
      #define _ARCH CORE_ARCH_ARM_64  // Détecte l'architecture ARM 64 bits
   #elif defined(__i386__)
      /**
       * @def _ARCH
       * @brief Detects the 32-bit CPU architecture.
       */
      #define _ARCH CORE_ARCH_CPU_32  // Détecte l'architecture CPU 32 bits
   #elif defined(__arm__)
      /**
       * @def _ARCH
       * @brief Detects the 64-bit ARM architecture.
       */
      #define _ARCH CORE_ARCH_ARM_64  // Détecte l'architecture ARM 64 bits
   #else
      /**
       * @def _ARCH
       * @brief Unknown architecture.
       */
      #define _ARCH CORE_ARCH_UNKNOWN  // Architecture inconnue
   #endif
#else
   #if defined(_M_IX86)
      /**
       * @def _ARCH
       * @brief Detects the 32-bit CPU architecture.
       */
      #define _ARCH CORE_ARCH_CPU_32  // Détecte l'architecture CPU 32 bits
   #elif defined(_M_ARM64)
      /**
       * @def _ARCH
       * @brief Detects the 64-bit ARM architecture.
       */
      #define _ARCH CORE_ARCH_ARM_64  // Détecte l'architecture ARM 64 bits
   #elif defined(_M_X64)
      /**
       * @def _ARCH
       * @brief Detects the 64-bit CPU architecture.
       */
      #define _ARCH CORE_ARCH_CPU_64  // Détecte l'architecture CPU 64 bits
   #elif defined(_M_ARM)
      /**
       * @def _ARCH
       * @brief Detects the 32-bit ARM architecture.
       */
      #define _ARCH CORE_ARCH_ARM_32  // Détecte l'architecture ARM 32 bits
   #else
      /**
       * @def _ARCH
       * @brief Unknown architecture.
       */
      #define _ARCH CORE_ARCH_UNKNOWN  // Architecture inconnue
   #endif
#endif
#endif

/* ========================================================================= */

/**
 * @def CORE_ENVIRONMENT_GNU
 * @brief Environment identifier for GNU.
 */
#define CORE_ENVIRONMENT_GNU 6

/**
 * @def CORE_ENVIRONMENT_WASM
 * @brief Environment identifier for WebAssembly.
 */
#define CORE_ENVIRONMENT_WASM 5

/**
 * @def CORE_ENVIRONMENT_MSYS2
 * @brief Environment identifier for MSYS2.
 */
#define CORE_ENVIRONMENT_MSYS2 4

/**
 * @def CORE_ENVIRONMENT_MINGW
 * @brief Environment identifier for MinGW.
 */
#define CORE_ENVIRONMENT_MINGW 3

/**
 * @def CORE_ENVIRONMENT_CYWIN
 * @brief Environment identifier for Cygwin.
 */
#define CORE_ENVIRONMENT_CYWIN 2

/**
 * @def CORE_ENVIRONMENT_UNKNOWN
 * @brief Environment identifier for unknown environments.
 */
#define CORE_ENVIRONMENT_UNKNOWN 0

#ifndef _ENVIRONMENT
#elif defined(__EMSCRIPTEN__)
   /**
    * @def _ENVIRONMENT
    * @brief Detects the WebAssembly environment.
    */
   #define _ENVIRONMENT CORE_ENVIRONMENT_WASM  // Détecte l'environnement WebAssembly
#if defined(__MSYS__)
   /**
    * @def _ENVIRONMENT
    * @brief Detects the MSYS2 environment.
    */
   #define _ENVIRONMENT CORE_ENVIRONMENT_MSYS2  // Détecte l'environnement MSYS2
#elif defined(__CYGWIN__)
   /**
    * @def _ENVIRONMENT
    * @brief Detects the Cygwin environment.
    */
   #define _ENVIRONMENT CORE_ENVIRONMENT_CYWIN  // Détecte l'environnement Cygwin
#elif defined(__MINGW32__) || defined(__MINGW64__)
   /**
    * @def _ENVIRONMENT
    * @brief Detects the MinGW environment.
    */
   #define _ENVIRONMENT CORE_ENVIRONMENT_MINGW  // Détecte l'environnement MinGW
#elif defined(__GNUC__)
   /**
    * @def _ENVIRONMENT
    * @brief Detects the GNU environment.
    */
   #define _ENVIRONMENT CORE_ENVIRONMENT_GNU    // Détecte l'environnement GNU
#else
   /**
    * @def _ENVIRONMENT
    * @brief Unknown environment.
    */
   #define _ENVIRONMENT CORE_ENVIRONMENT_UNKNOWN  // Environnement inconnu
#endif
#endif

/* ========================================================================= */

/**
 * @def CORE_POLL_WPOLL
 * @brief Polling type identifier for WPOLL.
 */
#define CORE_POLL_WPOLL 3

/**
 * @def CORE_POLL_KPOLL
 * @brief Polling type identifier for KPOLL.
 */
#define CORE_POLL_KPOLL 2

/**
 * @def CORE_POLL_EPOLL
 * @brief Polling type identifier for EPOLL.
 */
#define CORE_POLL_EPOLL 1

/**
 * @def CORE_POLL_POLL
 * @brief Polling type identifier for POLL.
 */
#define CORE_POLL_POLL 0

#ifndef _POLL
#if _OS == CORE_OS_WINDOWS
   /**
    * @def _POLL
    * @brief Uses WPOLL for Windows.
    */
   #define _POLL CORE_POLL_WPOLL  // Utilise WPOLL pour Windows
#elif _OS == CORE_OS_APPLE
   /**
    * @def _POLL
    * @brief Uses KPOLL for Apple.
    */
   #define _POLL CORE_POLL_KPOLL  // Utilise KPOLL pour Apple
#elif _OS == CORE_OS_FRBSD
   /**
    * @def _POLL
    * @brief Uses KPOLL for FreeBSD.
    */
   #define _POLL CORE_POLL_KPOLL  // Utilise KPOLL pour FreeBSD
#elif _OS == CORE_OS_LINUX
   /**
    * @def _POLL
    * @brief Uses EPOLL for Linux.
    */
   #define _POLL CORE_POLL_EPOLL  // Utilise EPOLL pour Linux
#else
   /**
    * @def _POLL
    * @brief Uses POLL by default.
    */
   #define _POLL CORE_POLL_POLL   // Utilise POLL par défaut
#endif
#endif

/* ========================================================================= */

/**
 * @def elif
 * @brief Shortcut for else if.
 */
#define elif else if

/* ========================================================================= */

/**
 * @typedef u8
 * @brief Unsigned 8-bit integer.
 */
typedef unsigned char u8;

/**
 * @typedef s8
 * @brief Signed 8-bit integer.
 */
typedef signed char s8;

/**
 * @typedef u16
 * @brief Unsigned 16-bit integer.
 */
typedef unsigned short int u16;

/**
 * @typedef s16
 * @brief Signed 16-bit integer.
 */
typedef signed short int s16;

/**
 * @typedef u32
 * @brief Unsigned 32-bit integer.
 */
typedef unsigned int u32;

/**
 * @typedef s32
 * @brief Signed 32-bit integer.
 */
typedef signed int s32;

#if __WORDSIZE >= 64
/**
 * @typedef u64
 * @brief Unsigned 64-bit integer.
 */
typedef unsigned long int u64;

/**
 * @typedef s64
 * @brief Signed 64-bit integer.
 */
typedef signed long int s64;
#else
__extension__
/**
 * @typedef u64
 * @brief Unsigned 64-bit integer.
 */
typedef unsigned long long int u64;

__extension__
/**
 * @typedef s64
 * @brief Signed 64-bit integer.
 */
typedef signed long long int s64;
#endif

/**
 * @typedef f32
 * @brief Low-precision f64ing point type, 4 bytes or 32 bits on almost all systems.
 */
typedef float f32;

/**
 * @typedef f64
 * @brief Standard precision f64ing point type, 8 bytes or 64 bits on almost all systems.
 */
typedef double f64;

/**
 * @typedef ld
 * @brief Floating point type of standard or extended precision.
 * In practice, depending on the system, from double precision to quadruple precision.
 */
typedef long double ld;

/**
 * @typedef wchar
 */
typedef wchar_t wchar;

/**
 * @typedef uchar
 */
typedef unsigned char uchar;

/**
 * @typedef uchar16
 */
typedef unsigned short uchar16;

/**
 * @typedef uchar32
 */
typedef unsigned int uchar32;

/**
 * @typedef schar
 */
typedef signed char schar;

/**
 * @typedef schar16
 */
typedef signed short schar16;

/**
 * @typedef schar32
 */
typedef signed int schar32;

/* ========================================================================= */

/**
 * @def rand_range(A, B)
 * @brief Generate a random number within a specified range.
 * @param A The minimum value.
 * @param B The maximum value.
 */
#define rand_range(A, B) clamp(rand() % B, A, B)

/**
 * @brief Returns the minimum of two values.
 * @tparam T The type of the values.
 * @param min The first value.
 * @param max The second value.
 * @return The minimum value.
 */
template< class T >
T min(const T& min, const T& max) {
   return min < max ? min : max;
}

/**
 * @brief Returns the maximum of two values.
 * @tparam T The type of the values.
 * @param min The first value.
 * @param max The second value.
 * @return The maximum value.
 */
template< class T >
T max(const T& min, const T& max) {
   return max > min ? max : min;
}

/**
 * @brief Clamps a value between a minimum and a maximum.
 * @tparam T The type of the values.
 * @param val The value to clamp.
 * @param _min The minimum value.
 * @param _max The maximum value.
 * @return The clamped value.
 */
template< class T >
T clamp(const T& val, const T& _min, const T& _max) {
   return max(_min, min(_max, val));
}

#endif /* CORE_COROUTINE_HPP */