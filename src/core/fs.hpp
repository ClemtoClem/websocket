#ifndef CORE_FS_HPP
#define CORE_FS_HPP

#include "coroutine.hpp"
#include "string.hpp"
#include "file.hpp"
#include "array.hpp"
#include "stdio.hpp"

#include <stdlib.h>

#if _KERNEL == CORE_KERNEL_WINDOWS
    #include <windows.h>
    #define STDIN_FILENO  "CONIN$
    #define STDOUT_FILENO "CONOUT$"
    #define STDERR_FILENO "CONERR$"
#elif _KERNEL == CORE_KERNEL_POSIX
    #include <sys/stat.h>
    #include <dirent.h>
    #include <time.h>
    #define STDIN_FILENO  stdin
    #define STDOUT_FILENO stdout
    #define STDERR_FILENO stderr
#endif

namespace core::fs {

    /**
     * @brief Opens a file in read mode.
     * @param path The path to the file.
     * @param _size The size of the buffer.
     * @return A file_t object opened in read mode.
     */
    file_t readable(const string_t& path, const u64& _size = CHUNK_SIZE) { return file_t(path, file_t::Mode::READ, _size); }

    /**
     * @brief Opens a file in write mode.
     * @param path The path to the file.
     * @param _size The size of the buffer.
     * @return A file_t object opened in write mode.
     */
    file_t writable(const string_t& path, const u64& _size = CHUNK_SIZE) { return file_t(path, file_t::Mode::WRITE, _size); }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Opens the standard output stream.
     * @param _size The size of the buffer.
     * @return A file_t object representing the standard output.
     */
    file_t std_output(const u64& _size=CHUNK_SIZE) { return file_t(STDOUT_FILENO, _size); }

    /**
     * @brief Opens the standard input stream.
     * @param _size The size of the buffer.
     * @return A file_t object representing the standard input.
     */
    file_t std_input(const u64& _size=CHUNK_SIZE) { return file_t(STDIN_FILENO, _size); }

    /**
     * @brief Opens the standard error stream.
     * @param _size The size of the buffer.
     * @return A file_t object representing the standard error.
     */
    file_t std_error(const u64& _size=CHUNK_SIZE) { return file_t(STDERR_FILENO, _size); }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Gets the last modification time of a file.
     * @param path The path to the file.
     * @return The last modification time of the file.
     */
    time_t file_modification_time(const string_t& path) {
        #if _KERNEL == CORE_KERNEL_WINDOWS
            WIN32_FILE_ATTRIBUTE_DATA fileData; ULARGE_INTEGER uli;

            if (!Getfile_tAttributesExA(path.get(),Getfile_tExInfoStandard,&fileData))
               { process::error("Failed to get file last modification time properties"); }

            FILETIME ftModified = fileData.ftLastWriteTime;
            uli.LowPart         = ftModified.dwLowDateTime;
            uli.HighPart        = ftModified.dwHighDateTime;

            return uli.QuadPart / 10000000ULL - 11644473600ULL;
        #elif _KERNEL == CORE_KERNEL_POSIX
            struct stat fileStat; if(stat(path.data(), &fileStat) < 0) {
                stdio::perr("Failed to get file last modification time properties");
            }
            return fileStat.st_mtime;
        #endif
    }

    /**
     * @brief Gets the last access time of a file.
     * @param path The path to the file.
     * @return The last access time of the file.
     */
    time_t file_access_time(const string_t& path) {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        #elif _KERNEL == CORE_KERNEL_POSIX
        struct stat fileStat; if(stat(path.data(), &fileStat) < 0) {
            stdio::perr("Failed to get file last access time properties");
        }
        return fileStat.st_atime;
        #endif
    }

    /**
     * @brief Gets the creation time of a file.
     * @param path The path to the file.
     * @return The creation time of the file.
     */
    time_t file_creation_time(const string_t& path) {
        #if _KERNEL == CORE_KERNEL_WINDOWS
        #elif _KERNEL == CORE_KERNEL_POSIX
        struct stat fileStat; if(stat(path.data(), &fileStat) < 0) {
            stdio::perr("Failed to get file creation time properties");
        }
        return fileStat.st_ctime;
        #endif
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Reads the content of a file.
     * @param path The path to the file.
     * @return The content of the file as a string_t.
     */
    string_t read_file(const string_t& path) {
        string_t s;
        if(path.empty()) { return s; }
        file_t _file(path, file_t::Mode::READ);
        return stream::await(_file);
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Copies a file from source to destination.
     * @param src The source file path.
     * @param des The destination file path.
     * @return true on success, false on failure.
     */
    s32 copy_file(const string_t& src, const string_t& des) {
        if(src.empty() || des.empty()) return -1;
        file_t _file_a (src, file_t::Mode::READ);
        if (!_file_a.is_open()) return false;
        file_t _file_b (des, file_t::Mode::WRITE);
        if (!_file_b.is_open()) return false;

        stream::pipe(_file_a, _file_b);
        return true;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Renames a file.
     * @param oname The old file name.
     * @param nname The new file name.
     * @return 0 on success, -1 on failure.
     */
    s32 rename_file(const string_t& oname, const string_t& nname) {
        if(oname.empty() || nname.empty()) return -1;
        return rename(oname.get(), nname.get());
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Moves a file.
     * @param oname The old file name.
     * @param nname The new file name.
     * @return 0 on success, -1 on failure.
     */
    s32 move_file(const string_t& oname, const string_t& nname) {
        return rename_file(oname, nname);
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Removes a file.
     * @param path The path to the file.
     * @return 0 on success, -1 on failure.
     */
    s32 remove_file(const string_t& path) {
        if(path.empty()) { return -1; }
        return remove(path.get());
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Checks if a file exists.
     * @param path The path to the file.
     * @return True if the file exists, false otherwise.
     */
    bool exists_file(const string_t& path) {
        if (path.empty()) { return 0; }
        file_t(path, file_t::Mode::READ);
        return file.is_open();
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Creates a file.
     * @param path The path to the file.
     * @return true on success, false on failure.
     */
    bool create_file(const string_t& path) {
        if(path.empty()) { return -1; }
        file_t(path, file_t::Mode::READ_WRITE);
        return file.is_open();
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Gets the size of a file.
     * @param path The path to the file.
     * @return The size of the file.
     */
    u64 file_size(const string_t& path) {
        file_t file(path, file_t::Mode::READ);
        if (!file.is_open()) return 0;
        return file.size();
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Writes data to a file.
     * @param path The path to the file.
     * @param data The data to write.
     */
    bool write_file(const string_t& path, const string_t& data) {
        file_t file(path, file_t::Mode::WRITE);
        if (!file.is_open()) return false;
        file.write(data);
        return true;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Appends data to a file.
     * @param path The path to the file.
     * @param data The data to append.
     */
    void append_file(const string_t& path, const string_t& data) {
        file_t file(path, file_t::Mode::APPEND);
        if (!file.is_open()) return false;
        file.write(data);
        return true;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Renames a folder.
     * @param oname The old folder name.
     * @param nname The new folder name.
     * @return 0 on success, -1 on failure.
     */
    s32 rename_folder(const string_t& oname, const string_t& nname) {
        return rename_file(oname, nname);
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Moves a folder.
     * @param oname The old folder name.
     * @param nname The new folder name.
     * @return 0 on success, -1 on failure.
     */
    s32 move_folder(const string_t& oname, const string_t& nname) {
        return rename_file(oname, nname);
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Creates a folder.
     * @param path The path to the folder.
     * @param permission The permission settings for the folder.
     * @return 0 on success, -1 on failure.
     */
    s32 create_folder(const string_t& path, u32 permission=0777) {
        if(path.empty()) { return -1; }
        return mkdir(path.get(), permission);
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Removes a folder.
     * @param path The path to the folder.
     * @return 0 on success, -1 on failure.
     */
    s32 remove_folder(const string_t& path) {
        if(path.empty()) { return -1; }
        return rmdir(path.get());
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Checks if a folder exists.
     * @param path The path to the folder.
     * @return True if the folder exists, false otherwise.
     */
    s32 exists_folder(const string_t& path) {
        if(path.empty()) { return 0; }
        DIR* dir = opendir(path.get());
        if(dir) { return closedir(dir)==0 ? 1 : 0; }
        return 0;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Reads the contents of a folder.
     * @param path The path to the folder.
     * @return An array of strings representing the contents of the folder.
     */
    array_t<string_t> read_folder(const string_t& path) {
        if(path.empty()) return { 0, "" };
        DIR* dir = opendir(path.get()); struct dirent* entry;

        array_t<string_t> list;

        if (dir) {
            while ((entry = readdir(dir)) != NULL) {
                if (string_t(entry->d_name) == "..") continue;
                if (string_t(entry->d_name) == ".") continue;
                list.push(entry->d_name);
            }
            closedir(dir);
        } else {
            return { 0, "" };
        }
        return list;
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Gets the size of a folder.
     * @param path The path to the folder.
     * @return The size of the folder.
     */
    s64 folder_size(const string_t& path) {
            auto list = read_folder(path);
        return list.size();
    }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Checks if a path is a folder.
     * @param path The path to check.
     * @return True if the path is a folder, false otherwise.
     */
    bool is_folder(const string_t& path) { return exists_folder(path); }

    /**
     * @brief Checks if a path is a file.
     * @param path The path to check.
     * @return True if the path is a file, false otherwise.
     */
    bool is_file(const string_t& path) { return exists_file(path); }

    /* --------------------------------------------------------------------- */

    /**
     * @brief Copies a folder.
     * @param opath The old folder path.
     * @param npath The new folder path.
     * @return 0 on success, -1 on failure.
     */
    s32 copy_folder(const string_t& opath, const string_t& npath) {
        auto cmd = string::format("cp -R %s %s", (char*)opath, (char*)npath);
        return system(cmd.get());
    }

}

#endif /* CORE_FS_HPP */