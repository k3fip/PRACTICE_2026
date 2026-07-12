#pragma once

#include <cstdint>

// ============================================================================
//  ОСНОВНЫЕ ОПКОДЫ ПРОЦЕССОРА x86
// ============================================================================

namespace Opcodes
{
    // ----- Арифметические операции -----
    constexpr uint8_t ADD_EAX_IMM32 = 0x05;
    constexpr uint8_t ADD_RM8_R8 = 0x00;
    constexpr uint8_t ADD_RM32_R32 = 0x01;
    constexpr uint8_t ADD_R8_RM8 = 0x02;
    constexpr uint8_t ADD_R32_RM32 = 0x03;

    constexpr uint8_t SUB_EAX_IMM32 = 0x2D;
    constexpr uint8_t SUB_RM8_R8 = 0x28;
    constexpr uint8_t SUB_RM32_R32 = 0x29;

    constexpr uint8_t CMP_RM8_R8 = 0x38;
    constexpr uint8_t CMP_RM32_R32 = 0x39;
    constexpr uint8_t CMP_R8_RM8 = 0x3A;
    constexpr uint8_t CMP_R32_RM32 = 0x3B;
    constexpr uint8_t CMP_EAX_IMM32 = 0x3D;

    // ----- Инкремент / Декремент (32-битные регистры) -----
    constexpr uint8_t INC_EAX = 0x40;
    constexpr uint8_t INC_ECX = 0x41;
    constexpr uint8_t INC_EDX = 0x42;
    constexpr uint8_t INC_EBX = 0x43;
    constexpr uint8_t INC_ESP = 0x44;
    constexpr uint8_t INC_EBP = 0x45;
    constexpr uint8_t INC_ESI = 0x46;
    constexpr uint8_t INC_EDI = 0x47;

    constexpr uint8_t DEC_EAX = 0x48;
    constexpr uint8_t DEC_ECX = 0x49;
    constexpr uint8_t DEC_EDX = 0x4A;
    constexpr uint8_t DEC_EBX = 0x4B;
    constexpr uint8_t DEC_ESP = 0x4C;
    constexpr uint8_t DEC_EBP = 0x4D;
    constexpr uint8_t DEC_ESI = 0x4E;
    constexpr uint8_t DEC_EDI = 0x4F;

    // ----- Работа со стеком -----
    constexpr uint8_t PUSH_EAX = 0x50;
    constexpr uint8_t PUSH_ECX = 0x51;
    constexpr uint8_t PUSH_EDX = 0x52;
    constexpr uint8_t PUSH_EBX = 0x53;
    constexpr uint8_t PUSH_ESP = 0x54;
    constexpr uint8_t PUSH_EBP = 0x55;
    constexpr uint8_t PUSH_ESI = 0x56;
    constexpr uint8_t PUSH_EDI = 0x57;

    constexpr uint8_t POP_EAX = 0x58;
    constexpr uint8_t POP_ECX = 0x59;
    constexpr uint8_t POP_EDX = 0x5A;
    constexpr uint8_t POP_EBX = 0x5B;
    constexpr uint8_t POP_ESP = 0x5C;
    constexpr uint8_t POP_EBP = 0x5D;
    constexpr uint8_t POP_ESI = 0x5E;
    constexpr uint8_t POP_EDI = 0x5F;

    // ----- Пересылка данных (MOV) -----
    constexpr uint8_t MOV_AL_IMM8 = 0xB0;
    constexpr uint8_t MOV_CL_IMM8 = 0xB1;
    constexpr uint8_t MOV_DL_IMM8 = 0xB2;
    constexpr uint8_t MOV_BL_IMM8 = 0xB3;
    constexpr uint8_t MOV_AH_IMM8 = 0xB4;
    constexpr uint8_t MOV_CH_IMM8 = 0xB5;
    constexpr uint8_t MOV_DH_IMM8 = 0xB6;
    constexpr uint8_t MOV_BH_IMM8 = 0xB7;

    constexpr uint8_t MOV_EAX_IMM32 = 0xB8;
    constexpr uint8_t MOV_ECX_IMM32 = 0xB9;
    constexpr uint8_t MOV_EDX_IMM32 = 0xBA;
    constexpr uint8_t MOV_EBX_IMM32 = 0xBB;
    constexpr uint8_t MOV_ESP_IMM32 = 0xBC;
    constexpr uint8_t MOV_EBP_IMM32 = 0xBD;
    constexpr uint8_t MOV_ESI_IMM32 = 0xBE;
    constexpr uint8_t MOV_EDI_IMM32 = 0xBF;

    // ----- Переходы -----
    constexpr uint8_t JMP_REL8 = 0xEB;
    constexpr uint8_t JMP_REL32 = 0xE9;
    constexpr uint8_t JE_REL8 = 0x74;
    constexpr uint8_t JZ_REL8 = 0x74;
    constexpr uint8_t JNE_REL8 = 0x75;
    constexpr uint8_t JNZ_REL8 = 0x75;
    constexpr uint8_t JL_REL8 = 0x7C;
    constexpr uint8_t JGE_REL8 = 0x7D;
    constexpr uint8_t JLE_REL8 = 0x7E;
    constexpr uint8_t JG_REL8 = 0x7F;

    // ----- Прерывания -----
    constexpr uint8_t INT = 0xCD;
    constexpr uint8_t IRET = 0xCF;

    // ----- Специальные инструкции -----
    constexpr uint8_t HLT = 0xF4;
    constexpr uint8_t NOP = 0x90;
    constexpr uint8_t CLI = 0xFA;
    constexpr uint8_t STI = 0xFB;
    constexpr uint8_t CLC = 0xF8;
    constexpr uint8_t STC = 0xF9;
    constexpr uint8_t RET = 0xC3;
    constexpr uint8_t RETF = 0xCB;

    // ----- Диапазоны опкодов -----
    constexpr uint8_t INC_RANGE_START = INC_EAX;
    constexpr uint8_t INC_RANGE_END = INC_EDI;

    constexpr uint8_t DEC_RANGE_START = DEC_EAX;
    constexpr uint8_t DEC_RANGE_END = DEC_EDI;

    constexpr uint8_t PUSH_RANGE_START = PUSH_EAX;
    constexpr uint8_t PUSH_RANGE_END = PUSH_EDI;

    constexpr uint8_t POP_RANGE_START = POP_EAX;
    constexpr uint8_t POP_RANGE_END = POP_EDI;

    constexpr uint8_t MOV_R8_IMM8_START = MOV_AL_IMM8;
    constexpr uint8_t MOV_R8_IMM8_END = MOV_BH_IMM8;

    constexpr uint8_t MOV_R32_IMM32_START = MOV_EAX_IMM32;
    constexpr uint8_t MOV_R32_IMM32_END = MOV_EDI_IMM32;
}

// ============================================================================
//  ВСПОМОГАТЕЛЬНЫЕ КОНСТАНТЫ
// ============================================================================

namespace Constants
{
    // Размеры операндов (в байтах)
    constexpr uint32_t OPERAND_SIZE_8BIT = 1;
    constexpr uint32_t OPERAND_SIZE_16BIT = 2;
    constexpr uint32_t OPERAND_SIZE_32BIT = 4;

    // Номера прерываний BIOS
    constexpr uint8_t INT_BIOS_VIDEO = 0x10;
    constexpr uint8_t INT_BIOS_KEYBOARD = 0x16;
    constexpr uint8_t INT_BIOS_DISK = 0x13;
    constexpr uint8_t INT_BIOS_PRINTER = 0x17;

    // Функции BIOS INT 0x10 (видео)
    constexpr uint8_t VIDEO_SET_MODE = 0x00;
    constexpr uint8_t VIDEO_TELETYPE = 0x0E;
    constexpr uint8_t VIDEO_GET_CURSOR = 0x03;
    constexpr uint8_t VIDEO_SET_CURSOR = 0x02;

    // Номера регистров
    constexpr uint8_t REG_EAX = 0;
    constexpr uint8_t REG_ECX = 1;
    constexpr uint8_t REG_EDX = 2;
    constexpr uint8_t REG_EBX = 3;
    constexpr uint8_t REG_ESP = 4;
    constexpr uint8_t REG_EBP = 5;
    constexpr uint8_t REG_ESI = 6;
    constexpr uint8_t REG_EDI = 7;

    // Имена регистров
    inline const char* GetRegisterName8(uint8_t index)
    {
        static const char* names[] = { "AL", "CL", "DL", "BL", "AH", "CH", "DH", "BH" };
        return (index < 8) ? names[index] : "???";
    }

    inline const char* GetRegisterName16(uint8_t index)
    {
        static const char* names[] = { "AX", "CX", "DX", "BX", "SP", "BP", "SI", "DI" };
        return (index < 8) ? names[index] : "???";
    }

    inline const char* GetRegisterName32(uint8_t index)
    {
        static const char* names[] = { "EAX", "ECX", "EDX", "EBX", "ESP", "EBP", "ESI", "EDI" };
        return (index < 8) ? names[index] : "???";
    }
}