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

#include "mshz_random_enchant.h"
#include "mshz_random_enchant_commands.h"
#include "mshz_random_enchant_script.h"
#include "ScriptMgr.h"
#include "Log.h"

class MSHZRandomEnchantModule : public ModuleScript
{
public:
    MSHZRandomEnchantModule() : ModuleScript("mshz_random_enchant") {}

    void OnLoad()
    {
        // 加载配置数据
        sMSHZRandomEnchant->LoadConfigData();
        
        LOG_INFO("module", "[MSHZ] 随机附魔系统模块已加载");
    }

    void OnUnload()
    {
        LOG_INFO("module", "[MSHZ] 随机附魔系统模块已卸载");
    }
};

// 注册模块
void AddSC_MSHZRandomEnchantModule()
{
    new MSHZRandomEnchantModule();
}

// 加载脚本 - 由 AzerothCore 模块系统自动调用
void Addmshz_random_enchantScripts()
{
    // 注册命令
    AddSC_MSHZ_Random_Enchant_Commands();
    
    // 注册脚本
    AddSC_MSHZRandomEnchantScript();
    
    LOG_INFO("module", "[MSHZ] 随机附魔系统脚本已注册");
}
