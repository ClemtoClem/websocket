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

class File {
protected:
    struct HOLD {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        HANDLE fd = INVALID_HANDLE_VALUE;
        OVERLAPPED ov;
        #elif _KERNEL == CORE_KERNEL_POSIX
        int fd = -1;
        #endif
        u64 range[2] = { 0, 0 };
        s32 state = 0;
        s32 feof = 1;
        Pointer<char> buffer;
        String borrow;
    };

    Pointer<HOLD> hold_ = new HOLD();

    /* --------------------------------------------------------------------- */

    #if _KERNEL == CORE_KERNEL_WINDOWS
    Pointer<u32> get_fd_flag(const String& flag) {
        Pointer<u32> fg({ 0x00, FILE_SHARE_READ|FILE_SHARE_WRITE, 0x00, FILE_FLAG_OVERLAPPED });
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
    u32 get_fd_flag(const String& flag) {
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
        s32 flags = fcntl(hold_->fd, F_GETFL, 0);
        return fcntl(hold_->fd, F_SETFL, flags | O_NONBLOCK);
        #endif
    }

    /* --------------------------------------------------------------------- */

    virtual bool is_blocked(const bool& x, DWORD& c) const noexcept {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        if (x || c != 0) { return 0; }
        if (GetOverlappedResult(hold_->fd, &hold_->ov, &c, 0)) {
            hold_->ov.Offset += c;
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
    File() noexcept {}

    /*Event<>          onUnpipe;
    Event<>          onResume;
    Event<except_t>  onError;
    Event<>          onDrain;
    Event<>          onClose;
    Event<>          onStop;
    Event<>          onOpen;
    Event<>          onPipe;
    Event<String>  onData;*/

    /* --------------------------------------------------------------------- */

    virtual ~File() noexcept {
        if (hold_.count() > 1) { return; }
        free();
    }

    /* --------------------------------------------------------------------- */

    File(const String& path, const String& mode, const u64& _size = CHUNK_SIZE) {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        auto fg = get_fd_flag(mode);
        hold_->fd = CreateFileA(path.get(), fg[0], fg[1], NULL, fg[2], fg[3], NULL);
        if (hold_->fd == INVALID_HANDLE_VALUE) {
            stdio::cerr("such file or directory does not exist");
        }
        #elif _KERNEL == CORE_KERNEL_POSIX
        hold_->fd = open(path.data(), get_fd_flag(mode), 0644);
        if (hold_->fd < 0) {
            stdio::cerr("such file or directory does not exist");
        }
        #endif
        set_nonblocking_mode();
        set_buffer_size(_size);
    }

    #if _KERNEL == CORE_KERNEL_WINDOWS
    File(const HANDLE& fd, const u64& _size = CHUNK_SIZE) {
        if (fd == INVALID_HANDLE_VALUE) {
            stdio::cerr("such file or directory does not exist");
        }
        hold_->fd = fd;
        set_nonblocking_mode();
        set_buffer_size(_size);
    }
    #elif _KERNEL == CORE_KERNEL_POSIX
    File(const s32& fd, const u64& _size = CHUNK_SIZE) {
        if (fd < 0) {
            stdio::cerr("such file or directory does not exist");
        }
        hold_->fd = fd;
        set_nonblocking_mode();
        set_buffer_size(_size);
    }
     #endif

    /* --------------------------------------------------------------------- */

    bool is_closed() const noexcept { return hold_->state < 0 || is_feof() || hold_->fd == #if _KERNEL == CORE_KERNEL_WINDOWS INVALID_HANDLE_VALUE #elif _KERNEL == CORE_KERNEL_POSIX -1 #endif; }
    bool is_feof() const noexcept { return hold_->feof <= 0 && hold_->feof != -2; }
    bool is_available() const noexcept { return hold_->state >= 0 && !is_closed(); }

    /* --------------------------------------------------------------------- */

    void resume() const noexcept { if (hold_->state == 0) { return; } hold_->state = 0; /*onResume.emit();*/ }
    void close() const noexcept { if (hold_->state < 0) { return; } hold_->state = -1; /*onDrain.emit();*/ }
    void stop() const noexcept { if (hold_->state == -3) { return; } hold_->state = -3; /*onStop.emit();*/ }
    void reset() const noexcept { if (hold_->state != -2) { return; } resume(); pos(0); }
    void flush() const noexcept { hold_->buffer.fill(0); }

    /* --------------------------------------------------------------------- */

    void set_range(u64 x, u64 y) const noexcept { hold_->range[0] = x; hold_->range[1] = y; }
    u64* get_range() const noexcept { return hold_ == nullptr ? nullptr : hold_->range; }
    s32 get_state() const noexcept { return hold_ == nullptr ? -1 : hold_->state; }
    #if _KERNEL == CORE_KERNEL_WINDOWS
    HANDLE get_fd() const noexcept { return hold_ == nullptr ? nullptr : hold_->fd; }
    #elif _KERNEL == CORE_KERNEL_POSIX
    s32 get_fd() const noexcept { return hold_ == nullptr ? -1 : hold_->fd; }
    #endif

    /* --------------------------------------------------------------------- */

    void set_borrow(const String& brr) const noexcept { hold_->borrow = brr; }
    u64 get_borrow_size() const noexcept { return hold_->borrow.size(); }
    char* get_borrow_data() const noexcept { return hold_->borrow.data(); }
    void del_borrow() const noexcept { hold_->borrow.clear(); }
    String& get_borrow() const noexcept { return hold_->borrow; }

    /* --------------------------------------------------------------------- */

    u64 get_buffer_size() const noexcept { return hold_->buffer.size(); }
    char* get_buffer_data() const noexcept { return hold_->buffer.data(); }
    Pointer<char>& get_buffer() const noexcept { return hold_->buffer; }

    /* --------------------------------------------------------------------- */

    u64 pos(u64 _pos) const noexcept {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        hold_->ov.Offset = _pos;
        return _pos;
        #elif _KERNEL == CORE_KERNEL_POSIX
        auto _npos = lseek(hold_->fd, _pos, SEEK_SET);
        return _npos < 0 ? 0 : _npos;
        #endif
    }

    u64 size() const noexcept {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        LARGE_INTEGER size;
        while (!GetFileSizeEx(hold_->fd, &size)) { stdio::next(); }
        return size.QuadPart;
        #elif _KERNEL == CORE_KERNEL_POSIX
        auto curr = pos();
        if (lseek(hold_->fd, 0, SEEK_END) < 0) return 0;
        u64 size = lseek(hold_->fd, 0, SEEK_END);
        pos(curr);
        return size;
        #endif
    }

    u64 pos() const noexcept {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        return hold_->ov.Offset;
        #elif _KERNEL == CORE_KERNEL_POSIX
        auto _npos = lseek(hold_->fd, 0, SEEK_CUR);
        return _npos < 0 ? 0 : _npos;
        #endif
    }

    /* --------------------------------------------------------------------- */

    virtual u64 set_buffer_size(u64 _size) const noexcept {
        hold_->buffer = Pointer<char>(_size);
        return _size;
    }

    /* --------------------------------------------------------------------- */

    virtual void free() const noexcept {
        if (hold_->state == -3 && hold_.count() > 1) { resume(); return; }
        if (hold_->state == -2) { return; }
        close();
        hold_->state = -2;
        #if _KERNEL == CORE_KERNEL_WINDOWS
        CloseHandle(hold_->fd);
        #elif _KERNEL == CORE_KERNEL_POSIX
        if (hold_->fd >= 3) { ::close(hold_->fd); }
        #endif
        //onClose.emit();
    }

    /* --------------------------------------------------------------------- */

    char read_char() const noexcept { return read(1)[0]; }

    String read_until(char ch) const noexcept {
        auto gen = core::_file_::until();
        while (gen(this, ch) == 1) { stdio::next(); }
        return gen.data;
    }

    String read_line() const noexcept {
        auto gen = core::_file_::line();
        while (gen(this) == 1) { stdio::next(); }
        return gen.data;
    }

    /* --------------------------------------------------------------------- */

    String read(u64 size = CHUNK_SIZE) const noexcept {
        auto gen = core::_file_::read();
        while (gen(this, size) == 1) { stdio::next(); }
        return gen.data;
    }

    u64 write(const String& msg) const noexcept {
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
        hold_->feof = ReadFile(hold_->fd, bf, sx, &c, &hold_->ov);
        hold_->feof = is_blocked(hold_->feof, c) ? -2 : c;
        if (hold_->feof <= 0 && hold_->feof != -2) { close(); }
        return hold_->feof;
        #elif _KERNEL == CORE_KERNEL_POSIX
        hold_->feof = ::read(hold_->fd, bf, sx);
        hold_->feof = is_blocked(hold_->feof) ? -2 : hold_->feof;
        if (hold_->feof <= 0 && hold_->feof != -2) { close(); }
        return hold_->feof;
        #endif
    }

    virtual s32 __write(char* bf, const u64& sx) const noexcept {
        if (is_closed()) { return -1; }
        if (sx == 0) { return 0; }
        #if _KERNEL == CORE_KERNEL_WINDOWS
        DWORD c = 0;
        hold_->feof = WriteFile(hold_->fd, bf, sx, &c, &hold_->ov);
        hold_->feof = is_blocked(hold_->feof, c) ? -2 : c;
        if (hold_->feof <= 0 && hold_->feof != -2) { close(); }
        return hold_->feof;
        #elif _KERNEL == CORE_KERNEL_POSIX
        hold_->feof = ::write(hold_->fd, bf, sx);
        hold_->feof = is_blocked(hold_->feof) ? -2 : hold_->feof;
        if (hold_->feof <= 0 && hold_->feof != -2) { close(); }
        return hold_->feof;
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
