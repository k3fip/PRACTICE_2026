#include "cpu.h"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <cassert>
#include <thread>
#include <chrono>

using namespace Opcodes;
using namespace Constants;

CPU::CPU(MemoryBus* memory)
    : m_memory(memory)
    , m_instructionCount(0)
    , m_halted(false)
    , m_debugMode(true)
{
    Reset();
}

void CPU::Reset()
{
    m_regs.eax = 0;
    m_regs.ebx = 0;
    m_regs.ecx = 0;
    m_regs.edx = 0;
    m_regs.esi = 0;
    m_regs.edi = 0;
    m_regs.ebp = 0;
    m_regs.esp = 0x7C00; 
    m_regs.cs = 0;
    m_regs.ds = 0;
    m_regs.ss = 0;
    m_regs.es = 0;
    m_regs.fs = 0;
    m_regs.gs = 0;
    m_regs.eip = DEFAULT_OFFSET;
    m_regs.eflags = 0;
    m_halted = false;
    m_instructionCount = 0;
}

// ===== Доступ к регистрам =====

uint8_t CPU::GetReg8(uint8_t index) const
{
    switch (index)
    {
    case 0: return static_cast<uint8_t>(m_regs.eax & 0xFF);
    case 1: return static_cast<uint8_t>(m_regs.ecx & 0xFF);
    case 2: return static_cast<uint8_t>(m_regs.edx & 0xFF);
    case 3: return static_cast<uint8_t>(m_regs.ebx & 0xFF);
    case 4: return static_cast<uint8_t>((m_regs.eax >> 8) & 0xFF);
    case 5: return static_cast<uint8_t>((m_regs.ecx >> 8) & 0xFF);
    case 6: return static_cast<uint8_t>((m_regs.edx >> 8) & 0xFF);
    case 7: return static_cast<uint8_t>((m_regs.ebx >> 8) & 0xFF);
    default: return 0;
    }
}

void CPU::SetReg8(uint8_t index, uint8_t value)
{
    switch (index)
    {
    case 0: m_regs.eax = (m_regs.eax & 0xFFFFFF00) | value; break;
    case 1: m_regs.ecx = (m_regs.ecx & 0xFFFFFF00) | value; break;
    case 2: m_regs.edx = (m_regs.edx & 0xFFFFFF00) | value; break;
    case 3: m_regs.ebx = (m_regs.ebx & 0xFFFFFF00) | value; break;
    case 4: m_regs.eax = (m_regs.eax & 0xFFFF00FF) | (static_cast<uint32_t>(value) << 8); break;
    case 5: m_regs.ecx = (m_regs.ecx & 0xFFFF00FF) | (static_cast<uint32_t>(value) << 8); break;
    case 6: m_regs.edx = (m_regs.edx & 0xFFFF00FF) | (static_cast<uint32_t>(value) << 8); break;
    case 7: m_regs.ebx = (m_regs.ebx & 0xFFFF00FF) | (static_cast<uint32_t>(value) << 8); break;
    default: break;
    }
}

uint16_t CPU::GetReg16(uint8_t index) const
{
    switch (index)
    {
    case 0: return static_cast<uint16_t>(m_regs.eax & 0xFFFF);
    case 1: return static_cast<uint16_t>(m_regs.ecx & 0xFFFF);
    case 2: return static_cast<uint16_t>(m_regs.edx & 0xFFFF);
    case 3: return static_cast<uint16_t>(m_regs.ebx & 0xFFFF);
    case 4: return static_cast<uint16_t>(m_regs.esp & 0xFFFF);
    case 5: return static_cast<uint16_t>(m_regs.ebp & 0xFFFF);
    case 6: return static_cast<uint16_t>(m_regs.esi & 0xFFFF);
    case 7: return static_cast<uint16_t>(m_regs.edi & 0xFFFF);
    default: return 0;
    }
}

void CPU::SetReg16(uint8_t index, uint16_t value)
{
    switch (index)
    {
    case 0: m_regs.eax = (m_regs.eax & 0xFFFF0000) | value; break;
    case 1: m_regs.ecx = (m_regs.ecx & 0xFFFF0000) | value; break;
    case 2: m_regs.edx = (m_regs.edx & 0xFFFF0000) | value; break;
    case 3: m_regs.ebx = (m_regs.ebx & 0xFFFF0000) | value; break;
    case 4: m_regs.esp = (m_regs.esp & 0xFFFF0000) | value; break;
    case 5: m_regs.ebp = (m_regs.ebp & 0xFFFF0000) | value; break;
    case 6: m_regs.esi = (m_regs.esi & 0xFFFF0000) | value; break;
    case 7: m_regs.edi = (m_regs.edi & 0xFFFF0000) | value; break;
    default: break;
    }
}

uint32_t CPU::GetReg32(uint8_t index) const
{
    switch (index)
    {
    case 0: return m_regs.eax;
    case 1: return m_regs.ecx;
    case 2: return m_regs.edx;
    case 3: return m_regs.ebx;
    case 4: return m_regs.esp;
    case 5: return m_regs.ebp;
    case 6: return m_regs.esi;
    case 7: return m_regs.edi;
    default: return 0;
    }
}

void CPU::SetReg32(uint8_t index, uint32_t value)
{
    switch (index)
    {
    case 0: m_regs.eax = value; break;
    case 1: m_regs.ecx = value; break;
    case 2: m_regs.edx = value; break;
    case 3: m_regs.ebx = value; break;
    case 4: m_regs.esp = value; break;
    case 5: m_regs.ebp = value; break;
    case 6: m_regs.esi = value; break;
    case 7: m_regs.edi = value; break;
    default: break;
    }
}

// ===== Флаги =====

bool CPU::GetFlag(Flags flag) const
{
    return (m_regs.eflags & flag) != 0;
}

void CPU::SetFlag(Flags flag, bool value)
{
    if (value)
        m_regs.eflags |= flag;
    else
        m_regs.eflags &= ~flag;
}

// ===== Основной цикл выполнения =====

bool CPU::Step()
{
    if (m_halted)
    {
        if (m_debugMode)
            std::cout << "CPU is halted. Press 'r' to reset." << std::endl;
        return false;
    }

    // Проверка переполнения стека
    if (m_regs.esp < 0x1000 && m_regs.esp > 0xFFF0)
    {
        if (m_debugMode)
            std::cout << "Warning: Stack near overflow! ESP=0x" << std::hex << m_regs.esp << std::endl;
    }

    uint32_t physAddr = m_memory->Translate(m_regs.cs, m_regs.eip);

    // Проверка валидности адреса
    if (physAddr >= MemoryBus::MEMORY_SIZE)
    {
        if (m_debugMode)
            std::cerr << "Error: Invalid address 0x" << std::hex << physAddr << std::endl;
        m_halted = true;
        return false;
    }

    uint8_t opcode = m_memory->ReadByte(physAddr);

    uint32_t currentEip = m_regs.eip;
    m_regs.eip++;

    uint32_t operandSize = 0;
    std::string mnemonic = Disassemble(opcode, operandSize);

    if (m_debugMode)
    {
        std::cout << std::hex << "0x" << std::setw(4) << std::setfill('0') << currentEip
            << ": " << std::setw(12) << std::setfill(' ') << mnemonic
            << "  [0x" << std::setw(2) << static_cast<int>(opcode) << "]";
    }

    bool handled = true;

    // ----- INC -----
    if (opcode >= INC_RANGE_START && opcode <= INC_RANGE_END)
    {
        ExecuteINC();
    }
    // ----- DEC -----
    else if (opcode >= DEC_RANGE_START && opcode <= DEC_RANGE_END)
    {
        ExecuteDEC();
    }
    // ----- PUSH -----
    else if (opcode >= PUSH_RANGE_START && opcode <= PUSH_RANGE_END)
    {
        ExecutePUSH();
    }
    // ----- POP -----
    else if (opcode >= POP_RANGE_START && opcode <= POP_RANGE_END)
    {
        ExecutePOP();
    }
    // ----- MOV r8, imm8 -----
    else if (opcode >= MOV_R8_IMM8_START && opcode <= MOV_R8_IMM8_END)
    {
        ExecuteMOV_R8_IMM8();
    }
    // ----- MOV r32, imm32 -----
    else if (opcode >= MOV_R32_IMM32_START && opcode <= MOV_R32_IMM32_END)
    {
        ExecuteMOV_R32_IMM32();
    }
    // ----- Одиночные опкоды -----
    else
    {
        switch (opcode)
        {
        case JE_REL8:
            ExecuteJE();
            break;

        case JNE_REL8:
            ExecuteJNE();
            break;

        case JMP_REL8:
            ExecuteJMP();
            break;

        case INT:
            ExecuteINT();
            break;

        case HLT:
            ExecuteHLT();
            break;

        case NOP:
            ExecuteNOP();
            break;

        default:
            if (m_debugMode)
                std::cout << " UNKNOWN OPCODE!";
            handled = false;
            m_halted = true;
            break;
        }
    }

    m_instructionCount++;

    if (m_debugMode)
        std::cout << " (EIP=0x" << std::hex << m_regs.eip << ")" << std::endl;

    return handled;
}

void CPU::Run(uint64_t steps)
{
    uint64_t count = 0;
    while (!m_halted && (steps == 0 || count < steps))
    {
        // Защита от бесконечного цикла
        if (count > 1000000)
        {
            std::cout << "Warning: Executed 1,000,000 instructions. Stopping." << std::endl;
            break;
        }
        Step();
        count++;

        // Небольшая задержка для отладки
        if (m_debugMode && steps == 0)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
}

// ===== Реализация инструкций =====

void CPU::ExecuteINC()
{
    uint32_t currentEip = m_regs.eip - 1;
    uint8_t opcode = m_memory->ReadByte(m_memory->Translate(m_regs.cs, currentEip));
    uint8_t regIndex = (opcode - INC_RANGE_START) & 0x07;

    uint32_t value = GetReg32(regIndex);
    value++;
    SetReg32(regIndex, value);

    SetFlag(FLAG_ZF, value == 0);
    SetFlag(FLAG_SF, (value & 0x80000000) != 0);
}

void CPU::ExecuteDEC()
{
    uint32_t currentEip = m_regs.eip - 1;
    uint8_t opcode = m_memory->ReadByte(m_memory->Translate(m_regs.cs, currentEip));
    uint8_t regIndex = (opcode - DEC_RANGE_START) & 0x07;

    uint32_t value = GetReg32(regIndex);
    value--;
    SetReg32(regIndex, value);

    SetFlag(FLAG_ZF, value == 0);
    SetFlag(FLAG_SF, (value & 0x80000000) != 0);
}

void CPU::ExecutePUSH()
{
    uint32_t currentEip = m_regs.eip - 1;
    uint8_t opcode = m_memory->ReadByte(m_memory->Translate(m_regs.cs, currentEip));
    uint8_t regIndex = (opcode - PUSH_RANGE_START) & 0x07;

    // Проверка стека
    if (m_regs.esp < 4)
    {
        if (m_debugMode)
            std::cerr << "Error: Stack overflow in PUSH!" << std::endl;
        m_halted = true;
        return;
    }

    m_regs.esp -= OPERAND_SIZE_32BIT;
    uint32_t physAddr = m_memory->Translate(m_regs.ss, m_regs.esp);

    // Проверка адреса
    if (physAddr < MemoryBus::MEMORY_SIZE)
    {
        m_memory->WriteDword(physAddr, GetReg32(regIndex));
    }
    else
    {
        if (m_debugMode)
            std::cerr << "Error: Invalid stack address in PUSH!" << std::endl;
        m_halted = true;
    }
}

void CPU::ExecutePOP()
{
    uint32_t currentEip = m_regs.eip - 1;
    uint8_t opcode = m_memory->ReadByte(m_memory->Translate(m_regs.cs, currentEip));
    uint8_t regIndex = (opcode - POP_RANGE_START) & 0x07;

    uint32_t physAddr = m_memory->Translate(m_regs.ss, m_regs.esp);

    // Проверка адреса
    if (physAddr < MemoryBus::MEMORY_SIZE)
    {
        uint32_t value = m_memory->ReadDword(physAddr);
        SetReg32(regIndex, value);
        m_regs.esp += OPERAND_SIZE_32BIT;
    }
    else
    {
        if (m_debugMode)
            std::cerr << "Error: Invalid stack address in POP!" << std::endl;
        m_halted = true;
    }
}

void CPU::ExecuteMOV_R8_IMM8()
{
    uint32_t currentEip = m_regs.eip - 1;
    uint8_t opcode = m_memory->ReadByte(m_memory->Translate(m_regs.cs, currentEip));
    uint8_t regIndex = (opcode - MOV_R8_IMM8_START) & 0x07;

    uint32_t physAddr = m_memory->Translate(m_regs.cs, m_regs.eip);
    if (physAddr < MemoryBus::MEMORY_SIZE)
    {
        uint8_t value = m_memory->ReadByte(physAddr);
        m_regs.eip++;
        SetReg8(regIndex, value);
    }
    else
    {
        if (m_debugMode)
            std::cerr << "Error: Invalid address in MOV_R8_IMM8!" << std::endl;
        m_halted = true;
    }
}

void CPU::ExecuteMOV_R32_IMM32()
{
    uint32_t currentEip = m_regs.eip - 1;
    uint8_t opcode = m_memory->ReadByte(m_memory->Translate(m_regs.cs, currentEip));
    uint8_t regIndex = (opcode - MOV_R32_IMM32_START) & 0x07;

    uint32_t physAddr = m_memory->Translate(m_regs.cs, m_regs.eip);
    if (physAddr + 3 < MemoryBus::MEMORY_SIZE)
    {
        uint32_t value = m_memory->ReadDword(physAddr);
        m_regs.eip += OPERAND_SIZE_32BIT;
        SetReg32(regIndex, value);
    }
    else
    {
        if (m_debugMode)
            std::cerr << "Error: Invalid address in MOV_R32_IMM32!" << std::endl;
        m_halted = true;
    }
}

void CPU::ExecuteJMP()
{
    uint32_t physAddr = m_memory->Translate(m_regs.cs, m_regs.eip);
    if (physAddr < MemoryBus::MEMORY_SIZE)
    {
        int8_t offset = static_cast<int8_t>(m_memory->ReadByte(physAddr));
        m_regs.eip += offset;
    }
    else
    {
        if (m_debugMode)
            std::cerr << "Error: Invalid address in JMP!" << std::endl;
        m_halted = true;
    }
}

void CPU::ExecuteJE()
{
    uint32_t physAddr = m_memory->Translate(m_regs.cs, m_regs.eip);
    if (physAddr < MemoryBus::MEMORY_SIZE)
    {
        int8_t offset = static_cast<int8_t>(m_memory->ReadByte(physAddr));
        if (GetFlag(FLAG_ZF))
            m_regs.eip += offset;
        else
            m_regs.eip++;
    }
    else
    {
        if (m_debugMode)
            std::cerr << "Error: Invalid address in JE!" << std::endl;
        m_halted = true;
    }
}

void CPU::ExecuteJNE()
{
    uint32_t physAddr = m_memory->Translate(m_regs.cs, m_regs.eip);
    if (physAddr < MemoryBus::MEMORY_SIZE)
    {
        int8_t offset = static_cast<int8_t>(m_memory->ReadByte(physAddr));
        if (!GetFlag(FLAG_ZF))
            m_regs.eip += offset;
        else
            m_regs.eip++;
    }
    else
    {
        if (m_debugMode)
            std::cerr << "Error: Invalid address in JNE!" << std::endl;
        m_halted = true;
    }
}

void CPU::ExecuteINT()
{
    uint32_t physAddr = m_memory->Translate(m_regs.cs, m_regs.eip);
    if (physAddr < MemoryBus::MEMORY_SIZE)
    {
        uint8_t intNum = m_memory->ReadByte(physAddr);
        m_regs.eip++;
        HandleInterrupt(intNum);
    }
    else
    {
        if (m_debugMode)
            std::cerr << "Error: Invalid address in INT!" << std::endl;
        m_halted = true;
    }
}

void CPU::ExecuteHLT()
{
    m_halted = true;
    if (m_debugMode)
        std::cout << " HLT";
}

void CPU::ExecuteNOP()
{
    // Nothing to do
}

// ===== Прерывания =====

void CPU::HandleInterrupt(uint8_t intNum)
{
    if (intNum == INT_BIOS_VIDEO)
    {
        uint8_t ah = static_cast<uint8_t>((m_regs.eax >> 8) & 0xFF);
        uint8_t al = static_cast<uint8_t>(m_regs.eax & 0xFF);

        if (ah == VIDEO_TELETYPE)
        {
            if (al >= 0x20 && al <= 0x7E)
            {
                if (m_debugMode)
                    std::cout << " ";
                std::cout << static_cast<char>(al);
            }
            else if (m_debugMode)
            {
                std::cout << "[0x" << std::hex << static_cast<int>(al) << "]";
            }
        }
    }
    else if (m_debugMode)
    {
        std::cout << " Unhandled interrupt: 0x" << std::hex << static_cast<int>(intNum);
    }
}

// ===== Загрузка программы =====

void CPU::LoadProgram(const std::string& filename, uint16_t segment, uint32_t offset)
{
    if (!filename.empty())
    {
        m_memory->LoadBinary(filename, m_memory->Translate(segment, offset));
    }
    m_regs.cs = segment;
    m_regs.eip = offset;
    // Инициализируем стек
    if (m_regs.esp == 0)
        m_regs.esp = 0x7C00;
}

// ===== Отладочные функции =====

void CPU::DumpRegisters() const
{
    std::cout << "\n=== REGISTERS ===" << std::endl;
    std::cout << "EAX: 0x" << std::hex << std::setw(8) << std::setfill('0') << m_regs.eax
        << "  EBX: 0x" << std::setw(8) << m_regs.ebx
        << "  ECX: 0x" << std::setw(8) << m_regs.ecx
        << "  EDX: 0x" << std::setw(8) << m_regs.edx << std::endl;
    std::cout << "ESI: 0x" << std::setw(8) << m_regs.esi
        << "  EDI: 0x" << std::setw(8) << m_regs.edi
        << "  EBP: 0x" << std::setw(8) << m_regs.ebp
        << "  ESP: 0x" << std::setw(8) << m_regs.esp << std::endl;
    std::cout << "CS: 0x" << std::setw(4) << m_regs.cs
        << "  DS: 0x" << std::setw(4) << m_regs.ds
        << "  SS: 0x" << std::setw(4) << m_regs.ss
        << "  ES: 0x" << std::setw(4) << m_regs.es << std::endl;
    std::cout << "EIP: 0x" << std::setw(8) << m_regs.eip << std::endl;
    std::cout << "EFLAGS: 0x" << std::setw(8) << m_regs.eflags << std::endl;
}

void CPU::DumpFlags() const
{
    std::cout << "Flags: ";
    std::cout << (GetFlag(FLAG_CF) ? "C" : "c");
    std::cout << (GetFlag(FLAG_PF) ? "P" : "p");
    std::cout << (GetFlag(FLAG_AF) ? "A" : "a");
    std::cout << (GetFlag(FLAG_ZF) ? "Z" : "z");
    std::cout << (GetFlag(FLAG_SF) ? "S" : "s");
    std::cout << (GetFlag(FLAG_OF) ? "O" : "o");
    std::cout << (GetFlag(FLAG_IF) ? "I" : "i");
    std::cout << std::endl;
}

void CPU::DumpState() const
{
    DumpRegisters();
    DumpFlags();
    std::cout << "Instructions executed: " << std::dec << m_instructionCount << std::endl;
}

// ===== Дизассемблер =====

std::string CPU::Disassemble(uint8_t opcode, uint32_t& operandSize) const
{
    // INC
    if (opcode >= INC_RANGE_START && opcode <= INC_RANGE_END)
    {
        operandSize = 0;
        uint8_t regIndex = (opcode - INC_RANGE_START) & 0x07;
        return std::string("INC ") + GetRegisterName32(regIndex);
    }

    // DEC
    if (opcode >= DEC_RANGE_START && opcode <= DEC_RANGE_END)
    {
        operandSize = 0;
        uint8_t regIndex = (opcode - DEC_RANGE_START) & 0x07;
        return std::string("DEC ") + GetRegisterName32(regIndex);
    }

    // PUSH
    if (opcode >= PUSH_RANGE_START && opcode <= PUSH_RANGE_END)
    {
        operandSize = 0;
        uint8_t regIndex = (opcode - PUSH_RANGE_START) & 0x07;
        return std::string("PUSH ") + GetRegisterName32(regIndex);
    }

    // POP
    if (opcode >= POP_RANGE_START && opcode <= POP_RANGE_END)
    {
        operandSize = 0;
        uint8_t regIndex = (opcode - POP_RANGE_START) & 0x07;
        return std::string("POP ") + GetRegisterName32(regIndex);
    }

    // MOV r8, imm8
    if (opcode >= MOV_R8_IMM8_START && opcode <= MOV_R8_IMM8_END)
    {
        operandSize = OPERAND_SIZE_8BIT;
        uint8_t regIndex = (opcode - MOV_R8_IMM8_START) & 0x07;
        return std::string("MOV ") + GetRegisterName8(regIndex) + ", imm8";
    }

    // MOV r32, imm32
    if (opcode >= MOV_R32_IMM32_START && opcode <= MOV_R32_IMM32_END)
    {
        operandSize = OPERAND_SIZE_32BIT;
        uint8_t regIndex = (opcode - MOV_R32_IMM32_START) & 0x07;
        return std::string("MOV ") + GetRegisterName32(regIndex) + ", imm32";
    }

    // Остальные опкоды
    switch (opcode)
    {
    case JE_REL8:  operandSize = OPERAND_SIZE_8BIT; return "JE";
    case JNE_REL8: operandSize = OPERAND_SIZE_8BIT; return "JNE";
    case JMP_REL8: operandSize = OPERAND_SIZE_8BIT; return "JMP";
    case INT:      operandSize = OPERAND_SIZE_8BIT; return "INT";
    case HLT:      operandSize = 0; return "HLT";
    case NOP:      operandSize = 0; return "NOP";
    default:       operandSize = 0; return "???";
    }
}