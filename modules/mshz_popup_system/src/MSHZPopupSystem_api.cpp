#include "MSHZPopupSystem_api.h"
#include "MSHZPopupSystem.h"

namespace MSHZ
{
    namespace PopupAPI
    {
        // 显示弹窗
        bool ShowPopup(Player* player, uint32 popupId)
        {
            return sPopupSystem->ShowPopup(player, popupId);
        }
        
        // 显示弹窗并传递GM命令
        bool ShowPopup(Player* player, uint32 popupId, std::string const& gmCommands)
        {
            return sPopupSystem->ShowPopup(player, popupId, gmCommands);
        }
        
        // 执行弹窗命令
        bool ExecutePopupCommand(Player* player, uint32 popupId)
        {
            return sPopupSystem->ExecutePopupCommand(player, popupId);
        }
        
        // 处理客户端消息
        void HandleAddonMessage(Player* player, std::string const& message)
        {
            sPopupSystem->HandleAddonMessage(player, message);
        }
    }
}