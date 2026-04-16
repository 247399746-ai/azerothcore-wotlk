-- MshzCore.lua
-- 隐藏属性显示插件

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

-- 事件处理函数
MshzCore:SetScript("OnEvent", function(self, event, ...)
    if event == "PLAYER_LOGIN" then
        -- 为物品提示框添加钩子
        GameTooltip:HookScript("OnTooltipSetItem", function(tooltip, ...)
            local name, link = tooltip:GetItem()
            if name and link then
                -- 解析超链接，获取物品ID
                local itemId = tonumber(link:match("item:(%d+)") or "0")
                if itemId > 0 then
                    -- 检查缓存是否存在
                    if itemHiddenAttributes[itemId] then
                        -- 使用缓存的信息
                        showItemHiddenAttributes(tooltip, itemId)
                    else
                        -- 向服务器发送请求，获取最新的隐藏属性信息
                        SendAddonMessage("MSHZ_GC", "GC_C_ITEM_HIDDEN_ATTR " .. itemId, "WHISPER", UnitName("player"))
                    end
                end
            end
        end)
    elseif event == "CHAT_MSG_ADDON" then
        local prefix, msg, channel, sender = ...
        if prefix == "GC_S_ITEM_HIDDEN_ATTR" then
            -- 解析物品ID和隐藏属性信息
            local parts = splitString(msg, " ")
            if #parts >= 2 then
                local itemId = tonumber(parts[1])
                if itemId then
                    -- 合并剩余部分作为属性信息
                    local attributesStr = table.concat(parts, " ", 2)
                    -- 存储隐藏属性信息
                    itemHiddenAttributes[itemId] = attributesStr
                end
            end
        end
    end
end)

-- 显示物品隐藏属性信息
function showItemHiddenAttributes(tooltip, itemId)
    local attributes = itemHiddenAttributes[itemId]
    if attributes then
        -- 分割隐藏属性信息
        local attrList = splitString(attributes, ";")
        
        -- 显示隐藏属性信息
        if #attrList > 0 then
            -- 清空提示框并重新设置物品
            local name, link = tooltip:GetItem()
            if name and link then
                local itemId = tonumber(link:match("item:(%d+)") or "0")
                tooltip:ClearLines()
                tooltip:SetItemByID(itemId)
                
                -- 添加隐藏属性信息
                for _, attr in ipairs(attrList) do
                    -- 移除首尾空格
                    attr = string.trim(attr)
                    if attr ~= "" then
                        tooltip:AddLine(attr)
                    end
                end
                
                -- 强制更新提示框
                tooltip:Show()
            end
        end
    end
end

-- 确保插件加载
MshzCore:Show()