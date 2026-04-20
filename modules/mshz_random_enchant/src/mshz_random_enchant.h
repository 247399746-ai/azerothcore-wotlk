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

#ifndef MSHZ_RANDOM_ENCHANT_H
#define MSHZ_RANDOM_ENCHANT_H

#include "Common.h"
#include "Database/DatabaseEnv.h"
#include "World.h"
#include "Entities/Item/Item.h"

class Player;

class MSHZRandomEnchant
{
public:
    static MSHZRandomEnchant* instance();

    // 加载配置数据
    void LoadConfigData(bool showLog = true);
    
    // 生成随机附魔
    void GenerateRandomEnchants(Item* item, Player* player = nullptr);
    
    // 提取附魔
    bool ExtractSingleEnchant(Player* player, Item* targetItem, Item* extractItem);
    bool ExtractAllEnchants(Player* player, Item* targetItem, Item* extractItem);
    
    // 转移附魔
    bool TransferEnchant(Player* player, Item* extractItem, Item* targetItem);
    
    // 检查附魔限制
    bool CheckEnchantLimit(Player* player, uint32 enchantId);
    
    // 获取附魔信息
    uint32 GetEnchantIdFromItem(Item* item, uint8 slot);
    
    // 配置结构
    struct EnchantConfig
    {
        uint32 groupId;
        uint32 enchantId;
        std::string enchantName;
        float chance;
        uint32 maxCount;
    };
    
    struct ExtractConfig
    {
        uint32 entry; // 物品ID
        uint32 enchantGroupId; // 附魔组ID
        bool canExtract; // 是否可提取
        bool canEnchant; // 是否可附魔
    };
    
    struct ExtractItemConfig
    {
        uint32 extractItemId; // 提取道具ID
        std::string extractType; // 提取类型 (single, all)
        float extractChance; // 提取成功率
        float coverChance; // 覆盖成功率
    };
    
    // 获取提取道具配置
    ExtractItemConfig* GetExtractItemConfig(uint32 extractItemId);

public:
    // 存储配置数据
    std::vector<EnchantConfig> _enchantConfigs;
    std::map<uint32, ExtractConfig> _extractConfigs;
    std::map<uint32, ExtractItemConfig> _extractItemConfigs;
    
    // 全局配置
    uint32 _maxEnchants;
    uint32 _minEnchants;
    
private:
    MSHZRandomEnchant();
    ~MSHZRandomEnchant();
    
    // 辅助方法
    uint32 GetRandomEnchantId(uint32 groupId);
    bool IsItemCanExtract(uint32 itemId);
    bool IsItemCanEnchant(uint32 itemId);
};

#define sMSHZRandomEnchant MSHZRandomEnchant::instance()

#endif // MSHZ_RANDOM_ENCHANT_H