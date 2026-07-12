#include "cpu.h"
#include "memory.h"
#include "opcodes.h"
#include <iostream>
#include <string>
#include <iomanip>
#include <memory>  

using namespace Constants;

void PrintHelp()
{
    std::cout << "\n=== x86 Emulator Controls ===" << std::endl;
    std::cout << "  Enter  - Execute one instruction" << std::endl;
    std::cout << "  r      - Reset CPU" << std::endl;
    std::cout << "  d      - Dump registers and flags" << std::endl;
    std::cout << "  m      - Dump memory (first 256 bytes)" << std::endl;
    std::cout << "  q      - Quit" << std::endl;
    std::cout << "  h      - Show this help" << std::endl;
}

void DumpMemory(const MemoryBus& memory, uint32_t start, uint32_t length)
{
    std::cout << "\n=== Memory Dump (0x" << std::hex << start << " - 0x" << start + length << ") ===" << std::endl;
    for (uint32_t i = 0; i < length; i += 16)
    {
        std::cout << std::hex << std::setw(8) << std::setfill('0') << start + i << ": ";
        for (uint32_t j = 0; j < 16 && i + j < length; ++j)
        {
            std::cout << std::setw(2) << std::setfill('0') << static_cast<int>(memory.ReadByte(start + i + j)) << " ";
            if (j == 7)
                std::cout << " ";
        }
        std::cout << std::endl;
    }
}

void LoadTestProgram(MemoryBus& memory)
{
    uint32_t addr = CPU::DEFAULT_OFFSET;

    // MOV AH, 0x0E
    memory.WriteByte(addr++, Opcodes::MOV_AH_IMM8);
    memory.WriteByte(addr++, VIDEO_TELETYPE);

    // MOV AL, 'A'
    memory.WriteByte(addr++, Opcodes::MOV_AL_IMM8);
    memory.WriteByte(addr++, 'A');

    // INT 0x10
    memory.WriteByte(addr++, Opcodes::INT);
    memory.WriteByte(addr++, INT_BIOS_VIDEO);

    // HLT
    memory.WriteByte(addr++, Opcodes::HLT);
}

int main(int argc, char* argv[])
{
    std::cout << "=== x86-32 Real Mode Emulator (Educational) ===" << std::endl;

    auto memory = std::make_unique<MemoryBus>();
    auto cpu = std::make_unique<CPU>(memory.get());


    if (argc > 1)
    {
        std::string filename = argv[1];
        std::cout << "Loading program: " << filename << std::endl;
        cpu->LoadProgram(filename, CPU::DEFAULT_SEGMENT, CPU::DEFAULT_OFFSET);
    }
    else
    {
        std::cout << "Loading test program..." << std::endl;
        LoadTestProgram(*memory);
        cpu->LoadProgram("", CPU::DEFAULT_SEGMENT, CPU::DEFAULT_OFFSET);
    }

    PrintHelp();
    cpu->DumpState();

    std::string command;
    bool running = true;

    while (running)
    {
        std::cout << "\n> ";
        std::getline(std::cin, command);

        if (command.empty())
        {
            if (!cpu->Step())
                std::cout << "Execution stopped." << std::endl;
            cpu->DumpState();
        }
        else if (command == "r")
        {
            cpu->Reset();
            std::cout << "CPU Reset." << std::endl;
            cpu->DumpState();
        }
        else if (command == "d")
        {
            cpu->DumpState();
        }
        else if (command == "m")
        {
            DumpMemory(*memory, CPU::DEFAULT_OFFSET, 64);
        }
        else if (command == "h")
        {
            PrintHelp();
        }
        else if (command == "q")
        {
            running = false;
            std::cout << "Goodbye!" << std::endl;
        }
        else
        {
            std::cout << "Unknown command: " << command << std::endl;
        }
    }

    return 0;
}