#include "mshz_gc_addon_script.h"
#include "mshz_gc_addon.h"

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
    if (lang == LANG_ADDON)
    {
        sMSHZGCAddon->OnRecv(player, msg);
    }
}

// 添加脚本
void Addmshz_gc_addonScripts()
{
    new MSHZGCAddonPlayerScript("MSHZGCAddonPlayerScript");
}
