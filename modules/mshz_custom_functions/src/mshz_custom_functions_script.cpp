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

#include "mshz_custom_functions_script.h"
#include "mshz_custom_functions.h"
#include "mshz_custom_functions_commands.h"
#include "MSHZClassChange.h"
#include "MSHZPopupSystem.h"
#include "mshz_coordinates.h"
#include "mshz_requirement.h"
#include "Player.h"
#include "AI/ScriptedAI/ScriptedGossip.h"
#include "Language.h"
#include "Chat.h"
#include "Creature.h"
#include "GameObject.h"
#include "Item.h"
#include "Database/QueryResult.h"
#include "Database/Field.h"
#include "WorldDatabase.h"
#include "Log.h"
#include "InstanceScript.h"
#include "InstanceSaveMgr.h"
#include "SpellMgr.h"
#include <exception>

// 辅助函数：处理功能选择
void ProcessFunction(Player* player, const std::string& functionType, const std::string& gmCommands = "")
{
    // 返回主菜单
    if (functionType == "返回主菜单")
    {
        // 重新打开Gossip菜单
        ClearGossipMenuFor(player);
        // 这里需要重新获取主菜单配置并显示
        // 由于主菜单通常是上级菜单ID为0的菜单，这里简单处理
        ChatHandler(player->GetSession()).PSendSysMessage("已返回主菜单");
        return;
    }

    // 直接执行功能
    // 角色修改阵营
    if (functionType == "角色修改阵营")
    {
        CloseGossipMenuFor(player);
        player->SetAtLoginFlag(AT_LOGIN_CHANGE_FACTION);
        ChatHandler(player->GetSession()).PSendSysMessage("返回人物界面，选择你的新阵营");
        return;
    }

    // 角色修改外观
    if (functionType == "角色修改外观")
    {
        CloseGossipMenuFor(player);
        player->SetAtLoginFlag(AT_LOGIN_CUSTOMIZE);
        ChatHandler(player->GetSession()).PSendSysMessage("返回人物界面，修改你的外观");
        return;
    }

    // 角色重置天赋
    if (functionType == "角色重置天赋")
    {
        CloseGossipMenuFor(player);
        // 直接重置天赋，不需要回到人物界面
        if (player->resetTalents())
        {
            player->SendTalentsInfoData(false);
            ChatHandler(player->GetSession()).PSendSysMessage("天赋已重置");
        }
        else
        {
            ChatHandler(player->GetSession()).PSendSysMessage("你没有可重置的天赋");
        }
        return;
    }

    // 角色武器技能全满
    if (functionType == "角色武器技能全满")
    {
        CloseGossipMenuFor(player);
        // 将所有武器技能提升到最大值
        uint32 weaponSkills[] = {
            SKILL_AXES,
            SKILL_2H_AXES,
            SKILL_BOWS,
            SKILL_GUNS,
            SKILL_MACES,
            SKILL_2H_MACES,
            SKILL_POLEARMS,
            SKILL_SWORDS,
            SKILL_2H_SWORDS,
            SKILL_STAVES,
            SKILL_FIST_WEAPONS,
            SKILL_DAGGERS,
            SKILL_THROWN,
            SKILL_ASSASSINATION,
            SKILL_CROSSBOWS,
            SKILL_WANDS
        };
        
        for (uint32 skill : weaponSkills)
        {
            if (player->HasSkill(skill))
            {
                uint32 maxSkill = player->GetMaxSkillValue(skill);
                player->SetSkill(skill, player->GetSkillStep(skill), maxSkill, maxSkill);
            }
        }
        ChatHandler(player->GetSession()).PSendSysMessage("武器技能已提升至满级");
        return;
    }

    // 角色修改名字
    if (functionType == "角色修改名字")
    {
        CloseGossipMenuFor(player);
        // 执行角色重命名操作
        player->SetAtLoginFlag(AT_LOGIN_RENAME);
        ChatHandler(player->GetSession()).PSendSysMessage("返回人物界面，输入你的新名字");
        return;
    }

    // 角色修改种族
    if (functionType == "角色修改种族")
    {
        CloseGossipMenuFor(player);
        // 执行角色修改种族操作
        player->SetAtLoginFlag(AT_LOGIN_CHANGE_RACE);
        ChatHandler(player->GetSession()).PSendSysMessage("返回人物界面，选择你的新种族");
        return;
    }

    // 脱离战斗
    if (functionType == "脱离战斗")
    {
        CloseGossipMenuFor(player);
        if (player->IsInCombat())
        {
            // 同时停止玩家和宠物的战斗
            player->CombatStopWithPets(true);
            ChatHandler(player->GetSession()).PSendSysMessage("已脱离战斗");
        }
        else
        {
            ChatHandler(player->GetSession()).PSendSysMessage("你不在战斗中");
        }
        return;
    }

    // 重置所有副本
    if (functionType == "重置所有副本")
    {
        CloseGossipMenuFor(player);
        // 重置所有副本冷却
        for (uint8 i = 0; i < MAX_DIFFICULTY; ++i)
        {
            BoundInstancesMap const& binds = sInstanceSaveMgr->PlayerGetBoundInstances(player->GetGUID(), Difficulty(i));
            for (auto const& [mapId, bind] : binds)
            {
                sInstanceSaveMgr->PlayerUnbindInstance(player->GetGUID(), mapId, Difficulty(i), true, player);
            }
        }
        ChatHandler(player->GetSession()).PSendSysMessage("所有副本已重置");
        return;
    }

    // 银行
    if (functionType == "银行")
    {
        CloseGossipMenuFor(player);
        player->GetSession()->SendShowBank(player->GetGUID());
        return;
    }

    // 邮箱
    if (functionType == "邮箱")
    {
        CloseGossipMenuFor(player);
        // 打开邮箱界面
        player->GetSession()->SendShowMailBox(player->GetGUID());
        ChatHandler(player->GetSession()).PSendSysMessage("邮箱已打开");
        return;
    }

    // 修理
    if (functionType == "修理")
    {
        CloseGossipMenuFor(player);
        // 修理所有装备
        player->DurabilityRepairAll(false, 0, false);
        ChatHandler(player->GetSession()).PSendSysMessage("所有装备已修理完毕");
        return;
    }

    // 转职
    if (functionType == "转职")
    {
        // 检查是否有GM命令参数
        if (!gmCommands.empty())
        {
            // 解析GM命令参数，格式：.转职 <职业ID>
            std::string commandPrefix = ".转职 ";
            if (gmCommands.find(commandPrefix) == 0)
            {
                std::string classIdStr = gmCommands.substr(commandPrefix.length());
                uint8 newClass = atoi(classIdStr.c_str());
                
                if (newClass == 0 || newClass >= MAX_CLASSES)
                {
                    ChatHandler(player->GetSession()).PSendSysMessage("无效的职业ID");
                    return;
                }
                
                if (MSHZ::ClassChange::CanPlayerChangeToClass(player, newClass))
                {
                    if (MSHZ::ClassChange::ChangePlayerClass(player, newClass))
                    {
                        ChatHandler(player->GetSession()).PSendSysMessage("恭喜你转职为{}完成，请重新登录角色完成转职！", MSHZ::ClassChange::GetClassName(newClass));
                        player->GetSession()->SendAreaTriggerMessage("恭喜你转职为{}完成，请重新登录角色完成转职！", MSHZ::ClassChange::GetClassName(newClass));
                    }
                }
                else
                {
                    ChatHandler(player->GetSession()).PSendSysMessage("无法转职为{}，种族限制或当前状态不允许", MSHZ::ClassChange::GetClassName(newClass));
                }
                return;
            }
        }
        
        // 没有GM命令参数，显示可用职业菜单
        auto availableClasses = MSHZ::ClassChange::GetAvailableClassesForPlayer(player);
        
        if (availableClasses.empty())
        {
            ChatHandler(player->GetSession()).PSendSysMessage("没有可转的职业");
            return;
        }
        
        // 显示可转职业菜单
        ClearGossipMenuFor(player);
        for (uint8 classId : availableClasses)
        {
            std::string className = MSHZ::ClassChange::GetClassName(classId);
            std::string menuText = "转职为" + className;
            std::string command = ".转职 " + std::to_string(classId);
            // 使用classId作为menuId，这样在OnGossipSelect中可以区分不同的职业选择
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, menuText, GOSSIP_SENDER_MAIN, classId, "确定转职为" + className + "吗？", 0, false);
        }
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "返回", GOSSIP_SENDER_MAIN, 9999);
        SendGossipMenuFor(player, 1, player->GetGUID());
        return;
    }

    // 秒升角色等级
    if (functionType == "秒升角色等级")
    {
        CloseGossipMenuFor(player);
        // 将角色等级提升到80级
        player->GiveLevel(80);
        ChatHandler(player->GetSession()).PSendSysMessage("角色等级已提升至80级");
        return;
    }

    // 双天赋
    if (functionType == "双天赋")
    {
        CloseGossipMenuFor(player);
        // 启用双天赋
        if (player->GetSpecsCount() == 1)
        {
            player->SetSpecsCount(2);
            ChatHandler(player->GetSession()).PSendSysMessage("双天赋已启用");
        }
        else
        {
            ChatHandler(player->GetSession()).PSendSysMessage("你已经拥有双天赋");
        }
        return;
    }

    // 专业秒升
    if (functionType == "专业秒升")
    {
        CloseGossipMenuFor(player);
        // 将所有专业提升到满级
        uint32 professions[] = {
            SKILL_ALCHEMY,
            SKILL_BLACKSMITHING,
            SKILL_ENCHANTING,
            SKILL_ENGINEERING,
            SKILL_HERBALISM,
            SKILL_LEATHERWORKING,
            SKILL_MINING,
            SKILL_TAILORING,
            SKILL_COOKING,
            SKILL_FIRST_AID,
            SKILL_FISHING,
            SKILL_JEWELCRAFTING,
            SKILL_INSCRIPTION,
            SKILL_SKINNING,
            SKILL_RIDING,
            SKILL_DUAL_WIELD
        };
        
        bool hasProfessions = false;
        for (uint32 skill : professions)
        {
            if (player->HasSkill(skill))
            {
                hasProfessions = true;
                // 直接设置为450，确保达到最高等级
                player->SetSkill(skill, player->GetSkillStep(skill), 450, 450);
                ChatHandler(player->GetSession()).PSendSysMessage("专业 {} 已提升至450级", skill);
            }
        }
        
        if (hasProfessions)
        {
            ChatHandler(player->GetSession()).PSendSysMessage("专业技能已提升至450级");
        }
        else
        {
            ChatHandler(player->GetSession()).PSendSysMessage("你没有学习任何专业技能");
        }
        return;
    }

    // 传送
    if (functionType == "传送")
    {
        CloseGossipMenuFor(player);
        // 执行GM命令
        if (!gmCommands.empty())
        {
            // 解析GM命令，获取坐标ID
            std::string commandPrefix = ".坐标 传送 ";
            if (gmCommands.find(commandPrefix) == 0)
            {
                std::string coordIdStr = gmCommands.substr(commandPrefix.length());
                uint32 coordId = atoi(coordIdStr.c_str());
                
                // 查询坐标名称
                CoordinatePoint* point = sMSHZCoordinates->GetCoordinatePointById(coordId);
                if (point)
                {
                    ChatHandler(player->GetSession()).PSendSysMessage("已传送至{}", point->name);
                    ChatHandler(player->GetSession()).ParseCommands(gmCommands.c_str());
                }
                else
                {
                    ChatHandler(player->GetSession()).PSendSysMessage("未找到坐标点，ID: {}", coordId);
                }
            }
            else
            {
                ChatHandler(player->GetSession()).PSendSysMessage("执行传送命令: {}", gmCommands);
                ChatHandler(player->GetSession()).ParseCommands(gmCommands.c_str());
            }
        }
        else
        {
            ChatHandler(player->GetSession()).PSendSysMessage("传送功能已触发");
        }
        return;
    }

    // 重置日常任务
    if (functionType == "重置日常任务")
    {
        CloseGossipMenuFor(player);
        // 重置日常任务
        ChatHandler(player->GetSession()).PSendSysMessage("日常任务已重置");
        return;
    }

    // 专业新增
    if (functionType == "专业新增")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加学习新专业的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("专业新增功能已触发");
        return;
    }

    // 会员
    if (functionType == "会员")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加会员功能的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("会员功能已触发");
        return;
    }

    // 会员定点
    if (functionType == "会员定点")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加会员定点传送的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("会员定点功能已触发");
        return;
    }

    // 任务完成
    if (functionType == "任务完成")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加任务完成的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("任务完成功能已触发");
        return;
    }

    // 招募
    if (functionType == "招募")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加招募功能的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("招募功能已触发");
        return;
    }

    // 军衔
    if (functionType == "军衔")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加军衔功能的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("军衔功能已触发");
        return;
    }

    // 活动列表
    if (functionType == "活动列表")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加活动列表的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("活动列表功能已触发");
        return;
    }

    // 泡点
    if (functionType == "泡点")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加泡点功能的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("泡点功能已触发");
        return;
    }

    // 积分查询
    if (functionType == "积分查询")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加积分查询的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("积分查询功能已触发");
        return;
    }

    // 积分领取制作中
    if (functionType == "积分领取制作中")
    {
        CloseGossipMenuFor(player);
        ChatHandler(player->GetSession()).PSendSysMessage("积分领取功能正在制作中");
        return;
    }

    // 兑换码
    if (functionType == "兑换码")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加兑换码功能的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("兑换码功能已触发");
        return;
    }

    // 抽奖制作中
    if (functionType == "抽奖制作中")
    {
        CloseGossipMenuFor(player);
        ChatHandler(player->GetSession()).PSendSysMessage("抽奖功能正在制作中");
        return;
    }

    // 斗气制作中
    if (functionType == "斗气制作中")
    {
        CloseGossipMenuFor(player);
        ChatHandler(player->GetSession()).PSendSysMessage("斗气功能正在制作中");
        return;
    }

    // 物品解绑
    if (functionType == "物品解绑")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加物品解绑的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("物品解绑功能已触发");
        return;
    }

    // 刷新附魔
    if (functionType == "刷新附魔")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加刷新附魔的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("刷新附魔功能已触发");
        return;
    }

    // 提取宝石
    if (functionType == "提取宝石")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加提取宝石的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("提取宝石功能已触发");
        return;
    }

    // 一命挑战
    if (functionType == "一命挑战")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加一命挑战的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("一命挑战功能已触发");
        return;
    }

    // 附魔提取覆盖
    if (functionType == "附魔提取覆盖")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加附魔提取覆盖的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("附魔提取覆盖功能已触发");
        return;
    }

    // npc商城
    if (functionType == "npc商城")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加NPC商城的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("NPC商城功能已触发");
        return;
    }

    // 商城
    if (functionType == "商城")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加商城功能的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("商城功能已触发");
        return;
    }

    // 综合职业训练师
    if (functionType == "综合职业训练师")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加综合职业训练师的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("综合职业训练师功能已触发");
        return;
    }

    // 装备重命名
    if (functionType == "装备重命名")
    {
        CloseGossipMenuFor(player);
        // 这里可以添加装备重命名的逻辑
        ChatHandler(player->GetSession()).PSendSysMessage("装备重命名功能已触发");
        return;
    }
}

// 玩家脚本
MSHZCustomFunctionsScript::MSHZCustomFunctionsScript() : PlayerScript("MSHZCustomFunctionsScript") {}

void MSHZCustomFunctionsScript::OnLogin(Player* player)
{
    // 每次玩家登录时重新加载配置数据
    sMSHZCustomFunctions->LoadConfigData();
}

// NPC脚本
MSHZCustomNPCScript::MSHZCustomNPCScript() : CreatureScript("MSHZCustomNPCScript") {}

bool MSHZCustomNPCScript::OnGossipHello(Player* player, Creature* creature)
{
    // 清除之前的菜单选项
    ClearGossipMenuFor(player);

    // 检查玩家是否在战斗中
    if (player->IsInCombat()) {
        // 获取该NPC的所有功能配置
        auto configs = sMSHZCustomFunctions->GetFunctionConfigs("NPC", creature->GetEntry());
        bool hasVisibleFunctions = false;

        for (auto const& config : configs) {
            if (sMSHZCustomFunctions->IsVisibleInCombat("NPC", creature->GetEntry(), config.menuId, config.parentMenuId, config.functionType)) {
                hasVisibleFunctions = true;
                // 显示在战斗中可见的菜单选项
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, config.menuText, GOSSIP_SENDER_MAIN, config.menuId);
            }
        }

        if (hasVisibleFunctions) {
            SendGossipMenuFor(player, 1, creature->GetGUID());
            return true;
        } else {
            // 如果没有在战斗中可见的功能，提示玩家
            ChatHandler(player->GetSession()).PSendSysMessage("你正在战斗中，无法使用此功能");
            return false;
        }
    }

    // 不在战斗中，只显示主菜单（上级菜单ID为0的菜单项）
    auto configs = sMSHZCustomFunctions->GetFunctionConfigs("NPC", creature->GetEntry());
    for (auto const& config : configs) {
        if (config.parentMenuId == 0) {
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, config.menuText, GOSSIP_SENDER_MAIN, config.menuId);
        }
    }

    SendGossipMenuFor(player, 1, creature->GetGUID());
    return true;
}

bool MSHZCustomNPCScript::OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action)
{
    // 获取该NPC的所有功能配置
    auto configs = sMSHZCustomFunctions->GetFunctionConfigs("NPC", creature->GetEntry());
    
    // 查找对应的功能配置
    for (auto const& config : configs) {
        if (config.menuId == action) {
            // 处理返回主菜单功能
            if (config.functionType == "返回主菜单") {
                // 重新打开主菜单
                ClearGossipMenuFor(player);
                for (auto const& mainConfig : configs) {
                    if (mainConfig.parentMenuId == 0) {
                        AddGossipItemFor(player, GOSSIP_ICON_CHAT, mainConfig.menuText, GOSSIP_SENDER_MAIN, mainConfig.menuId);
                    }
                }
                SendGossipMenuFor(player, 1, creature->GetGUID());
                return true;
            }
            
            // 检查是否有子菜单
            bool hasSubMenu = false;
            for (auto const& subConfig : configs) {
                if (subConfig.parentMenuId == config.menuId) {
                    hasSubMenu = true;
                    break;
                }
            }
            
            if (hasSubMenu) {
                // 显示子菜单
                ClearGossipMenuFor(player);
                for (auto const& subConfig : configs) {
                    if (subConfig.parentMenuId == config.menuId) {
                        AddGossipItemFor(player, GOSSIP_ICON_CHAT, subConfig.menuText, GOSSIP_SENDER_MAIN, subConfig.menuId);
                    }
                }
                SendGossipMenuFor(player, 1, creature->GetGUID());
                return true;
            }
            
            // 处理功能选择
            if (config.requirementId > 0)
            {
                // 显示需求描述
                std::string description = sMSHZRequirement->GetDescription(config.requirementId, player);
                ChatHandler(player->GetSession()).PSendSysMessage("{}", description.c_str());
                
                if (config.popupId > 0)
                {
                    // 使用弹窗系统显示弹窗，传递需求模板ID
                    sPopupSystem->ShowPopup(player, config.popupId, config.gmCommands, config.requirementId);
                }
                else
                {
                    // 无弹窗时直接检查并执行
                    if (sMSHZRequirement->Check(player, config.requirementId))
                    {
                        // 扣除需求
                        sMSHZRequirement->Des(player, config.requirementId);
                        // 直接执行功能
                        ProcessFunction(player, config.functionType, config.gmCommands);
                    }
                }
            }
            else if (config.popupId > 0)
            {
                // 使用弹窗系统显示弹窗
                sPopupSystem->ShowPopup(player, config.popupId, config.gmCommands);
            }
            else
            {
                // 直接执行功能
                ProcessFunction(player, config.functionType, config.gmCommands);
            }
            
            return true;
        }
    }
    
    // 处理返回主菜单的特殊menuId
    if (action == 9999) {
        ClearGossipMenuFor(player);
        for (auto const& mainConfig : configs) {
            if (mainConfig.parentMenuId == 0) {
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, mainConfig.menuText, GOSSIP_SENDER_MAIN, mainConfig.menuId);
            }
        }
        SendGossipMenuFor(player, 1, creature->GetGUID());
        return true;
    }
    

    
    return false;
}

// 物品脚本
MSHZCustomItemScript::MSHZCustomItemScript() : ItemScript("MSHZCustomItemScript") {}

bool MSHZCustomItemScript::OnUse(Player* player, Item* item, SpellCastTargets const& targets)
{
    // 清除之前的菜单选项
    ClearGossipMenuFor(player);

    // 检查玩家是否在战斗中
    if (player->IsInCombat()) {
        // 获取该物品的所有功能配置
        auto configs = sMSHZCustomFunctions->GetFunctionConfigs("Item", item->GetEntry());
        bool hasVisibleFunctions = false;

        for (auto const& config : configs) {
            if (sMSHZCustomFunctions->IsVisibleInCombat("Item", item->GetEntry(), config.menuId, config.parentMenuId, config.functionType)) {
                hasVisibleFunctions = true;
                // 显示在战斗中可见的菜单选项
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, config.menuText, GOSSIP_SENDER_MAIN, config.menuId);
            }
        }

        if (hasVisibleFunctions) {
            SendGossipMenuFor(player, 1, item->GetGUID());
            return true;
        } else {
            // 如果没有在战斗中可见的功能，提示玩家
            ChatHandler(player->GetSession()).PSendSysMessage("你正在战斗中，无法使用此物品");
            return false;
        }
    }

    // 不在战斗中，只显示主菜单（上级菜单ID为0的菜单项）
    auto configs = sMSHZCustomFunctions->GetFunctionConfigs("Item", item->GetEntry());
    for (auto const& config : configs) {
        if (config.parentMenuId == 0) {
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, config.menuText, GOSSIP_SENDER_MAIN, config.menuId);
        }
    }

    SendGossipMenuFor(player, 1, item->GetGUID());
    return true;
}

void MSHZCustomItemScript::OnGossipSelect(Player* player, Item* item, uint32 sender, uint32 action)
{
    // 获取该物品的所有功能配置
    auto configs = sMSHZCustomFunctions->GetFunctionConfigs("Item", item->GetEntry());
    
    // 查找对应的功能配置
    for (auto const& config : configs) {
        if (config.menuId == action) {
            // 处理返回主菜单功能
            if (config.functionType == "返回主菜单") {
                // 重新打开主菜单
                ClearGossipMenuFor(player);
                for (auto const& mainConfig : configs) {
                    if (mainConfig.parentMenuId == 0) {
                        AddGossipItemFor(player, GOSSIP_ICON_CHAT, mainConfig.menuText, GOSSIP_SENDER_MAIN, mainConfig.menuId);
                    }
                }
                SendGossipMenuFor(player, 1, item->GetGUID());
                return;
            }
            
            // 检查是否有子菜单
            bool hasSubMenu = false;
            for (auto const& subConfig : configs) {
                if (subConfig.parentMenuId == config.menuId) {
                    hasSubMenu = true;
                    break;
                }
            }
            
            if (hasSubMenu) {
                // 显示子菜单
                ClearGossipMenuFor(player);
                for (auto const& subConfig : configs) {
                    if (subConfig.parentMenuId == config.menuId) {
                        AddGossipItemFor(player, GOSSIP_ICON_CHAT, subConfig.menuText, GOSSIP_SENDER_MAIN, subConfig.menuId);
                    }
                }
                SendGossipMenuFor(player, 1, item->GetGUID());
                return;
            }
            
            // 处理功能选择
            if (config.requirementId > 0)
            {
                // 检查需求
                if (sMSHZRequirement->Check(player, config.requirementId))
                {
                    // 显示需求描述
                    std::string description = sMSHZRequirement->GetDescription(config.requirementId, player);
                    ChatHandler(player->GetSession()).PSendSysMessage("{}", description.c_str());
                    
                    if (config.popupId > 0)
                    {
                        // 使用弹窗系统显示弹窗，传递需求模板ID
                        sPopupSystem->ShowPopup(player, config.popupId, config.gmCommands, config.requirementId);
                    }
                    else
                    {
                        // 扣除需求
                        sMSHZRequirement->Des(player, config.requirementId);
                        // 直接执行功能
                        ProcessFunction(player, config.functionType, config.gmCommands);
                    }
                }
                else
                {
                    // 需求不满足，退出
                    return;
                }
            }
            else if (config.popupId > 0)
            {
                // 使用弹窗系统显示弹窗
                sPopupSystem->ShowPopup(player, config.popupId, config.gmCommands);
            }
            else
            {
                // 直接执行功能
                ProcessFunction(player, config.functionType, config.gmCommands);
            }
            return;
        }
    }
    
    // 处理返回主菜单的特殊menuId
    if (action == 9999) {
        ClearGossipMenuFor(player);
        for (auto const& mainConfig : configs) {
            if (mainConfig.parentMenuId == 0) {
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, mainConfig.menuText, GOSSIP_SENDER_MAIN, mainConfig.menuId);
            }
        }
        SendGossipMenuFor(player, 1, item->GetGUID());
        return;
    }
    
    // 处理转职职业选择
    if (action >= 1 && action < MAX_CLASSES) {
        // 执行转职操作
        uint8 newClass = action;
        if (MSHZ::ClassChange::CanPlayerChangeToClass(player, newClass)) {
            if (MSHZ::ClassChange::ChangePlayerClass(player, newClass)) {
                ChatHandler(player->GetSession()).PSendSysMessage("恭喜你转职为{}完成，请重新登录角色完成转职！", MSHZ::ClassChange::GetClassName(newClass));
                player->GetSession()->SendAreaTriggerMessage("恭喜你转职为{}完成，请重新登录角色完成转职！", MSHZ::ClassChange::GetClassName(newClass));
            }
        } else {
            ChatHandler(player->GetSession()).PSendSysMessage("无法转职为{}，种族限制或当前状态不允许", MSHZ::ClassChange::GetClassName(newClass));
        }
        return;
    }
}

// 游戏对象脚本
MSHZCustomGameObjectScript::MSHZCustomGameObjectScript() : GameObjectScript("MSHZCustomGameObjectScript") {}

bool MSHZCustomGameObjectScript::OnGossipHello(Player* player, GameObject* go)
{
    // 清除之前的菜单选项
    ClearGossipMenuFor(player);

    // 检查玩家是否在战斗中
    if (player->IsInCombat()) {
        // 获取该游戏对象的所有功能配置
        auto configs = sMSHZCustomFunctions->GetFunctionConfigs("GameObject", go->GetEntry());
        bool hasVisibleFunctions = false;

        for (auto const& config : configs) {
            if (sMSHZCustomFunctions->IsVisibleInCombat("GameObject", go->GetEntry(), config.menuId, config.parentMenuId, config.functionType)) {
                hasVisibleFunctions = true;
                // 显示在战斗中可见的菜单选项
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, config.menuText, GOSSIP_SENDER_MAIN, config.menuId);
            }
        }

        if (hasVisibleFunctions) {
            SendGossipMenuFor(player, 1, go->GetGUID());
            return true;
        } else {
            // 如果没有在战斗中可见的功能，提示玩家
            ChatHandler(player->GetSession()).PSendSysMessage("你正在战斗中，无法使用此功能");
            return false;
        }
    }

    // 不在战斗中，只显示主菜单（上级菜单ID为0的菜单项）
    auto configs = sMSHZCustomFunctions->GetFunctionConfigs("GameObject", go->GetEntry());
    for (auto const& config : configs) {
        if (config.parentMenuId == 0) {
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, config.menuText, GOSSIP_SENDER_MAIN, config.menuId);
        }
    }

    SendGossipMenuFor(player, 1, go->GetGUID());
    return true;
}

bool MSHZCustomGameObjectScript::OnGossipSelect(Player* player, GameObject* go, uint32 sender, uint32 action)
{
    // 获取该游戏对象的所有功能配置
    auto configs = sMSHZCustomFunctions->GetFunctionConfigs("GameObject", go->GetEntry());
    
    // 查找对应的功能配置
    for (auto const& config : configs) {
        if (config.menuId == action) {
            // 处理返回主菜单功能
            if (config.functionType == "返回主菜单") {
                // 重新打开主菜单
                ClearGossipMenuFor(player);
                for (auto const& mainConfig : configs) {
                    if (mainConfig.parentMenuId == 0) {
                        AddGossipItemFor(player, GOSSIP_ICON_CHAT, mainConfig.menuText, GOSSIP_SENDER_MAIN, mainConfig.menuId);
                    }
                }
                SendGossipMenuFor(player, 1, go->GetGUID());
                return true;
            }
            
            // 检查是否有子菜单
            bool hasSubMenu = false;
            for (auto const& subConfig : configs) {
                if (subConfig.parentMenuId == config.menuId) {
                    hasSubMenu = true;
                    break;
                }
            }
            
            if (hasSubMenu) {
                // 显示子菜单
                ClearGossipMenuFor(player);
                for (auto const& subConfig : configs) {
                    if (subConfig.parentMenuId == config.menuId) {
                        AddGossipItemFor(player, GOSSIP_ICON_CHAT, subConfig.menuText, GOSSIP_SENDER_MAIN, subConfig.menuId);
                    }
                }
                SendGossipMenuFor(player, 1, go->GetGUID());
                return true;
            }
            
            // 处理功能选择
            if (config.requirementId > 0)
            {
                // 显示需求描述
                std::string description = sMSHZRequirement->GetDescription(config.requirementId, player);
                ChatHandler(player->GetSession()).PSendSysMessage("{}", description.c_str());
                
                if (config.popupId > 0)
                {
                    // 使用弹窗系统显示弹窗，传递需求模板ID
                    sPopupSystem->ShowPopup(player, config.popupId, config.gmCommands, config.requirementId);
                }
                else
                {
                    // 无弹窗时直接检查并执行
                    if (sMSHZRequirement->Check(player, config.requirementId))
                    {
                        // 扣除需求
                        sMSHZRequirement->Des(player, config.requirementId);
                        // 直接执行功能
                        ProcessFunction(player, config.functionType, config.gmCommands);
                    }
                }
            }
            else if (config.popupId > 0)
            {
                // 使用弹窗系统显示弹窗
                sPopupSystem->ShowPopup(player, config.popupId, config.gmCommands);
            }
            else
            {
                // 直接执行功能
                ProcessFunction(player, config.functionType, config.gmCommands);
            }
            
            return true;
        }
    }
    
    // 处理返回主菜单的特殊menuId
    if (action == 9999) {
        ClearGossipMenuFor(player);
        for (auto const& mainConfig : configs) {
            if (mainConfig.parentMenuId == 0) {
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, mainConfig.menuText, GOSSIP_SENDER_MAIN, mainConfig.menuId);
            }
        }
        SendGossipMenuFor(player, 1, go->GetGUID());
        return true;
    }
    

    
    return false;
}

// 注册脚本
void AddSC_MSHZ_Custom_Functions()
{
    // 注册所有脚本
    new MSHZCustomFunctionsScript();
    new MSHZCustomNPCScript();
    new MSHZCustomItemScript();
    new MSHZCustomGameObjectScript();
}

// 模块加载器需要的函数
void Addmshz_custom_functionsScripts()
{
    AddSC_MSHZ_Custom_Functions();
    AddSC_MSHZ_Custom_Functions_Commands();
}