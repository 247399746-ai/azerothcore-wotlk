-- MSHZ随机附魔系统 - 角色库表结构

-- 玩家附魔数据存储表
CREATE TABLE IF NOT EXISTS `characters_mshz_enchant_data` (
    `guid` INT UNSIGNED NOT NULL,
    `enchantId` INT UNSIGNED NOT NULL,
    `count` INT UNSIGNED NOT NULL DEFAULT 1,
    PRIMARY KEY (`guid`, `enchantId`),
    FOREIGN KEY (`guid`) REFERENCES `characters` (`guid`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;