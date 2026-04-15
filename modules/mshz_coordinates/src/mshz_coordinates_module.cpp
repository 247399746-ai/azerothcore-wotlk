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
#include "mshz_coordinates_commands.h"

// 模块名
#define MODULE_NAME "MSHZ Coordinates Module"

class MSHZCoordinatesModule : public ModuleScript {
public:
    MSHZCoordinatesModule() : ModuleScript("MSHZCoordinatesModule") {}

    void OnBeforeConfigLoad(bool reload) {
        if (!reload) {
            // 模块加载时执行
            LOG_INFO("module", "[MSHZ] {} 加载中...", MODULE_NAME);
        }
    }

    void OnModuleLoad(bool reload) {
        if (!reload) {
            // 模块加载完成时执行
            LOG_INFO("module", "[MSHZ] {} 加载完成", MODULE_NAME);
        }
    }

    void OnModuleUnload() {
        // 模块卸载时执行
        LOG_INFO("module", "[MSHZ] {} 卸载", MODULE_NAME);
    }
};

// 注册模块和命令
void AddSC_MSHZ_Coordinates_Module() {
    new MSHZCoordinatesModule();
    AddSC_MSHZ_Coordinates_Commands();
}

// 模块入口点
void Addmshz_coordinatesScripts() {
    AddSC_MSHZ_Coordinates_Module();
}