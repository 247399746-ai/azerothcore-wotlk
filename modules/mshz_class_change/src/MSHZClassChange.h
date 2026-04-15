#ifndef MSHZ_CLASS_CHANGE_H
#define MSHZ_CLASS_CHANGE_H

#include "Define.h"
#include "Player.h"

namespace MSHZ
{
    namespace ClassChange
    {
        bool CanPlayerChangeToClass(Player* player, uint8 newClass);
        bool ChangePlayerClass(Player* player, uint8 newClass);
        std::vector<uint8> GetAvailableClassesForPlayer(Player* player);
        std::string GetClassName(uint8 classId);
    }
}

#endif
