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

#ifndef MSHZ_CUSTOM_FUNCTIONS_H
#define MSHZ_CUSTOM_FUNCTIONS_H

#include "Common.h"
#include "Database/DatabaseEnv.h"
#include "World.h"
#include <tuple>

class MSHZCustomFunctions
{
public:
    static MSHZCustomFunctions* instance();

    // 加载配置数据
    void LoadConfigData(bool showLog = true);
    
    // 获取功能配置
    struct FunctionConfig
    {
        std::string type;
        uint32 entry;
        uint32 menuId;
        int32 parentMenuId;
        std::string faction;
        std::string functionType;
        uint32 requirementId;
        std::string gmCommands;
        uint32 iconId;
        std::string bigIcon;
        std::string menuText;
        bool visibleInCombat;
        uint32 popupId;
    };

    // 根据条件获取功能配置
    std::vector<FunctionConfig> GetFunctionConfigs(std::string const& type, uint32 entry);
    
    // 检查功能是否在战斗中可见
    bool IsVisibleInCombat(std::string const& type, uint32 entry, uint32 menuId, int32 parentMenuId, std::string const& functionType);

private:
    MSHZCustomFunctions();
    ~MSHZCustomFunctions();

    // 存储功能配置
    std::map<std::tuple<std::string, uint32, uint32, int32, std::string>, FunctionConfig> _functionConfigs;
};

#define sMSHZCustomFunctions MSHZCustomFunctions::instance()

#endif // MSHZ_CUSTOM_FUNCTIONS_H
