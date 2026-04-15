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

#include "mshz_custom_functions_api.h"

MSHZCustomFunctionsAPI* MSHZCustomFunctionsAPI::instance()
{
    static MSHZCustomFunctionsAPI instance;
    return &instance;
}

MSHZCustomFunctionsAPI::MSHZCustomFunctionsAPI() {}

MSHZCustomFunctionsAPI::~MSHZCustomFunctionsAPI() {}

std::vector<MSHZCustomFunctions::FunctionConfig> MSHZCustomFunctionsAPI::GetFunctionsByTypeAndEntry(std::string const& type, uint32 entry)
{
    return sMSHZCustomFunctions->GetFunctionConfigs(type, entry);
}

bool MSHZCustomFunctionsAPI::IsFunctionVisibleInCombat(std::string const& type, uint32 entry, uint32 menuId, int32 parentMenuId, std::string const& functionType)
{
    return sMSHZCustomFunctions->IsVisibleInCombat(type, entry, menuId, parentMenuId, functionType);
}

void MSHZCustomFunctionsAPI::ReloadConfig()
{
    sMSHZCustomFunctions->LoadConfigData();
}
