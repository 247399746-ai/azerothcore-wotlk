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

#include "mshz_random_enchant.h"
#include "Entities/Player/Player.h"
#include "Spells/SpellMgr.h"
#include "DataStores/DBCStores.h"
#include "Chat/Chat.h"
#include "Log.h"

MSHZRandomEnchant* MSHZRandomEnchant::instance()
{
    static MSHZRandomEnchant instance;
    return &instance;
}

MSHZRandomEnchant::MSHZRandomEnchant() :
    _maxEnchants(5),
    _minEnchants(1)
{}

MSHZRandomEnchant::~MSHZRandomEnchant()
{}

void MSHZRandomEnchant::LoadConfigData(bool showLog)
{
    _enchantConfigs.clear();
    _extractConfigs.clear();
    _extractItemConfigs.clear();

    try
    {
        QueryResult result = WorldDatabase.Query("SELECT `附魔组ID`, `附魔ID`, `附魔名称`, `概率`, `最大数量` FROM `_mshz_配置_随机附魔`");
        if (result)
        {
            uint32 count = 0;
            do
            {
                Field* fields = result->Fetch();
                EnchantConfig config;
                config.groupId = fields[0].Get<uint32>();
                config.enchantId = fields[1].Get<uint32>();
                config.enchantName = fields[2].Get<std::string>();
                config.chance = fields[3].Get<float>();
                config.maxCount = fields[4].Get<uint32>();
                _enchantConfigs.push_back(config);
                count++;
            } while (result->NextRow());
        }
    }
    catch (std::exception const& e)
    {
    }

    try
    {
        QueryResult result = WorldDatabase.Query("SELECT `物品ID`, `附魔组ID`, `是否可提取`, `是否可附魔` FROM `_mshz_配置_提取与覆盖`");
        if (result)
        {
            uint32 count = 0;
            do
            {
                Field* fields = result->Fetch();
                ExtractConfig config;
                config.entry = fields[0].Get<uint32>();
                config.enchantGroupId = fields[1].Get<uint32>();
                config.canExtract = fields[2].Get<bool>();
                config.canEnchant = fields[3].Get<bool>();
                _extractConfigs[config.entry] = config;
                count++;
            } while (result->NextRow());
        }
    }
    catch (std::exception const& e)
    {
    }

    try
    {
        QueryResult result = WorldDatabase.Query("SELECT `提取道具ID`, `提取类型`, `提取成功率`, `覆盖成功率` FROM `_mshz_配置_提取道具`");
        if (result)
        {
            uint32 count = 0;
            do
            {
                Field* fields = result->Fetch();
                ExtractItemConfig config;
                config.extractItemId = fields[0].Get<uint32>();
                config.extractType = fields[1].Get<std::string>();
                config.extractChance = fields[2].Get<float>();
                config.coverChance = fields[3].Get<float>();
                _extractItemConfigs[config.extractItemId] = config;
                count++;
            } while (result->NextRow());
        }
    }
    catch (std::exception const& e)
    {
    }

    try
    {
        QueryResult result = WorldDatabase.Query("SELECT `每件装备最大附魔数量`, `每件装备最小附魔数量` FROM `_mshz_配置_全局设置`");
        if (result)
        {
            Field* fields = result->Fetch();
            _maxEnchants = fields[0].Get<uint32>();
            _minEnchants = fields[1].Get<uint32>();
        }
    }
    catch (std::exception const& e)
    {
    }
}

void MSHZRandomEnchant::GenerateRandomEnchants(Item* item, Player* player)
{
    if (!item)
    {
        return;
    }

    std::vector<EnchantConfig> tempEnchantConfigs;
    try
    {
        QueryResult result = WorldDatabase.Query("SELECT `附魔组ID`, `附魔ID`, `附魔名称`, `概率`, `最大数量` FROM `_mshz_配置_随机附魔`");
        if (result)
        {
            uint32 count = 0;
            do
            {
                Field* fields = result->Fetch();
                EnchantConfig config;
                config.groupId = fields[0].Get<uint32>();
                config.enchantId = fields[1].Get<uint32>();
                config.enchantName = fields[2].Get<std::string>();
                config.chance = fields[3].Get<float>();
                config.maxCount = fields[4].Get<uint32>();
                tempEnchantConfigs.push_back(config);
                count++;
            } while (result->NextRow());
        }
    }
    catch (std::exception const& e)
    {
        return;
    }

    std::map<uint32, ExtractConfig> tempExtractConfigs;
    try
    {
        QueryResult result = WorldDatabase.Query("SELECT `物品ID`, `附魔组ID`, `是否可提取`, `是否可附魔` FROM `_mshz_配置_提取与覆盖`");
        if (result)
        {
            uint32 count = 0;
            do
            {
                Field* fields = result->Fetch();
                ExtractConfig config;
                config.entry = fields[0].Get<uint32>();
                config.enchantGroupId = fields[1].Get<uint32>();
                config.canExtract = fields[2].Get<bool>();
                config.canEnchant = fields[3].Get<bool>();
                tempExtractConfigs[config.entry] = config;
                count++;
            } while (result->NextRow());
        }
    }
    catch (std::exception const& e)
    {
        return;
    }

    uint32 tempMaxEnchants = 5;
    uint32 tempMinEnchants = 1;
    try
    {
        QueryResult result = WorldDatabase.Query("SELECT `每件装备最大附魔数量`, `每件装备最小附魔数量` FROM `_mshz_配置_全局设置`");
        if (result)
        {
            Field* fields = result->Fetch();
            tempMaxEnchants = fields[0].Get<uint32>();
            tempMinEnchants = fields[1].Get<uint32>();
        }
    }
    catch (std::exception const& e)
    {
        return;
    }

    _enchantConfigs = tempEnchantConfigs;
    _extractConfigs = tempExtractConfigs;
    _maxEnchants = tempMaxEnchants;
    _minEnchants = tempMinEnchants;

    if (!IsItemCanEnchant(item->GetEntry()))
    {
        return;
    }

    uint32 enchantCount = urand(tempMinEnchants, tempMaxEnchants);
    if (enchantCount > 5)
        enchantCount = 5;
    if (enchantCount < 1)
        enchantCount = 1;

    for (uint8 i = PROP_ENCHANTMENT_SLOT_0; i < MAX_ENCHANTMENT_SLOT; i++)
    {
        item->ClearEnchantment(EnchantmentSlot(i));
    }

    for (uint32 i = 0; i < enchantCount; ++i)
    {
        uint32 groupId = 1;
        auto extractConfigIt = tempExtractConfigs.find(item->GetEntry());
        if (extractConfigIt != tempExtractConfigs.end())
        {
            groupId = extractConfigIt->second.enchantGroupId;
        }
        else
        {
            groupId = urand(1, 2);
        }

        uint32 enchantId = 0;
        if (!tempEnchantConfigs.empty())
        {
            std::vector<EnchantConfig> groupEnchants;
            for (auto& config : tempEnchantConfigs)
            {
                if (config.groupId == groupId)
                    groupEnchants.push_back(config);
            }

            if (!groupEnchants.empty())
            {
                float totalChance = 0.0f;
                for (auto& config : groupEnchants)
                    totalChance += config.chance;

                float random = (float)urand(0, 10000) / 10000.0f * totalChance;
                float current = 0.0f;
                for (auto& config : groupEnchants)
                {
                    current += config.chance;
                    if (random <= current)
                    {
                        enchantId = config.enchantId;
                        break;
                    }
                }
            }
        }

        if (enchantId)
        {
            if (!sSpellItemEnchantmentStore.LookupEntry(enchantId))
            {
                if (i == 0)
                    enchantId = 1;
                else if (i == 1)
                    enchantId = 2;
                else if (i == 2)
                    enchantId = 3;
                else if (i == 3)
                    enchantId = 4;
                else
                    enchantId = 5;
            }

            if (i < 5)
            {
                Player* itemOwner = item->GetOwner();
                if (itemOwner)
                {
                    item->SetEnchantment(EnchantmentSlot(PROP_ENCHANTMENT_SLOT_0 + i), enchantId, 0, 0);
                }
                else
                {
                    item->SetUInt32Value(ITEM_FIELD_ENCHANTMENT_1_1 + (PROP_ENCHANTMENT_SLOT_0 + i) * MAX_ENCHANTMENT_OFFSET + ENCHANTMENT_ID_OFFSET, enchantId);
                    item->SetUInt32Value(ITEM_FIELD_ENCHANTMENT_1_1 + (PROP_ENCHANTMENT_SLOT_0 + i) * MAX_ENCHANTMENT_OFFSET + ENCHANTMENT_DURATION_OFFSET, 0);
                    item->SetUInt32Value(ITEM_FIELD_ENCHANTMENT_1_1 + (PROP_ENCHANTMENT_SLOT_0 + i) * MAX_ENCHANTMENT_OFFSET + ENCHANTMENT_CHARGES_OFFSET, 0);
                    item->SetState(ITEM_CHANGED, player);
                }
            }
        }
    }

    try
    {
        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        if (trans)
        {
            item->SaveToDB(trans);
            CharacterDatabase.CommitTransaction(trans);
            if (player)
            {
                item->SetState(ITEM_CHANGED, player);
            }
        }
    }
    catch (std::exception const& e)
    {
    }
}

bool MSHZRandomEnchant::ExtractSingleEnchant(Player* player, Item* targetItem, Item* extractItem)
{
    if (!player || !targetItem || !extractItem)
    {
        return false;
    }

    if (!IsItemCanExtract(targetItem->GetEntry()))
    {
        return false;
    }

    ExtractItemConfig* config = GetExtractItemConfig(extractItem->GetEntry());
    if (!config)
    {
        return false;
    }

    std::vector<uint32> enchantIdVec;
    for (uint8 i = PROP_ENCHANTMENT_SLOT_0; i < MAX_ENCHANTMENT_SLOT; i++)
    {
        uint32 enchantId = targetItem->GetEnchantmentId(EnchantmentSlot(i));
        if (enchantId)
        {
            enchantIdVec.push_back(enchantId);
        }
    }

    if (enchantIdVec.empty())
    {
        return false;
    }

    uint32 enchantId = enchantIdVec[urand(0, enchantIdVec.size() - 1)];

    if (roll_chance_f(config->extractChance * 100))
    {
        extractItem->SetEnchantment(PROP_ENCHANTMENT_SLOT_0, enchantId, 0, 0);
        targetItem->ClearEnchantment(EnchantmentSlot(PROP_ENCHANTMENT_SLOT_0));
        return true;
    }
    else
    {
        return false;
    }
}

bool MSHZRandomEnchant::ExtractAllEnchants(Player* player, Item* targetItem, Item* extractItem)
{
    if (!player || !targetItem || !extractItem)
    {
        return false;
    }

    if (!IsItemCanExtract(targetItem->GetEntry()))
    {
        return false;
    }

    ExtractItemConfig* config = GetExtractItemConfig(extractItem->GetEntry());
    if (!config)
    {
        return false;
    }

    std::vector<uint32> enchantIdVec;
    for (uint8 i = PROP_ENCHANTMENT_SLOT_0; i < MAX_ENCHANTMENT_SLOT; i++)
    {
        uint32 enchantId = targetItem->GetEnchantmentId(EnchantmentSlot(i));
        if (enchantId)
        {
            enchantIdVec.push_back(enchantId);
        }
    }

    if (enchantIdVec.empty())
    {
        return false;
    }

    if (roll_chance_f(config->extractChance * 100))
    {
        for (uint32 i = 0; i < enchantIdVec.size(); i++)
        {
            extractItem->SetEnchantment(EnchantmentSlot(PROP_ENCHANTMENT_SLOT_0 + i), enchantIdVec[i], 0, 0);
        }

        for (uint8 i = PROP_ENCHANTMENT_SLOT_0; i < MAX_ENCHANTMENT_SLOT; i++)
        {
            targetItem->ClearEnchantment(EnchantmentSlot(i));
        }

        return true;
    }
    else
    {
        return false;
    }
}

bool MSHZRandomEnchant::TransferEnchant(Player* player, Item* extractItem, Item* targetItem)
{
    if (!player || !extractItem || !targetItem)
    {
        return false;
    }

    if (!IsItemCanEnchant(targetItem->GetEntry()))
    {
        return false;
    }

    ExtractItemConfig* config = GetExtractItemConfig(extractItem->GetEntry());
    if (!config)
    {
        return false;
    }

    uint32 enchantId = extractItem->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT);
    if (!enchantId)
    {
        return false;
    }

    uint8 slot = PROP_ENCHANTMENT_SLOT_0;
    for (uint8 i = PROP_ENCHANTMENT_SLOT_0; i < MAX_ENCHANTMENT_SLOT; i++)
    {
        uint32 existingEnchant = targetItem->GetEnchantmentId(EnchantmentSlot(i));
        if (!existingEnchant)
        {
            slot = i;
            break;
        }
    }

    targetItem->SetEnchantment(EnchantmentSlot(slot), enchantId, 0, 0);
    extractItem->ClearEnchantment(TEMP_ENCHANTMENT_SLOT);

    return true;
}

bool MSHZRandomEnchant::CheckEnchantLimit(Player* player, uint32 enchantId)
{
    if (!player)
        return false;

    EnchantConfig* enchantConfig = nullptr;
    for (auto& config : _enchantConfigs)
    {
        if (config.enchantId == enchantId)
        {
            enchantConfig = &config;
            break;
        }
    }

    if (!enchantConfig)
    {
        return true;
    }

    uint32 groupId = enchantConfig->groupId;
    uint32 maxCount = enchantConfig->maxCount;

    uint32 count = 0;
    for (uint8 equipSlot = 0; equipSlot < EQUIPMENT_SLOT_END; ++equipSlot)
    {
        Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, equipSlot);
        if (item)
        {
            for (uint8 i = PROP_ENCHANTMENT_SLOT_0; i < MAX_ENCHANTMENT_SLOT; i++)
            {
                uint32 currentEnchantId = item->GetEnchantmentId(EnchantmentSlot(i));
                if (currentEnchantId)
                {
                    for (auto& config : _enchantConfigs)
                    {
                        if (config.enchantId == currentEnchantId && config.groupId == groupId)
                        {
                            count++;
                            break;
                        }
                    }
                }
            }
        }
    }

    if (count < maxCount)
    {
        return true;
    }
    else
    {
        return false;
    }
}

uint32 MSHZRandomEnchant::GetEnchantIdFromItem(Item* item, uint8 slot)
{
    if (!item || slot >= 5)
        return 0;

    return item->GetEnchantmentId(EnchantmentSlot(PROP_ENCHANTMENT_SLOT_0 + slot));
}

uint32 MSHZRandomEnchant::GetRandomEnchantId(uint32 groupId)
{
    std::vector<EnchantConfig> groupEnchants;
    for (auto& config : _enchantConfigs)
    {
        if (config.groupId == groupId)
        {
            groupEnchants.push_back(config);
        }
    }

    if (groupEnchants.empty())
    {
        return 0;
    }

    float totalChance = 0.0f;
    for (auto& config : groupEnchants)
        totalChance += config.chance;

    float random = (float)urand(0, 10000) / 10000.0f * totalChance;
    float current = 0.0f;
    for (auto& config : groupEnchants)
    {
        current += config.chance;
        if (random <= current)
        {
            return config.enchantId;
        }
    }

    return groupEnchants[0].enchantId;
}

bool MSHZRandomEnchant::IsItemCanExtract(uint32 itemId)
{
    return true;
}

bool MSHZRandomEnchant::IsItemCanEnchant(uint32 itemId)
{
    auto it = _extractConfigs.find(itemId);
    if (it != _extractConfigs.end() && it->second.canEnchant)
        return true;
    return false;
}

MSHZRandomEnchant::ExtractItemConfig* MSHZRandomEnchant::GetExtractItemConfig(uint32 extractItemId)
{
    auto it = _extractItemConfigs.find(extractItemId);
    if (it != _extractItemConfigs.end())
        return &it->second;
    return nullptr;
}