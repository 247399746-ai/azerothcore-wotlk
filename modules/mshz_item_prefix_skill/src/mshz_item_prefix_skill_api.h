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

#ifndef MSHZ_ITEM_PREFIX_SKILL_API_H
#define MSHZ_ITEM_PREFIX_SKILL_API_H

#include "mshz_item_prefix_skill.h"

class MSHZItemPrefixSkillAPI
{
public:
    static MSHZItemPrefixSkillAPI* instance();
    
    // API: 获取物品前缀（带颜色）
    std::string GetItemPrefix(uint32 itemId);
    
    // API: 获取物品关联技能ID
    uint32 GetItemSpellId(uint32 itemId);
    
    // API: 重新加载配置
    void ReloadConfig();
    
    // API: 检查配置是否存在
    bool HasItemConfig(uint32 itemId);
    
    // API: 获取玩家已学习的技能列表
    std::unordered_set<uint32> GetPlayerLearnedSpells(uint64 playerGuid);

private:
    MSHZItemPrefixSkillAPI();
    ~MSHZItemPrefixSkillAPI();
};

#define sMSHZItemPrefixSkillAPI MSHZItemPrefixSkillAPI::instance()

#endif // MSHZ_ITEM_PREFIX_SKILL_API_H