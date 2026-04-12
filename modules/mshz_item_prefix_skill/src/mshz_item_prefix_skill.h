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

#ifndef MSHZ_ITEM_PREFIX_SKILL_H
#define MSHZ_ITEM_PREFIX_SKILL_H

#include "Common.h"
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <vector>
#include <mutex>

class Player;
class Item;

namespace MSHZ::ItemPrefixSkill
{
    // 物品前缀技能配置结构体
    struct ItemPrefixSkillConfig
    {
        uint32 id;          // 配置ID
        uint32 itemId;      // 物品ID
        std::string prefix; // 前缀文本
        uint32 spellId;     // 技能ID
    };

    class MSHZItemPrefixSkill
    {
    public:
        static MSHZItemPrefixSkill* instance();
        
        // 加载配置数据
        void LoadConfig();
        
        // 重新加载配置
        void ReloadConfig();
        
        // 获取物品前缀
        std::string GetItemPrefix(uint32 itemId);
        
        // 获取物品关联技能ID
        uint32 GetItemSpellId(uint32 itemId);
        
        // 检查配置是否存在
        bool HasItemConfig(uint32 itemId);
        
        // 玩家登录时处理
        void OnPlayerLogin(Player* player);
        
        // 玩家获得物品时处理
        void OnPlayerAddItem(Player* player, Item* item);
        
        // 玩家移除物品时处理
        void OnPlayerRemoveItem(Player* player, Item* item);
        
        // 安全的技能学习
        bool SafeLearnSpell(Player* player, uint32 spellId);
        
        // 安全的技能删除
        bool SafeRemoveSpell(Player* player, uint32 spellId);
        
        // 检查技能是否由本模块管理
        bool IsSpellManagedByModule(uint64 playerGuid, uint32 spellId);
        
        // 获取玩家已学习的技能列表
        std::unordered_set<uint32> GetPlayerLearnedSpells(uint64 playerGuid);

    private:
        MSHZItemPrefixSkill();
        ~MSHZItemPrefixSkill();
        
        // 清理无效的技能关联
        void CleanupInvalidSpellAssociations(Player* player);
        
        // 重建玩家技能状态
        void RebuildPlayerSpellState(Player* player);
        
        // 处理物品操作
        void HandleItemOperation(Player* player, Item* item, bool isAdding);
        
        // 学习物品技能
        void LearnItemSpell(Player* player, Item* item);
        
        // 删除物品技能
        void UnlearnItemSpell(Player* player, uint32 spellId);
        
    private:
        // 配置数据缓存
        std::unordered_map<uint32, ItemPrefixSkillConfig> m_itemConfigs;
        
        // 玩家与技能的关联关系缓存
        std::unordered_map<uint64, std::unordered_set<uint32>> m_playerItemSpells;
        
        // 互斥锁用于线程安全
        std::mutex m_mutex;
    };

    // 全局实例访问宏
    #define sMSHZItemPrefixSkill MSHZ::ItemPrefixSkill::MSHZItemPrefixSkill::instance()
}

// 脚本注册函数声明
void AddSC_MSHZ_Item_Prefix_Skill_Module();
void AddSC_MSHZ_Item_Prefix_Skill_Scripts();

#endif // MSHZ_ITEM_PREFIX_SKILL_H