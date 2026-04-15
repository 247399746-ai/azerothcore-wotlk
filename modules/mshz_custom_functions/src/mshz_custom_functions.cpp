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

#include "mshz_custom_functions.h"
#include "Database/DatabaseEnv.h"
#include "Database/QueryResult.h"
#include "Database/Field.h"
#include "Log.h"
#include <exception>
#include <fmt/format.h>

MSHZCustomFunctions* MSHZCustomFunctions::instance()
{
    static MSHZCustomFunctions instance;
    return &instance;
}

MSHZCustomFunctions::MSHZCustomFunctions() 
{
    // 在构造函数中加载配置数据，不显示日志
    LoadConfigData(false);
}

MSHZCustomFunctions::~MSHZCustomFunctions() {}

void MSHZCustomFunctions::LoadConfigData(bool showLog /*= true*/)
{
    _functionConfigs.clear();

    try
    {
        QueryResult result = WorldDatabase.Query("SELECT `类型`, `生物物品或物体ID`, `菜单ID`, `上级菜单ID`, `阵营`, `功能选择`, `需求模板ID`, `奖励模板ID`, `GM命令组`, `小图标ID`, `大图标`, `菜单文本`, `弹窗ID`, `战斗中可见` FROM `_MSHZ_配置_功能表`");

        if (!result) {
            if (showLog) {
                LOG_INFO("module", "[MSHZ] 未找到功能配置数据");
            }
            return;
        }

        uint32 count = 0;
        do {
            Field* fields = result->Fetch();
            if (!fields) {
                continue;
            }

            FunctionConfig config;
            config.type = fields[0].Get<std::string>();
            config.entry = fields[1].Get<uint32>();
            config.menuId = fields[2].Get<uint32>();
            config.parentMenuId = fields[3].Get<int32>();
            config.faction = fields[4].Get<std::string>();
            config.functionType = fields[5].Get<std::string>();
            config.requirementId = fields[6].Get<uint32>();
            config.gmCommands = fields[8].Get<std::string>();
            config.iconId = fields[9].Get<uint32>();
            config.bigIcon = fields[10].Get<std::string>();
            config.menuText = fields[11].Get<std::string>();
            config.popupId = fields[12].Get<uint32>();
            config.visibleInCombat = (fields[13].Get<std::string>() == "是");

            // 检查是否已经存在相同的配置
            auto key = std::make_tuple(config.type, config.entry, config.menuId, config.parentMenuId, config.functionType);
            if (_functionConfigs.find(key) == _functionConfigs.end()) {
                _functionConfigs[key] = config;
                count++;
            }
        } while (result->NextRow());

        if (showLog) {
            LOG_INFO("module", "[MSHZ] 已加载 {} 条功能配置数据", count);
        }
    }
    catch (std::exception const& e)
    {
        // 捕获异常，避免服务器崩溃
    }
}

std::vector<MSHZCustomFunctions::FunctionConfig> MSHZCustomFunctions::GetFunctionConfigs(std::string const& type, uint32 entry)
{
    std::vector<FunctionConfig> configs;
    
    for (auto const& pair : _functionConfigs)
    {
        auto const& config = pair.second;
        if (config.type == type && config.entry == entry)
        {
            configs.push_back(config);
        }
    }
    
    return configs;
}

bool MSHZCustomFunctions::IsVisibleInCombat(std::string const& type, uint32 entry, uint32 menuId, int32 parentMenuId, std::string const& functionType)
{
    auto key = std::make_tuple(type, entry, menuId, parentMenuId, functionType);
    auto it = _functionConfigs.find(key);
    
    if (it != _functionConfigs.end())
    {
        return it->second.visibleInCombat;
    }
    
    return false;
}