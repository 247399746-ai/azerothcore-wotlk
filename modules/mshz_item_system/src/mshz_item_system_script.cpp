/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "mshz_item_system_script.h"
#include "Player.h"
#include "mshz_item_system.h"

MSHZItemSystemScript::MSHZItemSystemScript() : WorldScript("MSHZItemSystemScript") {}

void MSHZItemSystemScript::OnStartup()
{
    sMSHZItemSystem->LoadItemConfigs();
}

void MSHZItemSystemScript::OnShutdown()
{
}

MSHZItemSystemPlayerScript::MSHZItemSystemPlayerScript() : PlayerScript("MSHZItemSystemPlayerScript") {}

void MSHZItemSystemPlayerScript::OnPlayerLogin(Player* player)
{
    if (!player)
        return;
}

// Add module loading function
void Addmshz_item_systemScripts()
{
    new MSHZItemSystemScript();
    new MSHZItemSystemPlayerScript();
}