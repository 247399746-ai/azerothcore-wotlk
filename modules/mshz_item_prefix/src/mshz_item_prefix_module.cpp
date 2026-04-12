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
#include "Player.h"
#include "Item.h"
#include "Bag.h"
#include "World.h"
#include "mshz_item_prefix.h"

// 事件钩子处理
class MSHZItemPrefixScript : public PlayerScript
{
public:
    MSHZItemPrefixScript() : PlayerScript("MSHZItemPrefixScript") {}

    // 玩家获得物品时触发
    void OnPlayerStoreNewItem(Player* player, Item* item, uint32 /*count*/)
    {
        LOG_INFO("module", "MSHZItemPrefixScript: OnPlayerStoreNewItem 事件触发");
        sMSHZItemPrefix->OnItemAdd(player, item);
    }

    // 玩家创建物品时触发
    void OnPlayerCreateItem(Player* player, Item* item, uint32 /*count*/)
    {
        LOG_INFO("module", "MSHZItemPrefixScript: OnPlayerCreateItem 事件触发");
        sMSHZItemPrefix->OnItemAdd(player, item);
    }

    // 玩家获得任务奖励物品时触发
    void OnPlayerQuestRewardItem(Player* player, Item* item, uint32 /*count*/)
    {
        LOG_INFO("module", "MSHZItemPrefixScript: OnPlayerQuestRewardItem 事件触发");
        sMSHZItemPrefix->OnItemAdd(player, item);
    }

    // 玩家获得团队roll奖励物品时触发
    void OnPlayerGroupRollRewardItem(Player* player, Item* item, uint32 /*count*/, RollVote /*voteType*/, Roll* /*roll*/)
    {
        LOG_INFO("module", "MSHZItemPrefixScript: OnPlayerGroupRollRewardItem 事件触发");
        sMSHZItemPrefix->OnItemAdd(player, item);
    }

    // 玩家拾取物品时触发
    void OnPlayerLootItem(Player* player, Item* item, uint32 /*count*/, ObjectGuid /*lootguid*/)
    {
        LOG_INFO("module", "MSHZItemPrefixScript: OnPlayerLootItem 事件触发");
        sMSHZItemPrefix->OnItemAdd(player, item);
    }

    // 玩家存储或装备新物品后触发
    void OnPlayerAfterStoreOrEquipNewItem(Player* player, uint32 /*vendorslot*/, Item* item, uint8 /*count*/, uint8 /*bag*/, uint8 /*slot*/, ItemTemplate const* /*pProto*/, Creature* /*pVendor*/, VendorItem const* /*crItem*/, bool /*bStore*/)
    {
        LOG_INFO("module", "MSHZItemPrefixScript: OnPlayerAfterStoreOrEquipNewItem 事件触发");
        sMSHZItemPrefix->OnItemAdd(player, item);
    }

    // 玩家装备物品时触发
    void OnPlayerEquip(Player* player, Item* item, uint8 /*bag*/, uint8 /*slot*/, bool /*update*/)
    {
        LOG_INFO("module", "MSHZItemPrefixScript: OnPlayerEquip 事件触发");
        sMSHZItemPrefix->OnItemAdd(player, item);
    }

    // 玩家设置可见物品槽位时触发
    void OnPlayerAfterSetVisibleItemSlot(Player* player, uint8 /*slot*/, Item* item)
    {
        LOG_INFO("module", "MSHZItemPrefixScript: OnPlayerAfterSetVisibleItemSlot 事件触发");
        sMSHZItemPrefix->OnItemAdd(player, item);
    }

    // 玩家登录时处理已有的物品
    void OnLogin(Player* player)
    {
        LOG_INFO("module", "MSHZItemPrefixScript: OnLogin 事件触发");
        // 处理玩家背包中的物品
        for (uint8 bagSlot = INVENTORY_SLOT_BAG_0; bagSlot < INVENTORY_SLOT_BAG_END; ++bagSlot)
        {
            if (Bag* bag = player->GetBagByPos(bagSlot))
            {
                for (uint8 slot = 0; slot < bag->GetBagSize(); ++slot)
                {
                    if (Item* item = bag->GetItemByPos(slot))
                    {
                        LOG_INFO("module", "MSHZItemPrefixScript: 处理背包物品: 物品ID={}", item->GetEntry());
                        sMSHZItemPrefix->ApplyPrefix(item);
                    }
                }
            }
        }

        // 处理玩家装备中的物品
        for (uint8 i = EQUIPMENT_SLOT_START; i < EQUIPMENT_SLOT_END; ++i)
        {
            if (Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, i))
            {
                LOG_INFO("module", "MSHZItemPrefixScript: 处理装备物品: 物品ID={}", item->GetEntry());
                sMSHZItemPrefix->ApplyPrefix(item);
            }
        }
    }
};

// 世界脚本，用于在服务器启动后加载配置
class MSHZItemPrefixWorldScript : public WorldScript
{
public:
    MSHZItemPrefixWorldScript() : WorldScript("MSHZItemPrefixWorldScript") {}

    void OnStartup() override
    {
        // 服务器启动后加载配置
        sMSHZItemPrefix->LoadConfig();
        LOG_INFO("module", "物品前缀模块加载完成");
    }
};

// 加载脚本
void Addmshz_item_prefixScripts()
{
    try
    {
        // 注册玩家脚本
        new MSHZItemPrefixScript();
        
        // 注册世界脚本
        new MSHZItemPrefixWorldScript();
        
        LOG_INFO("module", "物品前缀模块脚本注册成功");
    }
    catch (std::exception const& e)
    {
        LOG_ERROR("module", "物品前缀模块注册脚本时出错: {}", e.what());
    }
    catch (...)
    {
        LOG_ERROR("module", "物品前缀模块注册脚本时发生未知错误");
    }
}