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
    LOG_INFO("server.loading", "MSHZ GC Addon initialized - 调试版本 2");
    LOG_INFO("server.loading", "MSHZ GC Addon 编译时间: " __DATE__ " " __TIME__);
    LOG_INFO("server.loading", "MSHZ GC Addon 测试日志输出");
}

void MSHZGCAddon::SendPacketTo(const Player* player, std::string opcode, std::string msg)
{
    msg = opcode + "\t" + msg;
    LOG_INFO("module", "[MSHZ] SendPacketTo: opcode={}, msg={}", opcode, msg);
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
    LOG_INFO("module", "[MSHZ] SendPacketTo: packet sent");
}

bool MSHZGCAddon::OnRecv(Player* player, std::string msg)
{
    // 移除不可见字符
    stripLineInvisibleChars(msg);
    
    // 打印详细的调试信息
    LOG_INFO("module", "[MSHZ] OnRecv: received msg={}", msg);
    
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
    LOG_INFO("module", "[MSHZ] OnRecv: opcode={}", opcode);

    // 如果 opcode 是 "MSHZ"，则使用第二个部分作为真正的 opcode
    if (IsOpcode(opcode, "MSHZ"))
    {
        opcode = SplitStr(msg, 1);
        LOG_INFO("module", "[MSHZ] OnRecv: real opcode={}", opcode);
    }

    if (IsOpcode(opcode, "GC_C_RELOAD"))
    {
        LOG_INFO("module", "[MSHZ] OnRecv: GC_C_RELOAD");
        SendAllData(player);
        return true;
    }
    else if (IsOpcode(opcode, "GC_C_CHAR_DATA"))
    {
        LOG_INFO("module", "[MSHZ] OnRecv: GC_C_CHAR_DATA");
        SendCharData(player);
        return true;
    }
    else if (IsOpcode(opcode, "GC_C_ITEM_DATA"))
    {
        LOG_INFO("module", "[MSHZ] OnRecv: GC_C_ITEM_DATA");
        SendItemData(player);
        return true;
    }
    else if (IsOpcode(opcode, "GC_C_CONFIG_DATA"))
        {
            LOG_INFO("module", "[MSHZ] OnRecv: GC_C_CONFIG_DATA");
            SendConfigData(player);
            return true;
        }
        else if (IsOpcode(opcode, "GC_C_ITEM_ENCHANT"))
        {
            LOG_INFO("module", "[MSHZ] OnRecv: GC_C_ITEM_ENCHANT - 调试版本");
            std::string itemIdStr = SplitStr(msg, 2);
            LOG_INFO("module", "[MSHZ] OnRecv: itemIdStr={}", itemIdStr);
            if (!itemIdStr.empty())
            {
                uint32 itemId = atoi(itemIdStr.c_str());
                LOG_INFO("module", "[MSHZ] Received item enchant request for itemId={}", itemId);
                
                // 使用 itemId 获取物品模板
                ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
                if (itemTemplate)
                {
                    LOG_INFO("module", "[MSHZ] 找到物品模板，itemId={}, randomSuffix={}", itemId, itemTemplate->RandomSuffix);
                    std::ostringstream oss;
                    oss << itemId << " " << itemTemplate->RandomSuffix << " 0 0 0 0 0";
                    std::string data = oss.str();
                    LOG_INFO("module", "[MSHZ] 发送数据={}", data);
                    SendPacketTo(player, "GC_S_ITEM_ENCHANT", data);
                }
                else
                {
                    LOG_INFO("module", "[MSHZ] 未找到物品模板，itemId={}", itemId);
                    std::ostringstream oss;
                    oss << itemId << " 0 0 0 0 0 0";
                    std::string data = oss.str();
                    LOG_INFO("module", "[MSHZ] 发送数据={}", data);
                    SendPacketTo(player, "GC_S_ITEM_ENCHANT", data);
                }
            }
            else
            {
                LOG_INFO("module", "[MSHZ] OnRecv: GC_C_ITEM_ENCHANT with empty itemIdStr");
            }
            return true;
        }
    else
    {
        LOG_INFO("module", "[MSHZ] OnRecv: unknown opcode={}", opcode);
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

void MSHZGCAddon::SendItemEnchantData(Player* player, uint32 itemId)
{
    std::ostringstream oss;
    
    LOG_INFO("module", "[MSHZ] SendItemEnchantData: 开始处理，itemId={}", itemId);
    
    // 使用 itemId 获取物品模板
    ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
    if (itemTemplate)
    {
        LOG_INFO("module", "[MSHZ] 找到物品模板，itemId={}, randomSuffix={}", itemId, itemTemplate->RandomSuffix);
        oss << itemId << " " << itemTemplate->RandomSuffix << " 0 0 0 0 0";
    }
    else
    {
        LOG_INFO("module", "[MSHZ] 未找到物品模板，itemId={}", itemId);
        oss << itemId << " 0 0 0 0 0 0";
    }
    
    std::string data = oss.str();
    LOG_INFO("module", "[MSHZ] SendItemEnchantData: 发送数据={}", data);
    SendPacketTo(player, "GC_S_ITEM_ENCHANT", data);
}

void MSHZGCAddon::SendItemEnchantData(Player* player, uint32 itemId, uint32 randomSuffix)
{
    std::ostringstream oss;
    oss << itemId << " " << randomSuffix << " 0 0 0 0 0";
    std::string data = oss.str();
    LOG_INFO("module", "[MSHZ] 主动发送物品附魔数据: itemId={}, randomSuffix={}", itemId, randomSuffix);
    SendPacketTo(player, "GC_S_ITEM_ENCHANT", data);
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
