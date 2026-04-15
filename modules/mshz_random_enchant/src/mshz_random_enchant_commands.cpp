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

#include "mshz_random_enchant_commands.h"
#include "mshz_random_enchant.h"
#include "Entities/Player/Player.h"
#include "Entities/Item/Item.h"
#include "Chat.h"
#include "Chat/ChatCommands/ChatCommand.h"

using namespace Acore::ChatCommands;

MSHZRandomEnchantCommands::MSHZRandomEnchantCommands() : CommandScript("MSHZRandomEnchantCommands")
{
}

ChatCommandTable MSHZRandomEnchantCommands::GetCommands() const
{
    static ChatCommandTable subCommands = 
    {
        { "generate", HandleGenerateEnchantCommand, SEC_GAMEMASTER, Console::No },
        { "loadconfig", HandleLoadConfigCommand, SEC_GAMEMASTER, Console::No },
        { "check", HandleCheckEnchantCommand, SEC_GAMEMASTER, Console::No }
    };

    static ChatCommandTable commandTable = 
    {
        { "mshzenchant", subCommands }
    };

    return commandTable;
}

bool MSHZRandomEnchantCommands::HandleGenerateEnchantCommand(ChatHandler* handler, char const* args)
{
    Player* player = handler->GetPlayer();
    if (!player)
        return false;
    
    // 命令开始
    player->Say("[MSHZ] ===== 执行生成随机附魔命令 =====", LANG_UNIVERSAL);
    
    // 获取玩家当前装备的物品（示例：获取主手武器）
    player->Say("[MSHZ] 获取主手武器...", LANG_UNIVERSAL);
    Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
    if (!item)
    {
        handler->PSendSysMessage("你主手没有装备物品！");
        player->Say("[MSHZ] 错误: 主手没有装备物品", LANG_UNIVERSAL);
        return false;
    }
    
    // 显示物品信息
    player->Say(Acore::StringFormat("[MSHZ] 物品信息: ID={}, 名称={}", item->GetEntry(), item->GetTemplate()->Name1).c_str(), LANG_UNIVERSAL);
    
    // 生成随机附魔
    player->Say("[MSHZ] 开始生成随机附魔...", LANG_UNIVERSAL);
    sMSHZRandomEnchant->GenerateRandomEnchants(item, player);
    handler->PSendSysMessage("已为物品生成随机附魔！");
    player->Say("[MSHZ] 命令执行完成", LANG_UNIVERSAL);
    
    return true;
}

bool MSHZRandomEnchantCommands::HandleLoadConfigCommand(ChatHandler* handler, char const* args)
{
    Player* player = handler->GetPlayer();
    
    // 命令开始
    if (player)
        player->Say("[MSHZ] ===== 执行加载配置命令 =====", LANG_UNIVERSAL);
    
    // 重新加载配置
    if (player)
        player->Say("[MSHZ] 开始重新加载配置...", LANG_UNIVERSAL);
    
    sMSHZRandomEnchant->LoadConfigData(true);
    handler->PSendSysMessage("已重新加载附魔配置！");
    
    if (player)
        player->Say("[MSHZ] 命令执行完成", LANG_UNIVERSAL);
    
    return true;
}

bool MSHZRandomEnchantCommands::HandleCheckEnchantCommand(ChatHandler* handler, char const* args)
{
    Player* player = handler->GetPlayer();
    if (!player)
        return false;
    
    // 命令开始
    player->Say("[MSHZ] ===== 执行检查附魔限制命令 =====", LANG_UNIVERSAL);
    
    // 解析参数获取附魔ID
    char* enchantIdStr = strtok((char*)args, " ");
    if (!enchantIdStr)
    {
        handler->PSendSysMessage("请指定附魔ID！");
        player->Say("[MSHZ] 错误: 未指定附魔ID", LANG_UNIVERSAL);
        return false;
    }
    
    uint32 enchantId = atoi(enchantIdStr);
    player->Say(Acore::StringFormat("[MSHZ] 检查附魔ID: {}", enchantId).c_str(), LANG_UNIVERSAL);
    
    // 检查附魔限制
    player->Say("[MSHZ] 开始检查附魔限制...", LANG_UNIVERSAL);
    bool canUse = sMSHZRandomEnchant->CheckEnchantLimit(player, enchantId);
    if (canUse)
    {
        handler->PSendSysMessage("该附魔可以使用！");
        player->Say("[MSHZ] 该附魔可以使用", LANG_UNIVERSAL);
    }
    else
    {
        handler->PSendSysMessage("该附魔已达到使用限制！");
        player->Say("[MSHZ] 该附魔已达到使用限制", LANG_UNIVERSAL);
    }
    
    player->Say("[MSHZ] 命令执行完成", LANG_UNIVERSAL);
    
    return true;
}

void AddSC_MSHZ_Random_Enchant_Commands()
{
    new MSHZRandomEnchantCommands();
}