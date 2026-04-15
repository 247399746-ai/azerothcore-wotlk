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

#ifndef MSHZ_RANDOM_ENCHANT_API_H
#define MSHZ_RANDOM_ENCHANT_API_H

#include "Common.h"

class Player;
class Item;

namespace MSHZRandomEnchantAPI
{
    // 生成随机附魔
    void GenerateRandomEnchants(Item* item);
    
    // 提取附魔
    bool ExtractSingleEnchant(Player* player, Item* targetItem, Item* extractItem);
    bool ExtractAllEnchants(Player* player, Item* targetItem, Item* extractItem);
    
    // 转移附魔
    bool TransferEnchant(Player* player, Item* extractItem, Item* targetItem);
    
    // 检查附魔限制
    bool CheckEnchantLimit(Player* player, uint32 enchantId);
    
    // 获取附魔信息
    uint32 GetEnchantIdFromItem(Item* item, uint8 slot);
    
    // 加载配置
    void LoadConfig();
}

#endif // MSHZ_RANDOM_ENCHANT_API_H