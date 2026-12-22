

#include "Helper.hpp"
#include "Input.hpp"
#include "Naming.hpp"
#include "Script.hpp"
#include "VanillaTextbox.hpp"
#include "extern/dw1.hpp"

namespace
{
    void showNewGameDialogue(uint32_t line, uint16_t nextState)
    {
        showMapheadTextbox(line, 0xFE, 0, 0x4D6);
        SCRIPT_STATE_2      = 1;
        SCRIPT_NEXT_STATE_2 = nextState;
        SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
    }

    void showNewGameSelection(uint32_t line, uint16_t nextState)
    {
        uint32_t usePreviousSelection = 0;
        showMapheadSelection(line, 0xFE, 2, &usePreviousSelection, 0x4D6);
        SCRIPT_STATE_2      = 1;
        SCRIPT_NEXT_STATE_2 = nextState;
        SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::SELECTION;
    }
} // namespace

bool newGameStateMachine()
{
    switch (SCRIPT_STATE_2) {
        case 0:
        {
            setTrigger(49);
            getDigimonData(DigimonType::TAMER)->name[0] = 0;

            setupNewGameDialogueBox();
            showNewGameDialogue(16, 2);
            return false;
        }
        case 2:
        {
            showNewGameDialogue(17, 3);
            return false;
        }
        case 3:
        {
            showNewGameSelection(18, 4);
            return false;
        }
        case 4:
        {
            showNewGameDialogue(19, 6);
            return false;
        }
        case 5:
        {
            showNewGameDialogue(22, 10);
            return false;
        }
        case 6:
        {
            showNewGameDialogue(20, 7);
            return false;
        }
        case 7:
        {
            showNewGameSelection(21, 8);
            return false;
        }
        case 8:
        {
            writePStat(0xFE, 0);
            SCRIPT_STATE_2 = 17;
            return false;
        }
        case 9:
        {
            writePStat(0xFE, 1);
            SCRIPT_STATE_2 = 17;
            return false;
        }
        case 10:
        {
            showNewGameDialogue(23, 11);
            return false;
        }
        case 11:
        {
            showNewGameSelection(24, 8);
            return false;
        }
        case 17:
        {
            showNewGameDialogue(25, 18);
            return false;
        }
        case 18:
        {
            showNewGameDialogue(26, 19);
            return false;
        }
        case 19:
        {
            closeBox(0);
            SCRIPT_STATE_2 = 20;
            return false;
        }
        case 20:
        {
            setInputRepeatMask(InputButtons::BUTTON_UP | InputButtons::BUTTON_LEFT | InputButtons::BUTTON_RIGHT |
                               InputButtons::BUTTON_DOWN);
            setupNameSelectorBox();
            SCRIPT_STATE_2 = 1;
            return false;
        }
        case 21:
        {
            setInputRepeatMask(0);
            if ((NAMING_BOX_FLAG & 1) == 0)
                strncpy(getDigimonData(DigimonType::TAMER)->name, NAMING_BUFFER.data(), NAMING_BUFFER.size());
            else
                strncpy(PARTNER_ENTITY.name, NAMING_BUFFER.data(), NAMING_BUFFER.size());

            closeNameSelectorBox();
            SCRIPT_STATE_2 = 22;
            return false;
        }
        case 22:
        {
            if ((NAMING_BOX_FLAG & 2) == 0) {
                setupNewGameDialogueBox();
                if ((NAMING_BOX_FLAG & 1) == 0)
                    showNewGameDialogue(27, 23);
                else
                    showNewGameDialogue(30, 27);
                return false;
            }
            return true;
        }
        case 23:
        {
            showNewGameSelection(28, 24);
            return false;
        }
        case 24:
        {
            showNewGameDialogue(29, 26);
            return false;
        }
        case 25:
        {
            SCRIPT_STATE_2 = 19;
            return false;
        }
        case 26:
        {
            NAMING_BOX_FLAG |= 1;
            NAMING_BUFFER[0] = 0;
            SCRIPT_STATE_2   = 19;
            return false;
        }
        case 27:
        {
            showNewGameSelection(28, 28);
            return false;
        }
        case 28:
        {
            showNewGameDialogue(31, 30);
            return false;
        }
        case 29:
        {
            SCRIPT_STATE_2 = 19;
            return false;
        }
        case 30:
        {
            showNewGameDialogue(32, 31);
            return false;
        }
        case 31:
        {
            closeBox(0);
            unsetTrigger(49);
            return true;
        }
    }
    return false;
}
