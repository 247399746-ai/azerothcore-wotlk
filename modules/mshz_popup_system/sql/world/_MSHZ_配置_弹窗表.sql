-- ====================================================================================--
-- MySQL Table Structure for MSHZ Popup System
-- ====================================================================================--

-- Delete existing table
DROP TABLE IF EXISTS `_MSHZ_配置_弹窗表`;

-- Create popup system table
CREATE TABLE `_MSHZ_配置_弹窗表` (
    `弹窗ID` INT UNSIGNED NOT NULL AUTO_INCREMENT COMMENT '弹窗唯一标识符',
    `图标` VARCHAR(255) NOT NULL DEFAULT '' COMMENT '图标BLP路径',
    `弹窗描述` TEXT NOT NULL COMMENT '弹窗描述文本',
    `GM命令` TEXT NOT NULL COMMENT '点击确定后执行的GM命令',
    PRIMARY KEY (`弹窗ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='MSHZ弹窗系统配置表';

-- ====================================================================================--
-- Sample Data
-- ====================================================================================

-- Example 1: Basic popup
REPLACE INTO `_MSHZ_配置_弹窗表` (`弹窗ID`, `图标`, `弹窗描述`, `GM命令`) VALUES
(1, 'Interface\\AddOns\\ClientUI\\Icons\\MSHZ.BLP', '确定要执行此操作吗？', '.say 操作已执行');

-- Example 2: Advanced popup
REPLACE INTO `_MSHZ_配置_弹窗表` (`弹窗ID`, `图标`, `弹窗描述`, `GM命令`) VALUES
(2, 'Interface\\AddOns\\ClientUI\\Icons\\MSHZ.BLP', '确定要学习专业技能吗？', '.profession addprofession 171');

-- Example 3: Basic popup
REPLACE INTO `_MSHZ_配置_弹窗表` (`弹窗ID`, `图标`, `弹窗描述`, `GM命令`) VALUES
(3, 'Interface\\AddOns\\ClientUI\\Icons\\MSHZ.BLP', '确定要重置天赋吗？', '.reset talents');

-- 转职功能弹窗配置
REPLACE INTO `_MSHZ_配置_弹窗表` (`弹窗ID`, `图标`, `弹窗描述`, `GM命令`) VALUES
(100, 'Interface\\Icons\\Achievement_Character_Tauren', '确定要转职吗？转职后将重置所有天赋和技能，部分装备可能无法使用。', '.转职'),
(200, 'Interface\\Icons\\Achievement_Character_Human_Female', '确定要修改名字吗？修改名字需要重新登录角色。', '.character rename'),
(201, 'Interface\\Icons\\Achievement_Character_Bloodelf_Female', '确定要修改种族吗？修改种族需要重新登录角色。', '.character changerace'),
(202, 'Interface\\Icons\\Spell_Holy_WordFortitude', '确定要重置天赋吗？所有天赋点将被重置。', '.reset talents'),
(203, 'Interface\\Icons\\Ability_DualWield', '确定要学习所有武器技能吗？', '.maxskill');

-- ====================================================================================--
-- Usage Instructions
-- ====================================================================================
--
-- To use the popup system:
-- 1. Execute this SQL file in your world database
-- 2. Add popup configurations to the _MSHZ_配置_弹窗表 table
-- 3. In the _mshz_功能配置 table, set the 弹窗ID field to the ID of the popup you want to use
-- 4. When a player triggers a function, the popup will be displayed
-- 5. When the player confirms, the GM command will be executed
--