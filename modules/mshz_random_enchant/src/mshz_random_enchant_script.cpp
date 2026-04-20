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

#include "mshz_random_enchant_script.h"
#include "mshz_random_enchant.h"
#include "Entities/Player/Player.h"
#include "Spells/SpellMgr.h"
#include "Spells/Spell.h"
#include "DataStores/DBCStores.h"
#include "AllItemScript.h"

class MSHZRandomEnchantAllItemScript : public AllItemScript
{
public:
    MSHZRandomEnchantAllItemScript() : AllItemScript("MSHZRandomEnchantAllItemScript") {}

    [[nodiscard]] bool CanItemUse(Player* player, Item* item, SpellCastTargets const& targets) override
    {
        if (!player || !item)
            return false;

        try
        {
            ItemTemplate const* itemTemplate = item->GetTemplate();
            auto extractConfig = sMSHZRandomEnchant->GetExtractItemConfig(item->GetEntry());
            if (extractConfig)
            {
                if (targets.GetUnitTarget())
                {
                    return false;
                }

                Item* targetItem = nullptr;
                return true;
            }

            return false;
        }
        catch (std::exception const& e)
        {
            return false;
        }
    }
};

class MSHZRandomEnchantPlayerScript : public PlayerScript
{
public:
    MSHZRandomEnchantPlayerScript() : PlayerScript("mshz_random_enchant_player_script")
    {}

    void OnPlayerStoreNewItem(Player* player, Item* item, uint32 count) override
    {
        if (!item || !player)
            return;

        try
        {
            ItemTemplate const* itemTemplate = item->GetTemplate();
            bool hasEnchants = false;
            for (uint8 i = PROP_ENCHANTMENT_SLOT_0; i < MAX_ENCHANTMENT_SLOT; i++)
            {
                if (item->GetEnchantmentId(EnchantmentSlot(i)))
                {
                    hasEnchants = true;
                    break;
                }
            }

            if (!hasEnchants)
            {
                sMSHZRandomEnchant->GenerateRandomEnchants(item, player);
            }
        }
        catch (std::exception const& e)
        {
        }
    }

    void OnPlayerEquip(Player* player, Item* item, uint8 bag, uint8 slot, bool update) override
    {
        if (!item || !player)
            return;

        try
        {
            ItemTemplate const* itemTemplate = item->GetTemplate();
            bool hasEnchants = false;
            for (uint8 i = PROP_ENCHANTMENT_SLOT_0; i < MAX_ENCHANTMENT_SLOT; i++)
            {
                if (item->GetEnchantmentId(EnchantmentSlot(i)))
                {
                    hasEnchants = true;
                    break;
                }
            }

            if (!hasEnchants)
            {
                sMSHZRandomEnchant->GenerateRandomEnchants(item, player);
            }
        }
        catch (std::exception const& e)
        {
        }
    }

    void OnPlayerCreateItem(Player* player, Item* item, uint32 count) override
    {
        if (!item || !player)
            return;

        try
        {
            ItemTemplate const* itemTemplate = item->GetTemplate();
            sMSHZRandomEnchant->GenerateRandomEnchants(item, player);
        }
        catch (std::exception const& e)
        {
        }
    }

    void OnPlayerLogin(Player* player) override
    {
        if (!player)
            return;

        try
        {
            for (uint8 equipSlot = 0; equipSlot < EQUIPMENT_SLOT_END; ++equipSlot)
            {
                Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, equipSlot);
                if (item)
                {
                    bool hasEnchants = false;
                    for (uint8 i = PROP_ENCHANTMENT_SLOT_0; i < MAX_ENCHANTMENT_SLOT; i++)
                    {
                        if (item->GetEnchantmentId(EnchantmentSlot(i)))
                        {
                            hasEnchants = true;
                            break;
                        }
                    }

                    if (!hasEnchants)
                    {
                        sMSHZRandomEnchant->GenerateRandomEnchants(item, player);
                    }
                }
            }
        }
        catch (std::exception const& e)
        {
        }
    }
};

void AddSC_MSHZRandomEnchantScript()
{
    try
    {
        new MSHZRandomEnchantAllItemScript();
        new MSHZRandomEnchantPlayerScript();
    }
    catch (std::exception const& e)
    {
    }
}