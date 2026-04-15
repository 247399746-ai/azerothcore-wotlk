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

#include "mshz_item_system.h"
#include "Database/DatabaseEnv.h"
#include "Database/QueryResult.h"
#include "Log.h"
#include <sstream>
#include <algorithm>

MSHZItemSystem* MSHZItemSystem::instance()
{
    static MSHZItemSystem instance;
    return &instance;
}

MSHZItemSystem::MSHZItemSystem() {}

MSHZItemSystem::~MSHZItemSystem() {}

void MSHZItemSystem::LoadItemConfigs()
{
    _itemConfigs.clear();

    QueryResult result = WorldDatabase.Query("SELECT 物品ID, 隐藏属性ID, 套装ID, 附魔组合ID, 共鸣ID, 前缀 FROM _MSHZ_配置_装备配置关联");
    if (!result)
    {
        LOG_INFO("module", "MSHZItemSystem: No item configs found in database");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();
        ItemConfigTemplate config;
        config.itemId = fields[0].Get<uint32>();
        
        // 解析隐藏属性ID列表（逗号分隔）
        std::string hiddenAttributeIdStr = fields[1].Get<std::string>();
        if (!hiddenAttributeIdStr.empty())
        {
            std::stringstream ss(hiddenAttributeIdStr);
            std::string token;
            while (std::getline(ss, token, ','))
            {
                // 去除空格
                token.erase(std::remove_if(token.begin(), token.end(), ::isspace), token.end());
                if (!token.empty())
                {
                    try
                    {
                        config.hiddenAttributeIds.push_back(std::stoul(token));
                    }
                    catch (std::exception&) {}
                }
            }
        }
        
        config.setId = fields[2].Get<uint32>();
        config.enchantGroupId = fields[3].Get<uint32>();
        config.resonanceId = fields[4].Get<uint32>();
        config.prefix = fields[5].Get<std::string>();

        _itemConfigs[config.itemId] = config;
        count++;
    }
    while (result->NextRow());

    LOG_INFO("module", "MSHZItemSystem: Loaded {} item configs", count);
}

ItemConfigTemplate const* MSHZItemSystem::GetItemConfig(uint32 itemId) const
{
    auto itr = _itemConfigs.find(itemId);
    if (itr != _itemConfigs.end())
        return &itr->second;
    return nullptr;
}