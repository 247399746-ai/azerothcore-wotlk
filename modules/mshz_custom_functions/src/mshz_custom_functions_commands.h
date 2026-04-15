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

#ifndef MSHZ_CUSTOM_FUNCTIONS_COMMANDS_H
#define MSHZ_CUSTOM_FUNCTIONS_COMMANDS_H

#include "ScriptMgr.h"
#include "Chat.h"
#include "Chat/ChatCommands/ChatCommand.h"

using namespace Acore::ChatCommands;

class MSHZCustomFunctionsCommands : public CommandScript
{
public:
    MSHZCustomFunctionsCommands();

    ChatCommandTable GetCommands() const override;

    static bool HandleReloadConfigCommand(ChatHandler* handler, char const* args);
};

void AddSC_MSHZ_Custom_Functions_Commands();

#endif // MSHZ_CUSTOM_FUNCTIONS_COMMANDS_H
