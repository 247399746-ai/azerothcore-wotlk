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

#ifndef MSHZ_CUSTOM_FUNCTIONS_SCRIPT_H
#define MSHZ_CUSTOM_FUNCTIONS_SCRIPT_H

#include "ScriptMgr.h"
#include "GameObject.h"
#include "Creature.h"
#include "Item.h"

class MSHZCustomFunctionsScript : public PlayerScript
{
public:
    MSHZCustomFunctionsScript();

    // 玩家登录时加载配置
    void OnLogin(Player* player);
};

class MSHZCustomNPCScript : public CreatureScript
{
public:
    MSHZCustomNPCScript();

    // 生物被点击时的处理
    bool OnGossipHello(Player* player, Creature* creature) override;
    
    // 生物菜单选择时的处理
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override;
};

class MSHZCustomItemScript : public ItemScript
{
public:
    MSHZCustomItemScript();

    // 物品被使用时的处理
    bool OnUse(Player* player, Item* item, SpellCastTargets const& targets) override;
    
    // 物品菜单选择时的处理
    void OnGossipSelect(Player* player, Item* item, uint32 sender, uint32 action) override;
};

class MSHZCustomGameObjectScript : public GameObjectScript
{
public:
    MSHZCustomGameObjectScript();

    // 游戏对象被使用时的处理
    bool OnGossipHello(Player* player, GameObject* go) override;
    
    // 游戏对象菜单选择时的处理
    bool OnGossipSelect(Player* player, GameObject* go, uint32 sender, uint32 action) override;
};

#endif // MSHZ_CUSTOM_FUNCTIONS_SCRIPT_H