#ifndef CORE_PIPE_HPP
#define CORE_PIPE_HPP

/* ========================================================================= */

#include "coroutine.hpp"
#include "ptr.hpp"

/* ========================================================================= */

#if _KERNEL == CORE_KERNEL_WINDOWS
#include <windows.h>
#elif _KERNEL == CORE_KERNEL_POSIX
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#endif

/* ========================================================================= */

namespace core {

/**
 * @class pipe_t
 * @brief A class representing a pipe for inter-process communication.
 *
 * This class provides functionality to create, read from, and write to a pipe.
 * It supports both Windows and POSIX systems.
 */
class pipe_t {
public:
    /**
     * @brief Constructs a new pipe.
     *
     * Initializes a pipe for inter-process communication.
     */
    pipe_t() {
#if _KERNEL == CORE_KERNEL_WINDOWS
        if (!CreatePipe(&read_handle, &write_handle, nullptr, 0)) {
            read_handle = nullptr;
            write_handle = nullptr;
        } else {
            SetHandleInformation(read_handle, HANDLE_FLAG_INHERIT, 0);
        }
#elif _KERNEL == CORE_KERNEL_POSIX
        s32 fds[2] = {0, 0};
        if (pipe(fds) == -1) {
            read_fd = -1;
            write_fd = -1;
        } else {
            read_fd = fds[0];
            write_fd = fds[1];
        }
#endif
    }

    /**
     * @brief Destroys the pipe and closes any open handles or file descriptors.
     */
    ~pipe_t() {
        close();
    }

    // Non-copyable
    pipe_t(const pipe_t&) = delete;
    pipe_t& operator=(const pipe_t&) = delete;

    /**
     * @brief Move constructor for pipe_t.
     *
     * @param other The pipe_t object to move from.
     */
    pipe_t(pipe_t&& other) noexcept {
        _move_(type::move(other));
    }

    /**
     * @brief Move assignment operator for pipe_t.
     *
     * @param other The pipe_t object to move from.
     * @return pipe_t& A reference to this pipe_t object.
     */
    pipe_t& operator=(pipe_t&& other) noexcept {
        if (this != &other) {
            close();
            _move_(type::move(other));
        }
        return *this;
    }

    /**
     * @brief Checks if the pipe is open.
     *
     * @return bool True if the pipe is open, false otherwise.
     */
    bool is_open() const {
#if _KERNEL == CORE_KERNEL_WINDOWS
        return read_handle != nullptr && write_handle != nullptr;
#elif _KERNEL == CORE_KERNEL_POSIX
        return read_fd != -1 && write_fd != -1;
#endif
    }

    /**
     * @brief Writes raw data to the pipe.
     *
     * @param data The data to write.
     * @param size The size of the data.
     * @return s64 The number of bytes written, or -1 on error.
     */
    s64 _write(const void* data, u64 size) {
#if _KERNEL == CORE_KERNEL_WINDOWS
        if (!write_handle) return -1;
        DWORD written = 0;
        if (!WriteFile(write_handle, data, static_cast<DWORD>(size), &written, nullptr))
            return -1;
        return static_cast<s64>(written);
#elif _KERNEL == CORE_KERNEL_POSIX
        if (write_fd == -1) return -1;
        s64 bytes;
        do {
            bytes = ::write(write_fd, data, size);
        } while (bytes < 0 && errno == EINTR);
        if (bytes < 0)
            return -1;
        return bytes;
#endif
    }

    /**
     * @brief Reads raw data from the pipe.
     *
     * @param buffer The buffer to read into.
     * @param size The size of the buffer.
     * @return s64 The number of bytes read, or -1 on error.
     */
    s64 _read(void* buffer, u64 size) {
#if _KERNEL == CORE_KERNEL_WINDOWS
        if (!read_handle) return -1;
        DWORD read_bytes = 0;
        BOOL ok = ReadFile(read_handle, buffer, static_cast<DWORD>(size), &read_bytes, nullptr);
        if (ok || GetLastError() == ERROR_BROKEN_PIPE)
		    return static_cast<s64>(read_bytes);
        return -1;
#elif _KERNEL == CORE_KERNEL_POSIX
        if (read_fd == -1) return -1;
        s64 bytes = 0;
        do {
            bytes = ::read(read_fd, buffer, size);
        } while (bytes < 0 && errno == EINTR);
        if (bytes < 0) return -1;
        return bytes;
#endif
    }

    /**
     * @brief Writes data to the pipe.
     *
     * @tparam T The type of data to write.
     * @param data The data to write.
     * @return s64 The number of bytes written, or -1 on error.
     */
    template<typename T>
    s64 write(const ptr_t<T>& data) {
        return _write(data.get(), data.size() * sizeof(T));
    }

    /**
     * @brief Reads data from the pipe.
     *
     * @tparam T The type of data to read.
     * @param buffer The buffer to read into.
     * @return s64 The number of bytes read, or -1 on error.
     */
    template<typename T>
    s64 read(ptr_t<T>& buffer) {
        return _read(buffer.get(), buffer.size() * sizeof(T));
    }

    /**
     * @brief Closes the pipe.
     */
    void close() {
#if _KERNEL == CORE_KERNEL_WINDOWS
        if (read_handle) {
            CloseHandle(read_handle);
            read_handle = nullptr;
        }
        if (write_handle) {
            CloseHandle(write_handle);
            write_handle = nullptr;
        }
#elif _KERNEL == CORE_KERNEL_POSIX
        if (read_fd != -1) {
            ::close(read_fd);
            read_fd = -1;
        }
        if (write_fd != -1) {
            ::close(write_fd);
            write_fd = -1;
        }
#endif
    }



    /**
     * @brief Closes the pipe writer.
     */
    void close_writer() {
#if _KERNEL == CORE_KERNEL_WINDOWS
        if (write_handle) {
            CloseHandle(write_handle);
            write_handle = nullptr;
        }
#elif _KERNEL == CORE_KERNEL_POSIX
        if (write_fd != -1) {
            ::close(write_fd);
            write_fd = -1;
        }
#endif
    }

    /**
     * @brief Closes the pipe reader.
     */
    void close_reader() {
#if _KERNEL == CORE_KERNEL_WINDOWS
        if (read_handle) {
            CloseHandle(read_handle);
            read_handle = nullptr;
        }
#elif _KERNEL == CORE_KERNEL_POSIX
        if (read_fd != -1) {
            ::close(read_fd);
            read_fd = -1;
        }
#endif
    }

#if _KERNEL == CORE_KERNEL_WINDOWS
    /**
     * @brief Gets the read handle of the pipe.
     *
     * @return HANDLE The read handle.
     */
    HANDLE reader() const { return read_handle; }

    /**
     * @brief Gets the write handle of the pipe.
     *
     * @return HANDLE The write handle.
     */
    HANDLE writer() const { return write_handle; }
#elif _KERNEL == CORE_KERNEL_POSIX
    /**
     * @brief Gets the read file descriptor of the pipe.
     *
     * @return s32 The read file descriptor.
     */
    s32 reader() const { return read_fd; }

    /**
     * @brief Gets the write file descriptor of the pipe.
     *
     * @return s32 The write file descriptor.
     */
    s32 writer() const { return write_fd; }
#endif

private:
    /**
     * @brief Moves the contents of another pipe_t object into this one.
     *
     * @param other The pipe_t object to move from.
     */
    void _move_(pipe_t&& other) {
#if _KERNEL == CORE_KERNEL_WINDOWS
        read_handle = other.read_handle;
        write_handle = other.write_handle;
        other.read_handle = nullptr;
        other.write_handle = nullptr;
#elif _KERNEL == CORE_KERNEL_POSIX
        read_fd = other.read_fd;
        write_fd = other.write_fd;
        other.read_fd = -1;
        other.write_fd = -1;
#endif
    }

#if _KERNEL == CORE_KERNEL_WINDOWS
    HANDLE read_handle = nullptr; /**< The read handle for Windows. */
    HANDLE write_handle = nullptr; /**< The write handle for Windows. */
#elif _KERNEL == CORE_KERNEL_POSIX
    s32 read_fd = -1; /**< The read file descriptor for POSIX. */
    s32 write_fd = -1; /**< The write file descriptor for POSIX. */
#endif
};

}

#endif /* CORE_PIPE_HPP */
