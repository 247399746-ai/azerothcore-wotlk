-- MSHZ随机附魔系统 - 世界库表结构

-- 随机附魔配置表（关联Spell.dbc）
CREATE TABLE IF NOT EXISTS `_MSHZ_配置_随机附魔` (
    `附魔组ID` INT UNSIGNED NOT NULL COMMENT '用于分组和限制',
    `附魔ID` INT UNSIGNED NOT NULL COMMENT 'Spell.dbc中的真实附魔ID',
    `附魔名称` VARCHAR(255) NOT NULL COMMENT '附魔的名称',
    `概率` FLOAT NOT NULL DEFAULT 1.0 COMMENT '在该组内被随机选中的概率',
    `最大数量` INT UNSIGNED NOT NULL DEFAULT 5 COMMENT '该组附魔的最大数量限制',
    PRIMARY KEY (`附魔组ID`, `附魔ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- 提取与覆盖配置表（控制哪些物品可以提取/覆盖）
CREATE TABLE IF NOT EXISTS `_MSHZ_配置_提取与覆盖` (
    `物品ID` INT UNSIGNED NOT NULL COMMENT '物品ID',
    `附魔组ID` INT UNSIGNED NOT NULL DEFAULT 1 COMMENT '附魔组ID，用于指定物品使用哪个附魔组',
    `是否可提取` TINYINT(1) NOT NULL DEFAULT 1 COMMENT '是否可以提取附魔',
    `是否可附魔` TINYINT(1) NOT NULL DEFAULT 1 COMMENT '是否可以覆盖附魔',
    PRIMARY KEY (`物品ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- 提取道具配置表
CREATE TABLE IF NOT EXISTS `_MSHZ_配置_提取道具` (
    `提取道具ID` INT UNSIGNED NOT NULL COMMENT '提取道具ID',
    `提取类型` ENUM('single', 'all') NOT NULL DEFAULT 'single' COMMENT 'single=单条提取, all=全部提取',
    `提取成功率` FLOAT NOT NULL DEFAULT 0.8 COMMENT '从装备提取附魔的成功率',
    `覆盖成功率` FLOAT NOT NULL DEFAULT 0.7 COMMENT '覆盖附魔到装备的成功率',
    PRIMARY KEY (`提取道具ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- 全局配置表
CREATE TABLE IF NOT EXISTS `_MSHZ_配置_全局设置` (
    `每件装备最大附魔数量` INT UNSIGNED NOT NULL DEFAULT 5 COMMENT '每件装备最多拥有的附魔条数',
    `每件装备最小附魔数量` INT UNSIGNED NOT NULL DEFAULT 1 COMMENT '每件装备最少拥有的附魔条数'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- 插入默认全局配置
INSERT IGNORE INTO `_MSHZ_配置_全局设置` (`每件装备最大附魔数量`, `每件装备最小附魔数量`) VALUES (5, 1);

-- 插入示例数据
-- 随机附魔（按组分类，附魔ID为Spell.dbc中的真实ID）
INSERT IGNORE INTO `_MSHZ_配置_随机附魔` (`附魔组ID`, `附魔ID`, `概率`, `最大数量`) VALUES
(1, 266, 1.0, 5),    -- 邪恶魔法
(1, 267, 1.0, 5),    -- 生命偷取
(1, 284, 1.0, 5),    -- 猫鼬
(2, 18820, 1.0, 5),  -- 强效敏捷
(2, 18821, 1.0, 5);  -- 强效力量

-- 提取与覆盖配置
INSERT IGNORE INTO `_MSHZ_配置_提取与覆盖` (`物品ID`, `附魔组ID`, `是否可提取`, `是否可附魔`) VALUES
(1, 1, 1, 1),
(2, 2, 1, 1);

-- 提取道具配置
INSERT IGNORE INTO `_MSHZ_配置_提取道具` (`提取道具ID`, `提取类型`, `提取成功率`, `覆盖成功率`) VALUES
(100001, 'single', 0.8, 0.7),  -- 单条提取
(100002, 'all', 0.8, 0.7);      -- 全部提取