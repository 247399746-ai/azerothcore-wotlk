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

#ifndef MSHZ_ITEM_SYSTEM_API_H
#define MSHZ_ITEM_SYSTEM_API_H

#include "mshz_item_system.h"

class MSHZItemSystemAPI
{
public:
    static MSHZItemSystemAPI* instance();

    // API: 获取物品配置
    ItemConfigTemplate const* GetItemConfig(uint32 itemId);
    
    // API: 重新加载配置数据
    void ReloadConfig();

private:
    MSHZItemSystemAPI();
    ~MSHZItemSystemAPI();
};

#define sMSHZItemSystemAPI MSHZItemSystemAPI::instance()

#endif // MSHZ_ITEM_SYSTEM_API_H