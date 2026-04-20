-- MshzCore.lua
-- 核心功能插件

local MshzCore = CreateFrame("Frame")

-- 注册事件
MshzCore:RegisterEvent("PLAYER_LOGIN")
MshzCore:RegisterEvent("CHAT_MSG_ADDON")

-- 存储物品隐藏属性信息
local itemHiddenAttributes = {}

-- 安全的字符串分割函数
local function splitString(str, sep)
    local result = {}
    local pattern = string.format("([^%s]+)", sep)
    for token in string.gmatch(str, pattern) do
        table.insert(result, token)
    end
    return result
end

-- 存储物品信息
local itemInfo = {}
local itemSpellData = {}
local itemFGRunes = {}
local itemFGRunesItem = {}
local itemRunes = {}
local itemRuneEffects = {}
local itemRuneSlot = {}

-- 附魔ID到名称的映射表已删除，现在优先使用数据库中的附魔名称
local itemRuneMaxSlot = {}
local itemXxName = {}
local itemNameXx = {}

-- 事件处理函数
MshzCore:SetScript("OnEvent", function(self, event, ...)
    if event == "PLAYER_LOGIN" then
        -- 初始化完成
    elseif event == "CHAT_MSG_ADDON" then
        local prefix, msg, channel, sender = ...
        if prefix == "GC_S_ITEMGUID" then
            -- 处理物品GUID信息
            local tabPos = string.find(msg, "\t")
            if tabPos then
                local guid = string.sub(msg, 1, tabPos - 1)
                local enchantInfo = string.sub(msg, tabPos + 1)
                itemInfo[tonumber(guid)] = { enchantInfo = enchantInfo }
            end
        elseif prefix == "GC_S_ITEMSPELL" then
            -- 处理物品法术信息
            local guid, des = strsplit("#", msg)
            itemSpellData[tonumber(guid)] = tostring(des)
        elseif prefix == "GC_S_ITEM_FG_RUNES" then
            -- 处理物品符文信息
            local guid, runes = strsplit("#", msg)
            itemFGRunes[tonumber(guid)] = tostring(runes)
        elseif prefix == "GC_S_ITEM_FG_ITEM" then
            -- 处理物品符文类型信息
            local entry, type = strsplit("#", msg)
            itemFGRunesItem[tonumber(entry)] = tostring(type)
        elseif prefix == "GC_S_ItemRunes" then
            -- 处理物品符文信息
            local guid, runes, effects, slot, maxslot = strsplit("#", msg)
            if runes and runes ~= "" then
                itemRunes[tonumber(guid)] = splitString(runes, "_")
            else
                itemRunes[tonumber(guid)] = nil
            end
            if effects and effects ~= "" then
                itemRuneEffects[tonumber(guid)] = splitString(effects, "_")
            else
                itemRuneEffects[tonumber(guid)] = nil
            end
            itemRuneSlot[tonumber(guid)] = tonumber(slot)
            itemRuneMaxSlot[tonumber(guid)] = tonumber(maxslot)
        end
    end
end)

-- 发送物品查询请求到服务器
local function sendItemQuery(tooltip)
    local _, itemLink = tooltip:GetItem()
    if not itemLink then return end
    
    -- 解析物品链接
    local _,_,_,_, itementry, enchantId, jewelId1, jewelId2, jewelId3, jewelId4, suffixIdl, uniqueId, linkLevel = string.find(itemLink, "|?c?f?f?(%x*)|?H?([^:]*):?(%d*):?(%d*):?(%d*):?(%d*):?(%d*):?(%d*):?(%-?%d*):?(%-?%d*):?(%d*):?(%d*):?(%-?%d*)|?h?%[?([^%[%]]*)%]?|?h?|?r?")
    
    if itementry then
        -- 发送物品查询请求（使用WHISPER频道发送给自己）
        local playerName = UnitName("player")
        SendAddonMessage("GMS_LOAD_ITEMGUID", uniqueId, "WHISPER", playerName)
        SendAddonMessage("GMS_LOAD_ITEMSPELL", uniqueId, "WHISPER", playerName)
        SendAddonMessage("GMS_LOAD_ITEM_FG_RUNES", uniqueId, "WHISPER", playerName)
        SendAddonMessage("GMS_LOAD_ITEM_FG_ITEM", itementry, "WHISPER", playerName)
        -- 发送符文查询请求
        SendAddonMessage("GC_C_ItemRunes", uniqueId, "WHISPER", playerName)
    end
end

-- 显示物品信息
local function attachItemTooltip(self)
    local pretext = nil
    if self == GameTooltip then
        pretext = "GameTooltip"
    elseif self == ItemRefTooltip then
        pretext = "ItemRefTooltip"
    elseif self == ShoppingTooltip1 then
        pretext = "ShoppingTooltip1"
    elseif self == ShoppingTooltip2 then
        pretext = "ShoppingTooltip2"
    elseif self == ShoppingTooltip3 then
        pretext = "ShoppingTooltip3"
    end
    
    if not pretext then return end
    
    -- 发送物品查询请求
    sendItemQuery(self)
    
    local _, itemLink = self:GetItem()
    if not itemLink then return end
    
    -- 解析物品链接
    local _,_,_,_, itementry, enchantId, jewelId1, jewelId2, jewelId3, jewelId4, suffixIdl, uniqueId, linkLevel = string.find(itemLink, "|?c?f?f?(%x*)|?H?([^:]*):?(%d*):?(%d*):?(%d*):?(%d*):?(%d*):?(%d*):?(%-?%d*):?(%-?%d*):?(%d*):?(%d*):?(%-?%d*)|?h?%[?([^%[%]]*)%]?|?h?|?r?")
    
    if not itementry then return end
    
    local itemId = tonumber(itementry)
    local uniqueIdNum = tonumber(uniqueId)
    
    -- 处理物品信息
    local suffixId = uniqueIdNum
    
    -- 显示物品信息
    if itemInfo[suffixId] then
        -- 显示随机附魔信息
        local itemInfoData = itemInfo[suffixId]
        if itemInfoData.enchantInfo and itemInfoData.enchantInfo ~= "" then
            -- 找到需要等级的文本框
            local requiredLevelText = nil
            for i = 1, 20 do
                local textFrame = _G[pretext .. "TextLeft" .. i]
                if textFrame then
                    local text = textFrame:GetText()
                    if text and string.find(text, "需要等级") then
                        requiredLevelText = textFrame
                        break
                    end
                end
            end
            
            if requiredLevelText then
                -- 添加随机附魔标题
                requiredLevelText:SetText(requiredLevelText:GetText() .. "\n" .. "|cFFFF0000〓〓〓〓〓〓 随机附魔 〓〓〓〓〓〓|r")
                local enchantIds = splitString(itemInfoData.enchantInfo, ";")
                for _, enchantData in ipairs(enchantIds) do
                    local pipePos = string.find(enchantData, "|")
                    if pipePos then
                        local enchantId = string.sub(enchantData, 1, pipePos - 1)
                        local enchantName = string.sub(enchantData, pipePos + 1)
                        local enchantIdNum = tonumber(enchantId)
                        if enchantIdNum then
                            -- 优先使用服务端返回的附魔名称
                            if enchantName and enchantName ~= "" then
                                requiredLevelText:SetText(requiredLevelText:GetText() .. "\n" .. enchantName)
                            else
                                requiredLevelText:SetText(requiredLevelText:GetText() .. "\n" .. enchantId)
                            end
                        end
                    else
                        local enchantIdNum = tonumber(enchantData)
                        if enchantIdNum then
                            -- 直接显示附魔ID
                            requiredLevelText:SetText(requiredLevelText:GetText() .. "\n" .. enchantData)
                        end
                    end
                end
            else
                -- 如果没有找到需要等级文本框，就显示在提示框的最下面
                -- 添加随机附魔标题
                self:AddLine("|cFFFF0000〓〓〓〓〓〓 随机附魔 〓〓〓〓〓〓|r")
                local enchantIds = splitString(itemInfoData.enchantInfo, ";")
                for _, enchantData in ipairs(enchantIds) do
                    local pipePos = string.find(enchantData, "|")
                    if pipePos then
                        local enchantId = string.sub(enchantData, 1, pipePos - 1)
                        local enchantName = string.sub(enchantData, pipePos + 1)
                        local enchantIdNum = tonumber(enchantId)
                        if enchantIdNum then
                            -- 优先使用服务端返回的附魔名称
                            if enchantName and enchantName ~= "" then
                                self:AddLine(enchantName)
                            else
                                self:AddLine(enchantId)
                            end
                        end
                    else
                        local enchantIdNum = tonumber(enchantData)
                        if enchantIdNum then
                            -- 直接显示附魔ID
                            self:AddLine(enchantData)
                        end
                    end
                end
            end
        end
    end
    
    -- 显示物品法术信息
    if itemSpellData[suffixId] then
        local ItemSpellNotic = _G[pretext .. "TextLeft" .. 1]
        if ItemSpellNotic then
            ItemSpellNotic:SetText(ItemSpellNotic:GetText() .. "\n" .. itemSpellData[suffixId])
        end
    end
    
    -- 显示物品符文信息
    -- 不显示"符文·"，直接显示符文内容
    if itemFGRunes[suffixId] then
        local FGrunesText = _G[pretext .. "TextLeft" .. 2]
        if FGrunesText then
            FGrunesText:SetText(FGrunesText:GetText() .. "\n" .. itemFGRunes[suffixId])
        end
    end
    
    -- 显示物品符文类型信息
    if itemFGRunesItem[itemId] then
        local FGrunesItemText = _G[pretext .. "TextLeft" .. 2]
        if FGrunesItemText then
            FGrunesItemText:SetText(FGrunesItemText:GetText() .. "\n" .. itemFGRunesItem[itemId])
        end
    end
    
    -- 显示物品符文插槽信息
    if itemRuneSlot[suffixId] then
        local slot = itemRuneSlot[suffixId]
        local maxslot = itemRuneMaxSlot[suffixId]
        self:AddLine("|cFFFE8252〓〓〓〓〓符文插槽 ：" .. slot .. "/" .. maxslot .. "〓〓〓〓〓")
        self:AddLine(" ")
        self:AddLine(" ")
    end
    
    -- 显示物品符文效果信息
    -- 已删除符文组合显示
    --[[
    if itemRuneEffects[suffixId] then
        self:AddLine("|cFFFE8252〓〓〓〓〓〓 符文组合 〓〓〓〓〓〓")
        for _, effect in ipairs(itemRuneEffects[suffixId]) do
            local spellLink = GetSpellLink(tonumber(effect))
            if spellLink then
                self:AddLine("|cFF5EAED1·" .. spellLink .. "|r")
            end
            local spellName, _, _, _, _, _, spellId = GetSpellInfo(tonumber(effect))
            if spellName then
                local spellDesc = GetSpellDescription(spellId)
                if spellDesc then
                    self:AddLine(spellDesc)
                end
            end
        end
    end
    ]]
    
    -- 显示物品隐藏属性信息
    local attributes = itemHiddenAttributes[itemId]
    if attributes then
        -- 分割隐藏属性信息
        local attrList = splitString(attributes, ";")
        
        -- 显示隐藏属性信息
        if #attrList > 0 then
            -- 清空提示框并重新设置物品
            local name, link = self:GetItem()
            if name and link then
                local itemId = tonumber(link:match("item:(%d+)") or "0")
                self:ClearLines()
                self:SetItemByID(itemId)
                
                -- 添加隐藏属性信息
                for _, attr in ipairs(attrList) do
                    -- 移除首尾空格
                    attr = string.trim(attr)
                    if attr ~= "" then
                        self:AddLine(attr)
                    end
                end
                
                -- 强制更新提示框
                self:Show()
            end
        end
    end
end

-- 注册提示框事件
GameTooltip:HookScript("OnTooltipSetItem", attachItemTooltip)
ShoppingTooltip1:HookScript("OnTooltipSetItem", attachItemTooltip)
ShoppingTooltip2:HookScript("OnTooltipSetItem", attachItemTooltip)
ShoppingTooltip3:HookScript("OnTooltipSetItem", attachItemTooltip)
ItemRefTooltip:HookScript("OnTooltipSetItem", attachItemTooltip)

-- 确保插件加载
MshzCore:Show()