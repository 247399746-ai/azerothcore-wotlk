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
#include "mshz_coordinates_api.h"

MSHZCoordinatesAPI* MSHZCoordinatesAPI::instance()
{
    static MSHZCoordinatesAPI instance;
    return &instance;
}

MSHZCoordinatesAPI::MSHZCoordinatesAPI() {}

MSHZCoordinatesAPI::~MSHZCoordinatesAPI() {}

void MSHZCoordinatesAPI::ReloadCoordinatePoints()
{
    sMSHZCoordinates->LoadCoordinatePoints();
}

bool MSHZCoordinatesAPI::SaveCoordinatePoint(std::string const& name, uint32 mapId, float x, float y, float z, float orientation, std::string const& note)
{
    return sMSHZCoordinates->SaveCoordinatePoint(name, mapId, x, y, z, orientation, note);
}

CoordinatePoint* MSHZCoordinatesAPI::GetCoordinatePointByName(std::string const& name)
{
    return sMSHZCoordinates->GetCoordinatePointByName(name);
}

CoordinatePoint* MSHZCoordinatesAPI::GetCoordinatePointById(uint32 coordId)
{
    return sMSHZCoordinates->GetCoordinatePointById(coordId);
}

bool MSHZCoordinatesAPI::DeleteCoordinatePoint(uint32 coordId)
{
    return sMSHZCoordinates->DeleteCoordinatePoint(coordId);
}