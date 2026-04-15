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
#include "mshz_coordinates.h"
#include "Database/DatabaseEnv.h"
#include "Database/QueryResult.h"
#include "Database/Field.h"
#include "Log.h"
#include <exception>
#include <fmt/format.h>

MSHZCoordinates* MSHZCoordinates::instance()
{
    static MSHZCoordinates instance;
    return &instance;
}

MSHZCoordinates::MSHZCoordinates() 
{
    // 在构造函数中加载坐标点数据，不显示日志
    LoadCoordinatePoints(false);
}

MSHZCoordinates::~MSHZCoordinates() {}

void MSHZCoordinates::LoadCoordinatePoints(bool showLog /*= true*/)
{
    _coordinatePoints.clear();
    _coordinatePointNames.clear();

    try
    {
        QueryResult result = WorldDatabase.Query("SELECT `坐标ID`, `坐标名称`, `地图ID`, `X坐标`, `Y坐标`, `Z坐标`, `方向`, `备注` FROM `_MSHZ_配置_坐标点表`");

        if (!result) {
            return;
        }

        uint32 count = 0;
        do {
            Field* fields = result->Fetch();
            if (!fields) {
                continue;
            }

            CoordinatePoint point;
            point.coordId = fields[0].Get<uint32>();
            point.name = fields[1].Get<std::string>();
            point.mapId = fields[2].Get<uint32>();
            point.x = fields[3].Get<float>();
            point.y = fields[4].Get<float>();
            point.z = fields[5].Get<float>();
            point.orientation = fields[6].Get<float>();
            point.creator = "";
            point.note = fields[7].Get<std::string>();

            _coordinatePoints[point.coordId] = point;
            _coordinatePointNames[point.name] = point.coordId;
            count++;
        } while (result->NextRow());
    }
    catch (std::exception const& e)
    {
        // 捕获异常，避免服务器崩溃
    }
}

bool MSHZCoordinates::SaveCoordinatePoint(std::string const& name, uint32 mapId, float x, float y, float z, float orientation, std::string const& note)
{
    try
    {
        // 检查坐标点是否已存在
        auto it = _coordinatePointNames.find(name);
        if (it != _coordinatePointNames.end()) {
            // 更新已存在的坐标点
            uint32 coordId = it->second;
            WorldDatabase.Execute("UPDATE `_MSHZ_配置_坐标点表` SET `地图ID` = {}, `X坐标` = {}, `Y坐标` = {}, `Z坐标` = {}, `方向` = {}, `备注` = '{}' WHERE `坐标ID` = {}", 
                mapId, x, y, z, orientation, note, coordId);

            // 更新缓存
            _coordinatePoints[coordId].mapId = mapId;
            _coordinatePoints[coordId].x = x;
            _coordinatePoints[coordId].y = y;
            _coordinatePoints[coordId].z = z;
            _coordinatePoints[coordId].orientation = orientation;
            _coordinatePoints[coordId].note = note;
        }
        else {
            // 插入新坐标点
            WorldDatabase.Execute("INSERT INTO `_MSHZ_配置_坐标点表` (`坐标名称`, `地图ID`, `X坐标`, `Y坐标`, `Z坐标`, `方向`, `备注`) VALUES ('{}', {}, {}, {}, {}, {}, '{}')", 
                name, mapId, x, y, z, orientation, note);

            // 获取最后插入的ID
            auto idResult = WorldDatabase.Query("SELECT LAST_INSERT_ID()");
            if (!idResult) {
                return false;
            }

            Field* fields = idResult->Fetch();
            uint32 coordId = fields[0].Get<uint32>();
            CoordinatePoint point;
            point.coordId = coordId;
            point.name = name;
            point.mapId = mapId;
            point.x = x;
            point.y = y;
            point.z = z;
            point.orientation = orientation;
            point.creator = "";
            point.note = note;

            _coordinatePoints[coordId] = point;
            _coordinatePointNames[name] = coordId;
        }
        return true;
    }
    catch (std::exception const& e)
    {
        return false;
    }
}

CoordinatePoint* MSHZCoordinates::GetCoordinatePointByName(std::string const& name)
{
    auto it = _coordinatePointNames.find(name);
    if (it != _coordinatePointNames.end()) {
        return &_coordinatePoints[it->second];
    }
    return nullptr;
}

CoordinatePoint* MSHZCoordinates::GetCoordinatePointById(uint32 coordId)
{
    auto it = _coordinatePoints.find(coordId);
    if (it != _coordinatePoints.end()) {
        return &it->second;
    }
    return nullptr;
}

bool MSHZCoordinates::DeleteCoordinatePoint(uint32 coordId)
{
    try
    {
        WorldDatabase.Execute("DELETE FROM `_MSHZ_配置_坐标点表` WHERE `坐标ID` = {}", coordId);

        // 更新缓存
        auto it = _coordinatePoints.find(coordId);
        if (it != _coordinatePoints.end()) {
            _coordinatePointNames.erase(it->second.name);
            _coordinatePoints.erase(it);
        }
        return true;
    }
    catch (std::exception const& e)
    {
        return false;
    }
}