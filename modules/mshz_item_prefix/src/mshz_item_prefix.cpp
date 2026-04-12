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

#include "mshz_item_prefix.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "Chat.h"
#include "SpellMgr.h"

MSHZItemPrefix* MSHZItemPrefix::instance()
{
    static MSHZItemPrefix instance;
    return &instance;
}

MSHZItemPrefix::MSHZItemPrefix() {}

MSHZItemPrefix::~MSHZItemPrefix() {}

void MSHZItemPrefix::LoadConfig()
{
    _itemPrefixConfigs.clear();

    LOG_INFO("module", "开始加载物品前缀配置...");

    try
    {
        QueryResult result = WorldDatabase.Query("SELECT 物品ID, 前缀, 技能ID FROM _MSHZ_物品前缀");
        if (!result)
        {
            LOG_INFO("module", "加载物品前缀配置: 没有找到配置数据");
            return;
        }

        uint32 count = 0;
        do
        {
            Field* fields = result->Fetch();
            ItemPrefixConfig config;
            config.itemId = fields[0].Get<uint32>();
            config.prefix = fields[1].Get<std::string>();
            config.spellId = fields[2].Get<uint32>();

            _itemPrefixConfigs[config.itemId] = config;
            LOG_INFO("module", "加载物品前缀配置: 物品ID={}, 前缀={}, 技能ID={}", config.itemId, config.prefix, config.spellId);
            count++;
        } while (result->NextRow());

        LOG_INFO("module", "加载物品前缀配置: 成功加载 {} 条配置", count);
    }
    catch (std::exception const& e)
    {
        LOG_INFO("module", "加载物品前缀配置时出错: {}", e.what());
    }
    catch (...)
    {
        LOG_INFO("module", "加载物品前缀配置时发生未知错误");
    }
}

MSHZItemPrefix::ItemPrefixConfig const* MSHZItemPrefix::GetItemPrefixConfig(uint32 itemId) const
{
    LOG_INFO("module", "查找物品前缀配置: 物品ID={}", itemId);
    auto itr = _itemPrefixConfigs.find(itemId);
    if (itr != _itemPrefixConfigs.end())
    {
        LOG_INFO("module", "找到物品前缀配置: 物品ID={}, 前缀={}, 技能ID={}", 
            itr->second.itemId, itr->second.prefix, itr->second.spellId);
        return &itr->second;
    }
    LOG_INFO("module", "未找到物品前缀配置: 物品ID={}", itemId);
    return nullptr;
}

void MSHZItemPrefix::ApplyPrefix(Item* item)
{
    if (!item)
    {
        LOG_INFO("module", "ApplyPrefix: 物品指针为空");
        return;
    }

    uint32 itemId = item->GetEntry();
    LOG_INFO("module", "ApplyPrefix: 处理物品ID={}", itemId);

    ItemPrefixConfig const* config = GetItemPrefixConfig(itemId);
    if (!config)
    {
        LOG_INFO("module", "ApplyPrefix: 未找到物品配置");
        return;
    }

    const ItemTemplate* proto = item->GetTemplate();
    if (!proto)
    {
        LOG_INFO("module", "ApplyPrefix: 物品模板为空");
        return;
    }

    std::string baseName = proto->Name1;
    std::string newName = config->prefix + baseName;
    std::string oldName = baseName;

    LOG_INFO("module", "ApplyPrefix: 物品原始名称='{}', 基础名称='{}', 前缀='{}', 新名称='{}", 
        oldName, baseName, config->prefix, newName);

    // 物品名称修改逻辑
    LOG_INFO("module", "ApplyPrefix: 准备应用新名称='{}", newName);
    
    Player* owner = item->GetOwner();
    if (owner)
    {
        LOG_INFO("module", "ApplyPrefix: 找到物品所有者，开始处理");
        
        // 发送详细调试信息到聊天框
        LOG_INFO("module", "ApplyPrefix: 准备发送调试信息");
        ChatHandler(owner->GetSession()).PSendSysMessage("[物品前缀] 测试消息: 调试信息开始");
        ChatHandler(owner->GetSession()).PSendSysMessage("[物品前缀] 物品ID: {}", itemId);
        ChatHandler(owner->GetSession()).PSendSysMessage("[物品前缀] 原始名称: {}", oldName);
        ChatHandler(owner->GetSession()).PSendSysMessage("[物品前缀] 基础名称: {}", baseName);
        ChatHandler(owner->GetSession()).PSendSysMessage("[物品前缀] 应用前缀: {}", config->prefix);
        ChatHandler(owner->GetSession()).PSendSysMessage("[物品前缀] 新名称: {}", newName);
        ChatHandler(owner->GetSession()).PSendSysMessage("[物品前缀] 物品名称已更新，请重新打开背包查看");
        LOG_INFO("module", "ApplyPrefix: 调试信息发送完成");
        
        // 设置物品文本，用于存储修改后的名称
        item->SetText(newName);
        LOG_INFO("module", "ApplyPrefix: 已设置物品文本为新名称");
        
        item->SetState(ITEM_CHANGED, owner);
        LOG_INFO("module", "ApplyPrefix: 已设置物品状态为ITEM_CHANGED");
        
        // 向客户端发送物品查询响应，强制更新物品信息
        ItemTemplate const* pProto = item->GetTemplate();
        if (pProto)
        {
            std::string Name = newName; // 使用新名称
            std::string Description = pProto->Description;
            
            int loc_idx = owner->GetSession()->GetSessionDbLocaleIndex();
            if (loc_idx >= 0)
            {
                if (ItemLocale const* il = sObjectMgr->GetItemLocale(pProto->ItemId))
                {
                    ObjectMgr::GetLocaleString(il->Description, loc_idx, Description);
                }
            }
            
            WorldPacket queryData(SMSG_ITEM_QUERY_SINGLE_RESPONSE, 600);
            queryData << pProto->ItemId;
            queryData << pProto->Class;
            queryData << pProto->SubClass;
            queryData << pProto->SoundOverrideSubclass;
            queryData << Name;
            queryData << uint8(0x00); // pProto->Name2
            queryData << uint8(0x00); // pProto->Name3
            queryData << uint8(0x00); // pProto->Name4
            queryData << pProto->DisplayInfoID;
            queryData << pProto->Quality;
            queryData << pProto->Flags;
            queryData << pProto->Flags2;
            queryData << pProto->BuyPrice;
            queryData << pProto->SellPrice;
            queryData << pProto->InventoryType;
            queryData << pProto->AllowableClass;
            queryData << pProto->AllowableRace;
            queryData << pProto->ItemLevel;
            queryData << pProto->RequiredLevel;
            queryData << pProto->RequiredSkill;
            queryData << pProto->RequiredSkillRank;
            queryData << pProto->RequiredSpell;
            queryData << pProto->RequiredHonorRank;
            queryData << pProto->RequiredCityRank;
            queryData << pProto->RequiredReputationFaction;
            queryData << pProto->RequiredReputationRank;
            queryData << int32(pProto->MaxCount);
            queryData << int32(pProto->Stackable);
            queryData << pProto->ContainerSlots;
            queryData << pProto->StatsCount; // item stats count
            for (uint32 i = 0; i < pProto->StatsCount; ++i)
            {
                queryData << pProto->ItemStat[i].ItemStatType;
                queryData << pProto->ItemStat[i].ItemStatValue;
            }
            queryData << pProto->ScalingStatDistribution; // scaling stats distribution
            queryData << pProto->ScalingStatValue; // some kind of flags used to determine stat values column
            for (int i = 0; i < MAX_ITEM_PROTO_DAMAGES; ++i)
            {
                queryData << pProto->Damage[i].DamageMin;
                queryData << pProto->Damage[i].DamageMax;
                queryData << pProto->Damage[i].DamageType;
            }
            
            // resistances (7)
            queryData << pProto->Armor;
            queryData << pProto->HolyRes;
            queryData << pProto->FireRes;
            queryData << pProto->NatureRes;
            queryData << pProto->FrostRes;
            queryData << pProto->ShadowRes;
            queryData << pProto->ArcaneRes;
            
            queryData << pProto->Delay;
            queryData << pProto->AmmoType;
            queryData << pProto->RangedModRange;
            
            for (int s = 0; s < MAX_ITEM_PROTO_SPELLS; ++s)
            {
                // send DBC data for cooldowns in same way as it used in Spell::SendSpellCooldown
                // use `item_template` or if not set then only use spell cooldowns
                SpellInfo const* spell = sSpellMgr->GetSpellInfo(pProto->Spells[s].SpellId);
                if (spell)
                {
                    bool db_data = pProto->Spells[s].SpellCooldown >= 0 || pProto->Spells[s].SpellCategoryCooldown >= 0;
                    
                    queryData << pProto->Spells[s].SpellId;
                    queryData << pProto->Spells[s].SpellTrigger;
                    queryData << int32(pProto->Spells[s].SpellCharges);
                    
                    if (db_data)
                    {
                        queryData << uint32(pProto->Spells[s].SpellCooldown);
                        queryData << uint32(pProto->Spells[s].SpellCategory);
                        queryData << uint32(pProto->Spells[s].SpellCategoryCooldown);
                    }
                    else
                    {
                        queryData << uint32(spell->RecoveryTime);
                        queryData << uint32(spell->GetCategory());
                        queryData << uint32(spell->CategoryRecoveryTime);
                    }
                }
                else
                {
                    queryData << uint32(0);
                    queryData << uint32(0);
                    queryData << uint32(0);
                    queryData << uint32(-1);
                    queryData << uint32(0);
                    queryData << uint32(-1);
                }
            }
            queryData << pProto->Bonding;
            queryData << Description;
            queryData << pProto->PageText;
            queryData << pProto->LanguageID;
            queryData << pProto->PageMaterial;
            queryData << pProto->StartQuest;
            queryData << pProto->LockID;
            queryData << int32(pProto->Material);
            queryData << pProto->Sheath;
            queryData << pProto->RandomProperty;
            queryData << pProto->RandomSuffix;
            queryData << pProto->Block;
            queryData << pProto->ItemSet;
            queryData << pProto->MaxDurability;
            queryData << pProto->Area;
            queryData << pProto->Map; // Added in 1.12.x & 2.0.1 client branch
            queryData << pProto->BagFamily;
            queryData << pProto->TotemCategory;
            for (int s = 0; s < MAX_ITEM_PROTO_SOCKETS; ++s)
            {
                queryData << pProto->Socket[s].Color;
                queryData << pProto->Socket[s].Content;
            }
            queryData << pProto->socketBonus;
            queryData << pProto->GemProperties;
            queryData << pProto->RequiredDisenchantSkill;
            queryData << pProto->ArmorDamageModifier;
            queryData << pProto->Duration; // added in 2.4.2.8209, duration (seconds)
            queryData << pProto->ItemLimitCategory; // WotLK, ItemLimitCategory
            queryData << pProto->HolidayId; // Holiday.dbc?
            
            owner->GetSession()->SendPacket(&queryData);
            LOG_INFO("module", "ApplyPrefix: 已向客户端发送物品查询响应，物品ID: {}, 新名称: {}", pProto->ItemId, Name);
            
            // 将物品添加到对象更新列表，确保客户端收到更新
            item->AddToObjectUpdate();
            LOG_INFO("module", "ApplyPrefix: 已将物品添加到对象更新列表");
        }
    }
    else
    {
        LOG_INFO("module", "ApplyPrefix: 物品无所有者，无法设置状态");
    }
}

void MSHZItemPrefix::OnItemAdd(Player* player, Item* item)
{
    if (!player || !item)
        return;

    // 发送调试信息到聊天框
    const ItemTemplate* proto = item->GetTemplate();
    if (proto)
    {
        ChatHandler(player->GetSession()).SendNotification("[物品前缀] 检测到物品获得: {}", proto->Name1);
    }

    // 应用前缀
    ApplyPrefix(item);

    // 自动学习技能
    uint32 itemId = item->GetEntry();
    ItemPrefixConfig const* config = GetItemPrefixConfig(itemId);
    if (config)
    {
        if (config->spellId > 0)
        {
            if (!player->HasSpell(config->spellId))
            {
                player->learnSpell(config->spellId);
                SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(config->spellId);
                if (spellInfo)
                {
                    ChatHandler(player->GetSession()).SendNotification("[物品前缀] 自动学习技能: {}", spellInfo->SpellName[player->GetSession()->GetSessionDbcLocale()]);
                }
                else
                {
                    ChatHandler(player->GetSession()).SendNotification("[物品前缀] 尝试学习技能 ID: {}，但技能不存在", config->spellId);
                }
            }
            else
            {
                ChatHandler(player->GetSession()).SendNotification("[物品前缀] 技能已学习，跳过学习");
            }
        }
        else
        {
            ChatHandler(player->GetSession()).SendNotification("[物品前缀] 该物品未配置技能");
        }
    }
    else
    {
        ChatHandler(player->GetSession()).SendNotification("[物品前缀] 该物品未配置前缀");
    }
}