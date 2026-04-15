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
#include "MSHZPopupSystem.h"

// 模块初始化
class MSHZPopupSystemModule
{
public:
    static void Initialize()
    {
        // 初始化弹窗系统
        sPopupSystem->Initialize();
    }
};

// 添加脚本
void Addmshz_popup_systemScripts();

// 模块加载
void AddSC_MSHZ_Popup_System_Module()
{
    MSHZPopupSystemModule::Initialize();
    Addmshz_popup_systemScripts();
}
