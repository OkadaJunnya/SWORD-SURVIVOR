#pragma once
#include "IChoiceEffect.h"
#include <string>
#include <memory>

struct ChoiceData 
{
    //–¼‘O
    std::string name = "";
    //à–¾•¶
    std::string description = "";
    //‘I‘ğ‚Ìˆ—
    std::unique_ptr<IChoiceEffect> effect = nullptr;
};