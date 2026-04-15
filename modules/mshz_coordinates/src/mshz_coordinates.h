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

#ifndef MSHZ_COORDINATES_H
#define MSHZ_COORDINATES_H

#include "Common.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <tuple>

// 坐标点结构
struct CoordinatePoint {
    uint32 coordId;
    std::string name;
    uint32 mapId;
    float x;
    float y;
    float z;
    float orientation;
    std::string creator;
    std::string note;
};

class MSHZCoordinates {
private:
    MSHZCoordinates();
    ~MSHZCoordinates();

public:
    static MSHZCoordinates* instance();

    // 加载配置数据
    void LoadCoordinatePoints(bool showLog = true);

    // 保存坐标点到数据库
    bool SaveCoordinatePoint(std::string const& name, uint32 mapId, float x, float y, float z, float orientation, std::string const& note = "");

    // 根据名称获取坐标点
    CoordinatePoint* GetCoordinatePointByName(std::string const& name);

    // 根据ID获取坐标点
    CoordinatePoint* GetCoordinatePointById(uint32 coordId);

    // 删除坐标点
    bool DeleteCoordinatePoint(uint32 coordId);

private:
    // 坐标点缓存
    std::unordered_map<uint32, CoordinatePoint> _coordinatePoints;
    std::unordered_map<std::string, uint32> _coordinatePointNames;
};

#define sMSHZCoordinates MSHZCoordinates::instance()

#endif // MSHZ_COORDINATES_H