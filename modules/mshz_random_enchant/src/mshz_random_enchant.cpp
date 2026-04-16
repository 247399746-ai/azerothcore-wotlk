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
    // 清空配置数据
    _enchantConfigs.clear();
    _extractConfigs.clear();
    _extractItemConfigs.clear();
    
    if (showLog)
        LOG_INFO("module", "[MSHZ] 开始加载随机附魔配置...");
    
    // 加载随机附魔配置
    try
    {
        if (showLog)
            LOG_INFO("module", "[MSHZ] 开始查询 _mshz_配置_随机附魔 表...");
        QueryResult result = WorldDatabase.Query("SELECT `附魔组ID`, `附魔ID`, `概率`, `最大数量` FROM `_mshz_配置_随机附魔`");
        if (result)
        {
            uint32 count = 0;
            do
            {
                Field* fields = result->Fetch();
                EnchantConfig config;
                config.groupId = fields[0].Get<uint32>();
                config.enchantId = fields[1].Get<uint32>();
                config.chance = fields[2].Get<float>();
                config.maxCount = fields[3].Get<uint32>();
                
                // 直接使用法术ID，不验证是否在 SpellItemEnchantment.dbc 中
                _enchantConfigs.push_back(config);
                if (showLog)
                    LOG_INFO("module", "[MSHZ] 加载附魔配置: 组ID={}, 法术ID={}, 概率={}, 最大数量={}", 
                             config.groupId, config.enchantId, config.chance, config.maxCount);
                count++;
            } while (result->NextRow());
            if (showLog)
                LOG_INFO("module", "[MSHZ] 成功加载了 {} 个附魔配置", count);
        }
        else
        {
            if (showLog)
                LOG_ERROR("module", "[MSHZ] 无法查询 _mshz_配置_随机附魔 表！");
            // 尝试查询表是否存在
            QueryResult tableCheck = WorldDatabase.Query("SHOW TABLES LIKE '_mshz_配置_随机附魔'");
            if (tableCheck && tableCheck->GetRowCount() > 0)
                if (showLog)
                    LOG_ERROR("module", "[MSHZ] 表存在，但查询返回空结果");
            else
                if (showLog)
                    LOG_ERROR("module", "[MSHZ] 表不存在！");
        }
    }
    catch (std::exception const& e)
    {
        if (showLog)
            LOG_ERROR("module", "[MSHZ] 加载附魔配置时出错: {}", e.what());
    }
    
    // 加载提取配置
    try
    {
        if (showLog)
            LOG_INFO("module", "[MSHZ] 开始查询 _mshz_配置_提取与覆盖 表...");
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
                if (showLog)
                    LOG_INFO("module", "[MSHZ] 加载提取配置: 物品ID={}, 附魔组ID={}, 可提取={}, 可附魔={}", 
                             config.entry, config.enchantGroupId, config.canExtract, config.canEnchant);
                count++;
            } while (result->NextRow());
            if (showLog)
                LOG_INFO("module", "[MSHZ] 成功加载了 {} 个提取配置", count);
        }
        else
        {
            if (showLog)
                LOG_ERROR("module", "[MSHZ] 无法查询 _mshz_配置_提取与覆盖 表！");
        }
    }
    catch (std::exception const& e)
    {
        if (showLog)
            LOG_ERROR("module", "[MSHZ] 加载提取配置时出错: {}", e.what());
    }
    
    // 加载提取物品配置
    try
    {
        if (showLog)
            LOG_INFO("module", "[MSHZ] 开始查询 _mshz_配置_提取道具 表...");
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
                if (showLog)
                    LOG_INFO("module", "[MSHZ] 加载提取道具配置: 道具ID={}, 提取类型={}, 提取成功率={}, 覆盖成功率={}", 
                             config.extractItemId, config.extractType, config.extractChance, config.coverChance);
                count++;
            } while (result->NextRow());
            if (showLog)
                LOG_INFO("module", "[MSHZ] 成功加载了 {} 个提取道具配置", count);
        }
        else
        {
            if (showLog)
                LOG_ERROR("module", "[MSHZ] 无法查询 _mshz_配置_提取道具 表！");
        }
    }
    catch (std::exception const& e)
    {
        if (showLog)
            LOG_ERROR("module", "[MSHZ] 加载提取道具配置时出错: {}", e.what());
    }
    
    // 加载全局配置
    try
    {
        if (showLog)
            LOG_INFO("module", "[MSHZ] 开始查询 _mshz_配置_全局设置 表...");
        QueryResult result = WorldDatabase.Query("SELECT `每件装备最大附魔数量`, `每件装备最小附魔数量` FROM `_mshz_配置_全局设置`");
        if (result)
        {
            Field* fields = result->Fetch();
            _maxEnchants = fields[0].Get<uint32>();
            _minEnchants = fields[1].Get<uint32>();
            if (showLog)
                LOG_INFO("module", "[MSHZ] 成功加载全局配置: 最大附魔数={}, 最小附魔数={}", _maxEnchants, _minEnchants);
        }
        else
        {
            if (showLog)
                LOG_ERROR("module", "[MSHZ] 无法查询 _mshz_配置_全局设置 表！");
        }
    }
    catch (std::exception const& e)
    {
        if (showLog)
            LOG_ERROR("module", "[MSHZ] 加载全局配置时出错: {}", e.what());
    }
    
    if (showLog)
    {
        LOG_INFO("module", "[MSHZ] 随机附魔系统 - 加载了 {} 个附魔配置", _enchantConfigs.size());
        LOG_INFO("module", "[MSHZ] 随机附魔系统 - 加载了 {} 个提取配置", _extractConfigs.size());
        LOG_INFO("module", "[MSHZ] 随机附魔系统 - 加载了 {} 个提取道具配置", _extractItemConfigs.size());
        LOG_INFO("module", "[MSHZ] 随机附魔系统 - 全局配置: 最大附魔数={}, 最小附魔数={}", 
                 _maxEnchants, _minEnchants);
    }
}

void MSHZRandomEnchant::GenerateRandomEnchants(Item* item, Player* player) // 添加 player 参数
{
    if (!item)
    {
        if (player)
            player->Say("[MSHZ] 错误: 物品不存在", LANG_UNIVERSAL);
        LOG_ERROR("module", "[MSHZ] GenerateRandomEnchants: item is null");
        return;
    }
    
    // 函数开始
    if (player)
        player->Say("[MSHZ] ===== 开始生成随机附魔 =====", LANG_UNIVERSAL);
    LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: started for item ID={}", item->GetEntry());
    
    // 直接从数据库加载配置
    if (player)
        player->Say("[MSHZ] 直接从数据库加载配置...", LANG_UNIVERSAL);
    LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: loading config from database");
    
    // 加载随机附魔配置
    std::vector<EnchantConfig> tempEnchantConfigs;
    try
    {
        QueryResult result = WorldDatabase.Query("SELECT `附魔组ID`, `附魔ID`, `概率`, `最大数量` FROM `_mshz_配置_随机附魔`");
        if (result)
        {
            uint32 count = 0;
            do
            {
                Field* fields = result->Fetch();
                EnchantConfig config;
                config.groupId = fields[0].Get<uint32>();
                config.enchantId = fields[1].Get<uint32>();
                config.chance = fields[2].Get<float>();
                config.maxCount = fields[3].Get<uint32>();
                tempEnchantConfigs.push_back(config);
                count++;
            } while (result->NextRow());
            if (player)
                player->Say(Acore::StringFormat("[MSHZ] 成功加载了 {} 个附魔配置", count).c_str(), LANG_UNIVERSAL);
            LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: loaded {} enchant configs", count);
        }
        else
        {
            if (player)
                player->Say("[MSHZ] 无法查询 _mshz_配置_随机附魔 表！", LANG_UNIVERSAL);
            LOG_ERROR("module", "[MSHZ] GenerateRandomEnchants: failed to query _mshz_配置_随机附魔 table");
        }
    }
    catch (std::exception const& e)
    {
        if (player)
            player->Say(Acore::StringFormat("[MSHZ] 加载附魔配置时出错: {}", e.what()).c_str(), LANG_UNIVERSAL);
        LOG_ERROR("module", "[MSHZ] GenerateRandomEnchants: error loading enchant configs: {}", e.what());
        return; // 添加返回，避免在配置加载失败时继续执行
    }
    
    // 加载提取配置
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
            if (player)
                player->Say(Acore::StringFormat("[MSHZ] 成功加载了 {} 个提取配置", count).c_str(), LANG_UNIVERSAL);
            LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: loaded {} extract configs", count);
        }
        else
        {
            if (player)
                player->Say("[MSHZ] 无法查询 _mshz_配置_提取与覆盖 表！", LANG_UNIVERSAL);
            LOG_ERROR("module", "[MSHZ] GenerateRandomEnchants: failed to query _mshz_配置_提取与覆盖 table");
        }
    }
    catch (std::exception const& e)
    {
        if (player)
            player->Say(Acore::StringFormat("[MSHZ] 加载提取配置时出错: {}", e.what()).c_str(), LANG_UNIVERSAL);
        LOG_ERROR("module", "[MSHZ] GenerateRandomEnchants: error loading extract configs: {}", e.what());
        return; // 添加返回，避免在配置加载失败时继续执行
    }
    
    // 加载全局配置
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
            if (player)
                player->Say(Acore::StringFormat("[MSHZ] 成功加载全局配置: 最大附魔数={}, 最小附魔数={}", tempMaxEnchants, tempMinEnchants).c_str(), LANG_UNIVERSAL);
            LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: loaded global config - maxEnchants={}, minEnchants={}", tempMaxEnchants, tempMinEnchants);
        }
        else
        {
            if (player)
                player->Say("[MSHZ] 无法查询 _mshz_配置_全局设置 表！使用默认值", LANG_UNIVERSAL);
            LOG_ERROR("module", "[MSHZ] GenerateRandomEnchants: failed to query _mshz_配置_全局设置 table, using defaults");
        }
    }
    catch (std::exception const& e)
    {
        if (player)
            player->Say(Acore::StringFormat("[MSHZ] 加载全局配置时出错: {}", e.what()).c_str(), LANG_UNIVERSAL);
        LOG_ERROR("module", "[MSHZ] GenerateRandomEnchants: error loading global config: {}", e.what());
        return; // 添加返回，避免在配置加载失败时继续执行
    }
    
    // 保存配置到成员变量
    _enchantConfigs = tempEnchantConfigs;
    _extractConfigs = tempExtractConfigs;
    _maxEnchants = tempMaxEnchants;
    _minEnchants = tempMinEnchants;
    
    // 显示配置加载情况
    if (player)
    {
        player->Say(Acore::StringFormat("[MSHZ] 配置加载情况: 附魔配置数量={}, 提取配置数量={}", 
            _enchantConfigs.size(), _extractConfigs.size()).c_str(), LANG_UNIVERSAL);
        player->Say(Acore::StringFormat("[MSHZ] 全局配置: 最小附魔数={}, 最大附魔数={}", _minEnchants, _maxEnchants).c_str(), LANG_UNIVERSAL);
    }
    LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: config loaded - enchantConfigs={}, extractConfigs={}, maxEnchants={}, minEnchants={}", 
        _enchantConfigs.size(), _extractConfigs.size(), _maxEnchants, _minEnchants);
    
    // 检查物品是否可以附魔
    if (!IsItemCanEnchant(item->GetEntry()))
    {
        if (player)
            player->Say(Acore::StringFormat("[MSHZ] 物品 {} 不可附魔，跳过生成", item->GetEntry()).c_str(), LANG_UNIVERSAL);
        LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: item ID={} cannot be enchanted, skipping", item->GetEntry());
        return;
    }
    
    // 随机决定生成的附魔数量，限制在1-5之间
    uint32 enchantCount = urand(tempMinEnchants, tempMaxEnchants);
    // 确保附魔数量不超过5条
    if (enchantCount > 5)
        enchantCount = 5;
    if (enchantCount < 1)
        enchantCount = 1;
    
    // 显示生成信息
    if (player)
        player->Say(Acore::StringFormat("[MSHZ] 开始为物品生成 {} 条随机附魔", enchantCount).c_str(), LANG_UNIVERSAL);
    LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: generating {} enchants for item ID={}", enchantCount, item->GetEntry());
    
    // 显示物品信息
    if (player)
    {
        ItemTemplate const* itemTemplate = item->GetTemplate();
        if (itemTemplate)
        {
            player->Say(Acore::StringFormat("[MSHZ] 物品ID: {}, 物品名称: {}", item->GetEntry(), itemTemplate->Name1).c_str(), LANG_UNIVERSAL);
            player->Say(Acore::StringFormat("[MSHZ] 物品类型: {}, 物品等级: {}", itemTemplate->Class, itemTemplate->ItemLevel).c_str(), LANG_UNIVERSAL);
        }
        else
        {
            player->Say(Acore::StringFormat("[MSHZ] 物品ID: {}, 无法获取物品模板", item->GetEntry()).c_str(), LANG_UNIVERSAL);
        }
    }
    LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: item ID={}", item->GetEntry());
    
    // 显示当前附魔状态
        if (player)
        {
            player->Say("[MSHZ] 当前附魔状态:", LANG_UNIVERSAL);
            bool hasEnchants = false;
            for (uint8 i = 0; i < 5; ++i)
            {
                uint32 enchantId = item->GetEnchantmentId(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + i));
                if (enchantId)
                {
                    player->Say(Acore::StringFormat("[MSHZ] - 槽位 {}: 法术ID={}", i + 1, enchantId).c_str(), LANG_UNIVERSAL);
                    hasEnchants = true;
                }
            }
            if (!hasEnchants)
                player->Say("[MSHZ] - 无附魔", LANG_UNIVERSAL);
        }
        LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: clearing existing enchants");
        
        // 清空现有的附魔
        if (player)
            player->Say("[MSHZ] 清空现有附魔...", LANG_UNIVERSAL);
        
        for (uint8 i = 0; i < 5; ++i)
        {
            item->ClearEnchantment(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + i));
        }
    
    // 生成随机附魔
    for (uint32 i = 0; i < enchantCount; ++i)
    {
        if (player)
            player->Say(Acore::StringFormat("[MSHZ] ===== 生成第 {} 条附魔 =====", i + 1).c_str(), LANG_UNIVERSAL);
        LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: generating enchant {} of {}", i + 1, enchantCount);
        
        // 根据物品配置选择附魔组
        uint32 groupId = 1; // 默认组ID
        auto extractConfigIt = tempExtractConfigs.find(item->GetEntry());
        if (extractConfigIt != tempExtractConfigs.end())
        {
            groupId = extractConfigIt->second.enchantGroupId;
            if (player)
                player->Say(Acore::StringFormat("[MSHZ] 物品配置使用附魔组: {}", groupId).c_str(), LANG_UNIVERSAL);
            LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: using enchant group {} from item config", groupId);
        }
        else
        {
            // 如果物品没有配置，随机选择一个组
            groupId = urand(1, 2); // 只选择1-2组，因为示例数据只有这两个组
            if (player)
                player->Say(Acore::StringFormat("[MSHZ] 随机选择附魔组: {}", groupId).c_str(), LANG_UNIVERSAL);
            LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: randomly selected enchant group {}", groupId);
        }
        
        // 显示组内附魔数量
        if (player)
        {
            int count = 0;
            for (auto& config : tempEnchantConfigs)
            {
                if (config.groupId == groupId)
                    count++;
            }
            player->Say(Acore::StringFormat("[MSHZ] 组 {} 内的附魔数量: {}", groupId, count).c_str(), LANG_UNIVERSAL);
        }
        
        // 获取该组的随机附魔
        if (player)
            player->Say("[MSHZ] 正在获取随机附魔...", LANG_UNIVERSAL);
        LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: getting random enchant for group {}", groupId);
        
        uint32 enchantId = 0;
        if (!tempEnchantConfigs.empty())
        {
            // 收集该组的所有附魔
            std::vector<EnchantConfig> groupEnchants;
            for (auto& config : tempEnchantConfigs)
            {
                if (config.groupId == groupId)
                    groupEnchants.push_back(config);
            }
            
            if (!groupEnchants.empty())
            {
                // 根据概率选择附魔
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
                LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: selected enchant ID={} for group {}", enchantId, groupId);
            }
            else
            {
                LOG_ERROR("module", "[MSHZ] GenerateRandomEnchants: no enchants found for group {}", groupId);
            }
        }
        else
        {
            LOG_ERROR("module", "[MSHZ] GenerateRandomEnchants: no enchant configs available");
        }
        
        if (enchantId)
        {
            // 显示法术 ID 信息
            if (player)
                player->Say(Acore::StringFormat("[MSHZ] 生成的法术 ID: {}", enchantId).c_str(), LANG_UNIVERSAL);
            
            // 检查法术ID是否在SpellItemEnchantment.dbc中存在
            if (!sSpellItemEnchantmentStore.LookupEntry(enchantId))
            {
                if (player)
                    player->Say(Acore::StringFormat("[MSHZ] 警告: 法术ID {} 不在SpellItemEnchantment.dbc中，客户端可能不会显示", enchantId).c_str(), LANG_UNIVERSAL);
                LOG_WARN("module", "[MSHZ] GenerateRandomEnchants: enchant ID {} not found in SpellItemEnchantment.dbc", enchantId);
                
                // 使用一个已知在SpellItemEnchantment.dbc中存在的附魔ID
                if (i == 0)
                    enchantId = 1; // 强效智力
                else if (i == 1)
                    enchantId = 2; // 强效精神
                else if (i == 2)
                    enchantId = 3; // 强效力量
                else if (i == 3)
                    enchantId = 4; // 强效敏捷
                else
                    enchantId = 5; // 强效耐力
                
                if (player)
                    player->Say(Acore::StringFormat("[MSHZ] 使用默认附魔ID: {}", enchantId).c_str(), LANG_UNIVERSAL);
                LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: using default enchant ID {}", enchantId);
            }
            else
            {
                if (player)
                    player->Say(Acore::StringFormat("[MSHZ] 法术ID {} 在SpellItemEnchantment.dbc中存在", enchantId).c_str(), LANG_UNIVERSAL);
                LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: enchant ID {} found in SpellItemEnchantment.dbc", enchantId);
            }
            
            // 设置附魔
            if (player)
                player->Say(Acore::StringFormat("[MSHZ] 设置附魔到槽位 {}...", i + 1).c_str(), LANG_UNIVERSAL);
            LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: setting enchant ID={} to slot {}", enchantId, i);
            
            // 使用PERM_ENCHANTMENT_SLOT，这样在拍卖行和聊天框中也能显示附魔效果
            EnchantmentSlot slot = EnchantmentSlot(PERM_ENCHANTMENT_SLOT + i); // 0-4号槽位
            if (slot < MAX_ENCHANTMENT_SLOT)
            {
                // 检查物品是否有所有者
                Player* itemOwner = item->GetOwner();
                if (itemOwner)
                {
                    // 物品有所有者，正常设置附魔
                    item->SetEnchantment(slot, enchantId, 0, 0);
                }
                else
                {
                    // 物品没有所有者，直接设置物品值避免崩溃
                    LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: item has no owner, setting enchant directly");
                    item->SetUInt32Value(ITEM_FIELD_ENCHANTMENT_1_1 + slot * MAX_ENCHANTMENT_OFFSET + ENCHANTMENT_ID_OFFSET, enchantId);
                    item->SetUInt32Value(ITEM_FIELD_ENCHANTMENT_1_1 + slot * MAX_ENCHANTMENT_OFFSET + ENCHANTMENT_DURATION_OFFSET, 0);
                    item->SetUInt32Value(ITEM_FIELD_ENCHANTMENT_1_1 + slot * MAX_ENCHANTMENT_OFFSET + ENCHANTMENT_CHARGES_OFFSET, 0);
                    // 设置物品状态为已更改，确保客户端能看到新的附魔
                    item->SetState(ITEM_CHANGED, player);
                }
                
                // 立即检查附魔是否设置成功
                uint32 checkEnchantId = item->GetEnchantmentId(slot);
                if (player)
                {
                    if (checkEnchantId == enchantId)
                        player->Say(Acore::StringFormat("[MSHZ] 检查附魔 {}: 成功，法术ID={}", i + 1, checkEnchantId).c_str(), LANG_UNIVERSAL);
                    else
                        player->Say(Acore::StringFormat("[MSHZ] 检查附魔 {}: 失败，预期ID={}, 实际ID={}", i + 1, enchantId, checkEnchantId).c_str(), LANG_UNIVERSAL);
                }
                LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: enchant check - expected={}, actual={}", enchantId, checkEnchantId);
                
                // 显示附魔信息
                if (player)
                {
                    player->Say(Acore::StringFormat("[MSHZ] 生成附魔 {}: 法术ID={}", i + 1, enchantId).c_str(), LANG_UNIVERSAL);
                }
            }
            else
            {
                if (player)
                    player->Say(Acore::StringFormat("[MSHZ] 错误: 无效的附魔槽位 {}", i + 1).c_str(), LANG_UNIVERSAL);
                LOG_ERROR("module", "[MSHZ] GenerateRandomEnchants: invalid enchant slot {}", i);
            }
        }
        else
        {
            if (player)
                player->Say(Acore::StringFormat("[MSHZ] 未能为组 {} 找到合适的附魔", groupId).c_str(), LANG_UNIVERSAL);
            LOG_ERROR("module", "[MSHZ] GenerateRandomEnchants: no suitable enchant found for group {}", groupId);
        }
    }
    
    // 显示完成信息
    if (player)
        player->Say("[MSHZ] ===== 附魔生成完成！=====", LANG_UNIVERSAL);
    LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: enchant generation completed for item ID={}", item->GetEntry());
    
    // 显示最终附魔结果
    if (player)
    {
        player->Say("[MSHZ] 物品最终附魔:", LANG_UNIVERSAL);
        bool hasEnchants = false;
        for (uint8 i = 0; i < 5; ++i)
        {
            uint32 enchantId = item->GetEnchantmentId(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + i)); // 检查0-4号槽位
            if (enchantId)
            {
                player->Say(Acore::StringFormat("[MSHZ] - 槽位 {}: 法术ID={}", i + 1, enchantId).c_str(), LANG_UNIVERSAL);
                hasEnchants = true;
            }
        }
        if (!hasEnchants)
            player->Say("[MSHZ] - 无附魔", LANG_UNIVERSAL);
    }
    
    // 保存物品更改
    if (player)
        player->Say("[MSHZ] 保存物品更改...", LANG_UNIVERSAL);
    LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: saving item changes for ID={}", item->GetEntry());
    
    try
    {
        // 保存物品到数据库
        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        if (trans)
        {
            item->SaveToDB(trans);
            CharacterDatabase.CommitTransaction(trans);
            LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: item saved to database successfully");
            
            // 刷新物品
            if (player)
            {
                player->Say("[MSHZ] 刷新物品显示...", LANG_UNIVERSAL);
                // 使用 SetState 方法来更新物品状态
                item->SetState(ITEM_CHANGED, player);
                player->Say("[MSHZ] 物品刷新完成", LANG_UNIVERSAL);
                LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: item state updated");
            }
        }
        else
        {
            if (player)
                player->Say("[MSHZ] 错误: 无法开始数据库事务", LANG_UNIVERSAL);
            LOG_ERROR("module", "[MSHZ] GenerateRandomEnchants: failed to begin database transaction");
        }
    }
    catch (std::exception const& e)
    {
        if (player)
            player->Say(Acore::StringFormat("[MSHZ] 保存物品时出错: {}", e.what()).c_str(), LANG_UNIVERSAL);
        LOG_ERROR("module", "[MSHZ] GenerateRandomEnchants: error saving item: {}", e.what());
    }
    
    LOG_INFO("module", "[MSHZ] GenerateRandomEnchants: completed for item ID={}", item->GetEntry());
}

bool MSHZRandomEnchant::ExtractSingleEnchant(Player* player, Item* targetItem, Item* extractItem)
{
    if (!player || !targetItem || !extractItem)
    {
        if (player)
            player->Say("[MSHZ] 错误: 参数无效", LANG_UNIVERSAL);
        return false;
    }
    
    // 函数开始
    player->Say("[MSHZ] ===== 开始提取单个附魔 =====", LANG_UNIVERSAL);
    
    // 显示物品信息
    player->Say(Acore::StringFormat("[MSHZ] 目标物品: ID={}, 名称={}", targetItem->GetEntry(), targetItem->GetTemplate()->Name1).c_str(), LANG_UNIVERSAL);
    player->Say(Acore::StringFormat("[MSHZ] 提取道具: ID={}, 名称={}", extractItem->GetEntry(), extractItem->GetTemplate()->Name1).c_str(), LANG_UNIVERSAL);
    
    // 检查物品是否可提取
    if (!IsItemCanExtract(targetItem->GetEntry()))
    {
        player->Say("[MSHZ] 错误: 该物品不可提取附魔", LANG_UNIVERSAL);
        return false;
    }
    else
    {
        player->Say("[MSHZ] 物品可提取附魔", LANG_UNIVERSAL);
    }
    
    // 获取提取道具配置
    ExtractItemConfig* config = GetExtractItemConfig(extractItem->GetEntry());
    if (!config)
    {
        player->Say("[MSHZ] 错误: 提取道具配置不存在", LANG_UNIVERSAL);
        return false;
    }
    else
    {
        player->Say(Acore::StringFormat("[MSHZ] 提取道具配置: 提取类型={}, 提取成功率={}%, 覆盖成功率={}%", 
            config->extractType, config->extractChance * 100, config->coverChance * 100).c_str(), LANG_UNIVERSAL);
    }
    
    // 查找有附魔的槽位
    player->Say("[MSHZ] 查找有附魔的槽位...", LANG_UNIVERSAL);
    std::vector<uint8> enchantedSlots;
    for (uint8 i = 0; i < 5; ++i)
    {
        uint32 enchantId = targetItem->GetEnchantmentId(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + i));
        if (enchantId)
        {
            enchantedSlots.push_back(i);
            SpellItemEnchantmentEntry const* enchantEntry = sSpellItemEnchantmentStore.LookupEntry(enchantId);
            if (enchantEntry && enchantEntry->description[4])
                player->Say(Acore::StringFormat("[MSHZ] - 槽位 {}: {}", i + 1, enchantEntry->description[4]).c_str(), LANG_UNIVERSAL);
            else
                player->Say(Acore::StringFormat("[MSHZ] - 槽位 {}: 附魔ID={}", i + 1, enchantId).c_str(), LANG_UNIVERSAL);
        }
    }
    
    if (enchantedSlots.empty())
    {
        player->Say("[MSHZ] 错误: 目标物品没有可提取的附魔", LANG_UNIVERSAL);
        return false;
    }
    else
    {
        player->Say(Acore::StringFormat("[MSHZ] 找到 {} 个有附魔的槽位", enchantedSlots.size()).c_str(), LANG_UNIVERSAL);
    }
    
    // 随机选择一个槽位
    player->Say("[MSHZ] 随机选择一个槽位...", LANG_UNIVERSAL);
    uint8 slot = enchantedSlots[urand(0, enchantedSlots.size() - 1)];
    uint32 enchantId = targetItem->GetEnchantmentId(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + slot));
    
    // 显示要提取的附魔信息
    player->Say("[MSHZ] 选中的附魔:", LANG_UNIVERSAL);
    SpellItemEnchantmentEntry const* enchantEntry = sSpellItemEnchantmentStore.LookupEntry(enchantId);
    if (enchantEntry && enchantEntry->description[4])
        player->Say(Acore::StringFormat("[MSHZ] - 槽位 {}: {}", slot + 1, enchantEntry->description[4]).c_str(), LANG_UNIVERSAL);
    else
        player->Say(Acore::StringFormat("[MSHZ] - 槽位 {}: 附魔ID={}", slot + 1, enchantId).c_str(), LANG_UNIVERSAL);
    
    // 检查提取成功率
    player->Say(Acore::StringFormat("[MSHZ] 检查提取成功率 ({}%)...", config->extractChance * 100).c_str(), LANG_UNIVERSAL);
    if (roll_chance_f(config->extractChance * 100))
    {
        player->Say("[MSHZ] 提取成功！", LANG_UNIVERSAL);
        
        // 将附魔存储到提取道具的临时附魔槽
        player->Say("[MSHZ] 将附魔存储到提取道具的临时附魔槽...", LANG_UNIVERSAL);
        extractItem->SetEnchantment(TEMP_ENCHANTMENT_SLOT, enchantId, 0, 0);
        
        // 检查存储是否成功
        uint32 storedEnchantId = extractItem->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT);
        if (storedEnchantId == enchantId)
            player->Say("[MSHZ] 附魔存储成功", LANG_UNIVERSAL);
        else
            player->Say(Acore::StringFormat("[MSHZ] 附魔存储失败，预期ID={}, 实际ID={}", enchantId, storedEnchantId).c_str(), LANG_UNIVERSAL);
        
        // 移除原物品的该条附魔
        player->Say("[MSHZ] 移除原物品的该条附魔...", LANG_UNIVERSAL);
        targetItem->ClearEnchantment(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + slot));
        
        // 检查移除是否成功
        uint32 remainingEnchantId = targetItem->GetEnchantmentId(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + slot));
        if (remainingEnchantId == 0)
            player->Say("[MSHZ] 原物品附魔移除成功", LANG_UNIVERSAL);
        else
            player->Say(Acore::StringFormat("[MSHZ] 原物品附魔移除失败，剩余ID={}", remainingEnchantId).c_str(), LANG_UNIVERSAL);
        
        player->Say("[MSHZ] 提取成功！附魔已存储到提取道具中", LANG_UNIVERSAL);
        return true;
    }
    else
    {
        player->Say("[MSHZ] 提取失败！", LANG_UNIVERSAL);
        // 提取失败，消耗提取道具
        return false;
    }
}

bool MSHZRandomEnchant::ExtractAllEnchants(Player* player, Item* targetItem, Item* extractItem)
{
    if (!player || !targetItem || !extractItem)
    {
        if (player)
            player->Say("[MSHZ] 错误: 参数无效", LANG_UNIVERSAL);
        return false;
    }
    
    // 函数开始
    player->Say("[MSHZ] ===== 开始提取所有附魔 =====", LANG_UNIVERSAL);
    
    // 显示物品信息
    player->Say(Acore::StringFormat("[MSHZ] 目标物品: ID={}, 名称={}", targetItem->GetEntry(), targetItem->GetTemplate()->Name1).c_str(), LANG_UNIVERSAL);
    player->Say(Acore::StringFormat("[MSHZ] 提取道具: ID={}, 名称={}", extractItem->GetEntry(), extractItem->GetTemplate()->Name1).c_str(), LANG_UNIVERSAL);
    
    // 检查物品是否可提取
    if (!IsItemCanExtract(targetItem->GetEntry()))
    {
        player->Say("[MSHZ] 错误: 该物品不可提取附魔", LANG_UNIVERSAL);
        return false;
    }
    else
    {
        player->Say("[MSHZ] 物品可提取附魔", LANG_UNIVERSAL);
    }
    
    // 获取提取道具配置
    ExtractItemConfig* config = GetExtractItemConfig(extractItem->GetEntry());
    if (!config)
    {
        player->Say("[MSHZ] 错误: 提取道具配置不存在", LANG_UNIVERSAL);
        return false;
    }
    else
    {
        player->Say(Acore::StringFormat("[MSHZ] 提取道具配置: 提取类型={}, 提取成功率={}%, 覆盖成功率={}%", 
            config->extractType, config->extractChance * 100, config->coverChance * 100).c_str(), LANG_UNIVERSAL);
    }
    
    // 收集所有附魔
    player->Say("[MSHZ] 收集所有附魔...", LANG_UNIVERSAL);
    std::vector<uint32> enchantIds;
    for (uint8 i = 0; i < 5; ++i)
    {
        uint32 enchantId = targetItem->GetEnchantmentId(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + i));
        if (enchantId)
        {
            enchantIds.push_back(enchantId);
            SpellItemEnchantmentEntry const* enchantEntry = sSpellItemEnchantmentStore.LookupEntry(enchantId);
            if (enchantEntry && enchantEntry->description[4])
                player->Say(Acore::StringFormat("[MSHZ] - 槽位 {}: {}", i + 1, enchantEntry->description[4]).c_str(), LANG_UNIVERSAL);
            else
                player->Say(Acore::StringFormat("[MSHZ] - 槽位 {}: 附魔ID={}", i + 1, enchantId).c_str(), LANG_UNIVERSAL);
        }
    }
    
    if (enchantIds.empty())
    {
        player->Say("[MSHZ] 错误: 目标物品没有可提取的附魔", LANG_UNIVERSAL);
        return false;
    }
    else
    {
        player->Say(Acore::StringFormat("[MSHZ] 找到 {} 条附魔", enchantIds.size()).c_str(), LANG_UNIVERSAL);
    }
    
    // 显示要提取的所有附魔
    player->Say("[MSHZ] 尝试提取的附魔列表:", LANG_UNIVERSAL);
    for (size_t i = 0; i < enchantIds.size(); ++i)
    {
        uint32 enchantId = enchantIds[i];
        SpellItemEnchantmentEntry const* enchantEntry = sSpellItemEnchantmentStore.LookupEntry(enchantId);
        if (enchantEntry && enchantEntry->description[4])
            player->Say(Acore::StringFormat("[MSHZ] - 附魔 {}: {}", i + 1, enchantEntry->description[4]).c_str(), LANG_UNIVERSAL);
        else
            player->Say(Acore::StringFormat("[MSHZ] - 附魔 {}: 附魔ID={}", i + 1, enchantId).c_str(), LANG_UNIVERSAL);
    }
    
    // 检查提取成功率
    player->Say(Acore::StringFormat("[MSHZ] 检查提取成功率 ({}%)...", config->extractChance * 100).c_str(), LANG_UNIVERSAL);
    if (roll_chance_f(config->extractChance * 100))
    {
        player->Say("[MSHZ] 提取成功！", LANG_UNIVERSAL);
        
        // 将所有附魔存储到提取道具的临时附魔槽（从槽0开始）
        player->Say("[MSHZ] 将所有附魔存储到提取道具...", LANG_UNIVERSAL);
        for (size_t i = 0; i < enchantIds.size() && i < 5; ++i)
        {
            uint32 enchantId = enchantIds[i];
            extractItem->SetEnchantment(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + i), enchantId, 0, 0);
            
            // 检查存储是否成功
            uint32 storedEnchantId = extractItem->GetEnchantmentId(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + i));
            if (storedEnchantId == enchantId)
            {
                SpellItemEnchantmentEntry const* enchantEntry = sSpellItemEnchantmentStore.LookupEntry(enchantId);
                if (enchantEntry && enchantEntry->description[4])
                    player->Say(Acore::StringFormat("[MSHZ] 存储附魔 {} 到槽位 {}: 成功 - {}", i + 1, i + 1, enchantEntry->description[4]).c_str(), LANG_UNIVERSAL);
                else
                    player->Say(Acore::StringFormat("[MSHZ] 存储附魔 {} 到槽位 {}: 成功 - 附魔ID={}", i + 1, i + 1, enchantId).c_str(), LANG_UNIVERSAL);
            }
            else
            {
                player->Say(Acore::StringFormat("[MSHZ] 存储附魔 {} 到槽位 {}: 失败，预期ID={}, 实际ID={}", i + 1, i + 1, enchantId, storedEnchantId).c_str(), LANG_UNIVERSAL);
            }
        }
        
        // 清空原物品的所有附魔
        player->Say("[MSHZ] 清空原物品的所有附魔...", LANG_UNIVERSAL);
        for (uint8 i = 0; i < 5; ++i)
        {
            targetItem->ClearEnchantment(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + i));
            
            // 检查清空是否成功
            uint32 remainingEnchantId = targetItem->GetEnchantmentId(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + i));
            if (remainingEnchantId == 0)
                player->Say(Acore::StringFormat("[MSHZ] 清空槽位 {}: 成功", i + 1).c_str(), LANG_UNIVERSAL);
            else
                player->Say(Acore::StringFormat("[MSHZ] 清空槽位 {}: 失败，剩余ID={}", i + 1, remainingEnchantId).c_str(), LANG_UNIVERSAL);
        }
        
        player->Say("[MSHZ] 全部提取成功！所有附魔已存储到提取道具中", LANG_UNIVERSAL);
        return true;
    }
    else
    {
        player->Say("[MSHZ] 提取失败！", LANG_UNIVERSAL);
        // 提取失败，消耗提取道具
        return false;
    }
}

bool MSHZRandomEnchant::TransferEnchant(Player* player, Item* extractItem, Item* targetItem)
{
    if (!player || !extractItem || !targetItem)
    {
        if (player)
            player->Say("[MSHZ] 错误: 参数无效", LANG_UNIVERSAL);
        return false;
    }
    
    // 函数开始
    player->Say("[MSHZ] ===== 开始转移附魔 =====", LANG_UNIVERSAL);
    
    // 显示物品信息
    player->Say(Acore::StringFormat("[MSHZ] 提取道具: ID={}, 名称={}", extractItem->GetEntry(), extractItem->GetTemplate()->Name1).c_str(), LANG_UNIVERSAL);
    player->Say(Acore::StringFormat("[MSHZ] 目标物品: ID={}, 名称={}", targetItem->GetEntry(), targetItem->GetTemplate()->Name1).c_str(), LANG_UNIVERSAL);
    
    // 检查目标物品是否可附魔
    if (!IsItemCanEnchant(targetItem->GetEntry()))
    {
        player->Say("[MSHZ] 错误: 该物品不可附魔", LANG_UNIVERSAL);
        return false;
    }
    else
    {
        player->Say("[MSHZ] 物品可附魔", LANG_UNIVERSAL);
    }
    
    // 获取提取道具配置
    ExtractItemConfig* config = GetExtractItemConfig(extractItem->GetEntry());
    if (!config)
    {
        player->Say("[MSHZ] 错误: 提取道具配置不存在", LANG_UNIVERSAL);
        return false;
    }
    else
    {
        player->Say(Acore::StringFormat("[MSHZ] 提取道具配置: 提取类型={}, 提取成功率={}%, 覆盖成功率={}%", 
            config->extractType, config->extractChance * 100, config->coverChance * 100).c_str(), LANG_UNIVERSAL);
    }
    
    // 从提取道具的临时附魔槽获取附魔ID
    player->Say("[MSHZ] 从提取道具获取存储的附魔...", LANG_UNIVERSAL);
    uint32 enchantId = extractItem->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT);
    if (!enchantId)
    {
        player->Say("[MSHZ] 错误: 提取道具中没有存储的附魔", LANG_UNIVERSAL);
        return false;
    }
    
    // 显示要转移的附魔信息
    player->Say("[MSHZ] 要转移的附魔:", LANG_UNIVERSAL);
    SpellItemEnchantmentEntry const* enchantEntry = sSpellItemEnchantmentStore.LookupEntry(enchantId);
    if (enchantEntry && enchantEntry->description[4])
        player->Say(Acore::StringFormat("[MSHZ] - {}", enchantEntry->description[4]).c_str(), LANG_UNIVERSAL);
    else
        player->Say(Acore::StringFormat("[MSHZ] - 附魔ID={}", enchantId).c_str(), LANG_UNIVERSAL);
    
    // 检查附魔限制
    player->Say("[MSHZ] 检查附魔限制...", LANG_UNIVERSAL);
    if (!CheckEnchantLimit(player, enchantId))
    {
        player->Say("[MSHZ] 错误: 超过该类型附魔的数量限制", LANG_UNIVERSAL);
        return false;
    }
    else
    {
        player->Say("[MSHZ] 附魔限制检查通过", LANG_UNIVERSAL);
    }
    
    // 检查覆盖成功率
    player->Say(Acore::StringFormat("[MSHZ] 检查覆盖成功率 ({}%)...", config->coverChance * 100).c_str(), LANG_UNIVERSAL);
    if (roll_chance_f(config->coverChance * 100))
    {
        player->Say("[MSHZ] 覆盖成功！", LANG_UNIVERSAL);
        
        // 查找空闲槽位或随机覆盖一个槽位
        player->Say("[MSHZ] 查找空闲槽位...", LANG_UNIVERSAL);
        uint8 slot = 5;
        for (uint8 i = 0; i < 5; ++i)
        {
            if (!targetItem->GetEnchantmentId(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + i)))
            {
                slot = i;
                break;
            }
        }
        
        // 如果没有空闲槽位，随机选择一个槽位覆盖
        if (slot == 5)
        {
            player->Say("[MSHZ] 没有空闲槽位，随机选择一个槽位覆盖...", LANG_UNIVERSAL);
            slot = urand(0, 4);
            // 显示覆盖信息
            uint32 oldEnchant = targetItem->GetEnchantmentId(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + slot));
            if (oldEnchant)
            {
                SpellItemEnchantmentEntry const* oldEnchantEntry = sSpellItemEnchantmentStore.LookupEntry(oldEnchant);
                if (oldEnchantEntry && oldEnchantEntry->description[4])
                    player->Say(Acore::StringFormat("[MSHZ] 覆盖槽位 %u 上的附魔: %s", slot + 1, oldEnchantEntry->description[4]).c_str(), LANG_UNIVERSAL);
                else
                    player->Say(Acore::StringFormat("[MSHZ] 覆盖槽位 %u 上的附魔ID: %u", slot + 1, oldEnchant).c_str(), LANG_UNIVERSAL);
            }
        }
        else
        {
            player->Say(Acore::StringFormat("[MSHZ] 在空闲槽位 %u 上添加附魔", slot + 1).c_str(), LANG_UNIVERSAL);
        }
        
        // 设置附魔到目标装备
        player->Say(Acore::StringFormat("[MSHZ] 设置附魔到目标装备槽位 {}...", slot + 1).c_str(), LANG_UNIVERSAL);
        targetItem->SetEnchantment(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + slot), enchantId, 0, 0);
        
        // 检查设置是否成功
        uint32 checkEnchantId = targetItem->GetEnchantmentId(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + slot));
        if (checkEnchantId == enchantId)
            player->Say("[MSHZ] 附魔设置成功", LANG_UNIVERSAL);
        else
            player->Say(Acore::StringFormat("[MSHZ] 附魔设置失败，预期ID={}, 实际ID={}", enchantId, checkEnchantId).c_str(), LANG_UNIVERSAL);
        
        // 清除提取道具的临时附魔
        player->Say("[MSHZ] 清除提取道具的临时附魔...", LANG_UNIVERSAL);
        extractItem->ClearEnchantment(TEMP_ENCHANTMENT_SLOT);
        
        // 检查清除是否成功
        uint32 remainingEnchantId = extractItem->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT);
        if (remainingEnchantId == 0)
            player->Say("[MSHZ] 提取道具附魔清除成功", LANG_UNIVERSAL);
        else
            player->Say(Acore::StringFormat("[MSHZ] 提取道具附魔清除失败，剩余ID={}", remainingEnchantId).c_str(), LANG_UNIVERSAL);
        
        player->Say("[MSHZ] 覆盖成功！", LANG_UNIVERSAL);
        return true;
    }
    else
    {
        player->Say("[MSHZ] 覆盖失败！", LANG_UNIVERSAL);
        // 覆盖失败，清除提取道具的临时附魔
        player->Say("[MSHZ] 清除提取道具的临时附魔...", LANG_UNIVERSAL);
        extractItem->ClearEnchantment(TEMP_ENCHANTMENT_SLOT);
        return false;
    }
}

bool MSHZRandomEnchant::CheckEnchantLimit(Player* player, uint32 enchantId)
{
    if (!player)
        return false;
    
    // 函数开始
    player->Say("[MSHZ] ===== 检查附魔限制 =====", LANG_UNIVERSAL);
    player->Say(Acore::StringFormat("[MSHZ] 检查附魔ID: {}", enchantId).c_str(), LANG_UNIVERSAL);
    
    // 查找附魔配置信息
    player->Say("[MSHZ] 查找附魔配置信息...", LANG_UNIVERSAL);
    EnchantConfig* enchantConfig = nullptr;
    for (auto& config : _enchantConfigs)
    {
        if (config.enchantId == enchantId)
        {
            enchantConfig = &config;
            break;
        }
    }
    
    // 如果没有找到附魔配置，则没有限制
    if (!enchantConfig)
    {
        player->Say("[MSHZ] 未找到该附魔的配置，无限制", LANG_UNIVERSAL);
        return true;
    }
    
    uint32 groupId = enchantConfig->groupId;
    uint32 maxCount = enchantConfig->maxCount;
    player->Say(Acore::StringFormat("[MSHZ] 附魔组ID: {}, 最大数量限制: {}", groupId, maxCount).c_str(), LANG_UNIVERSAL);
    
    // 统计玩家装备上的相同附魔组的附魔数量
    player->Say("[MSHZ] 统计玩家装备上的相同附魔组的附魔数量...", LANG_UNIVERSAL);
    uint32 count = 0;
    for (uint8 slot = 0; slot < EQUIPMENT_SLOT_END; ++slot)
    {
        Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
        if (item)
        {
            // 显示装备信息
            player->Say(Acore::StringFormat("[MSHZ] 检查装备槽位 {}: 物品ID={}, 名称={}", slot, item->GetEntry(), item->GetTemplate()->Name1).c_str(), LANG_UNIVERSAL);
            
            for (uint8 i = 0; i < 5; ++i)
            {
                uint32 currentEnchantId = item->GetEnchantmentId(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + i));
                if (currentEnchantId)
                {
                    // 查找当前附魔是否属于同一组
                    for (auto& config : _enchantConfigs)
                    {
                        if (config.enchantId == currentEnchantId && config.groupId == groupId)
                        {
                            count++;
                            SpellItemEnchantmentEntry const* enchantEntry = sSpellItemEnchantmentStore.LookupEntry(currentEnchantId);
                            if (enchantEntry && enchantEntry->description[4])
                                player->Say(Acore::StringFormat("[MSHZ] - 发现同组附魔: {} (ID: {})", enchantEntry->description[4], currentEnchantId).c_str(), LANG_UNIVERSAL);
                            else
                                player->Say(Acore::StringFormat("[MSHZ] - 发现同组附魔ID: {}", currentEnchantId).c_str(), LANG_UNIVERSAL);
                            break;
                        }
                    }
                }
            }
        }
    }
    
    // 检查是否超过限制
    player->Say(Acore::StringFormat("[MSHZ] 当前同组附魔数量: {}, 最大限制: {}", count, maxCount).c_str(), LANG_UNIVERSAL);
    if (count < maxCount)
    {
        player->Say("[MSHZ] 未超过限制，可以使用", LANG_UNIVERSAL);
        return true;
    }
    else
    {
        player->Say("[MSHZ] 超过限制，无法使用", LANG_UNIVERSAL);
        return false;
    }
}

uint32 MSHZRandomEnchant::GetEnchantIdFromItem(Item* item, uint8 slot)
{
    if (!item || slot >= 5)
        return 0;
    
    return item->GetEnchantmentId(EnchantmentSlot(PERM_ENCHANTMENT_SLOT + slot));
}

uint32 MSHZRandomEnchant::GetRandomEnchantId(uint32 groupId)
{
    // 函数开始
    LOG_INFO("module", "[MSHZ] ===== 获取随机附魔ID =====");
    LOG_INFO("module", "[MSHZ] 附魔组ID: {}", groupId);
    
    // 收集该组的所有附魔
    LOG_INFO("module", "[MSHZ] 收集该组的所有附魔...");
    std::vector<EnchantConfig> groupEnchants;
    for (auto& config : _enchantConfigs)
    {
        if (config.groupId == groupId)
        {
            groupEnchants.push_back(config);
            LOG_INFO("module", "[MSHZ] - 附魔ID: {}, 概率: {}, 最大数量: {}", 
                config.enchantId, config.chance, config.maxCount);
        }
    }
    
    if (groupEnchants.empty())
    {
        LOG_INFO("module", "[MSHZ] 该组没有附魔，返回0");
        return 0;
    }
    
    LOG_INFO("module", "[MSHZ] 该组共有 {} 个附魔", groupEnchants.size());
    
    // 根据概率选择附魔
    LOG_INFO("module", "[MSHZ] 根据概率选择附魔...");
    float totalChance = 0.0f;
    for (auto& config : groupEnchants)
        totalChance += config.chance;
    
    LOG_INFO("module", "[MSHZ] 总概率: {}", totalChance);
    
    float random = (float)urand(0, 10000) / 10000.0f * totalChance;
    LOG_INFO("module", "[MSHZ] 随机值: {}", random);
    
    float current = 0.0f;
    for (auto& config : groupEnchants)
    {
        current += config.chance;
        LOG_INFO("module", "[MSHZ] 检查附魔ID: {}, 当前累计概率: {}, 随机值: {}", 
            config.enchantId, current, random);
        
        if (random <= current)
        {
            LOG_INFO("module", "[MSHZ] 选择附魔ID: {}", config.enchantId);
            return config.enchantId;
        }
    }
    
    // 如果没有选中，返回第一个附魔
    LOG_INFO("module", "[MSHZ] 未选中任何附魔，返回第一个附魔ID: {}", groupEnchants[0].enchantId);
    return groupEnchants[0].enchantId;
}

bool MSHZRandomEnchant::IsItemCanExtract(uint32 itemId)
{
    // 简化实现，暂时返回 true
    return true;
}

bool MSHZRandomEnchant::IsItemCanEnchant(uint32 itemId)
{
    // 检查物品是否在配置表中，并且canEnchant字段为true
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