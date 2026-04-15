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
#include "mshz_item_prefix_skill.h"

// 模块名
#define MODULE_NAME "MSHZ物品前缀技能模块"

class MSHZItemPrefixSkillModule : public ModuleScript {
public:
    MSHZItemPrefixSkillModule() : ModuleScript("MSHZItemPrefixSkillModule") {}

    void OnBeforeConfigLoad(bool reload) {
        // 模块加载时执行
    }

    void OnModuleLoad(bool reload) {
        // 模块加载完成时执行
        LOG_INFO("module.mshz_item_prefix_skill", "{} 已加载", MODULE_NAME);
    }

    void OnModuleUnload() {
        // 模块卸载时执行
        LOG_INFO("module.mshz_item_prefix_skill", "{} 已卸载", MODULE_NAME);
    }
};

// 注册模块
void AddSC_MSHZ_Item_Prefix_Skill_Module() {
    new MSHZItemPrefixSkillModule();
}



