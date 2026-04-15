#ifndef MSHZ_POPUP_SYSTEM_API_H
#define MSHZ_POPUP_SYSTEM_API_H

#include "Player.h"

namespace MSHZ
{
    namespace PopupAPI
    {
        // 显示弹窗
        bool ShowPopup(Player* player, uint32 popupId);
        
        // 显示弹窗并传递GM命令
        bool ShowPopup(Player* player, uint32 popupId, std::string const& gmCommands);
        
        // 执行弹窗命令
        bool ExecutePopupCommand(Player* player, uint32 popupId);
        
        // 处理客户端消息
        void HandleAddonMessage(Player* player, std::string const& message);
    }
}

#endif // MSHZ_POPUP_SYSTEM_API_H