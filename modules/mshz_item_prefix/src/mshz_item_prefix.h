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

#ifndef MSHZ_ITEM_PREFIX_H
#define MSHZ_ITEM_PREFIX_H

#include "Common.h"
#include "Player.h"
#include "Item.h"
#include "ObjectMgr.h"
#include "WorldPacket.h"
#include "Opcodes.h"
#include "ItemTemplate.h"
#include "mshz_item_system_api.h"

class MSHZItemPrefix
{
public:
    struct ItemPrefixConfig
    {
        uint32 itemId;
        std::string prefix;
    };

    static MSHZItemPrefix* instance();

    // 加载配置数据
    void LoadConfig();

    // 应用前缀到物品
    void ApplyPrefix(Item* item);

    // 处理物品获得时的逻辑
    void OnItemAdd(Player* player, Item* item);
    
    // 处理物品删除时的逻辑
    void OnItemRemove(Player* player, Item* item);

    // 处理物品装备时的逻辑
    void OnItemEquip(Player* player, Item* item);
    
    // 处理物品卸下时的逻辑
    void OnItemUnequip(Player* player, Item* item);

    // 获取物品的前缀配置
    ItemPrefixConfig const* GetItemPrefixConfig(uint32 itemId) const;
    
    // 获取所有物品前缀配置
    std::vector<ItemPrefixConfig> GetAllItemPrefixConfigs() const;



private:
    MSHZItemPrefix();
    ~MSHZItemPrefix();

    std::unordered_map<uint32, ItemPrefixConfig> _itemPrefixConfigs;
};

#define sMSHZItemPrefix MSHZItemPrefix::instance()

#endif // MSHZ_ITEM_PREFIX_H