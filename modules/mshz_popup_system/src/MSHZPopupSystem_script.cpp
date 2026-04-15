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

#include "MSHZPopupSystem.h"
#include "CommandScript.h"
#include "Chat.h"
#include "mshz_requirement.h"
#include "Language.h"
#include "Player.h"
#include "PlayerScript.h"
#include "Unit.h"
#include "WorldPacket.h"
#include "Opcodes.h"
#include "ScriptedGossip.h"
#include "MSHZClassChange.h"

using namespace Acore::ChatCommands;

// GM 命令处理
class MSHZPopupSystemCommands : public CommandScript
{
public:
    MSHZPopupSystemCommands() : CommandScript("MSHZPopupSystemCommands") {}

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable commandTable = 
        {
            { "弹窗", HandlePopupCommand, SEC_GAMEMASTER, Console::No },
            { "弹窗确认", HandlePopupConfirmCommand, SEC_PLAYER, Console::No },
            { "弹窗取消", HandlePopupCancelCommand, SEC_PLAYER, Console::No },
        };

        return commandTable;
    }

    static bool HandlePopupCommand(ChatHandler* handler, char const* args)
    {
        if (!args || !*args)
        {
            handler->SendSysMessage("用法: .弹窗 <弹窗ID>");
            return false;
        }

        uint32 popupId = atoi(args);
        if (popupId == 0)
        {
            handler->SendSysMessage("无效的弹窗ID");
            return false;
        }

        Player* player = handler->GetSession()->GetPlayer();
        if (!player)
        {
            handler->SendSysMessage("只有玩家可以使用此命令");
            return false;
        }

        // 显示弹窗
        bool success = sPopupSystem->ShowPopup(player, popupId);
        if (success)
        {
            handler->PSendSysMessage("已显示弹窗 ID: {}", popupId);
        }
        else
        {
            handler->PSendSysMessage("无法显示弹窗 ID: {}", popupId);
        }

        return true;
    }

    static bool HandlePopupConfirmCommand(ChatHandler* handler, char const* args)
    {
        if (!args || !*args)
        {
            handler->SendSysMessage("用法: .弹窗确认 <弹窗ID> [需求模板ID]");
            return false;
        }

        char* token = strtok((char*)args, " ");
        if (!token)
        {
            handler->SendSysMessage("无效的弹窗ID");
            return false;
        }

        uint32 popupId = atoi(token);
        if (popupId == 0)
        {
            handler->SendSysMessage("无效的弹窗ID");
            return false;
        }

        // 解析需求模板ID
        uint32 requirementId = 0;
        token = strtok(nullptr, " ");
        if (token)
        {
            requirementId = atoi(token);
        }

        // 解析GM命令
        std::string gmCommands;
        token = strtok(nullptr, ""); // 读取剩余的所有内容作为GM命令
        if (token)
        {
            gmCommands = token;
        }

        Player* player = handler->GetSession()->GetPlayer();
        if (!player)
        {
            handler->SendSysMessage("只有玩家可以使用此命令");
            return false;
        }

        // 检查需求
        if (requirementId > 0)
        {
            if (!sMSHZRequirement->Check(player, requirementId))
            {
                // 需求不满足，退出
                handler->SendSysMessage("需求不满足，无法执行");
                return false;
            }
            
            // 扣除需求
            sMSHZRequirement->Des(player, requirementId);
        }

        // 执行弹窗确认后的命令
        bool success = sPopupSystem->ExecutePopupCommand(player, popupId, gmCommands);
        if (!success)
        {
            handler->SendSysMessage("无法执行弹窗");
        }

        return true;
    }

    static bool HandlePopupCancelCommand(ChatHandler* handler, char const* args)
    {
        if (!args || !*args)
        {
            handler->SendSysMessage("用法: .弹窗取消 <弹窗ID>");
            return false;
        }

        uint32 popupId = atoi(args);
        if (popupId == 0)
        {
            handler->SendSysMessage("无效的弹窗ID");
            return false;
        }

        Player* player = handler->GetSession()->GetPlayer();
        if (!player)
        {
            handler->SendSysMessage("只有玩家可以使用此命令");
            return false;
        }

        return true;
    }


};

// 世界脚本，在服务器启动时加载弹窗配置
class MSHZPopupSystemWorldScript : public WorldScript
{
public:
    MSHZPopupSystemWorldScript() : WorldScript("MSHZPopupSystemWorldScript") {}

    void OnStartup() override
    {
        sPopupSystem->LoadPopups();
    }
};



// 玩家脚本，监听玩家的聊天消息和Addon消息
class MSHZPopupSystemPlayerScript : public PlayerScript
{
public:
    MSHZPopupSystemPlayerScript() : PlayerScript("MSHZPopupSystemPlayerScript")
    {
    }

    // 监听聊天消息，包括Addon消息
    void OnPlayerBeforeSendChatMessage(Player* player, uint32& type, uint32& lang, std::string& msg) override
    {
            // Check if message contains MSHZ_POPUP_ anywhere
        if (msg.find("MSHZ_POPUP_") != std::string::npos)
        {
            // Handle popup message
            sPopupSystem->HandleAddonMessage(player, msg);
            
            // Clear message to prevent sending to other players
            msg.clear();
        }
        // 检查是否是职业选择消息
        else if (msg.find("MSHZ_CLASS_SELECT") != std::string::npos)
        {
            // Handle class select message
            sPopupSystem->HandleAddonMessage(player, msg);
            
            // Clear message to prevent sending to other players
            msg.clear();
        }
    }
    
    bool OnPlayerCanUseChat(Player* player, uint32 type, uint32 lang, std::string& msg) override
    {
        // Always return true to allow message sending to server
        return true;
    }



};

// 添加脚本
void Addmshz_popup_systemScripts()
{
    // 注册世界脚本
    new MSHZPopupSystemWorldScript();
    // 注册玩家脚本
    new MSHZPopupSystemPlayerScript();
    // 注册 GM 命令
    new MSHZPopupSystemCommands();
}
