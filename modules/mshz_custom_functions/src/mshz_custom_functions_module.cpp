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

#include "ScriptMgr.h"
#include "mshz_custom_functions.h"
#include "mshz_custom_functions_script.h"
#include "mshz_custom_functions_commands.h"

// 模块初始化
class MSHZCustomFunctionsModule
{
public:
    static void Initialize()
    {
        // 加载功能配置数据
        sMSHZCustomFunctions->LoadConfigData();
        
        // 注册脚本会自动通过AddSC_函数完成
        
        LOG_INFO("module", "[MSHZ] Custom Functions Module loaded");
    }
};

// 模块加载
void AddSC_MSHZ_Custom_Functions_Module()
{
    MSHZCustomFunctionsModule::Initialize();
}
