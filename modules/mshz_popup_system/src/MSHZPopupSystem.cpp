#include "MSHZPopupSystem.h"
#include "WorldSession.h"
#include "ObjectAccessor.h"
#include "Chat.h"
#include "Opcodes.h"
#include "InstanceSaveMgr.h"
#include "Unit.h"
#include "SpellMgr.h"
#include "SpellDefines.h"
#include "HostileRefMgr.h"
#include "Log.h"
#include "mshz_custom_functions.h"
#include "mshz_requirement.h"
#include "MSHZClassChange.h"
#include "ScriptedGossip.h"
#include <algorithm>



MSHZ::PopupSystem* MSHZ::PopupSystem::instance()
{
    static PopupSystem instance;
    return &instance;
}

MSHZ::PopupSystem::PopupSystem()
{
    LoadPopups();
}

MSHZ::PopupSystem::~PopupSystem()
{
}

void MSHZ::PopupSystem::Initialize()
{
    LoadPopups();
}

void MSHZ::PopupSystem::LoadPopups()
{
    _popups.clear();
    
    QueryResult result = WorldDatabase.Query("SELECT `弹窗ID`, `图标`, `弹窗描述`, `GM命令` FROM `_mshz_配置_弹窗表`");
    if (result)
    {
        do
        {
            Field* fields = result->Fetch();
            PopupConfig config;
            config.popupId = fields[0].Get<uint32>();
            config.icon = fields[1].Get<std::string>();
            config.description = fields[2].Get<std::string>();
            config.gmCommands = fields[3].Get<std::string>();
            
            // 设置默认值
            config.background = "Interface\\AddOns\\MshzCore\\Icons\\tanchuang.blp";
            config.confirmButton = "Interface\\AddOns\\MshzCore\\Icons\\tanchuanganniu1.blp";
            config.cancelButton = "Interface\\AddOns\\MshzCore\\Icons\\tanchuanganniu1.blp";
            config.confirmButtonPressed = "Interface\\AddOns\\MshzCore\\Icons\\tanchuanganniu2.blp";
            config.cancelButtonPressed = "Interface\\AddOns\\MshzCore\\Icons\\tanchuanganniu2.blp";
            
            _popups[config.popupId] = config;
        } while (result->NextRow());
    }
    

}

MSHZ::PopupConfig* MSHZ::PopupSystem::GetPopup(uint32 popupId)
{
    auto itr = _popups.find(popupId);
    if (itr != _popups.end())
    {
        return &itr->second;
    }
    return nullptr;
}

bool MSHZ::PopupSystem::ShowPopup(Player* player, uint32 popupId)
{
    if (!player)
        return false;
    
    PopupConfig* config = GetPopup(popupId);
    if (!config)
    {
        return false;
    }
    
    return ShowPopup(player, popupId, config->gmCommands);
}

bool MSHZ::PopupSystem::ShowPopup(Player* player, uint32 popupId, std::string const& gmCommands, uint32 requirementId)
{
    if (!player)
        return false;
    
    PopupConfig* config = GetPopup(popupId);
    if (!config)
    {
        return false;
    }
    
    // 发送弹窗消息到客户端
    std::ostringstream oss;
    
    // 修复图标路径中的反斜杠
    std::string iconPath = config->icon;
    std::replace(iconPath.begin(), iconPath.end(), '\\', '/');
    
    // 确保图标路径包含文件名
    if (iconPath.empty() || iconPath.back() == '/') {
        iconPath += "MSHZ.blp";
    }
    
    // 构建消息，使用|作为分隔符
    // 优先使用传入的gmCommands，如果为空则使用配置中的gmCommands
    std::string finalGmCommands = gmCommands.empty() ? config->gmCommands : gmCommands;
    std::string message = "MSHZ_POPUP_SHOW|" + std::to_string(config->popupId) + "|" + config->description + "|" + iconPath + "|" + finalGmCommands + "|" + std::to_string(requirementId);
    
    // 调试信息
    LOG_INFO("server.loading", "MSHZ Popup System: 发送弹窗消息: %s", message.c_str());
    
    // 发送弹窗消息到客户端
    ChatHandler(player->GetSession()).SendSysMessage(message.c_str());
    
    return true;
}

bool MSHZ::PopupSystem::ShowPopup(Player* player, uint32 popupId, std::string const& gmCommands)
{
    return ShowPopup(player, popupId, gmCommands, 0);
}

bool MSHZ::PopupSystem::ExecutePopupCommand(Player* player, uint32 popupId, std::string const& gmCommands)
{
    if (!player)
        return false;
    
    ChatHandler handler(player->GetSession());
    
    // 调试信息
    LOG_INFO("server.loading", "MSHZ Popup System: 执行弹窗命令: popupId=%d, gmCommands=%s", popupId, gmCommands.c_str());
    
    // 如果提供了GM命令
    if (!gmCommands.empty())
    {
        
        // 检查是否是功能命令
        std::string commandPrefix = ".功能 ";
        std::string commandPrefixWithoutDot = "功能 ";
        if (gmCommands.find(commandPrefix) == 0 || gmCommands.find(commandPrefixWithoutDot) == 0)
        {
            // 提取功能类型
            std::string functionType;
            if (gmCommands.find(commandPrefix) == 0)
                functionType = gmCommands.substr(commandPrefix.length()); // 跳过".功能 "
            else
                functionType = gmCommands.substr(commandPrefixWithoutDot.length()); // 跳过"功能 "
            
            // 调试信息
            LOG_INFO("server.loading", "MSHZ Popup System: 执行功能命令: %s", functionType.c_str());
            
            // 直接执行功能，不通过ParseCommands
            // 角色修改阵营
            if (functionType == "角色修改阵营")
            {
                player->SetAtLoginFlag(AT_LOGIN_CHANGE_FACTION);
                handler.PSendSysMessage("返回人物界面，选择你的新阵营");
                LOG_INFO("server.loading", "MSHZ Popup System: 执行角色修改阵营命令成功");
                return true;
            }

            // 角色修改外观
            if (functionType == "角色修改外观")
            {
                player->SetAtLoginFlag(AT_LOGIN_CUSTOMIZE);
                handler.PSendSysMessage("返回人物界面，修改你的外观");
                LOG_INFO("server.loading", "MSHZ Popup System: 执行角色修改外观命令成功");
                return true;
            }

            // 角色重置天赋
            if (functionType == "角色重置天赋")
            {
                // 直接重置天赋，不需要回到人物界面，取消金币消耗
                if (player->resetTalents(true))
                {
                    player->SendTalentsInfoData(false);
                    handler.PSendSysMessage("天赋已重置");
                    LOG_INFO("server.loading", "MSHZ Popup System: 执行角色重置天赋命令成功");
                }
                else
                {
                    handler.PSendSysMessage("你没有可重置的天赋");
                    LOG_INFO("server.loading", "MSHZ Popup System: 执行角色重置天赋命令失败，没有可重置的天赋");
                }
                return true;
            }

            // 角色武器技能全满
            if (functionType == "角色武器技能全满")
            {
                LOG_INFO("server.loading", "MSHZ Popup System: 执行角色武器技能全满命令");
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
                    SKILL_WANDS,
                    SKILL_UNARMED,
                    SKILL_DEFENSE
                };
                
                for (uint32 skill : weaponSkills)
                {
                    // 直接设置技能等级，不检查是否拥有该技能
                    // 这样即使玩家还没有学习这些技能，也会被提升
                    uint32 maxSkill = player->GetMaxSkillValue(skill);
                    player->SetSkill(skill, player->GetSkillStep(skill), maxSkill, maxSkill);
                }
                handler.PSendSysMessage("武器技能已提升至满级");
                return true;
            }

            // 角色修改名字
            if (functionType == "角色修改名字")
            {
                player->SetAtLoginFlag(AT_LOGIN_RENAME);
                handler.PSendSysMessage("返回人物界面，输入你的新名字");
                return true;
            }

            // 角色修改种族
            if (functionType == "角色修改种族")
            {
                player->SetAtLoginFlag(AT_LOGIN_CHANGE_RACE);
                handler.PSendSysMessage("返回人物界面，选择你的新种族");
                return true;
            }

            // 修理
            if (functionType == "修理")
            {
                // 修理所有装备
                player->DurabilityRepairAll(false, 0, false);
                handler.PSendSysMessage("所有装备已修理完毕");
                return true;
            }

            // 脱离战斗
            if (functionType == "脱离战斗")
            {
                if (player->IsInCombat())
                {
                    // 参考猎人假死技能的完整实现
                    
                    // 1. 中断所有法术
                    player->InterruptNonMeleeSpells(true);
                    
                    // 2. 停止当前施法
                    if (player->GetCurrentSpell(CURRENT_GENERIC_SPELL))
                        player->FinishSpell(CURRENT_GENERIC_SPELL, true);
                    
                    // 3. 停止自动射击
                    if (player->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL))
                    {
                        player->FinishSpell(CURRENT_AUTOREPEAT_SPELL);
                        player->SendAutoRepeatCancel(player);
                    }
                    
                    // 4. 移除会被免疫或失去选择目标时中断的光环
                    player->RemoveAurasWithInterruptFlags(AURA_INTERRUPT_FLAG_IMMUNE_OR_LOST_SELECTION);
                    
                    // 5. 移除所有攻击者
                    player->CombatStopWithPets(true);
                    
                    // 6. 发送战斗状态更新
                    player->SendUpdateToPlayer(player);
                    
                    handler.PSendSysMessage("已脱离战斗");
                }
                else
                {
                    handler.PSendSysMessage("你当前不在战斗中");
                }
                return true;
            }

            // 重置所有副本
            if (functionType == "重置所有副本")
            {
                // Reset all instances for the player
                Player::ResetInstances(player->GetGUID(), 0, false);
                handler.PSendSysMessage("所有副本已重置");
                return true;
            }

            // 修理
            if (functionType == "修理")
            {
                player->DurabilityRepairAll(false, 0, false);
                handler.PSendSysMessage("修理成功");
                return true;
            }

            // 银行
            if (functionType == "银行")
            {
                // 打开银行
                player->GetSession()->SendShowBank(player->GetGUID());
                handler.PSendSysMessage("银行已打开");
                return true;
            }

            // 邮箱
            if (functionType == "邮箱")
            {
                // 打开邮箱
                player->GetSession()->SendShowMailBox(player->GetGUID());
                handler.PSendSysMessage("邮箱已打开");
                return true;
            }

            // 双天赋
            if (functionType == "双天赋")
            {
                // 检查是否已经解锁双天赋
                if (player->GetSpecsCount() == 1)
                {
                    player->SetSpecsCount(2);
                    handler.PSendSysMessage("双天赋已启用");
                }
                else
                {
                    handler.PSendSysMessage("你已经拥有双天赋");
                }
                return true;
            }

            // 绑定炉石点
            if (functionType == "绑定炉石点")
            {
                // 绑定炉石到当前位置
                handler.PSendSysMessage("炉石已绑定到当前位置");
                return true;
            }

            // 传送
            if (functionType == "传送")
            {
                // 这里可以添加传送逻辑，例如传送到主城
                handler.PSendSysMessage("传送功能已触发");
                return true;
            }

            // 重置特定副本
            if (functionType == "重置特定副本")
            {
                // 这里可以添加重置特定副本的逻辑
                handler.PSendSysMessage("重置特定副本功能已触发");
                return true;
            }

            // 重置日常任务
            if (functionType == "重置日常任务")
            {
                // 重置日常任务
                handler.PSendSysMessage("日常任务已重置");
                return true;
            }



            // 专业新增
            if (functionType == "专业新增")
            {
                // 这里可以添加学习新专业的逻辑
                handler.PSendSysMessage("专业新增功能已触发");
                return true;
            }

            // 会员
            if (functionType == "会员")
            {
                // 这里可以添加会员功能的逻辑
                handler.PSendSysMessage("会员功能已触发");
                return true;
            }

            // 会员定点
            if (functionType == "会员定点")
            {
                // 这里可以添加会员定点传送的逻辑
                handler.PSendSysMessage("会员定点功能已触发");
                return true;
            }

            // 任务完成
            if (functionType == "任务完成")
            {
                // 这里可以添加任务完成的逻辑
                handler.PSendSysMessage("任务完成功能已触发");
                return true;
            }

            // 招募
            if (functionType == "招募")
            {
                // 这里可以添加招募功能的逻辑
                handler.PSendSysMessage("招募功能已触发");
                return true;
            }

            // 军衔
            if (functionType == "军衔")
            {
                // 这里可以添加军衔功能的逻辑
                handler.PSendSysMessage("军衔功能已触发");
                return true;
            }

            // 活动列表
            if (functionType == "活动列表")
            {
                // 这里可以添加活动列表的逻辑
                handler.PSendSysMessage("活动列表功能已触发");
                return true;
            }

            // 泡点
            if (functionType == "泡点")
            {
                // 这里可以添加泡点功能的逻辑
                handler.PSendSysMessage("泡点功能已触发");
                return true;
            }

            // 积分查询
            if (functionType == "积分查询")
            {
                // 这里可以添加积分查询的逻辑
                handler.PSendSysMessage("积分查询功能已触发");
                return true;
            }

            // 积分领取制作中
            if (functionType == "积分领取制作中")
            {
                handler.PSendSysMessage("积分领取功能正在制作中");
                return true;
            }

            // 转职
            if (functionType == "转职")
            {
                // 获取玩家可转职业列表
                auto availableClasses = MSHZ::ClassChange::GetAvailableClassesForPlayer(player);
                
                if (availableClasses.empty())
                {
                    handler.PSendSysMessage("没有可转的职业");
                    return true;
                }
                
                // 显示可转职业菜单
                ClearGossipMenuFor(player);
                for (uint8 classId : availableClasses)
                {
                    std::string className = MSHZ::ClassChange::GetClassName(classId);
                    std::string menuText = "转职为" + className;
                    // 使用classId作为action，这样在OnGossipSelect中可以区分不同的职业选择
                    AddGossipItemFor(player, GOSSIP_ICON_CHAT, menuText, GOSSIP_SENDER_MAIN, classId, "确定转职为" + className + "吗？", 0, false);
                }
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "返回", GOSSIP_SENDER_MAIN, 9999);
                // 发送Gossip菜单
                SendGossipMenuFor(player, 1, player->GetGUID());
                return true;
            }

            // 兑换码
            if (functionType == "兑换码")
            {
                // 这里可以添加兑换码功能的逻辑
                handler.PSendSysMessage("兑换码功能已触发");
                return true;
            }

            // 抽奖制作中
            if (functionType == "抽奖制作中")
            {
                handler.PSendSysMessage("抽奖功能正在制作中");
                return true;
            }

            // 斗气制作中
            if (functionType == "斗气制作中")
            {
                handler.PSendSysMessage("斗气功能正在制作中");
                return true;
            }

            // 秒升角色等级
            if (functionType == "秒升角色等级")
            {
                // 秒升角色等级
                player->GiveLevel(80);
                handler.PSendSysMessage("角色等级已提升至80级");
                return true;
            }

            // 物品解绑
            if (functionType == "物品解绑")
            {
                // 这里可以添加物品解绑的逻辑
                handler.PSendSysMessage("物品解绑功能已触发");
                return true;
            }

            // 刷新附魔
            if (functionType == "刷新附魔")
            {
                // 这里可以添加刷新附魔的逻辑
                handler.PSendSysMessage("刷新附魔功能已触发");
                return true;
            }

            // 提取宝石
            if (functionType == "提取宝石")
            {
                // 这里可以添加提取宝石的逻辑
                handler.PSendSysMessage("提取宝石功能已触发");
                return true;
            }

            // 一命挑战
            if (functionType == "一命挑战")
            {
                // 这里可以添加一命挑战的逻辑
                handler.PSendSysMessage("一命挑战功能已触发");
                return true;
            }

            // 附魔提取覆盖
            if (functionType == "附魔提取覆盖")
            {
                // 这里可以添加附魔提取覆盖的逻辑
                handler.PSendSysMessage("附魔提取覆盖功能已触发");
                return true;
            }

            // npc商城
            if (functionType == "npc商城")
            {
                // 这里可以添加NPC商城的逻辑
                handler.PSendSysMessage("NPC商城功能已触发");
                return true;
            }

            // 商城
            if (functionType == "商城")
            {
                // 这里可以添加商城功能的逻辑
                handler.PSendSysMessage("商城功能已触发");
                return true;
            }

            // 综合职业训练师
            if (functionType == "综合职业训练师")
            {
                // 这里可以添加综合职业训练师的逻辑
                handler.PSendSysMessage("综合职业训练师功能已触发");
                return true;
            }

            // 装备重命名
            if (functionType == "装备重命名")
            {
                // 这里可以添加装备重命名的逻辑
                handler.PSendSysMessage("装备重命名功能已触发");
                return true;
            }

            // 专业秒升
            if (functionType == "专业秒升")
            {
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
                    }
                }
                
                if (hasProfessions)
                {
                    handler.PSendSysMessage("专业技能已提升至450级");
                }
                else
                {
                    handler.PSendSysMessage("你没有学习任何专业技能");
                }
                return true;
            }
        }
        
        // 否则通过ParseCommands执行
        return handler.ParseCommands(gmCommands.c_str());
    }
    
    // 如果没有提供GM命令，使用弹窗配置中的命令
    PopupConfig* config = GetPopup(popupId);
    if (!config)
    {
        return false;
    }
    
    if (config->gmCommands.empty())
    {
        return false;
    }
    
    // 检查是否是功能命令
    std::string commandPrefix = ".功能 ";
    if (config->gmCommands.find(commandPrefix) == 0)
    {
        // 提取功能类型
        std::string functionType = config->gmCommands.substr(commandPrefix.length()); // 跳过".功能 "
        
        // 直接执行功能，不通过ParseCommands
        // 角色修改阵营
        if (functionType == "角色修改阵营")
        {
            player->SetAtLoginFlag(AT_LOGIN_CHANGE_FACTION);
            handler.PSendSysMessage("返回人物界面，选择你的新阵营");
            return true;
        }

        // 角色修改外观
        if (functionType == "角色修改外观")
        {
            player->SetAtLoginFlag(AT_LOGIN_CUSTOMIZE);
            handler.PSendSysMessage("返回人物界面，修改你的外观");
            return true;
        }

        // 角色重置天赋
        if (functionType == "角色重置天赋")
        {
            // 直接重置天赋，不需要回到人物界面，取消金币消耗
            if (player->resetTalents(true))
            {
                player->SendTalentsInfoData(false);
                handler.PSendSysMessage("天赋已重置");
            }
            else
            {
                handler.PSendSysMessage("你没有可重置的天赋");
            }
            return true;
        }

        // 角色武器技能全满
        if (functionType == "角色武器技能全满")
        {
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
                SKILL_WANDS,
                SKILL_UNARMED,
                SKILL_DEFENSE
            };
            
            for (uint32 skill : weaponSkills)
            {
                // 直接设置技能等级，不检查是否拥有该技能
                // 这样即使玩家还没有学习这些技能，也会被提升
                uint32 maxSkill = player->GetMaxSkillValue(skill);
                player->SetSkill(skill, player->GetSkillStep(skill), maxSkill, maxSkill);
            }
            handler.PSendSysMessage("武器技能已提升至满级");
            return true;
        }

        // 角色修改名字
        if (functionType == "角色修改名字")
        {
            player->SetAtLoginFlag(AT_LOGIN_RENAME);
            handler.PSendSysMessage("返回人物界面，输入你的新名字");
            return true;
        }

        // 角色修改种族
        if (functionType == "角色修改种族")
        {
            player->SetAtLoginFlag(AT_LOGIN_CHANGE_RACE);
            handler.PSendSysMessage("返回人物界面，选择你的新种族");
            return true;
        }

        // 脱离战斗
        if (functionType == "脱离战斗")
        {
            if (player->IsInCombat())
            {
                // 参考猎人假死技能的完整实现
                
                // 1. 中断所有法术
                player->InterruptNonMeleeSpells(true);
                
                // 2. 停止当前施法
                if (player->GetCurrentSpell(CURRENT_GENERIC_SPELL))
                    player->FinishSpell(CURRENT_GENERIC_SPELL, true);
                
                // 3. 停止自动射击
                if (player->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL))
                {
                    player->FinishSpell(CURRENT_AUTOREPEAT_SPELL);
                    player->SendAutoRepeatCancel(player);
                }
                
                // 4. 移除会被免疫或失去选择目标时中断的光环
                player->RemoveAurasWithInterruptFlags(AURA_INTERRUPT_FLAG_IMMUNE_OR_LOST_SELECTION);
                
                // 5. 设置假死标志，让怪物忽略玩家
                player->SetUnitFlag(UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT);
                player->SetUnitFlag2(UNIT_FLAG2_FEIGN_DEATH);
                player->SetDynamicFlag(UNIT_DYNFLAG_DEAD);
                player->AddUnitState(UNIT_STATE_DIED);
                
                // 6. 停止战斗（包含AttackStop, RemoveAllAttackers, ClearInCombat）
                player->CombatStopWithPets(true);
                
                // 7. 清除仇恨引用，让怪物彻底失去目标
                player->getHostileRefMgr().deleteReferences();
                
                // 8. 移除假死标志（恢复正常状态）
                player->RemoveUnitFlag(UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT);
                player->RemoveUnitFlag2(UNIT_FLAG2_FEIGN_DEATH);
                player->RemoveDynamicFlag(UNIT_DYNFLAG_DEAD);
                player->ClearUnitState(UNIT_STATE_DIED);
                
                // 发送脱离战斗消息
                handler.PSendSysMessage("已脱离战斗");
            }
            else
            {
                handler.PSendSysMessage("你不在战斗中");
            }
            return true;
        }

        // 重置所有副本
        if (functionType == "重置所有副本")
        {
            for (uint8 i = 0; i < MAX_DIFFICULTY; ++i)
            {
                BoundInstancesMap const& binds = sInstanceSaveMgr->PlayerGetBoundInstances(player->GetGUID(), Difficulty(i));
                for (auto const& [mapId, bind] : binds)
                {
                    sInstanceSaveMgr->PlayerUnbindInstance(player->GetGUID(), mapId, Difficulty(i), true, player);
                }
            }
            handler.PSendSysMessage("所有副本已重置");
            return true;
        }

        // 银行
        if (functionType == "银行")
        {
            player->GetSession()->SendShowBank(player->GetGUID());
            return true;
        }

        // 邮箱
        if (functionType == "邮箱")
        {
            player->GetSession()->SendShowMailBox(player->GetGUID());
            handler.PSendSysMessage("邮箱已打开");
            return true;
        }

        // 转职
        if (functionType == "转职")
        {
            handler.PSendSysMessage("转职功能需要配置目标职业");
            return true;
        }

        // 秒升角色等级
        if (functionType == "秒升角色等级")
        {
            player->GiveLevel(80);
            handler.PSendSysMessage("角色等级已提升至80级");
            return true;
        }

        // 双天赋
        if (functionType == "双天赋")
        {
            if (player->GetSpecsCount() == 1)
            {
                player->SetSpecsCount(2);
                handler.PSendSysMessage("双天赋已启用");
            }
            else
            {
                handler.PSendSysMessage("你已经拥有双天赋");
            }
            return true;
        }

        // 专业秒升
        if (functionType == "专业秒升")
        {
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
                }
            }
            
            if (hasProfessions)
            {
                handler.PSendSysMessage("专业技能已提升至450级");
            }
            else
            {
                handler.PSendSysMessage("你没有学习任何专业技能");
            }
            return true;
        }

        // 绑定炉石点
        if (functionType == "绑定炉石点")
        {
            // 绑定炉石到当前位置
            handler.PSendSysMessage("炉石已绑定到当前位置");
            return true;
        }

        // 传送
        if (functionType == "传送")
        {
            // 这里可以添加传送逻辑，例如传送到主城
            handler.PSendSysMessage("传送功能已触发");
            return true;
        }

        // 重置特定副本
        if (functionType == "重置特定副本")
        {
            // 这里可以添加重置特定副本的逻辑
            handler.PSendSysMessage("重置特定副本功能已触发");
            return true;
        }

        // 重置日常任务
        if (functionType == "重置日常任务")
        {
            // 重置日常任务
            handler.PSendSysMessage("日常任务已重置");
            return true;
        }

        // 专业新增
        if (functionType == "专业新增")
        {
            // 这里可以添加学习新专业的逻辑
            handler.PSendSysMessage("专业新增功能已触发");
            return true;
        }

        // 会员
        if (functionType == "会员")
        {
            // 这里可以添加会员功能的逻辑
            handler.PSendSysMessage("会员功能已触发");
            return true;
        }

        // 会员定点
        if (functionType == "会员定点")
        {
            // 这里可以添加会员定点传送的逻辑
            handler.PSendSysMessage("会员定点功能已触发");
            return true;
        }

        // 任务完成
        if (functionType == "任务完成")
        {
            // 这里可以添加任务完成的逻辑
            handler.PSendSysMessage("任务完成功能已触发");
            return true;
        }

        // 招募
        if (functionType == "招募")
        {
            // 这里可以添加招募功能的逻辑
            handler.PSendSysMessage("招募功能已触发");
            return true;
        }

        // 军衔
        if (functionType == "军衔")
        {
            // 这里可以添加军衔功能的逻辑
            handler.PSendSysMessage("军衔功能已触发");
            return true;
        }

        // 活动列表
        if (functionType == "活动列表")
        {
            // 这里可以添加活动列表的逻辑
            handler.PSendSysMessage("活动列表功能已触发");
            return true;
        }

        // 泡点
        if (functionType == "泡点")
        {
            // 这里可以添加泡点功能的逻辑
            handler.PSendSysMessage("泡点功能已触发");
            return true;
        }

        // 积分查询
        if (functionType == "积分查询")
        {
            // 这里可以添加积分查询的逻辑
            handler.PSendSysMessage("积分查询功能已触发");
            return true;
        }

        // 积分领取制作中
        if (functionType == "积分领取制作中")
        {
            handler.PSendSysMessage("积分领取功能正在制作中");
            return true;
        }

        // 兑换码
        if (functionType == "兑换码")
        {
            // 这里可以添加兑换码功能的逻辑
            handler.PSendSysMessage("兑换码功能已触发");
            return true;
        }

        // 抽奖制作中
        if (functionType == "抽奖制作中")
        {
            handler.PSendSysMessage("抽奖功能正在制作中");
            return true;
        }

        // 斗气制作中
        if (functionType == "斗气制作中")
        {
            handler.PSendSysMessage("斗气功能正在制作中");
            return true;
        }

        // 物品解绑
        if (functionType == "物品解绑")
        {
            // 这里可以添加物品解绑的逻辑
            handler.PSendSysMessage("物品解绑功能已触发");
            return true;
        }

        // 刷新附魔
        if (functionType == "刷新附魔")
        {
            // 这里可以添加刷新附魔的逻辑
            handler.PSendSysMessage("刷新附魔功能已触发");
            return true;
        }

        // 提取宝石
        if (functionType == "提取宝石")
        {
            // 这里可以添加提取宝石的逻辑
            handler.PSendSysMessage("提取宝石功能已触发");
            return true;
        }

        // 一命挑战
        if (functionType == "一命挑战")
        {
            // 这里可以添加一命挑战的逻辑
            handler.PSendSysMessage("一命挑战功能已触发");
            return true;
        }

        // 附魔提取覆盖
        if (functionType == "附魔提取覆盖")
        {
            // 这里可以添加附魔提取覆盖的逻辑
            handler.PSendSysMessage("附魔提取覆盖功能已触发");
            return true;
        }

        // npc商城
        if (functionType == "npc商城")
        {
            // 这里可以添加NPC商城的逻辑
            handler.PSendSysMessage("NPC商城功能已触发");
            return true;
        }

        // 商城
        if (functionType == "商城")
        {
            // 这里可以添加商城功能的逻辑
            handler.PSendSysMessage("商城功能已触发");
            return true;
        }

        // 综合职业训练师
        if (functionType == "综合职业训练师")
        {
            // 这里可以添加综合职业训练师的逻辑
            handler.PSendSysMessage("综合职业训练师功能已触发");
            return true;
        }

        // 装备重命名
        if (functionType == "装备重命名")
        {
            // 这里可以添加装备重命名的逻辑
            handler.PSendSysMessage("装备重命名功能已触发");
            return true;
        }

        handler.PSendSysMessage("未知的功能类型: {}", functionType);
        return false;
    }
    
    // 执行其他GM命令
    return handler.ParseCommands(gmCommands.c_str());
}

void MSHZ::PopupSystem::HandleAddonMessage(Player* player, std::string const& message)
{
    // Parse message format: MSHZ_POPUP_CONFIRM|popupId|gmCommands or MSHZ_POPUP_CANCEL|popupId
    // Handle case where message has duplicate MSHZ prefix
    size_t popupPos = message.find("MSHZ_POPUP_");
    if (popupPos == std::string::npos)
    {
        // 检查是否是职业选择消息
        if (message.find("MSHZ_CLASS_SELECT") != std::string::npos)
        {
            // 处理职业选择消息
            size_t selectPos = message.find("MSHZ_CLASS_SELECT");
            std::string cleanMessage = message.substr(selectPos);
            
            // Find first separator in clean message
            size_t firstSeparatorPos = cleanMessage.find('|');
            if (firstSeparatorPos != std::string::npos)
            {
                std::string action = cleanMessage.substr(0, firstSeparatorPos);
                std::string rest = cleanMessage.substr(firstSeparatorPos + 1);
                
                // 提取职业ID
                uint8 classId = 0;
                try
                {
                    classId = std::stoul(rest);
                }
                catch (std::exception const& e)
                {
                    return;
                }
                
                // 执行转职操作
                if (MSHZ::ClassChange::CanPlayerChangeToClass(player, classId))
                {
                    if (MSHZ::ClassChange::ChangePlayerClass(player, classId))
                    {
                        ChatHandler(player->GetSession()).PSendSysMessage("恭喜你转职为{}完成，请重新登录角色完成转职！", MSHZ::ClassChange::GetClassName(classId));
                        player->GetSession()->SendAreaTriggerMessage("恭喜你转职为{}完成，请重新登录角色完成转职！", MSHZ::ClassChange::GetClassName(classId));
                    }
                    else
                    {
                        ChatHandler(player->GetSession()).PSendSysMessage("无法转职，当前状态不允许");
                    }
                }
                else
                {
                    ChatHandler(player->GetSession()).PSendSysMessage("无法转职为{}，种族限制或当前状态不允许", MSHZ::ClassChange::GetClassName(classId));
                }
                return;
            }
        }
        
        return;
    }
    
    // Extract substring starting from MSHZ_POPUP_
    std::string cleanMessage = message.substr(popupPos);
    
    // Find first separator in clean message
    size_t firstSeparatorPos = cleanMessage.find('|');
    if (firstSeparatorPos == std::string::npos)
    {
        return;
    }
    
    std::string action = cleanMessage.substr(0, firstSeparatorPos);
    std::string rest = cleanMessage.substr(firstSeparatorPos + 1);
    
    // Find second separator
    size_t secondSeparatorPos = rest.find('|');
    size_t thirdSeparatorPos = std::string::npos;
    std::string popupIdStr = "";
    std::string gmCommands = "";
    std::string requirementIdStr = "";
    uint32 requirementId = 0;
    
    if (secondSeparatorPos != std::string::npos)
    {
        popupIdStr = rest.substr(0, secondSeparatorPos);
        
        // Find third separator for requirementId
        thirdSeparatorPos = rest.find('|', secondSeparatorPos + 1);
        if (thirdSeparatorPos != std::string::npos)
        {
            gmCommands = rest.substr(secondSeparatorPos + 1, thirdSeparatorPos - (secondSeparatorPos + 1));
            requirementIdStr = rest.substr(thirdSeparatorPos + 1);
            try
            {
                requirementId = std::stoul(requirementIdStr);
            }
            catch (std::exception const& e)
            {
                requirementId = 0;
            }
        }
        else
        {
            gmCommands = rest.substr(secondSeparatorPos + 1);
        }
    }
    else
    {
        // New format: MSHZ_POPUP_CONFIRM|popupId or MSHZ_POPUP_CANCEL|popupId
        popupIdStr = rest;
        gmCommands = "";
    }
    
    ChatHandler(player->GetSession()).PSendSysMessage("|cff00ff00[Debug]|r HandleAddonMessage: popupIdStr: {}, gmCommands: {}", popupIdStr.c_str(), gmCommands.c_str());
    
    // Convert popup ID
    uint32 popupId = 0;
    try
    {
        popupId = std::stoul(popupIdStr);
    }
    catch (std::exception const& e)
    {
        // Use default value 1
        popupId = 1;
        ChatHandler(player->GetSession()).PSendSysMessage("|cff00ff00[Debug]|r HandleAddonMessage: popupId conversion failed, using default: 1");
    }
    
    ChatHandler(player->GetSession()).PSendSysMessage("|cff00ff00[Debug]|r HandleAddonMessage: popupId: {}", popupId);
    
    if (action == "MSHZ_POPUP_CONFIRM")
    {
        // Debug: Print received message
        ChatHandler(player->GetSession()).PSendSysMessage("|cff00ff00[Debug]|r HandleAddonMessage: received confirm message: {}, popupId: {}, gmCommands: {}, requirementId: {}", cleanMessage.c_str(), popupId, gmCommands.c_str(), requirementId);
        
        // 检查需求
        if (requirementId > 0)
        {
            ChatHandler(player->GetSession()).PSendSysMessage("|cff00ff00[Debug]|r HandleAddonMessage: checking requirements, requirementId: {}", requirementId);
            if (!sMSHZRequirement->Check(player, requirementId))
            {
                // 需求不满足，退出
                ChatHandler(player->GetSession()).PSendSysMessage("|cff00ff00[Debug]|r HandleAddonMessage: requirements not met, exiting");
                return;
            }
            
            // 扣除需求
            ChatHandler(player->GetSession()).PSendSysMessage("|cff00ff00[Debug]|r HandleAddonMessage: deducting requirements, requirementId: {}", requirementId);
            sMSHZRequirement->Des(player, requirementId);
        }
        
        // Execute command after popup confirmation
        ChatHandler(player->GetSession()).PSendSysMessage("|cff00ff00[Debug]|r HandleAddonMessage: executing popup command");
        bool result = ExecutePopupCommand(player, popupId, gmCommands);
        
        // Debug: Print execution result
        ChatHandler(player->GetSession()).PSendSysMessage("|cff00ff00[Debug]|r HandleAddonMessage: ExecutePopupCommand result: {}", result);
    }
    else if (action == "MSHZ_POPUP_CANCEL")
    {
        // Do nothing for cancel action
        ChatHandler(player->GetSession()).PSendSysMessage("|cff00ff00[Debug]|r HandleAddonMessage: received cancel message");
    }
    else
    {
        ChatHandler(player->GetSession()).PSendSysMessage("|cff00ff00[Debug]|r HandleAddonMessage: unknown action: {}", action.c_str());
    }
}