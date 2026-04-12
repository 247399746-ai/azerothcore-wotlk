-- 删除已存在的表
DROP TABLE IF EXISTS `_MSHZ_物品前缀`;

-- 创建物品前缀配置表
CREATE TABLE `_MSHZ_物品前缀` (
  `id` INT UNSIGNED NOT NULL AUTO_INCREMENT COMMENT '自主ID',
  `物品ID` INT UNSIGNED NOT NULL COMMENT '物品ID',
  `前缀` VARCHAR(255) NOT NULL COMMENT '物品前缀文本',
  `技能ID` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT '自动学习的技能ID',
  PRIMARY KEY (`id`),
  UNIQUE KEY `物品ID` (`物品ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='物品前缀配置表';

-- 插入示例数据
INSERT INTO `_MSHZ_物品前缀` (`物品ID`, `前缀`, `技能ID`) VALUES
(51858, '|cFF00FFFF[稀有]|r', 0),
(51859, '|cFF00FF00[优质]|r', 0),
(51860, '|cFFFF0000[传说]|r', 0);