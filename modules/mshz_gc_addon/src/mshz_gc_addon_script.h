#pragma once

#include "Player.h"
#include "ScriptMgr.h"

class MSHZGCAddonPlayerScript : public PlayerScript
{
private:
    MSHZGCAddonPlayerScript();

public:
    MSHZGCAddonPlayerScript(const char* name);

    // 玩家登录时
    void OnPlayerLogin(Player* player) override;
    
    // 玩家区域更新时
    void OnPlayerUpdateZone(Player* player, uint32 newZone, uint32 newArea) override;
    
    // 玩家发送聊天消息前
    void OnPlayerBeforeSendChatMessage(Player* player, uint32& type, uint32& lang, std::string& msg) override;
};
