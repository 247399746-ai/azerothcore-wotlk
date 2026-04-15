#include "ScriptMgr.h"
#include "Chat.h"
#include "Player.h"
#include "MSHZClassChange.h"
#include "ScriptedGossip.h"

class MSHZClassChangeCommands : public CommandScript
{
public:
    MSHZClassChangeCommands() : CommandScript("MSHZClassChangeCommands") {}

    std::vector<Acore::ChatCommands::ChatCommandBuilder> GetCommands() const override
    {
        static std::vector<Acore::ChatCommands::ChatCommandBuilder> commandTable =
        {
            { "转职", HandleChangeClassCommand, SEC_PLAYER, Acore::ChatCommands::Console::No },
        };

        return commandTable;
    }

    static bool HandleChangeClassCommand(ChatHandler* handler, char const* args)
    {
        if (!args || !*args)
        {
            handler->SendSysMessage("用法: .转职 <职业ID>");
            return true;
        }

        uint8 newClass = atoi(args);
        if (newClass == 0 || newClass >= MAX_CLASSES)
        {
            handler->SendSysMessage("无效的职业ID");
            return false;
        }

        Player* player = handler->GetSession()->GetPlayer();
        if (!player)
        {
            handler->SendSysMessage("只有玩家可以使用此命令");
            return false;
        }

        if (!MSHZ::ClassChange::CanPlayerChangeToClass(player, newClass))
        {
            handler->PSendSysMessage("无法转职为{}，种族限制或当前状态不允许", MSHZ::ClassChange::GetClassName(newClass));
            return false;
        }

        // 转职前提示信息
        handler->SendSysMessage("警告：转职后技能栏会被重置，部分技能会被自动映射到新职业的相似技能");
        handler->SendSysMessage("专业技能和通用技能将被保留");
        handler->SendSysMessage("请确认是否继续转职...");

        if (MSHZ::ClassChange::ChangePlayerClass(player, newClass))
        {
            handler->PSendSysMessage("恭喜你转职为{}完成，请重新登录角色完成转职！", MSHZ::ClassChange::GetClassName(newClass));
            player->GetSession()->SendAreaTriggerMessage("恭喜你转职为{}完成，请重新登录角色完成转职！", MSHZ::ClassChange::GetClassName(newClass));
            return true;
        }
        else
        {
            handler->SendSysMessage("转职失败");
            return false;
        }
    }
};

void AddSC_MSHZClassChange()
{
    new MSHZClassChangeCommands();
}

// 模块加载器需要的函数
void Addmshz_class_changeScripts()
{
    AddSC_MSHZClassChange();
}
