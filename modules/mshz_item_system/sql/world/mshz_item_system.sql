-- MSHZ物品系统 - 装备配置关联表
DROP TABLE IF EXISTS `_MSHZ_配置_装备配置关联`;
CREATE TABLE `_MSHZ_配置_装备配置关联` (
  `物品ID` int(10) unsigned NOT NULL,
  `隐藏属性ID` varchar(255) DEFAULT '',
  `套装ID` int(10) unsigned DEFAULT 0,
  `附魔组合ID` int(10) unsigned DEFAULT 0,
  `共鸣ID` int(10) unsigned DEFAULT 0,
  `前缀` varchar(50) DEFAULT '',
  PRIMARY KEY (`物品ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='装备配置关联表';

-- 插入示例数据
INSERT INTO `_MSHZ_配置_装备配置关联` (`物品ID`, `隐藏属性ID`, `套装ID`, `附魔组合ID`, `共鸣ID`, `前缀`) VALUES
(25, '1,2,3', 1, 1, 1, '|cFF00FF00[优质]|r'),
(51858, '4,5', 2, 2, 2, '|cFF00FFFF[稀有]|r'),
(38082, '6', 3, 3, 3, '|cFFFF0000[元神]|r');