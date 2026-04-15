#include "mshz_gc_addon.h"
#include "Log.h"
#include "mshz_custom_functions_script.h"
#include "mshz_requirement.h"
#include "Chat.h"

MSHZGCAddon::MSHZGCAddon() {}

MSHZGCAddon::~MSHZGCAddon() {}

MSHZGCAddon* MSHZGCAddon::instance()
{
    static MSHZGCAddon instance;
    return &instance;
}

void MSHZGCAddon::Initialize()
{
    // 初始化模块
    LOG_INFO("server.loading", "MSHZ GC Addon initialized");
}

void MSHZGCAddon::SendPacketTo(const Player* player, std::string opcode, std::string msg)
{
    msg = opcode + "\t" + msg;
    WorldPacket data(SMSG_MESSAGECHAT, 100);
    data << uint8(CHAT_MSG_WHISPER);
    data << int32(LANG_ADDON);
    data << player->GetGUID().GetRawValue();
    data << uint32(0);
    data << player->GetGUID().GetRawValue();
    data << uint32(msg.length() + 1);
    data << msg;
    data << uint8(0);
    player->GetSession()->SendPacket(&data);
}

bool MSHZGCAddon::OnRecv(Player* player, std::string msg)
{
    // 移除不可见字符
    stripLineInvisibleChars(msg);
    
    // 处理弹窗确认消息
    if (msg.find("MSHZ_POPUP_CONFIRM") == 0)
    {
        // 解析弹窗确认消息
        // 格式: MSHZ_POPUP_CONFIRM|popupId|gmCommands|requirementId
        size_t pos1 = msg.find('|', 17); // 17是"MSHZ_POPUP_CONFIRM"的长度
        if (pos1 == std::string::npos) 
        {
            return false;
        }
        
        size_t pos2 = msg.find('|', pos1 + 1);
        if (pos2 == std::string::npos) 
        {
            return false;
        }
        
        size_t pos3 = msg.find('|', pos2 + 1);
        
        std::string popupIdStr = msg.substr(17, pos1 - 17);
        std::string gmCommands, requirementIdStr;
        
        if (pos3 == std::string::npos)
        {
            // 消息格式: MSHZ_POPUP_CONFIRM|popupId|gmCommands
            gmCommands = msg.substr(pos1 + 1);
            requirementIdStr = "0";
        }
        else
        {
            // 消息格式: MSHZ_POPUP_CONFIRM|popupId|gmCommands|requirementId
            gmCommands = msg.substr(pos1 + 1, pos3 - pos1 - 1);
            requirementIdStr = msg.substr(pos3 + 1);
        }
        
        uint32 popupId = atoi(popupIdStr.c_str());
        uint32 requirementId = atoi(requirementIdStr.c_str());
        
        // 检查需求
        if (requirementId > 0)
        {
            if (!sMSHZRequirement->Check(player, requirementId))
            {
                ChatHandler(player->GetSession()).PSendSysMessage("需求不足，无法执行功能");
                return true;
            }
            
            // 扣除需求
            sMSHZRequirement->Des(player, requirementId);
        }
        
        // 执行GM命令
        if (!gmCommands.empty())
        {
            ChatHandler(player->GetSession()).ParseCommands(gmCommands.c_str());
        }
        
        return true;
    }
    
    // 处理其他操作码
    std::string opcode = SplitStr(msg, 0);

    if (IsOpcode(opcode, "GC_C_RELOAD"))
    {
        SendAllData(player);
        return true;
    }
    else if (IsOpcode(opcode, "GC_C_CHAR_DATA"))
    {
        SendCharData(player);
        return true;
    }
    else if (IsOpcode(opcode, "GC_C_ITEM_DATA"))
    {
        SendItemData(player);
        return true;
    }
    else if (IsOpcode(opcode, "GC_C_CONFIG_DATA"))
    {
        SendConfigData(player);
        return true;
    }

    return false;
}

void MSHZGCAddon::SendAllData(Player* player)
{
    SendCharData(player);
    SendItemData(player);
    SendConfigData(player);
}

void MSHZGCAddon::SendCharData(Player* player)
{
    std::ostringstream oss;
    oss << player->GetLevel() << " "
        << player->GetMoney() << " "
        << player->getRace() << " "
        << player->getClass() << " "
        << player->GetMapId() << " "
        << player->GetZoneId() << " "
        << player->GetAreaId();
    
    SendPacketTo(player, "GC_S_CHAR", oss.str());
}

void MSHZGCAddon::SendItemData(Player* player)
{
    std::ostringstream oss;
    
    // 发送装备栏物品
    for (uint8 i = EQUIPMENT_SLOT_START; i < EQUIPMENT_SLOT_END; ++i)
    {
        if (Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, i))
        {
            oss << item->GetEntry() << "-" << item->GetCount() << " ";
        }
        else
        {
            oss << "0-0 ";
        }
    }
    
    SendPacketTo(player, "GC_S_ITEM", oss.str());
}

void MSHZGCAddon::SendConfigData(Player* player)
{
    std::ostringstream oss;
    oss << "1.0.0" << " "  // 版本号
        << "true" << " "   // 功能开关
        << "100" << " ";  // 最大物品数量
    
    SendPacketTo(player, "GC_S_CONFIG", oss.str());
}

std::string MSHZGCAddon::SplitStr(std::string msg, uint32 index)
{
    std::string::size_type idx = msg.find(" ");

    if (idx != std::string::npos)
    {
        std::vector<std::string> vec;
        std::stringstream ss(msg);
        std::string token;
        
        while (ss >> token)
            vec.push_back(token);

        if (index < vec.size())
            return vec[index];
        else
            return msg;
    }
    else
        return msg;
}

bool MSHZGCAddon::IsOpcode(std::string opcode, std::string _opcode)
{
    return opcode == _opcode;
}
