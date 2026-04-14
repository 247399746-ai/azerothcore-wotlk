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
#include "Chat.h"
#include "AllItemScript.h"
#include "SpellMgr.h"
#include "mshz_item_prefix.h"

// 事件钩子处理
class MSHZItemPrefixScript : public PlayerScript
{
public:
    MSHZItemPrefixScript() : PlayerScript("MSHZItemPrefixScript") {}

    // 玩家获得物品时触发
    void OnPlayerStoreNewItem(Player* player, Item* item, uint32 /*count*/) override
    {
        // 处理物品添加
        sMSHZItemPrefix->OnItemAdd(player, item);
    }
    


    // 玩家创建物品时触发
    void OnPlayerCreateItem(Player* player, Item* item, uint32 /*count*/) override
    {
        sMSHZItemPrefix->OnItemAdd(player, item);
    }

    // 玩家获得任务奖励物品时触发
    void OnPlayerQuestRewardItem(Player* player, Item* item, uint32 /*count*/) override
    {
        sMSHZItemPrefix->OnItemAdd(player, item);
    }

    // 玩家获得团队roll奖励物品时触发
    void OnPlayerGroupRollRewardItem(Player* player, Item* item, uint32 /*count*/, RollVote /*voteType*/, Roll* /*roll*/) override
    {
        sMSHZItemPrefix->OnItemAdd(player, item);
    }

    // 玩家拾取物品时触发
    void OnPlayerLootItem(Player* player, Item* item, uint32 /*count*/, ObjectGuid /*lootguid*/) override
    {
        sMSHZItemPrefix->OnItemAdd(player, item);
    }

    // 玩家存储或装备新物品前触发
    void OnPlayerBeforeStoreOrEquipNewItem(Player* player, uint32 /*vendorslot*/, uint32& /*item*/, uint8 /*count*/, uint8 /*bag*/, uint8 slot, ItemTemplate const* /*pProto*/, Creature* /*pVendor*/, VendorItem const* /*crItem*/, bool bStore) override
    {
        // 检查是否是装备物品
        if (!bStore && slot < EQUIPMENT_SLOT_END)
        {
            // 检查装备槽位中是否有旧物品
            Item* oldItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
            if (oldItem)
            {
                sMSHZItemPrefix->OnItemUnequip(player, oldItem);
            }
        }
    }

    // 玩家存储或装备新物品后触发
    void OnPlayerAfterStoreOrEquipNewItem(Player* player, uint32 /*vendorslot*/, Item* item, uint8 /*count*/, uint8 /*bag*/, uint8 /*slot*/, ItemTemplate const* /*pProto*/, Creature* /*pVendor*/, VendorItem const* /*crItem*/, bool /*bStore*/) override
    {
        sMSHZItemPrefix->OnItemAdd(player, item);
    }

    // 玩家装备物品前触发，用于检查是否可以装备物品
    bool OnPlayerCanEquipItem(Player* player, uint8 /*slot*/, uint16& dest, Item* /*pItem*/, bool /*swap*/, bool /*not_loading*/) override
    {
        // 检查是否是装备槽位
        uint8 equipSlot = dest & 0xFF;
        if (equipSlot < EQUIPMENT_SLOT_END)
        {
            // 检查装备槽位中是否有旧物品
            Item* oldItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, equipSlot);
            if (oldItem)
            {
                sMSHZItemPrefix->OnItemUnequip(player, oldItem);
            }
        }
        return true;
    }

    // 玩家装备物品时触发
    void OnPlayerEquip(Player* player, Item* item, uint8 /*bag*/, uint8 /*slot*/, bool /*update*/) override
    {
        sMSHZItemPrefix->OnItemEquip(player, item);
    }

    // 玩家卸下物品时触发
    void OnPlayerUnequip(Player* player, Item* item) override
    {
        sMSHZItemPrefix->OnItemUnequip(player, item);
    }



    // 玩家设置可见物品槽位时触发
    void OnPlayerAfterSetVisibleItemSlot(Player* player, uint8 /*slot*/, Item* item) override
    {
        // 处理物品添加
        if (item)
        {
            sMSHZItemPrefix->OnItemAdd(player, item);
        }
    }// 玩家登录时处理已有的物品
    void OnPlayerLogin(Player* player) override
    {
        // 处理玩家背包中的物品
        for (uint8 bagSlot = INVENTORY_SLOT_BAG_0; bagSlot < INVENTORY_SLOT_BAG_END; ++bagSlot)
        {
            if (Bag* bag = player->GetBagByPos(bagSlot))
            {
                for (uint8 slot = 0; slot < bag->GetBagSize(); ++slot)
                {
                    if (Item* item = bag->GetItemByPos(slot))
                    {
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
                sMSHZItemPrefix->ApplyPrefix(item);
                // 处理装备生效方式的物品
                sMSHZItemPrefix->OnItemEquip(player, item);
            }
        }
    }
};

// 全物品脚本，处理所有物品删除时的逻辑
class MSHZItemPrefixAllItemScript : public AllItemScript
{
public:
    MSHZItemPrefixAllItemScript() : AllItemScript("MSHZItemPrefixAllItemScript") {}

    // 物品被删除时触发
    bool CanItemRemove(Player* player, Item* item) override
    {
        if (player && item)
        {
            sMSHZItemPrefix->OnItemRemove(player, item);
        }
        return true; // 允许删除物品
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
    }
};

// 加载脚本
void Addmshz_item_prefixScripts()
{
    try
    {
        // 注册玩家脚本
        new MSHZItemPrefixScript();
        
        // 注册全物品脚本
        new MSHZItemPrefixAllItemScript();
        
        // 注册世界脚本
        new MSHZItemPrefixWorldScript();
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