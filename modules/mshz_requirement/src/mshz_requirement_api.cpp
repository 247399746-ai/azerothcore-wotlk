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

#include "mshz_requirement_api.h"

// 静态函数，返回 MSHZRequirementAPI 实例
static MSHZRequirementAPI* GetMSHZRequirementAPI()
{
    static MSHZRequirementAPI* instance = nullptr;
    if (!instance)
    {
        instance = new MSHZRequirementAPI();
    }
    return instance;
}

MSHZRequirementAPI* MSHZRequirementAPI::instance()
{
    return GetMSHZRequirementAPI();
}

MSHZRequirementAPI::MSHZRequirementAPI() : requirement(nullptr), initialized(false) {}

MSHZRequirementAPI::~MSHZRequirementAPI() 
{
    if (requirement)
        delete requirement;
}

void MSHZRequirementAPI::Initialize()
{
    if (!initialized)
    {
        requirement = new MSHZRequirement();
        initialized = true;
    }
}

bool MSHZRequirementAPI::CheckRequirement(Player* player, uint32 reqId, uint32 count, bool notice)
{
    Initialize();
    return requirement->Check(player, reqId, count, notice);
}

void MSHZRequirementAPI::DeductResources(Player* player, uint32 reqId, uint32 count, uint32 expItemId)
{
    Initialize();
    requirement->Des(player, reqId, count, expItemId);
}

std::string MSHZRequirementAPI::GenerateNotice(Player* player, uint32 reqId, std::string generalText, std::string text, uint32 count, uint32 chance, uint32 vipRateType, uint32 hrRateType)
{
    Initialize();
    return requirement->Notice(player, reqId, generalText, text, count, chance, vipRateType, hrRateType);
}

uint32 MSHZRequirementAPI::GetGoldCost(uint32 reqId, uint32 count)
{
    Initialize();
    return requirement->Golds(reqId, count);
}

std::string MSHZRequirementAPI::GetRequirementDescription(uint32 reqId, Player* player, uint32 count)
{
    Initialize();
    return requirement->GetDescription(reqId, player, count);
}

bool MSHZRequirementAPI::IsRequirementExist(uint32 reqId)
{
    Initialize();
    return requirement->IsExist(reqId);
}

void MSHZRequirementAPI::ReloadConfig()
{
    Initialize();
    requirement->Load();
}