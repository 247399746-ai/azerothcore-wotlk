#include "mshz_gc_addon.h"
#include "Log.h"
#include "mshz_custom_functions_script.h"
#include "mshz_requirement.h"
#include "Chat.h"
#include "mshz_random_enchant.h"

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
    
    // 处理GMS_LOAD_ITEMGUID消息
    if (msg.find("GMS_LOAD_ITEMGUID") == 0)
    {
        // 解析消息，格式: GMS_LOAD_ITEMGUID itemGuid
        size_t pos = msg.find(' ');
        if (pos == std::string::npos)
        {
            return false;
        }
        
        std::string itemGuidStr = msg.substr(pos + 1);
        uint32 itemGuid = atoi(itemGuidStr.c_str());
        
        // 查找物品
        Item* item = nullptr;
        // 先在玩家背包中查找
        for (uint8 bag = INVENTORY_SLOT_BAG_START; bag < INVENTORY_SLOT_BAG_END; ++bag)
        {
            if (Bag* pBag = player->GetBagByPos(bag))
            {
                for (uint8 slot = 0; slot < pBag->GetBagSize(); ++slot)
                {
                    if (Item* pItem = player->GetItemByPos(bag, slot))
                    {
                        if (pItem->GetGUID().GetCounter() == itemGuid)
                        {
                            item = pItem;
                            break;
                        }
                    }
                }
                if (item)
                    break;
            }
        }
        
        // 在装备栏中查找
        if (!item)
        {
            for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
            {
                if (Item* pItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                {
                    if (pItem->GetGUID().GetCounter() == itemGuid)
                    {
                        item = pItem;
                        break;
                    }
                }
            }
        }
        
        // 如果找到物品，发送物品的随机附魔信息
        if (item)
        {
            // 获取物品的附魔信息
            std::string enchantInfo = "";
            // 只获取PROP_ENCHANTMENT_SLOT_0到PROP_ENCHANTMENT_SLOT_4的附魔槽，这些是随机附魔槽
            for (uint8 i = PROP_ENCHANTMENT_SLOT_0; i <= PROP_ENCHANTMENT_SLOT_4; ++i)
            {
                uint32 enchantId = item->GetEnchantmentId(EnchantmentSlot(i));
                if (enchantId > 0)
                {
                    // 获取附魔的名称
                    std::string enchantName = std::to_string(enchantId);
                    
                    // 首先尝试从mshz_random_enchant模块中获取附魔名称
                    for (auto& config : sMSHZRandomEnchant->_enchantConfigs)
                    {
                        if (config.enchantId == enchantId)
                        {
                            enchantName = config.enchantName;
                            break;
                        }
                    }
                    
                    // 如果从随机附魔配置中没有找到，尝试从SpellItemEnchantmentStore中获取
                    if (enchantName == std::to_string(enchantId))
                    {
                        if (SpellItemEnchantmentEntry const* enchant = sSpellItemEnchantmentStore.LookupEntry(enchantId))
                        {
                            // 尝试使用不同的description索引来获取附魔名称
                            for (int i = 0; i < 16; ++i)
                            {
                                if (enchant->description[i])
                                {
                                    enchantName = enchant->description[i];
                                    break;
                                }
                            }
                        }
                    }
                    
                    if (!enchantInfo.empty())
                        enchantInfo += ";";
                    enchantInfo += std::to_string(enchantId) + "|" + enchantName;
                }
            }
            
            // 发送物品的随机附魔信息
            std::ostringstream oss;
            oss << item->GetGUID().GetCounter() << "\t" << enchantInfo;
            SendPacketTo(player, "GC_S_ITEMGUID", oss.str());
        }
        else
        {
        }
        
        return true;
    }
    
    // 处理GMS_LOAD_ITEMSPELL消息
    if (msg.find("GMS_LOAD_ITEMSPELL") == 0)
    {
        // 解析消息，格式: GMS_LOAD_ITEMSPELL itemGuid
        size_t pos = msg.find(' ');
        if (pos == std::string::npos)
        {
            return false;
        }
        
        std::string itemGuidStr = msg.substr(pos + 1);
        uint32 itemGuid = atoi(itemGuidStr.c_str());
        
        // 查找物品
        Item* item = nullptr;
        // 先在玩家背包中查找
        for (uint8 bag = INVENTORY_SLOT_BAG_START; bag < INVENTORY_SLOT_BAG_END; ++bag)
        {
            if (Bag* pBag = player->GetBagByPos(bag))
            {
                for (uint8 slot = 0; slot < pBag->GetBagSize(); ++slot)
                {
                    if (Item* pItem = player->GetItemByPos(bag, slot))
                    {
                        if (pItem->GetGUID().GetCounter() == itemGuid)
                        {
                            item = pItem;
                            break;
                        }
                    }
                }
                if (item)
                    break;
            }
        }
        
        // 在装备栏中查找
        if (!item)
        {
            for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
            {
                if (Item* pItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                {
                    if (pItem->GetGUID().GetCounter() == itemGuid)
                    {
                        item = pItem;
                        break;
                    }
                }
            }
        }
        
        // 如果找到物品，发送物品的法术信息
        if (item)
        {
            // 发送物品的法术信息
            std::ostringstream oss;
            oss << item->GetGUID().GetCounter() << " # ";
            // 这里可以添加物品的法术信息
            SendPacketTo(player, "GC_S_ITEMSPELL", oss.str());
        }
        
        return true;
    }
    
    // 处理GMS_LOAD_ITEM_FG_RUNES消息
    if (msg.find("GMS_LOAD_ITEM_FG_RUNES") == 0)
    {
        // 解析消息，格式: GMS_LOAD_ITEM_FG_RUNES itemGuid
        size_t pos = msg.find(' ');
        if (pos == std::string::npos)
        {
            return false;
        }
        
        std::string itemGuidStr = msg.substr(pos + 1);
        uint32 itemGuid = atoi(itemGuidStr.c_str());
        
        // 查找物品
        Item* item = nullptr;
        // 先在玩家背包中查找
        for (uint8 bag = INVENTORY_SLOT_BAG_START; bag < INVENTORY_SLOT_BAG_END; ++bag)
        {
            if (Bag* pBag = player->GetBagByPos(bag))
            {
                for (uint8 slot = 0; slot < pBag->GetBagSize(); ++slot)
                {
                    if (Item* pItem = player->GetItemByPos(bag, slot))
                    {
                        if (pItem->GetGUID().GetCounter() == itemGuid)
                        {
                            item = pItem;
                            break;
                        }
                    }
                }
                if (item)
                    break;
            }
        }
        
        // 在装备栏中查找
        if (!item)
        {
            for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
            {
                if (Item* pItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                {
                    if (pItem->GetGUID().GetCounter() == itemGuid)
                    {
                        item = pItem;
                        break;
                    }
                }
            }
        }
        
        // 如果找到物品，发送物品的符文信息
        if (item)
        {
            // 发送物品的符文信息
            std::ostringstream oss;
            oss << item->GetGUID().GetCounter() << " # ";
            // 这里可以添加物品的符文信息
            SendPacketTo(player, "GC_S_ITEM_FG_RUNES", oss.str());
        }
        
        return true;
    }
    
    // 处理GMS_LOAD_ITEM_FG_ITEM消息
    if (msg.find("GMS_LOAD_ITEM_FG_ITEM") == 0)
    {
        // 解析消息，格式: GMS_LOAD_ITEM_FG_ITEM itemEntry
        size_t pos = msg.find(' ');
        if (pos == std::string::npos)
        {
            return false;
        }
        
        std::string itemEntryStr = msg.substr(pos + 1);
        uint32 itemEntry = atoi(itemEntryStr.c_str());
        
        // 发送物品的符文类型信息
        std::ostringstream oss;
        oss << itemEntry << " # ";
        // 这里可以添加物品的符文类型信息
        SendPacketTo(player, "GC_S_ITEM_FG_ITEM", oss.str());
        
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
    else if (IsOpcode(opcode, "GC_C_ItemRunes"))
    {
        // 解析消息，格式: GC_C_ItemRunes itemGuid
        std::string itemGuidStr = SplitStr(msg, 1);
        uint32 itemGuid = atoi(itemGuidStr.c_str());
        
        // 查找物品
        Item* item = nullptr;
        // 先在玩家背包中查找
        for (uint8 bag = INVENTORY_SLOT_BAG_START; bag < INVENTORY_SLOT_BAG_END; ++bag)
        {
            if (Bag* pBag = player->GetBagByPos(bag))
            {
                for (uint8 slot = 0; slot < pBag->GetBagSize(); ++slot)
                {
                    if (Item* pItem = player->GetItemByPos(bag, slot))
                    {
                        if (pItem->GetGUID().GetCounter() == itemGuid)
                        {
                            item = pItem;
                            break;
                        }
                    }
                }
                if (item)
                    break;
            }
        }
        
        // 在装备栏中查找
        if (!item)
        {
            for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
            {
                if (Item* pItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                {
                    if (pItem->GetGUID().GetCounter() == itemGuid)
                    {
                        item = pItem;
                        break;
                    }
                }
            }
        }
        
        // 如果找到物品，发送物品的符文信息
        if (item)
        {
            // 发送物品的符文信息
            std::ostringstream oss;
            oss << item->GetGUID().GetCounter() << " # # " << 0 << " " << 0;
            // 这里可以添加物品的符文信息
            SendPacketTo(player, "GC_S_ItemRunes", oss.str());
        }
        
        return true;
    }
    else if (IsOpcode(opcode, "GC_C_ITEMENTRY"))
    {
        // 解析消息，格式: GC_C_ITEMENTRY itemEntry
        std::string itemEntryStr = SplitStr(msg, 1);
        uint32 itemEntry = atoi(itemEntryStr.c_str());
        
        // 发送物品的基础信息
        std::ostringstream oss;
        oss << itemEntry << " 0 0 0";
        // 这里可以添加物品的基础信息
        SendPacketTo(player, "GC_S_ITEMENTRY", oss.str());
        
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
