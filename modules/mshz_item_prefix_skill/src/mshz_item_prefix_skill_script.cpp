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
#include "WorldSession.h"
#include "ItemTemplate.h"
#include "ObjectMgr.h"
#include "Chat.h"
#include "ServerScript.h"
#include "Opcodes.h"
#include "mshz_item_prefix_skill.h"

// 玩家脚本：处理玩家登录、物品获得/移除
class MSHZItemPrefixSkillPlayerScript : public PlayerScript
{
public:
    MSHZItemPrefixSkillPlayerScript() : PlayerScript("MSHZItemPrefixSkillPlayerScript") {}

    void OnPlayerLogin(Player* player)
    {
        sMSHZItemPrefixSkill->OnPlayerLogin(player);
    }

    void OnPlayerLootItem(Player* player, Item* item, uint32 /*count*/, ObjectGuid /*lootguid*/)
    {
        sMSHZItemPrefixSkill->OnPlayerAddItem(player, item);
    }

    void OnPlayerStoreNewItem(Player* player, Item* item, uint32 /*count*/)
    {
        sMSHZItemPrefixSkill->OnPlayerAddItem(player, item);
    }

    void OnPlayerCreateItem(Player* player, Item* item, uint32 /*count*/)
    {
        sMSHZItemPrefixSkill->OnPlayerAddItem(player, item);
    }

    void OnPlayerQuestRewardItem(Player* player, Item* item, uint32 /*count*/)
    {
        sMSHZItemPrefixSkill->OnPlayerAddItem(player, item);
    }

    void OnPlayerAfterStoreOrEquipNewItem(Player* player, uint32 /*vendorslot*/, Item* item, uint8 /*count*/, uint8 /*bag*/, uint8 /*slot*/, ItemTemplate const* /*pProto*/, Creature* /*pVendor*/, VendorItem const* /*crItem*/, bool /*bStore*/)
    {
        sMSHZItemPrefixSkill->OnPlayerAddItem(player, item);
    }

    void OnPlayerAfterMoveItemFromInventory(Player* player, Item* item, uint8 /*bag*/, uint8 /*slot*/, bool /*update*/)
    {
        sMSHZItemPrefixSkill->OnPlayerRemoveItem(player, item);
    }

    void OnPlayerUnequip(Player* player, Item* item)
    {
        sMSHZItemPrefixSkill->OnPlayerRemoveItem(player, item);
    }
};

// 世界脚本：处理服务器启动/关闭
class MSHZItemPrefixSkillWorldScript : public WorldScript
{
public:
    MSHZItemPrefixSkillWorldScript() : WorldScript("MSHZItemPrefixSkillWorldScript") {}

    void OnStartup()
    {
        // 服务器启动时加载配置
        sMSHZItemPrefixSkill->LoadConfig();
    }

    void OnShutdown()
    {
        // 服务器关闭时的清理工作
    }
};

// 物品脚本：处理物品相关事件
class MSHZItemPrefixSkillItemScript : public ItemScript
{
public:
    MSHZItemPrefixSkillItemScript() : ItemScript("MSHZItemPrefixSkillItemScript") {}

    bool OnItemRemove(Player* player, Item* item)
    {
        sMSHZItemPrefixSkill->OnPlayerRemoveItem(player, item);
        return true;
    }

    // 当物品被查询时调用
    void OnItemQuery(Item* item, WorldSession* session)
    {
        if (!item || !session)
            return;

        uint32 itemId = item->GetEntry();
        std::string prefix = sMSHZItemPrefixSkill->GetItemPrefix(itemId);
        
        if (!prefix.empty())
        {
            // 这里可以尝试修改物品的显示名称
            // 注意：具体的实现可能需要不同的方法
            session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 物品查询: 物品ID={}, 前缀={}", itemId, prefix));
        }
    }
};

// 服务器脚本：处理数据包发送
class MSHZItemPrefixSkillServerScript : public ServerScript
{
public:
    MSHZItemPrefixSkillServerScript() : ServerScript("MSHZItemPrefixSkillServerScript", { SERVERHOOK_CAN_PACKET_SEND }) {}

    bool CanPacketSend(WorldSession* session, WorldPacket const& packet) override
    {
        // 检查session是否为空
        if (!session)
            return true;

        // 检查是否是物品查询响应数据包
        if (packet.GetOpcode() == SMSG_ITEM_QUERY_SINGLE_RESPONSE)
        {
            // 发送调试消息：开始处理物品查询响应
            session->SendAreaTriggerMessage("[物品前缀技能] 开始处理物品查询响应数据包");

            // 保存原始数据包的内容
            std::vector<uint8> originalData(packet.contents(), packet.contents() + packet.size());

            // 发送调试消息：数据包大小
            session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 原始数据包大小: {}", originalData.size()));

            // 创建数据包的副本以便修改
            WorldPacket modifiedPacket(packet);
            modifiedPacket.rpos(0); // 重置读取位置

            // 读取物品ID
            uint32 itemId;
            modifiedPacket >> itemId;

            // 发送调试消息：物品ID
            session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 物品ID: {}", itemId));

            // 读取物品类别、子类和声音覆盖子类
            uint32 itemClass, itemSubClass, soundOverrideSubclass;
            modifiedPacket >> itemClass >> itemSubClass >> soundOverrideSubclass;

            // 发送调试消息：物品类别信息
            session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 物品类别: {}, 子类: {}, 声音覆盖子类: {}", 
                                              itemClass, itemSubClass, soundOverrideSubclass));

            // 读取原始物品名称
            std::string itemName;
            modifiedPacket >> itemName;

            // 发送调试消息：原始物品名称
            session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 原始物品名称: '{}'", itemName));

            // 计算物品名称在数据包中的位置（减去opcode和大小的长度）
            std::size_t namePosition = modifiedPacket.rpos() - itemName.length() - 1 - 4; // -1 for null terminator, -4 for opcode and size

            // 发送调试消息：名称位置
            session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 物品名称在数据包中的位置: {}", namePosition));

            // 检查物品是否有前缀配置
            std::string prefix = sMSHZItemPrefixSkill->GetItemPrefix(itemId);

            // 发送调试消息：前缀配置
            session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 物品前缀: '{}'", prefix));

            if (!prefix.empty())
            {
                // 创建新的物品名称
                std::string newName = prefix + " " + itemName;

                // 发送调试消息：新物品名称
                session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 新物品名称: '{}'", newName));

                // 计算需要调整的长度
                int lengthDiff = newName.length() - itemName.length();

                // 发送调试消息：长度差异
                session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 长度差异: {} (原始: {}, 新: {})", 
                                                  lengthDiff, itemName.length(), newName.length()));

                // 创建新的数据包
                WorldPacket newPacket(SMSG_ITEM_QUERY_SINGLE_RESPONSE, packet.size() + lengthDiff);

                // 发送调试消息：新数据包大小
                session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 新数据包大小: {}", packet.size() + lengthDiff));

                // 复制名称之前的数据
                newPacket.append(originalData.data(), namePosition);

                // 发送调试消息：复制名称之前的数据长度
                session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 复制名称之前的数据长度: {}", namePosition));

                // 添加新的物品名称（包括null terminator）
                newPacket << newName;

                // 发送调试消息：添加新物品名称后的数据包大小
                session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 添加新物品名称后的数据包大小: {}", newPacket.size()));

                // 计算名称之后的数据长度
                std::size_t afterNameLength = originalData.size() - (namePosition + itemName.length() + 1);

                // 发送调试消息：名称之后的数据长度
                session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 名称之后的数据长度: {}", afterNameLength));

                // 复制名称之后的数据
                newPacket.append(originalData.data() + namePosition + itemName.length() + 1, afterNameLength);

                // 发送调试消息：复制名称之后的数据后的数据包大小
                session->SendAreaTriggerMessage(Acore::StringFormat("[物品前缀技能] 复制名称之后的数据后的数据包大小: {}", newPacket.size()));

                // 发送修改后的数据包
                session->SendPacket(&newPacket);

                // 发送调试消息：发送修改后的数据包
                session->SendAreaTriggerMessage("[物品前缀技能] 发送修改后的数据包");

                // 返回false，阻止原始数据包的发送
                return false;
            }
            else
            {
                // 发送调试消息：没有前缀配置
                session->SendAreaTriggerMessage("[物品前缀技能] 物品没有前缀配置，使用原始数据包");
            }
        }

        // 其他数据包正常发送
        return true;
    }
};

// 注册所有脚本
void AddSC_MSHZ_Item_Prefix_Skill_Scripts()
{
    new MSHZItemPrefixSkillPlayerScript();
    new MSHZItemPrefixSkillWorldScript();
    new MSHZItemPrefixSkillItemScript();
    new MSHZItemPrefixSkillServerScript();
}

// 脚本入口点
void Addmshz_item_prefix_skillScripts() {
    AddSC_MSHZ_Item_Prefix_Skill_Scripts();
    AddSC_MSHZ_Item_Prefix_Skill_Module();
}

