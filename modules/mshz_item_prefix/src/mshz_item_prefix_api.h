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

#ifndef MSHZ_ITEM_PREFIX_API_H
#define MSHZ_ITEM_PREFIX_API_H

#include "mshz_item_prefix.h"

class MSHZItemPrefixAPI
{
public:
    static MSHZItemPrefixAPI* instance();

    // API: 应用前缀到物品
    void ApplyPrefix(Item* item);

    // API: 处理物品获得事件
    void OnItemAdd(Player* player, Item* item);

    // API: 重新加载配置
    void ReloadConfig();

private:
    MSHZItemPrefixAPI();
    ~MSHZItemPrefixAPI();
};

#define sMSHZItemPrefixAPI MSHZItemPrefixAPI::instance()

#endif // MSHZ_ITEM_PREFIX_API_H