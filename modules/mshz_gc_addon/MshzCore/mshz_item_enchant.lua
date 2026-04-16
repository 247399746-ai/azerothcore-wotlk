-- MSHZ Item Enchant Display Addon

local MSHZItemEnchant = {}

-- 存储物品附魔数据
local itemEnchantData = {}

-- 调试模式
local debugMode = true

-- 调试输出函数
local function debugPrint(msg)
    if debugMode then
        print("|cffff0000[MSHZ Debug]|r " .. msg)
    end
end

-- 发送物品附魔请求
function MSHZItemEnchant:RequestItemEnchant(itemGuid)
    if itemGuid and itemGuid ~= 0 then
        debugPrint("请求物品附魔数据: " .. itemGuid)
        local message = "GC_C_ITEM_ENCHANT " .. itemGuid
        debugPrint("发送消息内容: " .. message)
        
        -- 尝试使用不同的频道发送消息
        local channels = {"SAY", "PARTY", "GUILD", "RAID", "BATTLEGROUND"}
        for _, channel in ipairs(channels) do
            local success = pcall(function()
                SendAddonMessage("MSHZ", message, channel)
            end)
            if success then
                debugPrint("SendAddonMessage 发送成功 (频道: " .. channel .. ")")
            else
                debugPrint("SendAddonMessage 发送失败 (频道: " .. channel .. ")")
            end
        end
        
        -- 尝试使用 WHISPER 频道发送消息
        local playerName = UnitName("player")
        if playerName then
            local success = pcall(function()
                SendAddonMessage("MSHZ", message, "WHISPER", playerName)
            end)
            if success then
                debugPrint("SendAddonMessage 发送成功 (频道: WHISPER, 目标: " .. playerName .. ")")
            else
                debugPrint("SendAddonMessage 发送失败 (频道: WHISPER, 目标: " .. playerName .. ")")
            end
        end
        
        debugPrint("消息发送完成")
    end
end

-- 处理服务端返回的附魔数据
function MSHZItemEnchant:OnEnchantDataReceived(data)
    debugPrint("收到服务端附魔数据: " .. data)
    local parts = {strsplit(" ", data)}
    debugPrint("数据部分数量: " .. #parts)
    
    if #parts < 2 then 
        debugPrint("数据格式错误，部分数量不足")
        return 
    end
    
    local itemGuid = tonumber(parts[1])
    if not itemGuid or itemGuid == 0 then 
        debugPrint("无效的物品GUID")
        return 
    end
    
    -- 存储附魔数据
    itemEnchantData[itemGuid] = {}
    for i = 2, #parts do
        table.insert(itemEnchantData[itemGuid], tonumber(parts[i]) or 0)
    end
    
    debugPrint("存储物品附魔数据: " .. itemGuid)
    for i, enchantId in ipairs(itemEnchantData[itemGuid]) do
        debugPrint("  槽位 " .. i .. ": " .. enchantId)
    end
    
    -- 更新当前显示的物品提示
    if GameTooltip:IsShown() then
        debugPrint("更新GameTooltip")
        MSHZItemEnchant:UpdateTooltip(GameTooltip)
    end
    
    -- 检查其他tooltip框架
    local tooltips = {AuctionFrameItem, AuctionFrameAuctions, AuctionFrameBids, ShoppingTooltip1, ShoppingTooltip2}
    for _, tooltip in ipairs(tooltips) do
        if tooltip and tooltip:IsShown() then
            debugPrint("更新tooltip框架: " .. (tooltip:GetName() or "未知"))
            MSHZItemEnchant:UpdateTooltip(tooltip)
        end
    end
end

-- 从物品链接中提取GUID
function MSHZItemEnchant:GetItemGuidFromLink(itemLink)
    if not itemLink then return nil end
    
    debugPrint("解析物品链接: " .. itemLink)
    
    -- 解析物品链接
    local parts = {strsplit(":", itemLink)}
    debugPrint("物品链接部分数量: " .. #parts)
    
    -- 打印所有部分，以便调试
    for i, part in ipairs(parts) do
        debugPrint("  部分 " .. i .. ": " .. part)
    end
    
    -- 尝试从物品链接中提取物品ID
    local itemId = tonumber(parts[2])
    if itemId and itemId > 0 then
        debugPrint("从物品链接中提取物品ID: " .. itemId)
        return itemId
    end
    
    -- 尝试使用正则表达式提取物品ID
    itemId = tonumber(itemLink:match("item:(%d+)") or "0")
    if itemId and itemId > 0 then
        debugPrint("使用正则表达式提取物品ID: " .. itemId)
        return itemId
    end
    
    debugPrint("无法从物品链接中提取物品ID")
    return nil
end

-- 更新物品提示
function MSHZItemEnchant:UpdateTooltip(self)
    local tooltip = self or GameTooltip
    if not tooltip then
        debugPrint("UpdateTooltip: tooltip 为 nil")
        return
    end
    
    local tooltipName = tooltip:GetName() or "未知"
    debugPrint("开始更新物品提示，使用框架: " .. tooltipName)
    
    -- 尝试获取物品信息，使用pcall捕获可能的错误
    local success, name, link = pcall(function() return tooltip:GetItem() end)
    if not success then
        debugPrint("GetItem()调用失败: " .. tostring(name))
        return
    end
    
    if not name or not link then
        debugPrint("没有物品信息，name: " .. tostring(name) .. ", link: " .. tostring(link))
        return
    end
    
    debugPrint("找到物品信息: " .. name)
    debugPrint("物品链接: " .. link)
    
    -- 尝试获取标准物品链接
    local itemId = tonumber(link:match("item:(%d+)") or "0")
    if itemId > 0 then
        debugPrint("物品ID: " .. itemId)
        -- 尝试从物品链接中提取GUID
        local itemGuid = MSHZItemEnchant:GetItemGuidFromLink(link)
        if not itemGuid then
            -- 如果无法提取GUID，使用物品ID作为临时GUID
            itemGuid = itemId
            debugPrint("使用物品ID作为临时GUID: " .. itemGuid)
        else
            debugPrint("从物品链接中提取GUID: " .. itemGuid)
        end
        
        -- 检查是否有附魔数据
        if itemEnchantData[itemGuid] then
            local enchants = itemEnchantData[itemGuid]
            local hasEnchants = false
            
            -- 检查是否有非零的附魔
            for _, enchantId in ipairs(enchants) do
                if enchantId > 0 then
                    hasEnchants = true
                    break
                end
            end
            
            if hasEnchants then
                debugPrint("显示附魔效果")
                -- 添加附魔标题
                tooltip:AddLine("\n|cff00ff00随机附魔|r")
                
                -- 添加每个附魔
                for i, enchantId in ipairs(enchants) do
                    if enchantId > 0 then
                        -- 这里需要根据enchantId获取附魔名称和效果
                        -- 由于客户端没有直接访问SpellItemEnchantment.dbc的方法
                        -- 我们使用占位符，实际使用时需要从服务端获取详细信息
                        tooltip:AddLine("|cff00ff00- 附魔效果 " .. i .. "|r")
                    end
                end
                
                tooltip:Show()
            else
                debugPrint("物品没有附魔")
            end
        else
            -- 没有附魔数据，请求获取
            debugPrint("没有附魔数据，请求获取")
            MSHZItemEnchant:RequestItemEnchant(itemGuid)
        end
    else
        debugPrint("无法获取物品ID")
    end
end

-- 注册事件
function MSHZItemEnchant:RegisterEvents()
    -- 监听物品提示显示
    GameTooltip:HookScript("OnTooltipSetItem", function(self)
        MSHZItemEnchant:UpdateTooltip(self)
    end)
    
    -- 监听拍卖行物品提示
    if AuctionFrameItem then
        AuctionFrameItem:HookScript("OnTooltipSetItem", function(self)
            MSHZItemEnchant:UpdateTooltip(self)
        end)
    end
    
    -- 监听拍卖行其他提示框
    if AuctionFrameAuctions then
        AuctionFrameAuctions:HookScript("OnTooltipSetItem", function(self)
            MSHZItemEnchant:UpdateTooltip(self)
        end)
    end
    
    if AuctionFrameBids then
        AuctionFrameBids:HookScript("OnTooltipSetItem", function(self)
            MSHZItemEnchant:UpdateTooltip(self)
        end)
    end
    
    -- 监听购物提示框
    if ShoppingTooltip1 then
        ShoppingTooltip1:HookScript("OnTooltipSetItem", function(self)
            MSHZItemEnchant:UpdateTooltip(self)
        end)
    end
    
    if ShoppingTooltip2 then
        ShoppingTooltip2:HookScript("OnTooltipSetItem", function(self)
            MSHZItemEnchant:UpdateTooltip(self)
        end)
    end
    
    -- 监听插件消息
    RegisterAddonMessagePrefix("MSHZ")
    
    -- 监听聊天消息
    ChatFrame_AddMessageEventFilter("CHAT_MSG_ADDON", function(frame, event, prefix, msg, channel, sender)
        debugPrint("收到插件消息: prefix=" .. (prefix or "nil") .. ", msg=" .. (msg or "nil") .. ", channel=" .. (channel or "nil") .. ", sender=" .. (sender or "nil"))
        if prefix == "MSHZ" then
            -- 尝试使用制表符分割消息
            local opcode, data = strsplit("\t", msg, 2)
            debugPrint("MSHZ消息: opcode=" .. (opcode or "nil") .. ", data=" .. (data or "nil"))
            if opcode == "GC_S_ITEM_ENCHANT" then
                MSHZItemEnchant:OnEnchantDataReceived(data)
                return true
            end
        end
        return false
    end)
    
    -- 监听系统消息
    ChatFrame_AddMessageEventFilter("CHAT_MSG_SYSTEM", function(frame, event, msg)
        if msg and msg:find("MSHZ") then
            debugPrint("收到系统消息: " .. msg)
            return true
        end
        return false
    end)
end

-- 初始化
function MSHZItemEnchant:Initialize()
    MSHZItemEnchant:RegisterEvents()
    print("|cff00ff00MSHZ Item Enchant Display Addon initialized|r")
    debugPrint("调试模式已启用")
end

-- 启动插件
MSHZItemEnchant:Initialize()