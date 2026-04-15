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

#include "mshz_custom_functions_commands.h"
#include "mshz_custom_functions.h"
#include "Chat.h"
#include <cstring>

MSHZCustomFunctionsCommands::MSHZCustomFunctionsCommands() : CommandScript("MSHZCustomFunctionsCommands")
{
}

ChatCommandTable MSHZCustomFunctionsCommands::GetCommands() const
{
    static ChatCommandTable commandTable =
    {
        { "加载", MSHZCustomFunctionsCommands::HandleReloadConfigCommand, SEC_ADMINISTRATOR, Console::No },
    };

    return commandTable;
}

bool MSHZCustomFunctionsCommands::HandleReloadConfigCommand(ChatHandler* handler, char const* args)
{
    if (!args || strcmp(args, "_MSHZ_配置_功能表") != 0)
    {
        handler->SendSysMessage("用法: .加载 _MSHZ_配置_功能表");
        return false;
    }

    sMSHZCustomFunctions->LoadConfigData(false);
    handler->SendSysMessage("_MSHZ_配置_功能表 已重新加载");
    return true;
}

void AddSC_MSHZ_Custom_Functions_Commands()
{
    new MSHZCustomFunctionsCommands();
}