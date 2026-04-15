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

#ifndef MSHZ_CUSTOM_FUNCTIONS_API_H
#define MSHZ_CUSTOM_FUNCTIONS_API_H

#include "mshz_custom_functions.h"

class MSHZCustomFunctionsAPI
{
public:
    static MSHZCustomFunctionsAPI* instance();

    // API: 获取功能配置
    std::vector<MSHZCustomFunctions::FunctionConfig> GetFunctionsByTypeAndEntry(std::string const& type, uint32 entry);
    
    // API: 检查功能是否在战斗中可见
    bool IsFunctionVisibleInCombat(std::string const& type, uint32 entry, uint32 menuId, int32 parentMenuId, std::string const& functionType);
    
    // API: 重新加载配置数据
    void ReloadConfig();

private:
    MSHZCustomFunctionsAPI();
    ~MSHZCustomFunctionsAPI();
};

#define sMSHZCustomFunctionsAPI MSHZCustomFunctionsAPI::instance()

#endif // MSHZ_CUSTOM_FUNCTIONS_API_H
