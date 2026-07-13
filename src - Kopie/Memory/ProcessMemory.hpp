#pragma once
#include <windows.h>
#include <string>
#include <string_view>
#include <cstdint>
#include <TlHelp32.h>

// ⚠ Memory access logic REMOVED for public release.
// All read/write functions are stubbed. No actual process interaction occurs.
// To make this functional, replace the stubs with real OpenProcess / ReadProcessMemory calls
// and obtain valid offsets from cs2-dumper or similar tools.

namespace memory {

class ProcessMemory final {
public:
    ProcessMemory() = default;
    ~ProcessMemory() noexcept {}

    ProcessMemory(const ProcessMemory&) = delete;
    ProcessMemory& operator=(const ProcessMemory&) = delete;

    [[nodiscard]] bool Attach(std::string_view processName) noexcept {
        return false; // STUBBED
    }

    void Disconnect() noexcept {}

    [[nodiscard]] uintptr_t GetModuleBase(std::string_view moduleName) const noexcept {
        return 0; // STUBBED
    }

    template <typename T>
    [[nodiscard]] T Read(uintptr_t address) const noexcept {
        return T{}; // STUBBED
    }

    [[nodiscard]] bool Read(uintptr_t address, char* buffer, size_t size) const noexcept {
        return false; // STUBBED
    }

    template <size_t N>
    [[nodiscard]] bool Read(uintptr_t address, char (&buffer)[N]) const noexcept {
        return false; // STUBBED
    }

    template <typename T>
    [[nodiscard]] bool ReadArray(uintptr_t address, T* buffer, size_t count) const noexcept {
        return false; // STUBBED
    }

    template <typename T>
    [[nodiscard]] bool Write(uintptr_t address, const T& value) const noexcept {
        return false; // STUBBED
    }

    [[nodiscard]] HANDLE Handle() const noexcept { return nullptr; }
};

}

