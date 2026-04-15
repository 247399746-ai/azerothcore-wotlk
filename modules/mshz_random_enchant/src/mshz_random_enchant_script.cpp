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

#include "mshz_random_enchant_script.h"
#include "mshz_random_enchant.h"
#include "Entities/Player/Player.h"
#include "Spells/SpellMgr.h"
#include "Spells/Spell.h"
#include "DataStores/DBCStores.h"
#include "AllItemScript.h"

// 全物品脚本，处理所有物品的事件
class MSHZRandomEnchantAllItemScript : public AllItemScript
{
public:
    MSHZRandomEnchantAllItemScript() : AllItemScript("MSHZRandomEnchantAllItemScript") {}

    // 物品被使用时触发
    [[nodiscard]] bool CanItemUse(Player* player, Item* item, SpellCastTargets const& targets) override
    {
        if (!player || !item)
            return false;
        
        try
        {
            // 函数开始
            player->Say("[MSHZ] ===== 物品使用事件 =====", LANG_UNIVERSAL);
            
            // 显示物品信息
            ItemTemplate const* itemTemplate = item->GetTemplate();
            if (itemTemplate)
            {
                player->Say(Acore::StringFormat("[MSHZ] 使用物品: ID={}, 名称={}", item->GetEntry(), itemTemplate->Name1).c_str(), LANG_UNIVERSAL);
            }
            else
            {
                player->Say(Acore::StringFormat("[MSHZ] 使用物品: ID={}", item->GetEntry()).c_str(), LANG_UNIVERSAL);
            }
            
            // 检查是否是提取道具
            player->Say("[MSHZ] 检查是否是提取道具...", LANG_UNIVERSAL);
            auto extractConfig = sMSHZRandomEnchant->GetExtractItemConfig(item->GetEntry());
            if (extractConfig)
            {
                player->Say("[MSHZ] 是提取道具", LANG_UNIVERSAL);
                
                // 检查目标是否是物品
                if (targets.GetUnitTarget())
                {
                    player->Say("[MSHZ] 错误: 请选择一个物品作为目标", LANG_UNIVERSAL);
                    return false;
                }
                
                // 从目标获取物品
                Item* targetItem = nullptr;
                
                // 尝试从玩家的当前目标获取物品
                // 这里使用简化实现，实际需要根据AzerothCore的API获取目标
                // 暂时让玩家使用命令来测试功能
                player->Say("[MSHZ] 提示: 请使用 .mshzenchant 命令来测试功能", LANG_UNIVERSAL);
                player->Say("[MSHZ] 例如: .mshzenchant generate 为当前装备生成随机附魔", LANG_UNIVERSAL);
                
                player->Say("[MSHZ] 物品使用事件处理完成", LANG_UNIVERSAL);
                return true;
            }
            
            player->Say("[MSHZ] 不是提取道具", LANG_UNIVERSAL);
            player->Say("[MSHZ] 物品使用事件处理完成", LANG_UNIVERSAL);
            return false;
        }
        catch (std::exception const& e)
        {
            player->Say(Acore::StringFormat("[MSHZ] 物品使用事件处理出错: {}", e.what()).c_str(), LANG_UNIVERSAL);
            return false;
        }
    }
};

// 玩家脚本，处理物品获取时的附魔生成
class MSHZRandomEnchantPlayerScript : public PlayerScript
{
public:
    MSHZRandomEnchantPlayerScript() : PlayerScript("mshz_random_enchant_player_script")
    {}
    
    // 当玩家获得新物品时触发
    void OnPlayerStoreNewItem(Player* player, Item* item, uint32 count) override
    {
        if (!item || !player)
            return;
        
        try
        {
            // 函数开始
            player->Say("[MSHZ] ===== 玩家获得新物品事件 =====", LANG_UNIVERSAL);
            
            // 显示物品信息
            ItemTemplate const* itemTemplate = item->GetTemplate();
            if (itemTemplate)
            {
                player->Say(Acore::StringFormat("[MSHZ] 获得新物品: ID={}, 名称={}, 数量={}", item->GetEntry(), itemTemplate->Name1, count).c_str(), LANG_UNIVERSAL);
            }
            else
            {
                player->Say(Acore::StringFormat("[MSHZ] 获得新物品: ID={}, 数量={}", item->GetEntry(), count).c_str(), LANG_UNIVERSAL);
            }
            
            // 检查物品是否已有附魔
            player->Say("[MSHZ] 检查物品是否已有附魔...", LANG_UNIVERSAL);
            bool hasEnchants = false;
            for (uint8 i = 0; i < 5; ++i)
            {
                if (item->GetEnchantmentId(EnchantmentSlot(PROP_ENCHANTMENT_SLOT_0 + i)))
                {
                    hasEnchants = true;
                    break;
                }
            }
            
            // 如果没有附魔，自动生成
            if (!hasEnchants)
            {
                player->Say("[MSHZ] 物品没有附魔，自动生成...", LANG_UNIVERSAL);
                sMSHZRandomEnchant->GenerateRandomEnchants(item, player);
                
                // 检查是否真的生成了附魔
                bool hasNewEnchants = false;
                for (uint8 i = 0; i < 5; ++i)
                {
                    if (item->GetEnchantmentId(EnchantmentSlot(PROP_ENCHANTMENT_SLOT_0 + i)))
                    {
                        hasNewEnchants = true;
                        break;
                    }
                }
                
                if (hasNewEnchants)
                {
                    if (itemTemplate)
                    {
                        player->Say(Acore::StringFormat("[MSHZ] 为新物品 {} 自动生成了随机附魔", itemTemplate->Name1).c_str(), LANG_UNIVERSAL);
                    }
                    else
                    {
                        player->Say(Acore::StringFormat("[MSHZ] 为新物品 ID={} 自动生成了随机附魔", item->GetEntry()).c_str(), LANG_UNIVERSAL);
                    }
                }
            }
            else
            {
                player->Say("[MSHZ] 物品已有附魔，不需要生成", LANG_UNIVERSAL);
            }
            
            player->Say("[MSHZ] 玩家获得新物品事件处理完成", LANG_UNIVERSAL);
        }
        catch (std::exception const& e)
        {
            player->Say(Acore::StringFormat("[MSHZ] 玩家获得新物品事件处理出错: {}", e.what()).c_str(), LANG_UNIVERSAL);
        }
    }
    
    // 当玩家装备物品时触发
    void OnPlayerEquip(Player* player, Item* item, uint8 bag, uint8 slot, bool update) override
    {
        if (!item || !player)
            return;
        
        try
        {
            // 函数开始
            player->Say("[MSHZ] ===== 物品装备事件 =====", LANG_UNIVERSAL);
            
            // 显示物品信息
            ItemTemplate const* itemTemplate = item->GetTemplate();
            if (itemTemplate)
            {
                player->Say(Acore::StringFormat("[MSHZ] 装备物品: ID={}, 名称={}, 槽位={}", item->GetEntry(), itemTemplate->Name1, slot).c_str(), LANG_UNIVERSAL);
            }
            else
            {
                player->Say(Acore::StringFormat("[MSHZ] 装备物品: ID={}, 槽位={}", item->GetEntry(), slot).c_str(), LANG_UNIVERSAL);
            }
            
            // 检查物品是否已有附魔
            player->Say("[MSHZ] 检查物品是否已有附魔...", LANG_UNIVERSAL);
            bool hasEnchants = false;
            for (uint8 i = 0; i < 5; ++i)
            {
                if (item->GetEnchantmentId(EnchantmentSlot(PROP_ENCHANTMENT_SLOT_0 + i)))
                {
                    hasEnchants = true;
                    break;
                }
            }
            
            // 如果没有附魔，自动生成
            if (!hasEnchants)
            {
                player->Say("[MSHZ] 物品没有附魔，自动生成...", LANG_UNIVERSAL);
                sMSHZRandomEnchant->GenerateRandomEnchants(item, player);
                if (itemTemplate)
                {
                    player->Say(Acore::StringFormat("[MSHZ] 为装备 {} 自动生成了随机附魔", itemTemplate->Name1).c_str(), LANG_UNIVERSAL);
                }
                else
                {
                    player->Say(Acore::StringFormat("[MSHZ] 为装备 ID={} 自动生成了随机附魔", item->GetEntry()).c_str(), LANG_UNIVERSAL);
                }
            }
            else
            {
                player->Say("[MSHZ] 物品已有附魔，不需要生成", LANG_UNIVERSAL);
            }
            
            player->Say("[MSHZ] 物品装备事件处理完成", LANG_UNIVERSAL);
        }
        catch (std::exception const& e)
        {
            player->Say(Acore::StringFormat("[MSHZ] 物品装备事件处理出错: {}", e.what()).c_str(), LANG_UNIVERSAL);
        }
    }
    
    // 当玩家创建物品时触发
    void OnPlayerCreateItem(Player* player, Item* item, uint32 count) override
    {
        if (!item || !player)
            return;
        
        try
        {
            // 函数开始
            player->Say("[MSHZ] ===== 物品创建事件 =====", LANG_UNIVERSAL);
            
            // 显示物品信息
            ItemTemplate const* itemTemplate = item->GetTemplate();
            if (itemTemplate)
            {
                player->Say(Acore::StringFormat("[MSHZ] 物品创建: ID={}, 名称={}, 数量={}", item->GetEntry(), itemTemplate->Name1, count).c_str(), LANG_UNIVERSAL);
            }
            else
            {
                player->Say(Acore::StringFormat("[MSHZ] 物品创建: ID={}, 数量={}", item->GetEntry(), count).c_str(), LANG_UNIVERSAL);
            }
            
            // 为新创建的物品生成随机附魔
            player->Say("[MSHZ] 为新创建的物品生成随机附魔...", LANG_UNIVERSAL);
            
            sMSHZRandomEnchant->GenerateRandomEnchants(item, player);
            
            // 调试信息
            player->Say(Acore::StringFormat("[MSHZ] 物品创建: 为物品 {} 生成了随机附魔", item->GetEntry()).c_str(), LANG_UNIVERSAL);
            player->Say("[MSHZ] 物品创建事件处理完成", LANG_UNIVERSAL);
        }
        catch (std::exception const& e)
        {
            player->Say(Acore::StringFormat("[MSHZ] 物品创建事件处理出错: {}", e.what()).c_str(), LANG_UNIVERSAL);
        }
    }
    
    // 当玩家登录时触发
    void OnPlayerLogin(Player* player) override
    {
        if (!player)
            return;
        
        try
        {
            // 函数开始
            player->Say("[MSHZ] ===== 玩家登录事件 =====", LANG_UNIVERSAL);
            
            // 显示玩家信息
            player->Say(Acore::StringFormat("[MSHZ] 玩家登录: 名称={}", player->GetName().c_str()).c_str(), LANG_UNIVERSAL);
            
            // 遍历玩家的装备，检查是否需要生成附魔
            player->Say("[MSHZ] 检查玩家装备...", LANG_UNIVERSAL);
            
            for (uint8 slot = 0; slot < EQUIPMENT_SLOT_END; ++slot)
            {
                Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
                if (item)
                {
                    // 检查物品是否已有附魔
                    bool hasEnchants = false;
                    for (uint8 i = 0; i < 5; ++i)
                    {
                        if (item->GetEnchantmentId(EnchantmentSlot(PROP_ENCHANTMENT_SLOT_0 + i)))
                        {
                            hasEnchants = true;
                            break;
                        }
                    }
                    
                    // 如果没有附魔，自动生成
                    if (!hasEnchants)
                    {
                        player->Say(Acore::StringFormat("[MSHZ] 装备 {} 没有附魔，自动生成...", item->GetEntry()).c_str(), LANG_UNIVERSAL);
                        sMSHZRandomEnchant->GenerateRandomEnchants(item, player);
                    }
                }
            }
            
            player->Say("[MSHZ] 玩家登录事件处理完成", LANG_UNIVERSAL);
        }
        catch (std::exception const& e)
        {
            player->Say(Acore::StringFormat("[MSHZ] 玩家登录事件处理出错: {}", e.what()).c_str(), LANG_UNIVERSAL);
        }
    }
};

// 注册脚本
void AddSC_MSHZRandomEnchantScript()
{
    try
    {
        new MSHZRandomEnchantAllItemScript();
        new MSHZRandomEnchantPlayerScript();
    }
    catch (std::exception const& e)
    {
        LOG_ERROR("module", "[MSHZ] 注册脚本时出错: {}", e.what());
    }
}