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

#ifndef MSHZ_COORDINATES_COMMANDS_H
#define MSHZ_COORDINATES_COMMANDS_H

#include "Common.h"
#include "CommandScript.h"
#include "ChatCommands/ChatCommand.h"

using namespace Acore::ChatCommands;

class MSHZCoordinatesCommands : public CommandScript {
public:
    MSHZCoordinatesCommands();

    ChatCommandTable GetCommands() const override;

    // 处理坐标采集命令
    static bool HandleCollectCoordinateCommand(ChatHandler* handler, char const* args);

    // 处理坐标传送命令
    static bool HandleTeleportToCoordinateCommand(ChatHandler* handler, char const* args);

    // 处理重新加载坐标点命令
    static bool HandleReloadCoordinatesCommand(ChatHandler* handler, char const* args);
};

void AddSC_MSHZ_Coordinates_Commands();

#endif // MSHZ_COORDINATES_COMMANDS_H