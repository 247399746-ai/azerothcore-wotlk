-- 简化版弹窗测试
local MshzPopup = {}

-- 弹窗数据
local popupData = {
    popupId = 0,
    icon = "",
    description = "",
    gmCommands = "",
    requirementId = 0
}

-- 初始化
function MshzPopup:Initialize()
    -- 注册事件
    self:RegisterEvents()
    
    -- 创建弹窗帧
    self:CreatePopupFrame()
end

-- 注册事件
function MshzPopup:RegisterEvents()
    -- 直接注册事件
    local frame = CreateFrame("Frame", "MshzPopupEventFrame")
    
    -- 注册事件
    pcall(frame.RegisterEvent, frame, "CHAT_MSG_SYSTEM")
    pcall(frame.RegisterEvent, frame, "PLAYER_ENTERING_WORLD")
    
    -- 设置事件处理函数
    frame:SetScript("OnEvent", function(self, event, ...)
        if event == "CHAT_MSG_SYSTEM" then
            local message = ...
            if string.find(message, "MSHZ_POPUP") then
                MshzPopup:HandlePopupMessage(message)
            end
        end
    end)
    
    -- 添加聊天消息过滤器，阻止MSHZ_POPUP消息显示在聊天框中
    ChatFrame_AddMessageEventFilter("CHAT_MSG_SYSTEM", function(self, event, message, ...)
        if string.find(message, "MSHZ_POPUP") then
            return true -- 阻止消息显示
        end
        return false -- 允许消息显示
    end)
end

-- 创建弹窗帧
function MshzPopup:CreatePopupFrame()
    -- 创建主帧
    local frame = CreateFrame("Frame", "MshzPopupFrame", UIParent)
    frame:SetSize(400, 250) -- 增大高度以容纳两个按钮
    frame:SetPoint("CENTER", UIParent, "CENTER", 0, 0)
    frame:SetMovable(false) -- 暂时禁用移动功能，确保按钮点击正常
    frame:EnableMouse(false) -- 禁用主帧的鼠标事件，确保按钮能够正常接收点击事件
    frame:SetFrameStrata("FULLSCREEN_DIALOG")
    frame:SetFrameLevel(1000)
    frame:Hide()
    
    -- 设置简单背景
    frame:SetBackdrop({
        bgFile = "Interface/Tooltips/UI-Tooltip-Background",
        edgeFile = "Interface/Tooltips/UI-Tooltip-Border",
        tile = true,
        tileSize = 16,
        edgeSize = 16,
        insets = { left = 4, right = 4, top = 4, bottom = 4 }
    })
    frame:SetBackdropColor(0, 0, 0, 0.9) -- 不透明黑色背景
    
    -- 创建描述文本
    local description = frame:CreateFontString("MshzPopupFrameDescription", "ARTWORK", "GameFontNormal")
    description:SetSize(360, 80)
    description:SetPoint("TOP", frame, "TOP", 0, -20)
    description:SetJustifyH("CENTER")
    description:SetTextColor(1, 1, 1, 1)
    
    -- 创建取消按钮
    local cancelButton = CreateFrame("Button", "MshzPopupFrameCancelButton", frame, "UIPanelButtonTemplate")
    cancelButton:SetSize(100, 30)
    cancelButton:SetPoint("BOTTOM", frame, "BOTTOM", 60, 20)
    cancelButton:SetFrameLevel(9999) -- 确保按钮在最上层
    cancelButton:EnableMouse(true) -- 确保按钮能接收鼠标事件
    cancelButton:RegisterForClicks("AnyUp") -- 注册所有鼠标按钮点击事件
    cancelButton:SetText("取消")
    
    -- 设置取消按钮点击事件
    cancelButton:SetScript("OnClick", function()
        print("取消按钮被点击了") -- 调试信息
        MshzPopup:OnCancel()
    end)
    
    -- 创建确认按钮
    local confirmButton = CreateFrame("Button", "MshzPopupFrameConfirmButton", frame, "UIPanelButtonTemplate")
    confirmButton:SetSize(100, 30)
    confirmButton:SetPoint("BOTTOM", frame, "BOTTOM", -60, 20)
    confirmButton:SetFrameLevel(9999) -- 确保按钮在最上层
    confirmButton:EnableMouse(true) -- 确保按钮能接收鼠标事件
    confirmButton:RegisterForClicks("AnyUp") -- 注册所有鼠标按钮点击事件
    confirmButton:SetText("确定")
    
    -- 设置确认按钮点击事件
    confirmButton:SetScript("OnClick", function()
        print("确认按钮被点击了") -- 调试信息
        MshzPopup:OnConfirm()
    end)
    
    -- 存储引用
    frame.Description = description
    frame.ConfirmButton = confirmButton
    frame.CancelButton = cancelButton
end

-- 处理弹窗消息
function MshzPopup:HandlePopupMessage(message)
    -- 尝试从消息中提取弹窗ID
    local popupId = nil
    local description = ""
    local iconPath = ""
    local gmCommands = ""
    local requirementId = 0
    
    print("接收到弹窗消息: " .. message) -- 调试信息
    
    -- 尝试匹配新格式：MSHZ_POPUP_SHOW|1001|确定要执行吗？|Interface/AddOns/MshzCore/Icons/MSHZ.BLP|坐标 传送 4|1
    local parts = {}
    for part in string.gmatch(message, "([^|]+)") do
        table.insert(parts, part)
    end
    
    print("消息分割后有 " .. #parts .. " 个部分") -- 调试信息
    for i, part in ipairs(parts) do
        print("部分 " .. i .. ": " .. part) -- 调试信息
    end
    
    if #parts >= 4 and parts[1] == "MSHZ_POPUP_SHOW" then
        popupId = tonumber(parts[2])
        description = parts[3]
        iconPath = parts[4]
        
        if #parts >= 5 then
            gmCommands = parts[5]
        end
        
        if #parts >= 6 then
            -- 确保requirementId是一个数字，并且不包含其他字符
            local reqIdStr = parts[6]
            -- 只提取数字部分
            reqIdStr = string.match(reqIdStr, "%d+") or "0"
            requirementId = tonumber(reqIdStr) or 0
        end
    else
        -- 尝试匹配旧格式：MSHZ_POPUP_SHOW{popupId}{description}{iconPath}{gmCommands}
        local popupIdStart, popupIdEnd = string.find(message, "MSHZ_POPUP_SHOW(%d+)")
        if popupIdStart then
            local popupIdStr = string.sub(message, popupIdStart + 14, popupIdEnd) -- 14是"MSHZ_POPUP_SHOW"的长度
            popupId = tonumber(popupIdStr)
            
            -- 提取剩余部分
            local rest = string.sub(message, popupIdEnd + 1)
            
            -- 检查剩余部分是否包含"|"分隔符
            if string.find(rest, "|") then
                local restParts = {}
                for part in string.gmatch(rest, "([^|]+)") do
                    table.insert(restParts, part)
                end
                
                if #restParts >= 1 then
                    description = restParts[1]
                end
                
                if #restParts >= 2 then
                    iconPath = restParts[2]
                end
                
                if #restParts >= 3 then
                    gmCommands = restParts[3]
                end
                
                if #restParts >= 4 then
                    -- 确保requirementId是一个数字，并且不包含其他字符
                    local reqIdStr = restParts[4]
                    -- 只提取数字部分
                    reqIdStr = string.match(reqIdStr, "%d+") or "0"
                    requirementId = tonumber(reqIdStr) or 0
                end
            else
                -- 尝试找到图标路径的位置
                local iconStart = string.find(rest, "Interface/")
                if iconStart then
                    description = string.sub(rest, 1, iconStart - 1)
                    local iconPathAndCommand = string.sub(rest, iconStart)
                    
                    -- 分离图标路径和GM命令（如果有的话）
                    local colonPos = string.find(iconPathAndCommand, ":")
                    if colonPos then
                        iconPath = string.sub(iconPathAndCommand, 1, colonPos - 1)
                        gmCommands = string.sub(iconPathAndCommand, colonPos + 1)
                    else
                        iconPath = iconPathAndCommand
                    end
                end
            end
        end
    end
    
    -- 处理特殊情况
    if gmCommands == "功能 修理" then
        gmCommands = ".修理"
        print("修复修理功能命令: " .. gmCommands) -- 调试信息
    end
    
    print("提取到的参数:") -- 调试信息
    print("popupId: " .. (popupId or "nil")) -- 调试信息
    print("description: " .. description) -- 调试信息
    print("iconPath: " .. iconPath) -- 调试信息
    print("gmCommands: " .. gmCommands) -- 调试信息
    print("requirementId: " .. requirementId) -- 调试信息
    
    -- 如果成功提取到弹窗ID，显示弹窗
    if popupId then
        -- 设置弹窗数据
        popupData.popupId = popupId
        popupData.description = description
        popupData.icon = iconPath
        popupData.gmCommands = gmCommands
        popupData.requirementId = requirementId or 0
        
        -- 显示弹窗
        self:ShowPopup()
    end
end

-- 显示弹窗
function MshzPopup:ShowPopup()
    print("ShowPopup函数被调用") -- 调试信息
    
    local frame = _G["MshzPopupFrame"]
    if frame then
        print("找到弹窗帧") -- 调试信息
        
        -- 重置位置
        frame:ClearAllPoints()
        frame:SetPoint("CENTER", UIParent, "CENTER", 0, 0)
        
        -- 设置描述文本
        if frame.Description then
            frame.Description:SetText(popupData.description)
            print("设置描述文本: " .. popupData.description) -- 调试信息
        end
        
        -- 检查按钮是否存在
        if frame.ConfirmButton then
            print("确认按钮存在") -- 调试信息
        else
            print("确认按钮不存在") -- 调试信息
        end
        
        if frame.CancelButton then
            print("取消按钮存在") -- 调试信息
        else
            print("取消按钮不存在") -- 调试信息
        end
        
        -- 显示弹窗
        frame:Show()
        print("显示弹窗") -- 调试信息
    else
        print("未找到弹窗帧，创建新帧") -- 调试信息
        self:CreatePopupFrame()
        frame = _G["MshzPopupFrame"]
        if frame then
            print("创建弹窗帧成功") -- 调试信息
            
            -- 重置位置
            frame:ClearAllPoints()
            frame:SetPoint("CENTER", UIParent, "CENTER", 0, 0)
            
            -- 设置描述文本
            if frame.Description then
                frame.Description:SetText(popupData.description)
                print("设置描述文本: " .. popupData.description) -- 调试信息
            end
            
            -- 检查按钮是否存在
            if frame.ConfirmButton then
                print("确认按钮存在") -- 调试信息
            else
                print("确认按钮不存在") -- 调试信息
            end
            
            if frame.CancelButton then
                print("取消按钮存在") -- 调试信息
            else
                print("取消按钮不存在") -- 调试信息
            end
            
            -- 显示弹窗
            frame:Show()
            print("显示弹窗") -- 调试信息
        else
            print("创建弹窗帧失败") -- 调试信息
        end
    end
end

-- 隐藏弹窗
function MshzPopup:HidePopup()
    local frame = _G["MshzPopupFrame"]
    if frame then
        frame:Hide()
    end
end

-- 发送插件消息到服务器
function MshzPopup:SendAddonMessage(message)
    -- 使用SendAddonMessage函数发送消息，确保语言类型为LANG_ADDON
    local prefix = "MSHZ"
    local distribution = "WHISPER"
    local target = UnitName("player")
    
    local sendSuccess, sendError = pcall(SendAddonMessage, prefix, message, distribution, target)
    if sendSuccess then
        print("使用SendAddonMessage发送消息成功")
    else
        print("发送失败，尝试使用SendChatMessage")
        -- 尝试使用SendChatMessage发送消息，指定语言类型为ADDON
        local sendSuccess, sendError = pcall(SendChatMessage, message, "SAY", "ADDON")
        if sendSuccess then
            print("使用SendChatMessage发送消息成功")
        else
            print("发送失败，尝试使用/run命令")
            RunScript("SendChatMessage('" .. message .. "', 'SAY', 'ADDON')")
        end
    end
end

-- 点击确认按钮
function MshzPopup:OnConfirm()
    print("OnConfirm函数被调用") -- 调试信息
    
    -- 检查popupData是否存在
    if not popupData then
        print("popupData不存在")
        return
    end
    
    -- 使用竖线作为分隔符，与服务器端保持一致
    local popupId = popupData.popupId
    local gmCommands = popupData.gmCommands or ""
    local requirementId = popupData.requirementId or 0
    
    -- 打印原始的gmCommands值
    print("原始GM命令: " .. gmCommands) -- 调试信息
    print("原始GM命令长度: " .. string.len(gmCommands)) -- 调试信息
    
    -- 清理GM命令中的特殊字符，确保消息格式正确
    gmCommands = string.gsub(gmCommands, "\n", "")
    gmCommands = string.gsub(gmCommands, "\r", "")
    gmCommands = string.gsub(gmCommands, "\t", "")
    
    print("弹窗ID: " .. tostring(popupId)) -- 调试信息
    print("GM命令: " .. gmCommands) -- 调试信息
    print("GM命令长度: " .. string.len(gmCommands)) -- 调试信息
    print("GM命令字节数: " .. string.byte(gmCommands, -1)) -- 调试信息
    print("需求ID: " .. tostring(requirementId)) -- 调试信息
    
    -- 构建完整的确认消息
    local confirmMessage = "MSHZ_POPUP_CONFIRM|" .. tostring(popupId) .. "|" .. gmCommands .. "|" .. tostring(requirementId)
    print("发送确认消息: " .. confirmMessage)
    print("确认消息长度: " .. string.len(confirmMessage)) -- 调试信息
    
    -- 直接打印所有参数，确保它们的值正确
    print("构建确认消息时的参数:")
    print("  MSHZ_POPUP_CONFIRM: " .. "MSHZ_POPUP_CONFIRM")
    print("  popupId: " .. tostring(popupId))
    print("  gmCommands: " .. gmCommands)
    print("  requirementId: " .. tostring(requirementId))
    
    -- 使用SendAddonMessage函数发送消息，避免字符串转义问题
    MshzPopup:SendAddonMessage(confirmMessage)
    print("消息发送完成") -- 调试信息
    
    -- 隐藏弹窗
    print("隐藏弹窗") -- 调试信息
    MshzPopup:HidePopup()
end

-- 点击取消按钮
function MshzPopup:OnCancel()
    print("OnCancel函数被调用") -- 调试信息
    
    -- 使用竖线作为分隔符，与服务器端保持一致
    local popupId = popupData.popupId
    local cancelMessage = "MSHZ_POPUP_CANCEL|" .. popupId
    
    print("发送取消消息: " .. cancelMessage) -- 调试信息
    
    -- 发送取消消息到服务器
    MshzPopup:SendAddonMessage(cancelMessage)
    
    -- 隐藏弹窗
    print("隐藏弹窗") -- 调试信息
    MshzPopup:HidePopup()
end

-- 初始化插件
MshzPopup:Initialize()