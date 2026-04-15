-- SQL for MSHZ Coordinates Module (World Database)

-- 删除已存在的表
DROP TABLE IF EXISTS `_MSHZ_配置_坐标点表`;

-- 创建坐标点配置表（世界库）
CREATE TABLE `_MSHZ_配置_坐标点表` (
  `坐标ID` INT UNSIGNED NOT NULL AUTO_INCREMENT,
  `坐标名称` VARCHAR(100) NOT NULL,
  `地图ID` INT UNSIGNED NOT NULL,
  `X坐标` FLOAT NOT NULL,
  `Y坐标` FLOAT NOT NULL,
  `Z坐标` FLOAT NOT NULL,
  `方向` FLOAT NOT NULL DEFAULT 0,
  `备注` VARCHAR(255) DEFAULT NULL,
  PRIMARY KEY (`坐标ID`),
  UNIQUE KEY `坐标名称` (`坐标名称`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='MSHZ坐标点配置表';

-- 插入一些示例数据
INSERT INTO `_MSHZ_配置_坐标点表` (`坐标名称`, `地图ID`, `X坐标`, `Y坐标`, `Z坐标`, `方向`) VALUES
('暴风城', 0, -8949.68, 624.47, 94.05, 0),
('奥格瑞玛', 1, -1271.53, -4823.84, 90.58, 0),
('达拉然', 571, 5805.9, 624.8, 647.2, 0);
