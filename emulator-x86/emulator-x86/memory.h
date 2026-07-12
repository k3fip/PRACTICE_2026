#pragma once

#include <cstdint>
#include <array>
#include <string>

class MemoryBus
{
public:
    static constexpr uint32_t MEMORY_SIZE = 1024 * 1024;

    MemoryBus();

    uint8_t  ReadByte(uint32_t addr) const;
    void     WriteByte(uint32_t addr, uint8_t value);
    uint16_t ReadWord(uint32_t addr) const;
    void     WriteWord(uint32_t addr, uint16_t value);
    uint32_t ReadDword(uint32_t addr) const;
    void     WriteDword(uint32_t addr, uint32_t value);

    uint32_t Translate(uint16_t segment, uint32_t offset) const;
    bool     LoadBinary(const std::string& filename, uint32_t address);
    void     Clear();

private:
    std::array<uint8_t, MEMORY_SIZE> m_ram;
};