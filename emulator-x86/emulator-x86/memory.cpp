#include "memory.h"
#include <fstream>
#include <iostream>
#include <iomanip>

MemoryBus::MemoryBus()
{
    Clear();
}

void MemoryBus::Clear()
{
    m_ram.fill(0);
}

uint8_t MemoryBus::ReadByte(uint32_t addr) const
{
    if (addr >= MEMORY_SIZE)
    {
        return 0;
    }
    return m_ram[addr];
}

void MemoryBus::WriteByte(uint32_t addr, uint8_t value)
{
    if (addr >= MEMORY_SIZE)
    {
        return;
    }
    m_ram[addr] = value;
}

uint16_t MemoryBus::ReadWord(uint32_t addr) const
{
    return static_cast<uint16_t>(ReadByte(addr) | (ReadByte(addr + 1) << 8));
}

void MemoryBus::WriteWord(uint32_t addr, uint16_t value)
{
    WriteByte(addr, static_cast<uint8_t>(value & 0xFF));
    WriteByte(addr + 1, static_cast<uint8_t>((value >> 8) & 0xFF));
}

uint32_t MemoryBus::ReadDword(uint32_t addr) const
{
    return ReadByte(addr) | (static_cast<uint32_t>(ReadByte(addr + 1)) << 8)
        | (static_cast<uint32_t>(ReadByte(addr + 2)) << 16)
        | (static_cast<uint32_t>(ReadByte(addr + 3)) << 24);
}

void MemoryBus::WriteDword(uint32_t addr, uint32_t value)
{
    WriteByte(addr, static_cast<uint8_t>(value & 0xFF));
    WriteByte(addr + 1, static_cast<uint8_t>((value >> 8) & 0xFF));
    WriteByte(addr + 2, static_cast<uint8_t>((value >> 16) & 0xFF));
    WriteByte(addr + 3, static_cast<uint8_t>((value >> 24) & 0xFF));
}

uint32_t MemoryBus::Translate(uint16_t segment, uint32_t offset) const
{
    return (static_cast<uint32_t>(segment) << 4) + (offset & 0xFFFF);
}

bool MemoryBus::LoadBinary(const std::string& filename, uint32_t address)
{
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open())
    {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return false;
    }

    file.seekg(0, std::ios::end);
    size_t size = file.tellg();
    file.seekg(0, std::ios::beg);

    if (address + size > MEMORY_SIZE)
    {
        std::cerr << "Error: File too large for memory" << std::endl;
        return false;
    }

    file.read(reinterpret_cast<char*>(m_ram.data() + address), size);
    file.close();

    std::cout << "Loaded " << size << " bytes at 0x" << std::hex << address << std::endl;
    return true;
}