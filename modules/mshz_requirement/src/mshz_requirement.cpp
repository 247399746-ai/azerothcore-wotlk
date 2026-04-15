/*
 * Copyright (C) 2026 AzerothCore <https://github.com/azerothcore/azerothcore-wotlk>
 * 
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 * 
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
 * for more details.
 * 
 * You should have received a copy of the GNU Affero General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#pragma execution_character_set("utf-8")
#include "mshz_requirement.h"
#include "Database/DatabaseEnv.h"
#include "Database/QueryResult.h"
#include "Database/Field.h"
#include "Log.h"
#include "Chat.h"
#include "SpellMgr.h"
#include "ObjectMgr.h"
#include "AchievementMgr.h"
#include "DBCStores.h"
#include "Tokenize.h"
#include <fmt/format.h>

MSHZRequirement* MSHZRequirement::instance()
{
    static MSHZRequirement instance;
    return &instance;
}

MSHZRequirement::MSHZRequirement() 
{
    Load();
}

MSHZRequirement::~MSHZRequirement() 
{
}

void MSHZRequirement::Load()
{
    ReqMap.clear();
    
    try
    {
        QueryResult result = WorldDatabase.Query(
            "SELECT `需求模板ID`, `会员等级`, `军衔等级`, `成就点数`, `金币数量`, `积分数量`, `荣誉点数`, `竞技点数`, "
            "`物品ID1`, `物品数量1`, `物品ID2`, `物品数量2`, `物品ID3`, `物品数量3`, `物品ID4`, `物品数量4`, `物品ID5`, `物品数量5`, `物品ID6`, `物品数量6`, `物品ID7`, `物品数量7`, `物品ID8`, `物品数量8`, `物品ID9`, `物品数量9`, `物品ID10`, `物品数量10`, "
            "`经验数量`, `是否在副本`, `等级`, `自定义等级`, `自定义阵营ID`, `GM命令组`, `灵力值`, `转生等级`, `地图组`, `技能或光环组`, `任务组`, `成就组` "
            "FROM `_mshz_模板_需求`"
        );

        if (!result)
        {
            return;
        }

        uint32 count = 0;
        do
        {
            Field* fields = result->Fetch();
            uint32 reqId = fields[0].Get<uint32>();
            ReqTemplate ReqTemp;
            ReqTemp.meetVipLevel = fields[1].Get<int32>();
            ReqTemp.meetHRRank = fields[2].Get<int32>();
            ReqTemp.meetAchievementPoints = fields[3].Get<uint32>();
            ReqTemp.desGoldCount = fields[4].Get<uint32>() * GOLD;
            ReqTemp.desTokenCount = fields[5].Get<uint32>();
            ReqTemp.desHRPoints = fields[6].Get<uint32>();
            ReqTemp.desArenaPoints = fields[7].Get<uint32>();

            for (size_t i = 0; i < REQ_ITEM_MAX; i++)
            {
                ReqTemp.desItem[i] = fields[8 + 2 * i].Get<uint32>();
                ReqTemp.desItemCount[i] = fields[9 + 2 * i].Get<uint32>();
            }

            ReqTemp.desXp = fields[28].Get<uint32>();
            ReqTemp.inInstance = fields[29].Get<bool>();
            ReqTemp.meetLevel = fields[30].Get<int32>();
            ReqTemp.meetRankLevel = fields[31].Get<int32>();
            ReqTemp.meetFaction = fields[32].Get<int32>();

            std::string commandDataStr = fields[33].Get<std::string>();
            std::vector<std::string_view> commandData = Acore::Tokenize(commandDataStr, '#', false);
            for (std::string_view cmdData : commandData)
            {
                std::vector<std::string_view> commands = Acore::Tokenize(cmdData, '$', false);
                ReqCommandTemplate temp;
                if (commands.size() > 0)
                    temp.command = std::string(commands[0]);
                if (commands.size() > 1)
                    temp.icon = std::string(commands[1]);
                if (commands.size() > 2)
                    temp.des = std::string(commands[2]);
                ReqTemp.CommandDataVec.push_back(temp);
            }

            ReqTemp.desSpiritPower = fields[34].Get<uint32>();
            ReqTemp.reincarnation = fields[35].Get<int32>();

            std::string mapDataStr = fields[36].Get<std::string>();
            std::vector<std::string_view> mapData = Acore::Tokenize(mapDataStr, '#', false);
            for (std::string_view mapDataItem : mapData)
            {
                std::vector<std::string_view> mapParts = Acore::Tokenize(mapDataItem, ',', false);
                if (mapParts.empty())
                    continue;

                ReqMapData t;
                t.map = std::stoi(std::string(mapParts[0]));
                if (mapParts.size() > 1)
                    t.zone = std::stoi(std::string(mapParts[1]));
                if (mapParts.size() > 2)
                    t.area = std::stoi(std::string(mapParts[2]));
                ReqTemp.MapDataVec.push_back(t);
            }

            std::string spellDataStr = fields[37].Get<std::string>();
            std::vector<std::string_view> spellData = Acore::Tokenize(spellDataStr, '#', false);
            for (std::string_view spellDataItem : spellData)
            {
                int32 spellId = std::stoi(std::string(spellDataItem));
                if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(std::abs(spellId)))
                    ReqTemp.SpellDataVec.push_back(spellId);
            }

            std::string questDataStr = fields[38].Get<std::string>();
            std::vector<std::string_view> questData = Acore::Tokenize(questDataStr, '#', false);
            for (std::string_view questDataItem : questData)
            {
                int32 questId = std::stoi(std::string(questDataItem));
                if (Quest const* questProto = sObjectMgr->GetQuestTemplate(std::abs(questId)))
                    ReqTemp.QuestDataVec.push_back(questId);
            }

            std::string achieveDataStr = fields[39].Get<std::string>();
            std::vector<std::string_view> achieveData = Acore::Tokenize(achieveDataStr, '#', false);
            for (std::string_view achieveDataItem : achieveData)
            {
                uint32 achieveId = std::stoi(std::string(achieveDataItem));
                if (AchievementEntry const* achieve = sAchievementStore.LookupEntry(achieveId))
                    ReqTemp.AchieveDataVec.push_back(achieveId);
            }

            ReqMap.insert({ reqId, ReqTemp });
            count++;
        } while (result->NextRow());

    }
    catch (std::exception const& e)
    {
    }
}

std::string MSHZRequirement::Notice(Player* player, uint32 reqId, std::string generalText, std::string text, uint32 count, uint32 chance, uint32 vipRateType, uint32 hrRateType)
{
    uint32 meetLevel = 0;
    int32 meetHRRank = 0;
    int32 meetVipLevel = 0;
    int32 meetRankLevel = 0;
    int32 meetFaction = 0;
    uint32 meetAchievementPoints = 0;
    uint32 desXp = 0;
    uint32 desGoldCount = 0;
    uint32 desTokenCount = 0;
    uint32 desHRPoints = 0;
    uint32 desArenaPoints = 0;
    uint32 desItem[REQ_ITEM_MAX] = { 0 };
    uint32 desItemCount[REQ_ITEM_MAX] = { 0 };
    uint32 desSpiritPower = 0;
    int32 reincarnation = 0;
    bool inInstance = false;
    
    auto iter = ReqMap.find(reqId);
    if (iter != ReqMap.end())
    {
        meetLevel = iter->second.meetLevel;
        meetHRRank = iter->second.meetHRRank;
        meetVipLevel = iter->second.meetVipLevel;
        meetRankLevel = iter->second.meetRankLevel;
        meetFaction = iter->second.meetFaction;
        meetAchievementPoints = iter->second.meetAchievementPoints;
        desXp = iter->second.desXp;
        desGoldCount = count * iter->second.desGoldCount;
        desTokenCount = count * iter->second.desTokenCount;
        desHRPoints = count * iter->second.desHRPoints;
        desArenaPoints = count * iter->second.desArenaPoints;

        for (size_t i = 0; i < REQ_ITEM_MAX; i++)
        {
            desItem[i] = iter->second.desItem[i];
            desItemCount[i] = count * iter->second.desItemCount[i];
        }

        desSpiritPower = count * iter->second.desSpiritPower;
        reincarnation = iter->second.reincarnation;
        inInstance = iter->second.inInstance;
    }
    else
        return "";

    std::stringstream oss;
    oss << generalText << text;
    
    if (std::abs(meetVipLevel) > 0 || std::abs(meetHRRank) > 0 || meetAchievementPoints > 0 || meetLevel > 0 || std::abs(meetRankLevel) > 0 || std::abs(reincarnation) > 0 || std::abs(meetFaction) > 0)
    {
        oss << "\n\n|cFFFF1717需要满足|r\n\n";

        if (meetLevel > 0)
            oss << fmt::format("|cFFFFCC00[等级{}]|r", meetLevel);

        if (std::abs(meetVipLevel) > 0)
        {
            if (meetVipLevel > 0)
                oss << fmt::format("|cFFFFCC00[VIP等级{}]|r", meetVipLevel);
            else
                oss << fmt::format("|cFFFFCC00[当前是VIP等级{}]|r", std::abs(meetVipLevel));
        }

        if (std::abs(meetHRRank) > 0)
        {
            if (meetHRRank > 0)
                oss << fmt::format("|cFFFFCC00[军衔等级{}]|r", meetHRRank);
            else
                oss << fmt::format("|cFFFFCC00[当前是军衔等级{}]|r", std::abs(meetHRRank));
        }

        if (std::abs(meetRankLevel) > 0)
        {
            if (meetRankLevel > 0)
                oss << fmt::format("|cFFFFCC00[自定义等级{}]|r", meetRankLevel);
            else
                oss << fmt::format("|cFFFFCC00[当前是自定义等级{}]|r", std::abs(meetRankLevel));
        }

        if (std::abs(reincarnation) > 0)
        {
            if (reincarnation > 0)
                oss << fmt::format("|cFFFFCC00[转生等级{}]|r", reincarnation);
            else
                oss << fmt::format("|cFFFFCC00[当前是转生等级{}]|r", std::abs(reincarnation));
        }

        if (std::abs(meetFaction) > 0)
        {
            if (meetFaction > 0)
                oss << fmt::format("|cFFFFCC00[阵营ID{}]|r", meetFaction);
            else
                oss << fmt::format("|cFFFFCC00[当前是阵营ID{}]|r", std::abs(meetFaction));
        }
        
        if (meetAchievementPoints > 0)
            oss << fmt::format("|cFFFFCC00[成就点{}]|r", meetAchievementPoints);

        if (inInstance)
            oss << "|cFFFFCC00[在副本中]|r";

        oss << "\n";
    }

    bool reqItem = false;
    for (size_t i = 0; i < REQ_ITEM_MAX; i++)
        if (desItem[i] > 0 && desItemCount[i] > 0)
            reqItem = true;

    if (desGoldCount > 0 || desXp > 0 || desTokenCount > 0 || desHRPoints > 0 || desArenaPoints > 0 || reqItem)
    {
        oss << "\n|cFFFF1717将消耗|r\n\n";

        if (desTokenCount > 0)
            oss << fmt::format("|cFF0030FF{}|r|cFFFFCC00积分|r", desTokenCount);
        if (desHRPoints > 0)
            oss << fmt::format("|cFF0030FF{}|r|cFFFFCC00荣誉|r", desHRPoints);
        if (desArenaPoints > 0)
            oss << fmt::format("|cFF0030FF{}|r|cFFFFCC00竞技点|r", desArenaPoints);
        if (desXp > 0)
            oss << fmt::format("|cFF0030FF{}|r|cFFFFCC00经验|r", desXp);
        if (desGoldCount > 0)
            oss << fmt::format("|cFF0030FF{}|r|cFFFFCC00金币|r", desGoldCount / GOLD);

        if (desXp > 0 || desTokenCount > 0 || desHRPoints > 0 || desArenaPoints > 0 || desGoldCount > 0)
            oss << "\n\n";

        for (size_t i = 0; i < REQ_ITEM_MAX; i++)
            if (desItem[i] > 0 && desItemCount[i] > 0)
                if (ItemTemplate const* pProto = sObjectMgr->GetItemTemplate(desItem[i]))
                    oss << fmt::format("|cFF0070DD[{}]|r X |cFFFF1717{}|r\n\n", pProto->Name1, desItemCount[i]);
        
        if (chance < 100)
        {
            oss << fmt::format("成功几率是{}%", chance);
        }
            
        oss << "\n\n";
    }
    
    return oss.str();
}

uint32 MSHZRequirement::Golds(uint32 reqId, uint32 count)
{
    auto iter = ReqMap.find(reqId);
    if (iter != ReqMap.end())
        return count * iter->second.desGoldCount;
    return 0;
}

bool MSHZRequirement::Check(Player* player, uint32 reqId, uint32 count, bool notice)
{
    if (reqId == 0)
        return true;

    // 如果ReqMap为空，尝试加载数据
    if (ReqMap.empty())
    {
        try
        {
            Load();
        }
        catch (std::exception const& e)
        {
            if (notice)
                ChatHandler(player->GetSession()).SendSysMessage("|cFFFF1717数据库未正常配置: 加载需求模板数据失败|r");
            return false;
        }
    }
    
    bool legal = true;
    uint32 meetLevel = 0;
    int32 meetHRRank = 0;
    int32 meetVipLevel = 0;
    int32 meetRankLevel = 0;
    int32 reincarnation = 0;
    int32 meetFaction = 0;
    uint32 meetAchievementPoints = 0;
    uint32 desXp = 0;
    uint32 desGoldCount = 0;
    uint32 desTokenCount = 0;
    uint32 desHRPoints = 0;
    uint32 desArenaPoints = 0;
    uint32 desItem[REQ_ITEM_MAX] = { 0 };
    uint32 desItemCount[REQ_ITEM_MAX] = { 0 };
    uint32 desSpiritPower = 0;
    bool inInstance = false;

    auto iter = ReqMap.find(reqId);
    if (iter != ReqMap.end())
    {
        meetLevel = iter->second.meetLevel;
        meetHRRank = iter->second.meetHRRank;
        meetVipLevel = iter->second.meetVipLevel;
        meetRankLevel = iter->second.meetRankLevel;
        reincarnation = iter->second.reincarnation;
        meetFaction = iter->second.meetFaction;
        meetAchievementPoints = iter->second.meetAchievementPoints;
        desXp = iter->second.desXp;
        desGoldCount = count * iter->second.desGoldCount;
        desTokenCount = count * iter->second.desTokenCount;
        desHRPoints = count * iter->second.desHRPoints;
        desArenaPoints = count * iter->second.desArenaPoints;

        for (size_t i = 0; i < REQ_ITEM_MAX; i++)
        {
            desItem[i] = iter->second.desItem[i];
            desItemCount[i] = count * iter->second.desItemCount[i];
        }
        desSpiritPower = count * iter->second.desSpiritPower;
        inInstance = iter->second.inInstance;
    }
    else
    {
        if (notice)
            ChatHandler(player->GetSession()).PSendSysMessage("|cFFFF1717数据库未正常配置: 需求模板ID {} 不存在|r", reqId);
        return false;
    }

    // 显示需求物品信息（无论是否满足）
    if (notice)
    {
        ChatHandler(player->GetSession()).SendSysMessage("|cFFFFCC00===== 需求信息 =====|r");
        
        // 显示等级需求
        if (meetLevel > 0)
        {
            uint32 currentLevel = player->GetLevel();
            ChatHandler(player->GetSession()).PSendSysMessage("|cFF0070DD等级需求:|r |cFFFFCC00{}|r，|cFF0070DD当前等级:|r |cFFFFCC00{}|r", meetLevel, currentLevel);
        }
        
        // 显示会员等级需求
        if (std::abs(meetVipLevel) > 0)
        {
            // 这里需要根据实际的VIP系统获取VIP等级
            uint32 currentVipLevel = 0; // 暂时设为0
            ChatHandler(player->GetSession()).PSendSysMessage("|cFF0070DD会员等级需求:|r |cFFFFCC00{}|r，|cFF0070DD当前会员等级:|r |cFFFFCC00{}|r", std::abs(meetVipLevel), currentVipLevel);
        }
        
        // 显示军衔等级需求
        if (std::abs(meetHRRank) > 0)
        {
            // 这里需要根据实际的军衔系统获取军衔等级
            uint32 currentHRRank = 0; // 暂时设为0
            ChatHandler(player->GetSession()).PSendSysMessage("|cFF0070DD军衔等级需求:|r |cFFFFCC00{}|r，|cFF0070DD当前军衔等级:|r |cFFFFCC00{}|r", std::abs(meetHRRank), currentHRRank);
        }
        
        // 显示成就点数需求
        if (meetAchievementPoints > 0)
        {
            uint32 currentAchievementPoints = 0; // 暂时设为0
            ChatHandler(player->GetSession()).PSendSysMessage("|cFF0070DD成就点数需求:|r |cFFFFCC00{}|r，|cFF0070DD当前成就点数:|r |cFFFFCC00{}|r", meetAchievementPoints, currentAchievementPoints);
        }
        
        // 显示金币需求
        if (desGoldCount > 0)
        {
            uint32 currentGold = player->GetMoney() / GOLD;
            uint32 requiredGold = desGoldCount / GOLD;
            ChatHandler(player->GetSession()).PSendSysMessage("|cFF0070DD金币需求:|r |cFFFFCC00{}|r，|cFF0070DD当前金币:|r |cFFFFCC00{}|r，|cFFFF1717需消耗:|r |cFFFFCC00{}|r", requiredGold, currentGold, requiredGold);
        }
        
        // 显示积分需求
        if (desTokenCount > 0)
        {
            // 这里需要根据实际的积分系统获取积分
            uint32 currentTokenCount = 0; // 暂时设为0
            ChatHandler(player->GetSession()).PSendSysMessage("|cFF0070DD积分需求:|r |cFFFFCC00{}|r，|cFF0070DD当前积分:|r |cFFFFCC00{}|r，|cFFFF1717需消耗:|r |cFFFFCC00{}|r", desTokenCount, currentTokenCount, desTokenCount);
        }
        
        // 显示荣誉点需求
        if (desHRPoints > 0)
        {
            uint32 currentHRPoints = player->GetHonorPoints();
            ChatHandler(player->GetSession()).PSendSysMessage("|cFF0070DD荣誉点需求:|r |cFFFFCC00{}|r，|cFF0070DD当前荣誉点:|r |cFFFFCC00{}|r，|cFFFF1717需消耗:|r |cFFFFCC00{}|r", desHRPoints, currentHRPoints, desHRPoints);
        }
        
        // 显示竞技点需求
        if (desArenaPoints > 0)
        {
            uint32 currentArenaPoints = player->GetArenaPoints();
            ChatHandler(player->GetSession()).PSendSysMessage("|cFF0070DD竞技点需求:|r |cFFFFCC00{}|r，|cFF0070DD当前竞技点:|r |cFFFFCC00{}|r，|cFFFF1717需消耗:|r |cFFFFCC00{}|r", desArenaPoints, currentArenaPoints, desArenaPoints);
        }
        
        // 显示经验需求
        if (desXp > 0)
        {
            uint32 currentXp = player->GetUInt32Value(PLAYER_XP);
            ChatHandler(player->GetSession()).PSendSysMessage("|cFF0070DD经验需求:|r |cFFFFCC00{}|r，|cFF0070DD当前经验:|r |cFFFFCC00{}|r，|cFFFF1717需消耗:|r |cFFFFCC00{}|r", desXp, currentXp, desXp);
        }
        
        // 显示灵力值需求
        if (desSpiritPower > 0)
        {
            // 这里需要根据实际的灵力系统获取灵力值
            uint32 currentSpiritPower = 0; // 暂时设为0
            ChatHandler(player->GetSession()).PSendSysMessage("|cFF0070DD灵力值需求:|r |cFFFFCC00{}|r，|cFF0070DD当前灵力值:|r |cFFFFCC00{}|r，|cFFFF1717需消耗:|r |cFFFFCC00{}|r", desSpiritPower, currentSpiritPower, desSpiritPower);
        }
        
        // 显示转生等级需求
        if (std::abs(reincarnation) > 0)
        {
            // 这里需要根据实际的转生系统获取转生等级
            uint32 currentReincarnation = 0; // 暂时设为0
            ChatHandler(player->GetSession()).PSendSysMessage("|cFF0070DD转生等级需求:|r |cFFFFCC00{}|r，|cFF0070DD当前转生等级:|r |cFFFFCC00{}|r", std::abs(reincarnation), currentReincarnation);
        }
        
        // 显示物品需求
        for (size_t i = 0; i < REQ_ITEM_MAX; i++)
        {
            if (desItem[i] > 0 && desItemCount[i] > 0)
            {
                if (ItemTemplate const* pProto = sObjectMgr->GetItemTemplate(desItem[i]))
                {
                    uint32 currentCount = player->GetItemCount(desItem[i]);
                    ChatHandler(player->GetSession()).PSendSysMessage("|cFF0070DD需求物品:|r |cFFFFCC00{}|r，|cFF0070DD数量:|r |cFFFFCC00{}|r，|cFF0070DD当前拥有:|r |cFFFFCC00{}|r，|cFFFF1717需消耗:|r |cFFFFCC00{}|r", pProto->Name1, desItemCount[i], currentCount, desItemCount[i]);
                }
            }
        }
        
        // 显示副本需求
        if (inInstance)
        {
            bool currentInInstance = player->GetMap()->IsDungeon();
            ChatHandler(player->GetSession()).PSendSysMessage("|cFF0070DD副本需求:|r |cFFFFCC00是|r，|cFF0070DD当前是否在副本:|r |cFFFFCC00{}|r", currentInInstance ? "是" : "否");
        }
        
        ChatHandler(player->GetSession()).SendSysMessage("|cFFFFCC00==================|r");
    }

    if (inInstance && !player->GetMap()->IsDungeon())
    {
        if (notice)
            ChatHandler(player->GetSession()).SendSysMessage("需要在副本中");
        legal = false;
    }

    if (meetLevel > 0)
    {
        if (player->GetLevel() < meetLevel)
        {
            if (notice)
                ChatHandler(player->GetSession()).PSendSysMessage("当前等级{}，需达到等级{}", player->GetLevel(), meetLevel);
            legal = false;
        }
    }

    if (std::abs(meetVipLevel) > 0)
    {
        // 这里需要根据实际的VIP系统获取VIP等级
        // 暂时跳过VIP检查
    }

    if (std::abs(meetHRRank) > 0)
    {
        // 这里需要根据实际的军衔系统获取军衔等级
        // 暂时跳过军衔检查
    }

    if (meetAchievementPoints > 0)
    {
        uint32 achievementPoints = 0;
        // 这里需要计算玩家的成就点数
        if (achievementPoints < meetAchievementPoints)
        {
            if (notice)
                ChatHandler(player->GetSession()).PSendSysMessage("当前成就点{}，需达到{}点", achievementPoints, meetAchievementPoints);
            legal = false;
        }
    }

    if (std::abs(meetRankLevel) > 0)
    {
        // 这里需要根据实际的自定义等级系统获取等级
        // 暂时跳过自定义等级检查
    }

    if (std::abs(reincarnation) > 0)
    {
        // 这里需要根据实际的转生系统获取转生等级
        // 暂时跳过转生等级检查
    }

    if (meetFaction > 0)
    {
        // 这里需要根据实际的阵营系统获取阵营
        // 暂时跳过阵营检查
    }

    if (desXp > 0)
    {
        if (player->GetUInt32Value(PLAYER_XP) < desXp)
        {
            if (notice)
                ChatHandler(player->GetSession()).PSendSysMessage("当前经验{}，需消耗{}", player->GetUInt32Value(PLAYER_XP), desXp);
            legal = false;
        }
    }

    if (desGoldCount > 0)
    {
        if (!player->HasEnoughMoney(desGoldCount))
        {
            if (notice)
                ChatHandler(player->GetSession()).PSendSysMessage("当前金币{}，需消耗{}", player->GetMoney() / GOLD, desGoldCount / GOLD);
            legal = false;
        }
    }

    if (desSpiritPower > 0)
    {
        // 这里需要根据实际的灵力系统获取灵力值
        // 暂时跳过灵力检查
    }

    if (desTokenCount > 0)
    {
        // 这里需要根据实际的积分系统获取积分
        // 暂时跳过积分检查
    }

    if (desHRPoints > 0 && player->GetHonorPoints() < desHRPoints)
    {
        if (notice)
            ChatHandler(player->GetSession()).PSendSysMessage("当前荣誉点{}，需消耗{}", player->GetHonorPoints(), desHRPoints);
        legal = false;
    }

    if (desArenaPoints > 0 && player->GetArenaPoints() < desArenaPoints)
    {
        if (notice)
            ChatHandler(player->GetSession()).PSendSysMessage("当前竞技点{}，需消耗{}", player->GetArenaPoints(), desArenaPoints);
        legal = false;
    }

    for (size_t i = 0; i < REQ_ITEM_MAX; i++)
        if (desItem[i] > 0 && desItemCount[i] > 0)
            if (player->GetItemCount(desItem[i]) < desItemCount[i])
            {
                if (notice)
                {
                    if (ItemTemplate const* pProto = sObjectMgr->GetItemTemplate(desItem[i]))
                        ChatHandler(player->GetSession()).PSendSysMessage("缺少物品：{} x {}", pProto->Name1, desItemCount[i] - player->GetItemCount(desItem[i]));
                }
                legal = false;
            }

    if (!CheckQuest(player, reqId, notice))
        legal = false;

    if (!CheckMap(player, reqId, notice))
        legal = false;

    if (!CheckSpell(player, reqId, notice))
        legal = false;

    if (!CheckAchieve(player, reqId, notice))
        legal = false;

    if (!legal && notice)
        ChatHandler(player->GetSession()).SendNotification("条件不满足");
    return legal;
}

void MSHZRequirement::Des(Player* player, uint32 reqId, uint32 count, uint32 expItemId)
{
    if (reqId == 0)
        return;

    uint32 desXp = 0;
    uint32 desGoldCount = 0;
    uint32 desTokenCount = 0;
    uint32 desHRPoints = 0;
    uint32 desArenaPoints = 0;
    uint32 desItem[REQ_ITEM_MAX] = { 0 };
    uint32 desItemCount[REQ_ITEM_MAX] = { 0 };
    uint32 desSpiritPower = 0;

    auto iter = ReqMap.find(reqId);
    if (iter != ReqMap.end())
    {
        desXp = iter->second.desXp;
        desGoldCount = count * iter->second.desGoldCount;
        desTokenCount = count * iter->second.desTokenCount;
        desHRPoints = count * iter->second.desHRPoints;
        desArenaPoints = count * iter->second.desArenaPoints;
        for (size_t i = 0; i < REQ_ITEM_MAX; i++)
        {
            desItem[i] = iter->second.desItem[i];
            desItemCount[i] = count * iter->second.desItemCount[i];
        }
        desSpiritPower = count * iter->second.desSpiritPower;
    }
    else
        return;

    // 显示扣除信息
    ChatHandler(player->GetSession()).SendSysMessage("|cFFFFCC00===== 扣除信息 =====|r");

    if (desXp > 0)
    {
        uint32 currentXP = player->GetUInt32Value(PLAYER_XP);
        if (currentXP >= desXp)
        {
            player->SetUInt32Value(PLAYER_XP, currentXP - desXp);
            ChatHandler(player->GetSession()).PSendSysMessage("|cFFFF1717扣除经验:|r |cFFFFCC00{}|r", desXp);
        }
    }

    if (desGoldCount > 0)
    {
        player->ModifyMoney(-int32(desGoldCount));
        ChatHandler(player->GetSession()).PSendSysMessage("|cFFFF1717扣除金币:|r |cFFFFCC00{}|r", desGoldCount / GOLD);
    }

    if (desHRPoints > 0)
    {
        player->ModifyHonorPoints(-int32(desHRPoints));
        ChatHandler(player->GetSession()).PSendSysMessage("|cFFFF1717扣除荣誉点:|r |cFFFFCC00{}|r", desHRPoints);
    }

    if (desArenaPoints > 0)
    {
        player->ModifyArenaPoints(-int32(desArenaPoints));
        ChatHandler(player->GetSession()).PSendSysMessage("|cFFFF1717扣除竞技点:|r |cFFFFCC00{}|r", desArenaPoints);
    }

    for (size_t i = 0; i < REQ_ITEM_MAX; i++)
        if (desItem[i] > 0 && desItemCount[i] > 0)
        {
            player->DestroyItemCount(desItem[i], desItemCount[i], true);
            if (ItemTemplate const* pProto = sObjectMgr->GetItemTemplate(desItem[i]))
                ChatHandler(player->GetSession()).PSendSysMessage("|cFFFF1717扣除物品:|r |cFFFFCC00{}|r x |cFFFFCC00{}|r", pProto->Name1, desItemCount[i]);
        }

    ChatHandler(player->GetSession()).SendSysMessage("|cFFFFCC00==================|r");

    // 其他资源的扣除需要根据实际系统实现
}

std::string MSHZRequirement::GetDescription(uint32 reqId, Player* player, uint32 count)
{
    // 实现获取需求描述的逻辑
    return "";
}

bool MSHZRequirement::IsExist(uint32 reqId)
{
    return ReqMap.find(reqId) != ReqMap.end();
}

std::string MSHZRequirement::GetExtraDes(uint32 reqId, uint32 count)
{
    // 实现获取额外描述的逻辑
    return "";
}

bool MSHZRequirement::CheckMap(Player* pl, uint32 reqId, bool notice)
{
    auto iter = ReqMap.find(reqId);
    if (iter == ReqMap.end())
        return true;

    // 如果没有配置地图数据，直接返回true
    if (iter->second.MapDataVec.empty())
        return true;

    for (ReqMapData const& mapData : iter->second.MapDataVec)
    {
        if (mapData.map == pl->GetMapId())
        {
            if (mapData.zone == 0 || mapData.zone == pl->GetZoneId())
            {
                if (mapData.area == 0 || mapData.area == pl->GetAreaId())
                    return true;
            }
        }
    }

    if (notice)
        ChatHandler(pl->GetSession()).SendSysMessage("不在指定地图区域");
    return false;
}

bool MSHZRequirement::CheckSpell(Player* pl, uint32 reqId, bool notice)
{
    auto iter = ReqMap.find(reqId);
    if (iter == ReqMap.end())
        return true;

    for (int32 spellId : iter->second.SpellDataVec)
    {
        if (spellId > 0)
        {
            if (!pl->HasSpell(spellId))
            {
                if (notice)
                    ChatHandler(pl->GetSession()).PSendSysMessage("缺少技能ID: {}", spellId);
                return false;
            }
        }
        else
        {
            if (pl->HasSpell(std::abs(spellId)))
            {
                if (notice)
                    ChatHandler(pl->GetSession()).PSendSysMessage("不能拥有技能ID: {}", std::abs(spellId));
                return false;
            }
        }
    }

    return true;
}

bool MSHZRequirement::CheckQuest(Player* pl, uint32 reqId, bool notice)
{
    auto iter = ReqMap.find(reqId);
    if (iter == ReqMap.end())
        return true;

    for (int32 questId : iter->second.QuestDataVec)
    {
        if (questId > 0)
        {
            if (!pl->IsQuestRewarded(questId))
            {
                if (notice)
                    ChatHandler(pl->GetSession()).PSendSysMessage("需要完成任务ID: {}", questId);
                return false;
            }
        }
        else
        {
            if (pl->IsQuestRewarded(std::abs(questId)))
            {
                if (notice)
                    ChatHandler(pl->GetSession()).PSendSysMessage("不能完成任务ID: {}", std::abs(questId));
                return false;
            }
        }
    }

    return true;
}

bool MSHZRequirement::CheckAchieve(Player* pl, uint32 reqId, bool notice)
{
    auto iter = ReqMap.find(reqId);
    if (iter == ReqMap.end())
        return true;

    for (uint32 achieveId : iter->second.AchieveDataVec)
    {
        if (!pl->GetAchievementMgr()->HasAchieved(achieveId))
        {
            if (notice)
                ChatHandler(pl->GetSession()).PSendSysMessage("需要完成成就ID: {}", achieveId);
            return false;
        }
    }

    return true;
}