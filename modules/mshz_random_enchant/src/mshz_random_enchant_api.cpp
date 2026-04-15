/*
 * Copyright (C) 2026 AzerothCore <https://github.com/azerothcore/azerothcore-wotlk>
 * 
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 * 
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
 * for more details.
 * 
 * You should have received a copy of the GNU Affero General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "mshz_random_enchant_api.h"
#include "mshz_random_enchant.h"

namespace MSHZRandomEnchantAPI
{
    void GenerateRandomEnchants(Item* item)
    {
        sMSHZRandomEnchant->GenerateRandomEnchants(item);
    }
    
    bool ExtractSingleEnchant(Player* player, Item* targetItem, Item* extractItem)
    {
        return sMSHZRandomEnchant->ExtractSingleEnchant(player, targetItem, extractItem);
    }
    
    bool ExtractAllEnchants(Player* player, Item* targetItem, Item* extractItem)
    {
        return sMSHZRandomEnchant->ExtractAllEnchants(player, targetItem, extractItem);
    }
    
    bool TransferEnchant(Player* player, Item* extractItem, Item* targetItem)
    {
        return sMSHZRandomEnchant->TransferEnchant(player, extractItem, targetItem);
    }
    
    bool CheckEnchantLimit(Player* player, uint32 enchantId)
    {
        return sMSHZRandomEnchant->CheckEnchantLimit(player, enchantId);
    }
    
    uint32 GetEnchantIdFromItem(Item* item, uint8 slot)
    {
        return sMSHZRandomEnchant->GetEnchantIdFromItem(item, slot);
    }
    
    void LoadConfig()
    {
        sMSHZRandomEnchant->LoadConfigData();
    }
}