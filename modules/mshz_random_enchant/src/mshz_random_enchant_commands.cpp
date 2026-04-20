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

    Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
    if (!item)
    {
        handler->PSendSysMessage("你主手没有装备物品！");
        return false;
    }

    sMSHZRandomEnchant->GenerateRandomEnchants(item, player);
    handler->PSendSysMessage("已为物品生成随机附魔！");

    return true;
}

bool MSHZRandomEnchantCommands::HandleLoadConfigCommand(ChatHandler* handler, char const* args)
{
    Player* player = handler->GetPlayer();

    sMSHZRandomEnchant->LoadConfigData(true);
    handler->PSendSysMessage("已重新加载附魔配置！");

    return true;
}

bool MSHZRandomEnchantCommands::HandleCheckEnchantCommand(ChatHandler* handler, char const* args)
{
    Player* player = handler->GetPlayer();
    if (!player)
        return false;

    char* enchantIdStr = strtok((char*)args, " ");
    if (!enchantIdStr)
    {
        handler->PSendSysMessage("请指定附魔ID！");
        return false;
    }

    uint32 enchantId = atoi(enchantIdStr);

    bool canUse = sMSHZRandomEnchant->CheckEnchantLimit(player, enchantId);
    if (canUse)
    {
        handler->PSendSysMessage("该附魔可以使用！");
    }
    else
    {
        handler->PSendSysMessage("该附魔已达到使用限制！");
    }

    return true;
}

void AddSC_MSHZ_Random_Enchant_Commands()
{
    new MSHZRandomEnchantCommands();
}