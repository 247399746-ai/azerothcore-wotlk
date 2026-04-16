#include "mshz_gc_addon_script.h"
#include "mshz_gc_addon.h"
#include "AuctionHouseMgr.h"

MSHZGCAddonPlayerScript::MSHZGCAddonPlayerScript() : PlayerScript("MSHZGCAddonPlayerScript") {}

MSHZGCAddonPlayerScript::MSHZGCAddonPlayerScript(const char* name) : PlayerScript(name) {}

void MSHZGCAddonPlayerScript::OnPlayerLogin(Player* player)
{
    // 玩家登录时发送初始数据
    sMSHZGCAddon->SendAllData(player);
}

void MSHZGCAddonPlayerScript::OnPlayerUpdateZone(Player* player, uint32 newZone, uint32 newArea)
{
    // 玩家区域更新时发送区域数据
    std::ostringstream oss;
    oss << newZone << " " << newArea;
    sMSHZGCAddon->SendPacketTo(player, "GC_S_ZONE", oss.str());
}

void MSHZGCAddonPlayerScript::OnPlayerBeforeSendChatMessage(Player* player, uint32& type, uint32& lang, std::string& msg)
{
    // 处理玩家发送的消息
    // 只处理包含 MSHZ 前缀的消息
    if (msg.find("MSHZ") != std::string::npos)
    {
        LOG_INFO("module", "[MSHZ] OnPlayerBeforeSendChatMessage: type={}, lang={}, msg={} - 调试版本", type, lang, msg);
        sMSHZGCAddon->OnRecv(player, msg);
        // 清空消息，防止发送到其他玩家
        msg.clear();
    }
}

void MSHZGCAddonPlayerScript::OnPlayerStoreNewItem(Player* player, Item* item, uint32 count)
{
    if (item)
    {
        uint64 itemGuid = item->GetGUID().GetRawValue();
        ItemTemplate const* itemTemplate = item->GetTemplate();
        if (itemTemplate)
        {
            LOG_INFO("module", "[MSHZ] OnPlayerStoreNewItem: itemGuid={}, itemId={}, randomSuffix={}, count={}", itemGuid, itemTemplate->ItemId, itemTemplate->RandomSuffix, count);
            sMSHZGCAddon->SendItemEnchantData(player, itemTemplate->ItemId, itemTemplate->RandomSuffix);
        }
    }
}

void MSHZGCAddonPlayerScript::OnPlayerCreateItem(Player* player, Item* item, uint32 count)
{
    if (item)
    {
        uint64 itemGuid = item->GetGUID().GetRawValue();
        ItemTemplate const* itemTemplate = item->GetTemplate();
        if (itemTemplate)
        {
            LOG_INFO("module", "[MSHZ] OnPlayerCreateItem: itemGuid={}, itemId={}, randomSuffix={}, count={}", itemGuid, itemTemplate->ItemId, itemTemplate->RandomSuffix, count);
            sMSHZGCAddon->SendItemEnchantData(player, itemTemplate->ItemId, itemTemplate->RandomSuffix);
        }
    }
}

void MSHZGCAddonPlayerScript::OnPlayerQuestRewardItem(Player* player, Item* item, uint32 count)
{
    if (item)
    {
        uint64 itemGuid = item->GetGUID().GetRawValue();
        ItemTemplate const* itemTemplate = item->GetTemplate();
        if (itemTemplate)
        {
            LOG_INFO("module", "[MSHZ] OnPlayerQuestRewardItem: itemGuid={}, itemId={}, randomSuffix={}, count={}", itemGuid, itemTemplate->ItemId, itemTemplate->RandomSuffix, count);
            sMSHZGCAddon->SendItemEnchantData(player, itemTemplate->ItemId, itemTemplate->RandomSuffix);
        }
    }
}

MSHZGCAddonAuctionHouseScript::MSHZGCAddonAuctionHouseScript() : AuctionHouseScript("MSHZGCAddonAuctionHouseScript") {}

MSHZGCAddonAuctionHouseScript::MSHZGCAddonAuctionHouseScript(const char* name) : AuctionHouseScript(name) {}

void MSHZGCAddonAuctionHouseScript::OnAuctionAdd(AuctionHouseObject* ah, AuctionEntry* entry)
{
    if (entry)
    {
        uint32 itemId = entry->item_template;
        LOG_INFO("module", "[MSHZ] OnAuctionAdd: itemId={}", itemId);
        // 这里可以添加发送物品附魔数据的逻辑
    }
}

// 添加脚本
void Addmshz_gc_addonScripts()
{
    new MSHZGCAddonPlayerScript("MSHZGCAddonPlayerScript");
    new MSHZGCAddonAuctionHouseScript("MSHZGCAddonAuctionHouseScript");
}
