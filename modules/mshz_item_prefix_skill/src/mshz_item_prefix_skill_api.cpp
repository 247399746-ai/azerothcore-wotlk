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

#include "mshz_item_prefix_skill_api.h"

MSHZItemPrefixSkillAPI::MSHZItemPrefixSkillAPI()
{
}

MSHZItemPrefixSkillAPI::~MSHZItemPrefixSkillAPI()
{
}

MSHZItemPrefixSkillAPI* MSHZItemPrefixSkillAPI::instance()
{
    static MSHZItemPrefixSkillAPI instance;
    return &instance;
}

std::string MSHZItemPrefixSkillAPI::GetItemPrefix(uint32 itemId)
{
    return sMSHZItemPrefixSkill->GetItemPrefix(itemId);
}

uint32 MSHZItemPrefixSkillAPI::GetItemSpellId(uint32 itemId)
{
    return sMSHZItemPrefixSkill->GetItemSpellId(itemId);
}

void MSHZItemPrefixSkillAPI::ReloadConfig()
{
    sMSHZItemPrefixSkill->ReloadConfig();
}

bool MSHZItemPrefixSkillAPI::HasItemConfig(uint32 itemId)
{
    return sMSHZItemPrefixSkill->HasItemConfig(itemId);
}

std::unordered_set<uint32> MSHZItemPrefixSkillAPI::GetPlayerLearnedSpells(uint64 playerGuid)
{
    return sMSHZItemPrefixSkill->GetPlayerLearnedSpells(playerGuid);
}