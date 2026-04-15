/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef MSHZ_ITEM_SYSTEM_H
#define MSHZ_ITEM_SYSTEM_H

#include "Common.h"
#include <vector>
#include <unordered_map>
#include <string>

struct ItemConfigTemplate
{
    uint32 itemId;
    std::vector<uint32> hiddenAttributeIds;
    uint32 setId;
    uint32 enchantGroupId;
    uint32 resonanceId;
    std::string prefix;
};

class MSHZItemSystem
{
public:
    static MSHZItemSystem* instance();

    void LoadItemConfigs();
    ItemConfigTemplate const* GetItemConfig(uint32 itemId) const;

private:
    MSHZItemSystem();
    ~MSHZItemSystem();

    std::unordered_map<uint32, ItemConfigTemplate> _itemConfigs;
};

#define sMSHZItemSystem MSHZItemSystem::instance()

#endif // MSHZ_ITEM_SYSTEM_H