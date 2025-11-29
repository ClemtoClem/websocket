#ifndef CORE_FILE_HPP
#define CORE_FILE_HPP

#include "coroutine.hpp"
#include "ptr.hpp"
#include "string.hpp"
//#include "event.hpp"
//#include "task.hpp"

#if _KERNEL == CORE_KERNEL_WINDOWS
#include <windows.h>
#elif _KERNEL == CORE_KERNEL_POSIX
#include <sys/file.h>
#include <unistd.h>
#include <fcntl.h>
#endif

namespace core {

class file_t {
protected:
    struct OBJECT {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        HANDLE fd = INVALID_HANDLE_VALUE;
        OVERLAPPED ov;
        #elif _KERNEL == CORE_KERNEL_POSIX
        int fd = -1;
        #endif
        u64 range[2] = { 0, 0 };
        s32 state = 0;
        s32 feof = 1;
        ptr_t<char> buffer;
        string_t borrow;
    };

    ptr_t<OBJECT> obj = new OBJECT();

    /* --------------------------------------------------------------------- */

    #if _KERNEL == CORE_KERNEL_WINDOWS
    ptr_t<u32> get_fd_flag(const string_t& flag) {
        ptr_t<u32> fg({ 0x00, FILE_SHARE_READ|FILE_SHARE_WRITE, 0x00, FILE_FLAG_OVERLAPPED });
        if (flag == "r")  { fg[0] |= GENERIC_READ;               fg[2] |= OPEN_EXISTING; }
        if (flag == "w")  { fg[0] |= GENERIC_WRITE;              fg[2] |= CREATE_ALWAYS; }
        if (flag == "a")  { fg[0] |= FILE_APPEND_DATA;           fg[2] |= OPEN_ALWAYS;   }
        if (flag == "r+") { fg[0] |= GENERIC_READ|GENERIC_WRITE; fg[2] |= OPEN_EXISTING; }
        if (flag == "w+") { fg[0] |= GENERIC_READ|GENERIC_WRITE; fg[2] |= OPEN_ALWAYS;   }
        if (flag == "a+") { fg[0] |= FILE_APPEND_DATA;           fg[2] |= OPEN_EXISTING; }
        elif _KERNEL == CORE_KERNEL_POSIX               { fg[0] |= GENERIC_READ|GENERIC_WRITE; fg[2] |= OPEN_EXISTING; }
        return fg;
    }
    #elif _KERNEL == CORE_KERNEL_POSIX
    u32 get_fd_flag(const string_t& flag) {
        u32 _flag = O_NONBLOCK;
        if (flag == "r")  { _flag |= O_RDONLY;                     }
        if (flag == "w")  { _flag |= O_WRONLY | O_CREAT  | O_TRUNC; }
        if (flag == "a")  { _flag |= O_WRONLY | O_APPEND | O_CREAT; }
        if (flag == "r+") { _flag |= O_RDWR   | O_APPEND;          }
        if (flag == "w+") { _flag |= O_RDWR   | O_APPEND | O_CREAT; }
        if (flag == "a+") { _flag |= O_RDWR   | O_APPEND;          }
        elif _KERNEL == CORE_KERNEL_POSIX               { _flag |= O_RDWR   | O_APPEND;          }
        return _flag;
    }
    #endif

    /* --------------------------------------------------------------------- */

    virtual s32 set_nonblocking_mode() const noexcept {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        return 0;
        #elif _KERNEL == CORE_KERNEL_POSIX
        s32 flags = fcntl(obj->fd, F_GETFL, 0);
        return fcntl(obj->fd, F_SETFL, flags | O_NONBLOCK);
        #endif
    }

    /* --------------------------------------------------------------------- */

    virtual bool is_blocked(const bool& x, DWORD& c) const noexcept {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        if (x || c != 0) { return 0; }
        if (GetOverlappedResult(obj->fd, &obj->ov, &c, 0)) {
            obj->ov.Offset += c;
        }
        return GetLastError() == ERROR_IO_INCOMPLETE ? 1 :
               GetLastError() == ERROR_HANDLE_EOF    ? 0 :
               GetLastError() == ERROR_IO_PENDING    ? 1 : c < 0;
        #elif _KERNEL == CORE_KERNEL_POSIX
        auto error = errno;
        if (c < 0) {
            return (error == EWOULDBLOCK || error == EINPROGRESS ||
                    error == EALREADY    || error == EAGAIN);
        }
        return 0;
        #endif
    }

public:
    file_t() noexcept {}

    /*event_t<>          onUnpipe;
    event_t<>          onResume;
    event_t<except_t>  onError;
    event_t<>          onDrain;
    event_t<>          onClose;
    event_t<>          onStop;
    event_t<>          onOpen;
    event_t<>          onPipe;
    event_t<string_t>  onData;*/

    /* --------------------------------------------------------------------- */

    virtual ~file_t() noexcept {
        if (obj.count() > 1) { return; }
        free();
    }

    /* --------------------------------------------------------------------- */

    file_t(const string_t& path, const string_t& mode, const u64& _size = CHUNK_SIZE) {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        auto fg = get_fd_flag(mode);
        obj->fd = CreateFileA(path.get(), fg[0], fg[1], NULL, fg[2], fg[3], NULL);
        if (obj->fd == INVALID_HANDLE_VALUE) {
            stdio::cerr("such file or directory does not exist");
        }
        #elif _KERNEL == CORE_KERNEL_POSIX
        obj->fd = open(path.data(), get_fd_flag(mode), 0644);
        if (obj->fd < 0) {
            stdio::cerr("such file or directory does not exist");
        }
        #endif
        set_nonblocking_mode();
        set_buffer_size(_size);
    }

    #if _KERNEL == CORE_KERNEL_WINDOWS
    file_t(const HANDLE& fd, const u64& _size = CHUNK_SIZE) {
        if (fd == INVALID_HANDLE_VALUE) {
            stdio::cerr("such file or directory does not exist");
        }
        obj->fd = fd;
        set_nonblocking_mode();
        set_buffer_size(_size);
    }
    #elif _KERNEL == CORE_KERNEL_POSIX
    file_t(const s32& fd, const u64& _size = CHUNK_SIZE) {
        if (fd < 0) {
            stdio::cerr("such file or directory does not exist");
        }
        obj->fd = fd;
        set_nonblocking_mode();
        set_buffer_size(_size);
    }
     #endif

    /* --------------------------------------------------------------------- */

    bool is_closed() const noexcept { return obj->state < 0 || is_feof() || obj->fd == #if _KERNEL == CORE_KERNEL_WINDOWS INVALID_HANDLE_VALUE #elif _KERNEL == CORE_KERNEL_POSIX -1 #endif; }
    bool is_feof() const noexcept { return obj->feof <= 0 && obj->feof != -2; }
    bool is_available() const noexcept { return obj->state >= 0 && !is_closed(); }

    /* --------------------------------------------------------------------- */

    void resume() const noexcept { if (obj->state == 0) { return; } obj->state = 0; /*onResume.emit();*/ }
    void close() const noexcept { if (obj->state < 0) { return; } obj->state = -1; /*onDrain.emit();*/ }
    void stop() const noexcept { if (obj->state == -3) { return; } obj->state = -3; /*onStop.emit();*/ }
    void reset() const noexcept { if (obj->state != -2) { return; } resume(); pos(0); }
    void flush() const noexcept { obj->buffer.fill(0); }

    /* --------------------------------------------------------------------- */

    void set_range(u64 x, u64 y) const noexcept { obj->range[0] = x; obj->range[1] = y; }
    u64* get_range() const noexcept { return obj == nullptr ? nullptr : obj->range; }
    s32 get_state() const noexcept { return obj == nullptr ? -1 : obj->state; }
    #if _KERNEL == CORE_KERNEL_WINDOWS
    HANDLE get_fd() const noexcept { return obj == nullptr ? nullptr : obj->fd; }
    #elif _KERNEL == CORE_KERNEL_POSIX
    s32 get_fd() const noexcept { return obj == nullptr ? -1 : obj->fd; }
    #endif

    /* --------------------------------------------------------------------- */

    void set_borrow(const string_t& brr) const noexcept { obj->borrow = brr; }
    u64 get_borrow_size() const noexcept { return obj->borrow.size(); }
    char* get_borrow_data() const noexcept { return obj->borrow.data(); }
    void del_borrow() const noexcept { obj->borrow.clear(); }
    string_t& get_borrow() const noexcept { return obj->borrow; }

    /* --------------------------------------------------------------------- */

    u64 get_buffer_size() const noexcept { return obj->buffer.size(); }
    char* get_buffer_data() const noexcept { return obj->buffer.data(); }
    ptr_t<char>& get_buffer() const noexcept { return obj->buffer; }

    /* --------------------------------------------------------------------- */

    u64 pos(u64 _pos) const noexcept {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        obj->ov.Offset = _pos;
        return _pos;
        #elif _KERNEL == CORE_KERNEL_POSIX
        auto _npos = lseek(obj->fd, _pos, SEEK_SET);
        return _npos < 0 ? 0 : _npos;
        #endif
    }

    u64 size() const noexcept {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        LARGE_INTEGER size;
        while (!GetFileSizeEx(obj->fd, &size)) { stdio::next(); }
        return size.QuadPart;
        #elif _KERNEL == CORE_KERNEL_POSIX
        auto curr = pos();
        if (lseek(obj->fd, 0, SEEK_END) < 0) return 0;
        u64 size = lseek(obj->fd, 0, SEEK_END);
        pos(curr);
        return size;
        #endif
    }

    u64 pos() const noexcept {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        return obj->ov.Offset;
        #elif _KERNEL == CORE_KERNEL_POSIX
        auto _npos = lseek(obj->fd, 0, SEEK_CUR);
        return _npos < 0 ? 0 : _npos;
        #endif
    }

    /* --------------------------------------------------------------------- */

    virtual u64 set_buffer_size(u64 _size) const noexcept {
        obj->buffer = ptr_t<char>(_size);
        return _size;
    }

    /* --------------------------------------------------------------------- */

    virtual void free() const noexcept {
        if (obj->state == -3 && obj.count() > 1) { resume(); return; }
        if (obj->state == -2) { return; }
        close();
        obj->state = -2;
        #if _KERNEL == CORE_KERNEL_WINDOWS
        CloseHandle(obj->fd);
        #elif _KERNEL == CORE_KERNEL_POSIX
        if (obj->fd >= 3) { ::close(obj->fd); }
        #endif
        //onClose.emit();
    }

    /* --------------------------------------------------------------------- */

    char read_char() const noexcept { return read(1)[0]; }

    string_t read_until(char ch) const noexcept {
        auto gen = core::_file_::until();
        while (gen(this, ch) == 1) { stdio::next(); }
        return gen.data;
    }

    string_t read_line() const noexcept {
        auto gen = core::_file_::line();
        while (gen(this) == 1) { stdio::next(); }
        return gen.data;
    }

    /* --------------------------------------------------------------------- */

    string_t read(u64 size = CHUNK_SIZE) const noexcept {
        auto gen = core::_file_::read();
        while (gen(this, size) == 1) { stdio::next(); }
        return gen.data;
    }

    u64 write(const string_t& msg) const noexcept {
        auto gen = core::_file_::write();
        while (gen(this, msg) == 1) { stdio::next(); }
        return gen.data;
    }

    /* --------------------------------------------------------------------- */

    virtual s32 _read(char* bf, const u64& sx) const noexcept { return __read(bf, sx); }

    virtual s32 _write(char* bf, const u64& sx) const noexcept { return __write(bf, sx); }

    /* --------------------------------------------------------------------- */

    virtual s32 __read(char* bf, const u64& sx) const noexcept {
        if (is_closed()) { return -1; }
        if (sx == 0) { return 0; }
        #if _KERNEL == CORE_KERNEL_WINDOWS
        DWORD c = 0;
        obj->feof = ReadFile(obj->fd, bf, sx, &c, &obj->ov);
        obj->feof = is_blocked(obj->feof, c) ? -2 : c;
        if (obj->feof <= 0 && obj->feof != -2) { close(); }
        return obj->feof;
        #elif _KERNEL == CORE_KERNEL_POSIX
        obj->feof = ::read(obj->fd, bf, sx);
        obj->feof = is_blocked(obj->feof) ? -2 : obj->feof;
        if (obj->feof <= 0 && obj->feof != -2) { close(); }
        return obj->feof;
        #endif
    }

    virtual s32 __write(char* bf, const u64& sx) const noexcept {
        if (is_closed()) { return -1; }
        if (sx == 0) { return 0; }
        #if _KERNEL == CORE_KERNEL_WINDOWS
        DWORD c = 0;
        obj->feof = WriteFile(obj->fd, bf, sx, &c, &obj->ov);
        obj->feof = is_blocked(obj->feof, c) ? -2 : c;
        if (obj->feof <= 0 && obj->feof != -2) { close(); }
        return obj->feof;
        #elif _KERNEL == CORE_KERNEL_POSIX
        obj->feof = ::write(obj->fd, bf, sx);
        obj->feof = is_blocked(obj->feof) ? -2 : obj->feof;
        if (obj->feof <= 0 && obj->feof != -2) { close(); }
        return obj->feof;
        #endif
    }

    /* --------------------------------------------------------------------- */

    bool _write_(char* bf, const u64& sx, u64& sy) const noexcept {
        if (sx == 0 || is_closed()) { return 1; }
        while (sy < sx) {
            s32 c = __write(bf + sy, sx - sy);
            if (c <= 0 && c != -2) { return 0; }
            if (c > 0) { sy += c; continue; }
            return 1;
        }
        return 0;
    }

    bool _read_(char* bf, const u64& sx, u64& sy) const noexcept {
        if (sx == 0 || is_closed()) { return 1; }
        while (sy < sx) {
            s32 c = __read(bf + sy, sx - sy);
            if (c <= 0 && c != -2) { return 0; }
            if (c > 0) { sy += c; continue; }
            return 1;
        }
        return 0;
    }
};

}

#endif /* CORE_FILE_HPP */
