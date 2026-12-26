// WIN32 libc-shim: the Win32 ELF loader resolves guest libc/pthread
// calls through win32/host_wrappers_win32.cpp (host_symbol), so the
// Bionic-compat symbol table is empty here. Only the filesystem
// rewrite table and the error handler need to exist for the client.
#include <libc_shim.h>

#include <cstdio>
#include <cstdlib>
#include <cstdarg>

namespace shim {

std::vector<std::pair<std::string, std::string>> rewrite_filesystem_access;

std::vector<shimmed_symbol> get_shimmed_symbols() {
    return {};
}

[[noreturn]] void handle_runtime_error(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    std::vfprintf(stderr, fmt, ap);
    va_end(ap);
    std::exit(1);
}

}
