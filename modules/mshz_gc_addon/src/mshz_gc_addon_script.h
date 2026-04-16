#pragma once

#include "Player.h"
#include "ScriptMgr.h"
#include "AuctionHouseScript.h"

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
    
    // 玩家获得新物品时
    void OnPlayerStoreNewItem(Player* player, Item* item, uint32 count) override;
    
    // 玩家创建物品时
    void OnPlayerCreateItem(Player* player, Item* item, uint32 count) override;
    
    // 玩家获得任务奖励物品时
    void OnPlayerQuestRewardItem(Player* player, Item* item, uint32 count) override;

};

class MSHZGCAddonAuctionHouseScript : public AuctionHouseScript
{
private:
    MSHZGCAddonAuctionHouseScript();

public:
    MSHZGCAddonAuctionHouseScript(const char* name);

    // 当物品被添加到拍卖行时
    void OnAuctionAdd(AuctionHouseObject* ah, AuctionEntry* entry) override;

};


