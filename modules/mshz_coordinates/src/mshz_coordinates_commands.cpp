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

#include "Common.h"
#include "mshz_coordinates_commands.h"
#include "mshz_coordinates.h"
#include "Chat.h"
#include "Player.h"
#include "ChatCommands/ChatCommand.h"
#include <cstring>
#include <sstream>

using namespace Acore::ChatCommands;

MSHZCoordinatesCommands::MSHZCoordinatesCommands() : CommandScript("MSHZCoordinatesCommands")
{
}

ChatCommandTable MSHZCoordinatesCommands::GetCommands() const
{
    static ChatCommandTable coordinateCommandTable = {
        { "采集", MSHZCoordinatesCommands::HandleCollectCoordinateCommand, SEC_ADMINISTRATOR, Console::No },
        { "传送", MSHZCoordinatesCommands::HandleTeleportToCoordinateCommand, SEC_PLAYER, Console::No },
        { "加载", MSHZCoordinatesCommands::HandleReloadCoordinatesCommand, SEC_ADMINISTRATOR, Console::No },
    };
    static ChatCommandTable commandTable = {
        { "坐标", coordinateCommandTable },
    };
    return commandTable;
}

bool MSHZCoordinatesCommands::HandleCollectCoordinateCommand(ChatHandler* handler, char const* args)
{
    if (!args || *args == '\0')
    {
        handler->SendSysMessage("用法: .坐标 采集 <坐标ID> <坐标名称> [备注]");
        return false;
    }

    Player* player = handler->GetSession()->GetPlayer();
    if (!player)
    {
        handler->SendSysMessage("只有玩家可以使用此命令");
        return false;
    }

    std::stringstream ss(args);
    uint32 coordId;
    std::string name, note;
    ss >> coordId >> name;
    std::getline(ss, note);

    if (name.empty())
    {
        handler->SendSysMessage("请指定坐标名称");
        return false;
    }

    // 获取玩家当前坐标
    uint32 mapId = player->GetMapId();
    float x = player->GetPositionX();
    float y = player->GetPositionY();
    float z = player->GetPositionZ();
    float orientation = player->GetOrientation();

    // 保存到世界库（公共坐标）
    bool saved = sMSHZCoordinates->SaveCoordinatePoint(name, mapId, x, y, z, orientation, note);

    if (saved)
    {
        handler->SendSysMessage("坐标采集成功");
        handler->PSendSysMessage("坐标名称: {}", name);
        handler->PSendSysMessage("地图ID: {}", mapId);
        handler->PSendSysMessage("坐标: X={:.2f}, Y={:.2f}, Z={:.2f}, 方向={:.2f}", x, y, z, orientation);
    }
    else
    {
        handler->SendSysMessage("坐标采集失败");
    }

    return true;
}

bool MSHZCoordinatesCommands::HandleTeleportToCoordinateCommand(ChatHandler* handler, char const* args)
{
    if (!args || *args == '\0')
    {
        handler->SendSysMessage("用法: .坐标 传送 <坐标ID>");
        return false;
    }

    Player* player = handler->GetSession()->GetPlayer();
    if (!player)
    {
        handler->SendSysMessage("只有玩家可以使用此命令");
        return false;
    }

    uint32 coordId = atoi(args);
    CoordinatePoint* point = sMSHZCoordinates->GetCoordinatePointById(coordId);

    if (!point)
    {
        handler->SendSysMessage("未找到指定的坐标点");
        return false;
    }

    // 传送玩家到指定坐标
    player->TeleportTo(point->mapId, point->x, point->y, point->z, point->orientation);

    return true;
}

bool MSHZCoordinatesCommands::HandleReloadCoordinatesCommand(ChatHandler* handler, char const* args)
{
    sMSHZCoordinates->LoadCoordinatePoints();
    handler->SendSysMessage("坐标点数据已重新加载");
    return true;
}

void AddSC_MSHZ_Coordinates_Commands()
{
    new MSHZCoordinatesCommands();
}