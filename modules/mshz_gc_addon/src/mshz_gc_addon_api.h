#pragma once

#include "Common.h"
#include "Player.h"

class MSHZGCAddonAPI
{
private:
    MSHZGCAddonAPI();
    ~MSHZGCAddonAPI();

public:
    static MSHZGCAddonAPI* instance();

    // 发送消息到客户端
    void SendMessage(Player* player, std::string message);
    
    // 发送错误消息到客户端
    void SendErrorMessage(Player* player, std::string message);
    
    // 发送成功消息到客户端
    void SendSuccessMessage(Player* player, std::string message);
    
    // 发送物品数据到客户端
    void SendItemInfo(Player* player, uint32 itemId, uint32 count);
    
    // 发送技能数据到客户端
    void SendSpellInfo(Player* player, uint32 spellId, uint32 level);
    
    // 发送任务数据到客户端
    void SendQuestInfo(Player* player, uint32 questId, uint32 status);
};

#define sMSHZGCAddonAPI MSHZGCAddonAPI::instance()
