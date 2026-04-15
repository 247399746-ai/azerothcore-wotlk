#include "MSHZClassChange.h"
#include "Chat.h"
#include "ObjectMgr.h"
#include "ScriptMgr.h"
#include "Item.h"
#include "Config.h"
#include "Pet.h"
#include "DatabaseEnv.h"
#include "PreparedStatement.h"
#include "CharacterDatabase.h"
#include "SpellMgr.h"
#include "SpellInfo.h"
#include "World.h"
#include "Player.h"
#include "Mail.h"

namespace MSHZ::ClassChange
{
    bool CanPlayerChangeToClass(Player* player, uint8 newClass)
    {
        if (!player || !player->IsInWorld() || !player->IsAlive() || player->IsInCombat())
        {
            return false;
        }

        if (newClass == player->getClass() || newClass == 0 || newClass >= MAX_CLASSES)
        {
            return false;
        }

        uint8 race = player->getRace();

        switch (race)
        {
            case RACE_ORC:
                // 兽人不能转的职业：圣骑士，牧师，法师，德鲁伊
                if (newClass == CLASS_PALADIN || newClass == CLASS_PRIEST || newClass == CLASS_MAGE || newClass == CLASS_DRUID)
                    return false;
                break;
            case RACE_UNDEAD_PLAYER:
                // 亡灵不能转的职业：圣骑士，猎人，萨满，德鲁伊
                if (newClass == CLASS_PALADIN || newClass == CLASS_HUNTER || newClass == CLASS_SHAMAN || newClass == CLASS_DRUID)
                    return false;
                break;
            case RACE_TAUREN:
                // 牛头人不能转的职业：圣骑士，盗贼，牧师，法师，术士
                if (newClass == CLASS_PALADIN || newClass == CLASS_ROGUE || newClass == CLASS_PRIEST || newClass == CLASS_MAGE || newClass == CLASS_WARLOCK)
                    return false;
                break;
            case RACE_TROLL:
                // 巨魔不能转的职业：圣骑士，术士，德鲁伊
                if (newClass == CLASS_PALADIN || newClass == CLASS_WARLOCK || newClass == CLASS_DRUID)
                    return false;
                break;
            case RACE_BLOODELF:
                // 血精灵不能转的职业：战士，萨满，德鲁伊
                if (newClass == CLASS_WARRIOR || newClass == CLASS_SHAMAN || newClass == CLASS_DRUID)
                    return false;
                break;
            case RACE_HUMAN:
                // 人类不能转的职业：猎人，萨满，德鲁伊
                if (newClass == CLASS_HUNTER || newClass == CLASS_SHAMAN || newClass == CLASS_DRUID)
                    return false;
                break;
            case RACE_DWARF:
                // 矮人不能转的职业：萨满，法师，术士，德鲁伊
                if (newClass == CLASS_SHAMAN || newClass == CLASS_MAGE || newClass == CLASS_WARLOCK || newClass == CLASS_DRUID)
                    return false;
                break;
            case RACE_NIGHTELF:
                // 暗夜精灵不能转的职业：圣骑士，萨满，法师，术士
                if (newClass == CLASS_PALADIN || newClass == CLASS_SHAMAN || newClass == CLASS_MAGE || newClass == CLASS_WARLOCK)
                    return false;
                break;
            case RACE_GNOME:
                // 侏儒不能转的职业：圣骑士，猎人，牧师，萨满，德鲁伊
                if (newClass == CLASS_PALADIN || newClass == CLASS_HUNTER || newClass == CLASS_PRIEST || newClass == CLASS_SHAMAN || newClass == CLASS_DRUID)
                    return false;
                break;
            case RACE_DRAENEI:
                // 德莱尼不能转的职业：盗贼，术士，德鲁伊
                if (newClass == CLASS_ROGUE || newClass == CLASS_WARLOCK || newClass == CLASS_DRUID)
                    return false;
                break;
            default:
                break;
        }

        return true;
    }

    bool ChangePlayerClass(Player* player, uint8 newClass)
    {
        if (!player || !player->IsInWorld() || !player->IsAlive() || player->IsInCombat())
        {
            return false;
        }

        if (!CanPlayerChangeToClass(player, newClass))
        {
            return false;
        }

        // 保存玩家的通用技能
        std::vector<uint32> playerGeneralSkills;
        {
            QueryResult result = WorldDatabase.Query("SELECT `技能ID` FROM `_MSHZ_配置_转职技能保留表`");
            if (result)
            {
                do
                {
                    Field* fields = result->Fetch();
                    uint32 spellId = fields[0].Get<uint32>();
                    if (player->HasSpell(spellId))
                    {
                        playerGeneralSkills.push_back(spellId);
                    }
                } while (result->NextRow());
            }
        }

        // 保存玩家的技能栏配置
        std::vector<std::pair<uint8, uint32>> playerActionButtons;
        for (uint8 i = 0; i < MAX_ACTION_BUTTONS; ++i)
        {
            ActionButton const* button = player->GetActionButton(i);
            if (button && button->GetAction() > 0 && button->GetType() == ACTION_BUTTON_SPELL)
            {
                playerActionButtons.emplace_back(i, button->GetAction());
            }
        }

        Pet* pet = player->GetPet();
        if (pet)
        {
            uint32 petGuid = pet->GetCharmInfo()->GetPetNumber();
            player->RemovePet(pet, PET_SAVE_NOT_IN_SLOT);
            CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
            CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_CHAR_PET_DECLINEDNAME);
            stmt->SetData(0, petGuid);
            trans->Append(stmt);
            stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_PET_AURAS);
            stmt->SetData(0, petGuid);
            trans->Append(stmt);
            stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_PET_SPELLS);
            stmt->SetData(0, petGuid);
            trans->Append(stmt);
            stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_PET_SPELL_COOLDOWNS);
            stmt->SetData(0, petGuid);
            trans->Append(stmt);
            stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_CHAR_PET_BY_OWNER);
            stmt->SetData(0, player->GetGUID().GetCounter());
            trans->Append(stmt);
            CharacterDatabase.CommitTransaction(trans);
        }

        for (uint32 slot = 0; slot < MAX_GLYPH_SLOT_INDEX; ++slot)
        {
            if (slot >= MAX_GLYPH_SLOT_INDEX)
            {
                continue;
            }

            if (uint32 glyph = player->GetGlyph(slot))
            {
                if (GlyphPropertiesEntry const* gp = sGlyphPropertiesStore.LookupEntry(glyph))
                {
                    player->RemoveAurasDueToSpell(gp->SpellId);
                    player->SetGlyph(slot, 0, true);
                    player->SendTalentsInfoData(false);
                }
            }
        }

        PlayerInfo const* info = sObjectMgr->GetPlayerInfo(player->getRace(true), player->getClass());
        if (info)
        {
            for (auto const& spell : info->customSpells)
            {
                player->removeSpell(spell, SPEC_MASK_ALL, false);
            }
        }

        player->resetTalents();
        player->InitTalentForLevel();
        player->SendTalentsInfoData(false);

        // 变更职业
        player->SetByteValue(UNIT_FIELD_BYTES_0, 1, newClass);

        // 从数据库中删除玩家的技能和法术记录，确保没有无效技能残留
        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        
        // 清除角色的所有职业任务技能
        std::vector<uint32> questsToRemove = { 1785,1788,9600,9685,1652,9691,6082,6085,6088,6102,9485,9593,6081,6086,6089,6103,9673,9675,1518,1521,9451,1527,9555,96,9509,1531,1532,9554,6001,6002,6125,6130,1470,1485,1598,1599,8344,1471,1504,1689,9619,1474,1513,1739,1795,1474,1513,1739,7603,9364,12228,3381,3503,8250,12172,12173,1498,1665,1678,1683,1819,9582,10350,5641,5645,5647,10377,5644,5646,5679 };
        for (uint32 questId : questsToRemove)
        {
            player->RemoveRewardedQuest(questId);
            // 使用参数化查询避免SQL注入
            CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_CHAR_QUESTSTATUS_REWARDED_BY_QUEST);
            stmt->SetData(0, player->GetGUID().GetCounter());
            stmt->SetData(1, questId);
            trans->Append(stmt);
        }
        
        // 删除技能记录
        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_CHAR_SKILLS);
        stmt->SetData(0, player->GetGUID().GetCounter());
        trans->Append(stmt);
        
        // 删除法术记录
        stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_CHAR_SPELL);
        stmt->SetData(0, player->GetGUID().GetCounter());
        trans->Append(stmt);
        
        // 删除法术冷却时间记录
        stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_CHAR_SPELL_COOLDOWN);
        stmt->SetData(0, player->GetGUID().GetCounter());
        trans->Append(stmt);
        
        // 提交事务
        CharacterDatabase.CommitTransaction(trans);
        
        // 清理所有法术
        for (uint32 i = 0; i < sSpellStore.GetNumRows(); ++i)
        {
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(i);
            if (spellInfo)
            {
                player->removeSpell(i, SPEC_MASK_ALL, false);
            }
        }

        // 清理内存中的所有技能
        for (uint32 i = 0; i < sSkillLineStore.GetNumRows(); ++i)
        {
            SkillLineEntry const* skillLine = sSkillLineStore.LookupEntry(i);
            if (skillLine)
            {
                player->SetSkill(i, 0, 0, 0);
            }
        }

        // 清理所有技能和法术相关的状态
        // 由于Player类中没有ResetSpells和ResetSkills方法，我们使用现有的清理方法

        // 清理技能栏配置
        for (uint8 i = 0; i < MAX_ACTION_BUTTONS; ++i)
        {
            player->removeActionButton(i);
        }

        // 学习新职业的默认技能
        player->LearnDefaultSkills();

        // 重新学习通用技能
        for (uint32 spellId : playerGeneralSkills)
        {
            player->learnSpell(spellId, false);
        }

        // 重置属性和状态
        player->InitStatsForLevel(true);
        player->InitRunes();
        player->SetCanModifyStats(true);
        player->UpdateAllStats();

        // 处理装备
        for (uint8 i = EQUIPMENT_SLOT_START; i < EQUIPMENT_SLOT_END; ++i)
        {
            if (Item* pItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, i))
            {
                uint16 dest = 0;
                ItemTemplate const* pProto = pItem->GetTemplate();
                InventoryResult check = player->CanEquipItem(NULL_SLOT, dest, pItem, false);
                if ((pProto->AllowableClass & player->getClassMask()) == 0 || (pProto->RequiredSpell != 0 && !player->HasSpell(pProto->RequiredSpell)) || check != EQUIP_ERR_OK)
                {
                    ItemPosCountVec dest;
                    uint8 msg = player->CanStoreItem(NULL_BAG, NULL_SLOT, dest, pItem, false);
                    if (msg == EQUIP_ERR_OK)
                    {
                        player->RemoveItem(INVENTORY_SLOT_BAG_0, pItem->GetSlot(), true);
                        player->StoreItem(dest, pItem, true);
                        player->UpdateTitansGrip();
                    }
                    else
                    {
                        player->MoveItemFromInventory(INVENTORY_SLOT_BAG_0, pItem->GetSlot(), true);
                        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
                        pItem->DeleteFromInventoryDB(trans);
                        pItem->SaveToDB(trans);
                        MailDraft draft("转职", "这些装备不支持新职业");
                        draft.AddItem(pItem);
                        draft.SendMailTo(trans, player, MailSender(player, MAIL_STATIONERY_GM), MAIL_CHECK_MASK_COPIED);
                        CharacterDatabase.CommitTransaction(trans);
                    }
                }
            }
        }

        // 设置登录标志，让系统在登录时重置所有法术和技能
        player->SetAtLoginFlag(AT_LOGIN_RESET_SPELLS);
        player->SetAtLoginFlag(AT_LOGIN_CHANGE_RACE);

        // 保存玩家数据
        player->SaveToDB(false, false);

        // 提示玩家手动重新登录
        ChatHandler(player->GetSession()).PSendSysMessage("|CFFFF0000转职完成，请手动重新登录角色以完成所有变更！|r");

        return true;
    }

    std::vector<uint8> GetAvailableClassesForPlayer(Player* player)
    {
        std::vector<uint8> availableClasses;
        uint8 race = player->getRace();
        uint8 currentClass = player->getClass();

        // 只遍历有效的职业ID
        uint8 validClasses[] = {CLASS_WARRIOR, CLASS_PALADIN, CLASS_HUNTER, CLASS_ROGUE, CLASS_PRIEST, CLASS_DEATH_KNIGHT, CLASS_SHAMAN, CLASS_MAGE, CLASS_WARLOCK, CLASS_DRUID};
        for (uint8 classId : validClasses)
        {
            if (classId == currentClass)
            {
                continue;
            }

            bool isAvailable = true;

            switch (race)
            {
                case RACE_ORC:
                    // 兽人不能转的职业：圣骑士，牧师，法师，德鲁伊
                    if (classId == CLASS_PALADIN || classId == CLASS_PRIEST || classId == CLASS_MAGE || classId == CLASS_DRUID)
                        isAvailable = false;
                    break;
                case RACE_UNDEAD_PLAYER:
                    // 亡灵不能转的职业：圣骑士，猎人，萨满，德鲁伊
                    if (classId == CLASS_PALADIN || classId == CLASS_HUNTER || classId == CLASS_SHAMAN || classId == CLASS_DRUID)
                        isAvailable = false;
                    break;
                case RACE_TAUREN:
                    // 牛头人不能转的职业：圣骑士，盗贼，牧师，法师，术士
                    if (classId == CLASS_PALADIN || classId == CLASS_ROGUE || classId == CLASS_PRIEST || classId == CLASS_MAGE || classId == CLASS_WARLOCK)
                        isAvailable = false;
                    break;
                case RACE_TROLL:
                    // 巨魔不能转的职业：圣骑士，术士，德鲁伊
                    if (classId == CLASS_PALADIN || classId == CLASS_WARLOCK || classId == CLASS_DRUID)
                        isAvailable = false;
                    break;
                case RACE_BLOODELF:
                    // 血精灵不能转的职业：战士，萨满，德鲁伊
                    if (classId == CLASS_WARRIOR || classId == CLASS_SHAMAN || classId == CLASS_DRUID)
                        isAvailable = false;
                    break;
                case RACE_HUMAN:
                    // 人类不能转的职业：猎人，萨满，德鲁伊
                    if (classId == CLASS_HUNTER || classId == CLASS_SHAMAN || classId == CLASS_DRUID)
                        isAvailable = false;
                    break;
                case RACE_DWARF:
                    // 矮人不能转的职业：萨满，法师，术士，德鲁伊
                    if (classId == CLASS_SHAMAN || classId == CLASS_MAGE || classId == CLASS_WARLOCK || classId == CLASS_DRUID)
                        isAvailable = false;
                    break;
                case RACE_NIGHTELF:
                    // 暗夜精灵不能转的职业：圣骑士，萨满，法师，术士
                    if (classId == CLASS_PALADIN || classId == CLASS_SHAMAN || classId == CLASS_MAGE || classId == CLASS_WARLOCK)
                        isAvailable = false;
                    break;
                case RACE_GNOME:
                    // 侏儒不能转的职业：圣骑士，猎人，牧师，萨满，德鲁伊
                    if (classId == CLASS_PALADIN || classId == CLASS_HUNTER || classId == CLASS_PRIEST || classId == CLASS_SHAMAN || classId == CLASS_DRUID)
                        isAvailable = false;
                    break;
                case RACE_DRAENEI:
                    // 德莱尼不能转的职业：盗贼，术士，德鲁伊
                    if (classId == CLASS_ROGUE || classId == CLASS_WARLOCK || classId == CLASS_DRUID)
                        isAvailable = false;
                    break;
                default:
                    break;
            }

            if (isAvailable)
            {
                availableClasses.push_back(classId);
            }
        }

        return availableClasses;
    }

    std::string GetClassName(uint8 classId)
    {
        switch (classId)
        {
            case CLASS_WARRIOR:
                return "战士";
            case CLASS_PALADIN:
                return "骑士";
            case CLASS_HUNTER:
                return "猎人";
            case CLASS_ROGUE:
                return "盗贼";
            case CLASS_PRIEST:
                return "牧师";
            case CLASS_DEATH_KNIGHT:
                return "死骑";
            case CLASS_SHAMAN:
                return "萨满";
            case CLASS_MAGE:
                return "法师";
            case CLASS_WARLOCK:
                return "术士";
            case CLASS_DRUID:
                return "小德";
            default:
                return "未知";
        }
    }


}
