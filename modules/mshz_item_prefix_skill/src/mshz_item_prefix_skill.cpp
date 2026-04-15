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

#include "mshz_item_prefix_skill.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "Player.h"
#include "Item.h"
#include "SpellMgr.h"
#include "SpellInfo.h"
#include "World.h"
#include "Chat.h"
#include "ObjectMgr.h"
#include <mutex>

namespace MSHZ::ItemPrefixSkill
{
    MSHZItemPrefixSkill::MSHZItemPrefixSkill()
    {
        LoadConfig();
    }

    MSHZItemPrefixSkill::~MSHZItemPrefixSkill()
    {
    }

    MSHZItemPrefixSkill* MSHZItemPrefixSkill::instance()
    {
        static MSHZItemPrefixSkill instance;
        return &instance;
    }

    void MSHZItemPrefixSkill::LoadConfig()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_itemConfigs.clear();

        QueryResult result = WorldDatabase.Query(
            "SELECT `_ID`, `_物品ID`, `_前缀文本`, `_技能ID` FROM `_MSHZ_配置_物品前缀技能表`"
        );

        if (!result)
        {
            LOG_INFO("module.mshz_item_prefix_skill", "未找到物品前缀技能配置数据");
            return;
        }

        uint32 count = 0;
        do
        {
            Field* fields = result->Fetch();
            ItemPrefixSkillConfig config;
            config.id = fields[0].Get<uint32>();
            config.itemId = fields[1].Get<uint32>();
            config.prefix = fields[2].Get<std::string>();
            config.spellId = fields[3].Get<uint32>();

            m_itemConfigs[config.itemId] = config;
            count++;

        } while (result->NextRow());

        LOG_INFO("module.mshz_item_prefix_skill", "成功加载 {} 个物品前缀技能配置", count);
    }

    void MSHZItemPrefixSkill::ReloadConfig()
    {
        LoadConfig();
        LOG_INFO("module.mshz_item_prefix_skill", "物品前缀技能配置重新加载完成");
    }

    std::string MSHZItemPrefixSkill::GetItemPrefix(uint32 itemId)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        auto it = m_itemConfigs.find(itemId);
        if (it != m_itemConfigs.end())
        {
            return it->second.prefix;
        }
        return "";
    }

    uint32 MSHZItemPrefixSkill::GetItemSpellId(uint32 itemId)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        auto it = m_itemConfigs.find(itemId);
        if (it != m_itemConfigs.end())
        {
            return it->second.spellId;
        }
        return 0;
    }

    bool MSHZItemPrefixSkill::HasItemConfig(uint32 itemId)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_itemConfigs.find(itemId) != m_itemConfigs.end();
    }

    void MSHZItemPrefixSkill::OnPlayerLogin(Player* player)
    {
        if (!player)
            return;

        CleanupInvalidSpellAssociations(player);
        RebuildPlayerSpellState(player);
        
        // 发送登录时的调试消息
        if (player->GetSession())
            ChatHandler(player->GetSession()).SendSysMessage("[物品前缀技能] 登录时已重建技能状态");
    }

    void MSHZItemPrefixSkill::OnPlayerAddItem(Player* player, Item* item)
    {
        if (!player || !item)
            return;

        HandleItemOperation(player, item, true);
    }

    void MSHZItemPrefixSkill::OnPlayerRemoveItem(Player* player, Item* item)
    {
        if (!player || !item)
            return;

        HandleItemOperation(player, item, false);
    }

    bool MSHZItemPrefixSkill::SafeLearnSpell(Player* player, uint32 spellId)
    {
        if (!player || !spellId)
            return false;

        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
        if (!spellInfo)
        {
            LOG_ERROR("module.mshz_item_prefix_skill", "无效的技能ID: {}", spellId);
            return false;
        }

        if (player->HasSpell(spellId))
            return true;

        player->learnSpell(spellId, false);
        m_playerItemSpells[player->GetGUID().GetCounter()].insert(spellId);

        LOG_DEBUG("module.mshz_item_prefix_skill", "玩家 {} 学习了技能 {}", 
                 player->GetGUID().ToString(), spellId);
        
        // 发送聊天消息
        if (player->GetSession())
            ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat("[物品前缀技能] 学习了技能: {}", spellId));
        
        return true;
    }

    bool MSHZItemPrefixSkill::SafeRemoveSpell(Player* player, uint32 spellId)
    {
        if (!player || !spellId)
            return false;

        uint64 playerGuid = player->GetGUID().GetCounter();
        
        if (!IsSpellManagedByModule(playerGuid, spellId))
            return false;

        if (!player->HasSpell(spellId))
        {
            m_playerItemSpells[playerGuid].erase(spellId);
            return true;
        }

        player->removeSpell(spellId, 0xFF, false);
        m_playerItemSpells[playerGuid].erase(spellId);

        LOG_DEBUG("module.mshz_item_prefix_skill", "玩家 {} 删除了技能 {}", 
                 player->GetGUID().ToString(), spellId);
        
        // 发送聊天消息
        if (player->GetSession())
            ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat("[物品前缀技能] 删除了技能: {}", spellId));
        
        return true;
    }

    bool MSHZItemPrefixSkill::IsSpellManagedByModule(uint64 playerGuid, uint32 spellId)
    {
        auto it = m_playerItemSpells.find(playerGuid);
        if (it != m_playerItemSpells.end())
        {
            return it->second.find(spellId) != it->second.end();
        }
        return false;
    }

    std::unordered_set<uint32> MSHZItemPrefixSkill::GetPlayerLearnedSpells(uint64 playerGuid)
    {
        auto it = m_playerItemSpells.find(playerGuid);
        if (it != m_playerItemSpells.end())
        {
            return it->second;
        }
        return {};
    }

    void MSHZItemPrefixSkill::CleanupInvalidSpellAssociations(Player* player)
    {
        uint64 playerGuid = player->GetGUID().GetCounter();
        auto& managedSpells = m_playerItemSpells[playerGuid];

        std::unordered_set<uint32> spellsToRemove;
        for (uint32 spellId : managedSpells)
        {
            if (!player->HasSpell(spellId))
            {
                spellsToRemove.insert(spellId);
            }
        }

        for (uint32 spellId : spellsToRemove)
        {
            managedSpells.erase(spellId);
        }
    }

    void MSHZItemPrefixSkill::RebuildPlayerSpellState(Player* player)
    {
        uint64 playerGuid = player->GetGUID().GetCounter();
        std::unordered_set<uint32> expectedSpells;

        // 检查背包物品
        for (uint8 i = INVENTORY_SLOT_ITEM_START; i < INVENTORY_SLOT_ITEM_END; ++i)
        {
            if (Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, i))
            {
                uint32 spellId = GetItemSpellId(item->GetEntry());
                if (spellId)
                {
                    expectedSpells.insert(spellId);
                }
            }
        }

        // 检查背包中的物品
        for (uint8 i = INVENTORY_SLOT_BAG_START; i < INVENTORY_SLOT_BAG_END; ++i)
        {
            if (Bag* bag = player->GetBagByPos(i))
            {
                for (uint32 j = 0; j < bag->GetBagSize(); ++j)
                {
                    if (Item* item = bag->GetItemByPos(j))
                    {
                        uint32 spellId = GetItemSpellId(item->GetEntry());
                        if (spellId)
                        {
                            expectedSpells.insert(spellId);
                        }
                    }
                }
            }
        }

        // 发送重建技能状态的调试消息
        if (player->GetSession())
        {
            ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat("[物品前缀技能] 开始重建技能状态，检测到 {} 个物品技能", 
                                                  expectedSpells.size()));
        }

        // 学习缺失的技能
        for (uint32 spellId : expectedSpells)
        {
            if (!player->HasSpell(spellId))
            {
                SafeLearnSpell(player, spellId);
            }
        }

        // 删除多余的技能
        auto& managedSpells = m_playerItemSpells[playerGuid];
        std::unordered_set<uint32> spellsToRemove;

        for (uint32 spellId : managedSpells)
        {
            if (expectedSpells.find(spellId) == expectedSpells.end())
            {
                spellsToRemove.insert(spellId);
            }
        }

        // 发送删除多余技能的调试消息
        if (player->GetSession() && !spellsToRemove.empty())
        {
            ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat("[物品前缀技能] 检测到 {} 个多余技能需要删除", 
                                                  spellsToRemove.size()));
        }

        for (uint32 spellId : spellsToRemove)
        {
            SafeRemoveSpell(player, spellId);
        }

        // 发送重建完成的调试消息
        if (player->GetSession())
        {
            ChatHandler(player->GetSession()).SendSysMessage("[物品前缀技能] 技能状态重建完成");
        }
    }

    void MSHZItemPrefixSkill::HandleItemOperation(Player* player, Item* item, bool isAdding)
    {
        try
        {
            uint32 itemId = item->GetEntry();
            uint32 spellId = GetItemSpellId(itemId);
            
            // 检查物品是否有前缀配置
            std::string prefix = GetItemPrefix(itemId);
            if (!spellId && prefix.empty())
                return;

            // 发送物品操作的调试消息
            if (player->GetSession())
            {
                if (isAdding)
                    ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat("[物品前缀技能] 获得物品: {}, 前缀: {}, 技能ID: {}", 
                                                          itemId, prefix, spellId));
                else
                    ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat("[物品前缀技能] 失去物品: {}, 前缀: {}, 技能ID: {}", 
                                                          itemId, prefix, spellId));
            }

            if (spellId)
            {
                if (isAdding)
                {
                    if (!SafeLearnSpell(player, spellId))
                    {
                        LOG_ERROR("module.mshz_item_prefix_skill", 
                                 "玩家 {} 获得物品 {} 时学习技能 {} 失败", 
                                 player->GetGUID().ToString(), itemId, spellId);
                    }
                }
                else
                {
                    if (!SafeRemoveSpell(player, spellId))
                    {
                        LOG_WARN("module.mshz_item_prefix_skill",
                                "玩家 {} 失去物品 {} 时技能 {} 删除失败", 
                                player->GetGUID().ToString(), itemId, spellId);
                    }
                }
            }
        }
        catch (const std::exception& e)
        {
            LOG_ERROR("module.mshz_item_prefix_skill",
                     "处理物品操作时发生异常: {}", e.what());
        }
    }

    void MSHZItemPrefixSkill::LearnItemSpell(Player* player, Item* item)
    {
        uint32 spellId = GetItemSpellId(item->GetEntry());
        if (spellId && !player->HasSpell(spellId))
        {
            SafeLearnSpell(player, spellId);
        }
    }

    void MSHZItemPrefixSkill::UnlearnItemSpell(Player* player, uint32 spellId)
    {
        if (player->HasSpell(spellId))
        {
            SafeRemoveSpell(player, spellId);
        }
    }
}