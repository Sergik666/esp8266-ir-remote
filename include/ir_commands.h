#pragma once

#include <Arduino.h>

struct IRCommand {
    const char* name;
    uint32_t code;
};

constexpr IRCommand IR_COMMANDS[] = {
    {"on",              0xFFA25D},
    {"off",             0xFFE21D},
    {"timer",           0xFF629D},
    {"mode1",           0xFF22DD},
    {"mode2",           0xFFC23D},
    {"mode3",           0xFFE01F},
    {"mode4",           0xFF906F},
    {"mode5",           0xFF6897},
    {"mode6",           0xFFB04F},
    {"mode7",           0xFF30CF},
    {"mode8",           0xFF7A85},
    {"brightness_up",   0xFF5AA5},
    {"brightness_down", 0xFF10EF}
};

constexpr size_t IR_COMMAND_COUNT =
    sizeof(IR_COMMANDS) / sizeof(IR_COMMANDS[0]);
