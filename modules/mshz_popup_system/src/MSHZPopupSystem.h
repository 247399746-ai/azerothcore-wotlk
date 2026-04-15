#ifndef MSHZ_POPUP_SYSTEM_H
#define MSHZ_POPUP_SYSTEM_H

#include "ScriptMgr.h"
#include "Player.h"
#include "Chat.h"
#include "DatabaseEnv.h"
#include <string>
#include <unordered_map>

namespace MSHZ
{
    // 弹窗配置结构
    struct PopupConfig
    {
        uint32 popupId;
        std::string icon;
        std::string description;
        std::string gmCommands;
        std::string background;
        std::string confirmButton;
        std::string cancelButton;
        std::string confirmButtonPressed;
        std::string cancelButtonPressed;
    };

    // MSHZ弹窗系统管理器
    class PopupSystem
    {
    public:
        static PopupSystem* instance();
        
        void Initialize();
        void LoadPopups();
        PopupConfig* GetPopup(uint32 popupId);
        bool ShowPopup(Player* player, uint32 popupId);
        bool ShowPopup(Player* player, uint32 popupId, std::string const& gmCommands);
        bool ShowPopup(Player* player, uint32 popupId, std::string const& gmCommands, uint32 requirementId);
        bool ExecutePopupCommand(Player* player, uint32 popupId, std::string const& gmCommands = "");
        void HandleAddonMessage(Player* player, std::string const& message);
        
    private:
        PopupSystem();
        ~PopupSystem();
        
        std::unordered_map<uint32, PopupConfig> _popups;
    };

    #define sPopupSystem MSHZ::PopupSystem::instance()
}

#endif // MSHZ_POPUP_SYSTEM_H