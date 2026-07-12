#pragma once

#include <cstdint>
#include <string>
#include "memory.h"
#include "opcodes.h"

enum Flags : uint32_t
{
    FLAG_CF = 1 << 0,
    FLAG_PF = 1 << 2,
    FLAG_AF = 1 << 4,
    FLAG_ZF = 1 << 6,
    FLAG_SF = 1 << 7,
    FLAG_TF = 1 << 8,
    FLAG_IF = 1 << 9,
    FLAG_DF = 1 << 10,
    FLAG_OF = 1 << 11
};

class CPU
{
public:
    static constexpr uint16_t DEFAULT_SEGMENT = 0x0000;
    static constexpr uint32_t DEFAULT_OFFSET = 0x7C00;

    CPU(MemoryBus* memory);

    void LoadProgram(const std::string& filename, uint16_t segment = DEFAULT_SEGMENT, uint32_t offset = DEFAULT_OFFSET);
    bool Step();
    void Run(uint64_t steps = 0);
    void Reset();
    void DumpState() const;
    void DumpRegisters() const;
    void DumpFlags() const;

    // Включить/выключить отладочный режим
    void SetDebugMode(bool enabled) { m_debugMode = enabled; }

private:
    struct Registers
    {
        uint32_t eax, ebx, ecx, edx;
        uint32_t esi, edi, ebp, esp;
        uint16_t cs, ds, ss, es, fs, gs;
        uint32_t eip;
        uint32_t eflags;
    };

    Registers m_regs;
    MemoryBus* m_memory;
    uint64_t m_instructionCount;
    bool m_halted;
    bool m_debugMode;  // Новый флаг для отладки

    // Доступ к регистрам
    uint8_t  GetReg8(uint8_t index) const;
    void     SetReg8(uint8_t index, uint8_t value);
    uint16_t GetReg16(uint8_t index) const;
    void     SetReg16(uint8_t index, uint16_t value);
    uint32_t GetReg32(uint8_t index) const;
    void     SetReg32(uint8_t index, uint32_t value);

    // Работа с флагами
    bool GetFlag(Flags flag) const;
    void SetFlag(Flags flag, bool value);

    // Исполнение инструкций
    void ExecuteINC();
    void ExecuteDEC();
    void ExecutePUSH();
    void ExecutePOP();
    void ExecuteJMP();
    void ExecuteJE();
    void ExecuteJNE();
    void ExecuteINT();
    void ExecuteHLT();
    void ExecuteNOP();
    void ExecuteMOV_R8_IMM8();
    void ExecuteMOV_R32_IMM32();

    void HandleInterrupt(uint8_t intNum);
    std::string Disassemble(uint8_t opcode, uint32_t& operandSize) const;
};