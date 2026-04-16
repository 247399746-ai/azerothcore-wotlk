#pragma once

#include "Common.h"
#include "Player.h"
#include "Chat.h"
#include "World.h"

class MSHZGCAddon
{
private:
    MSHZGCAddon();
    ~MSHZGCAddon();

public:
    static MSHZGCAddon* instance();

    // 初始化模块
    void Initialize();
    
    // 发送数据包到客户端
    void SendPacketTo(const Player* player, std::string opcode, std::string msg);
    
    // 处理客户端请求
    bool OnRecv(Player* player, std::string msg);
    
    // 发送所有数据
    void SendAllData(Player* player);
    
    // 发送角色数据
    void SendCharData(Player* player);
    
    // 发送物品数据
    void SendItemData(Player* player);
    
    // 发送配置数据
    void SendConfigData(Player* player);
    
    // 发送物品附魔数据
    void SendItemEnchantData(Player* player, uint32 itemId);
    
    // 主动发送物品附魔数据
    void SendItemEnchantData(Player* player, uint32 itemId, uint32 randomSuffix);
    
    // 分割字符串
    std::string SplitStr(std::string msg, uint32 index);
    
    // 检查操作码
    bool IsOpcode(std::string opcode, std::string targetOpcode);
};

#define sMSHZGCAddon MSHZGCAddon::instance()
