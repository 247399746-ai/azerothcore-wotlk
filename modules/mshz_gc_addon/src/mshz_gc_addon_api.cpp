#include "mshz_gc_addon_api.h"
#include "mshz_gc_addon.h"

MSHZGCAddonAPI::MSHZGCAddonAPI() {}

MSHZGCAddonAPI::~MSHZGCAddonAPI() {}

MSHZGCAddonAPI* MSHZGCAddonAPI::instance()
{
    static MSHZGCAddonAPI instance;
    return &instance;
}

void MSHZGCAddonAPI::SendMessage(Player* player, std::string message)
{
    sMSHZGCAddon->SendPacketTo(player, "GC_S_MESSAGE", message);
}

void MSHZGCAddonAPI::SendErrorMessage(Player* player, std::string message)
{
    sMSHZGCAddon->SendPacketTo(player, "GC_S_ERROR", message);
}

void MSHZGCAddonAPI::SendSuccessMessage(Player* player, std::string message)
{
    sMSHZGCAddon->SendPacketTo(player, "GC_S_SUCCESS", message);
}

void MSHZGCAddonAPI::SendItemInfo(Player* player, uint32 itemId, uint32 count)
{
    std::ostringstream oss;
    oss << itemId << " " << count;
    sMSHZGCAddon->SendPacketTo(player, "GC_S_ITEM_INFO", oss.str());
}

void MSHZGCAddonAPI::SendSpellInfo(Player* player, uint32 spellId, uint32 level)
{
    std::ostringstream oss;
    oss << spellId << " " << level;
    sMSHZGCAddon->SendPacketTo(player, "GC_S_SPELL_INFO", oss.str());
}

void MSHZGCAddonAPI::SendQuestInfo(Player* player, uint32 questId, uint32 status)
{
    std::ostringstream oss;
    oss << questId << " " << status;
    sMSHZGCAddon->SendPacketTo(player, "GC_S_QUEST_INFO", oss.str());
}
