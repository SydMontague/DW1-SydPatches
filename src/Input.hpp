#pragma once

#include "extern/dw1.hpp"

extern "C"
{
    /*
     * Checks if a button has been pressed and consumes it (i.e. subsequent checks for the same button within the same
     * tick return false).
     */
    bool isKeyDown(uint16_t keyMask);
    uint32_t processInput();
    bool isXPressedAfterDialogue();
    void setInputRepeatMask(uint32_t mask);
    void inputInit();
}

bool isKeyDownPolled(uint16_t button);
bool isKeyDownPolledP2(uint16_t button);
bool isKeyPressed(uint16_t button);
void setFreshDialogue();
