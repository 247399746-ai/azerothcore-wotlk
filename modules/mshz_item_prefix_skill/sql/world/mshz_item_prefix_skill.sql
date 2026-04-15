-- MSHZ物品前缀技能模块数据库表结构
-- 创建时间: 2026-04-12
-- 作者: AzerothCore MSHZ团队

-- 配置表：物品前缀技能配置
DROP TABLE IF EXISTS `_MSHZ_配置_物品前缀技能表`;
CREATE TABLE `_MSHZ_配置_物品前缀技能表` (
    `_ID` INT UNSIGNED NOT NULL AUTO_INCREMENT COMMENT '自增主键',
    `_物品ID` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT '关联item_template表的entry字段',
    `_前缀文本` VARCHAR(255) NOT NULL DEFAULT '' COMMENT '带颜色的前缀文本（支持颜色代码）',
    `_技能ID` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT '关联DBC中的SPELL ID',
    PRIMARY KEY (`_ID`),
    UNIQUE KEY `uk_物品ID` (`_物品ID`),
    KEY `idx_技能ID` (`_技能ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='MSHZ物品前缀技能配置表';

-- 插入示例数据
INSERT INTO `_MSHZ_配置_物品前缀技能表` (`_物品ID`, `_前缀文本`, `_技能ID`) VALUES
(19019, '|cFF00FF00[史诗]|r', 12345),
(19808, '|cFFFF0000[传说]|r', 23456),
(18803, '|cFF00FFFF[稀有]|r', 34567),
(19364, '|cFFFFFF00[英雄]|r', 45678);