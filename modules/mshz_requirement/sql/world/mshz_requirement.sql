-- MSHZ 需求验证模块 SQL
SET NAMES utf8mb4;
USE acore_world;

-- 需求模板表
DROP TABLE IF EXISTS `_MSHZ_模板_需求`;
CREATE TABLE `_MSHZ_模板_需求` (
  `需求模板ID` int unsigned NOT NULL DEFAULT '0',
  `会员等级` int NOT NULL DEFAULT '0' COMMENT '会员等级要求',
  `军衔等级` int NOT NULL DEFAULT '0' COMMENT '军衔等级要求',
  `成就点数` int unsigned NOT NULL DEFAULT '0' COMMENT '成就点数要求',
  `金币数量` int unsigned NOT NULL DEFAULT '0' COMMENT '金币消耗数量',
  `积分数量` int unsigned NOT NULL DEFAULT '0' COMMENT '积分消耗数量',
  `荣誉点数` int unsigned NOT NULL DEFAULT '0' COMMENT '荣誉点数消耗',
  `竞技点数` int unsigned NOT NULL DEFAULT '0' COMMENT '竞技点数消耗',
  `物品ID1` int unsigned NOT NULL DEFAULT '0' COMMENT '物品1 ID',
  `物品数量1` int unsigned NOT NULL DEFAULT '0' COMMENT '物品1 数量',
  `物品ID2` int unsigned NOT NULL DEFAULT '0' COMMENT '物品2 ID',
  `物品数量2` int unsigned NOT NULL DEFAULT '0' COMMENT '物品2 数量',
  `物品ID3` int unsigned NOT NULL DEFAULT '0' COMMENT '物品3 ID',
  `物品数量3` int unsigned NOT NULL DEFAULT '0' COMMENT '物品3 数量',
  `物品ID4` int unsigned NOT NULL DEFAULT '0' COMMENT '物品4 ID',
  `物品数量4` int unsigned NOT NULL DEFAULT '0' COMMENT '物品4 数量',
  `物品ID5` int unsigned NOT NULL DEFAULT '0' COMMENT '物品5 ID',
  `物品数量5` int unsigned NOT NULL DEFAULT '0' COMMENT '物品5 数量',
  `物品ID6` int unsigned NOT NULL DEFAULT '0' COMMENT '物品6 ID',
  `物品数量6` int unsigned NOT NULL DEFAULT '0' COMMENT '物品6 数量',
  `物品ID7` int unsigned NOT NULL DEFAULT '0' COMMENT '物品7 ID',
  `物品数量7` int unsigned NOT NULL DEFAULT '0' COMMENT '物品7 数量',
  `物品ID8` int unsigned NOT NULL DEFAULT '0' COMMENT '物品8 ID',
  `物品数量8` int unsigned NOT NULL DEFAULT '0' COMMENT '物品8 数量',
  `物品ID9` int unsigned NOT NULL DEFAULT '0' COMMENT '物品9 ID',
  `物品数量9` int unsigned NOT NULL DEFAULT '0' COMMENT '物品9 数量',
  `物品ID10` int unsigned NOT NULL DEFAULT '0' COMMENT '物品10 ID',
  `物品数量10` int unsigned NOT NULL DEFAULT '0' COMMENT '物品10 数量',
  `经验数量` int unsigned NOT NULL DEFAULT '0' COMMENT '经验消耗数量',
  `是否在副本` tinyint(1) NOT NULL DEFAULT '0' COMMENT '是否需要在副本中',
  `等级` int NOT NULL DEFAULT '0' COMMENT '等级要求',
  `自定义等级` int NOT NULL DEFAULT '0' COMMENT '自定义等级要求',
  `自定义阵营ID` int NOT NULL DEFAULT '0' COMMENT '自定义阵营要求',
  `GM命令组` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NULL COMMENT 'GM命令组',
  `灵力值` int unsigned NOT NULL DEFAULT '0' COMMENT '灵力值消耗',
  `转生等级` int NOT NULL DEFAULT '0' COMMENT '转生等级要求',
  `地图组` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NULL COMMENT '地图组',
  `技能或光环组` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NULL COMMENT '技能或光环组',
  `任务组` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NULL COMMENT '任务组',
  `成就组` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NULL COMMENT '成就组',
  PRIMARY KEY (`需求模板ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci ROW_FORMAT=DYNAMIC;

-- 示例数据
INSERT INTO `_MSHZ_模板_需求` (`需求模板ID`, `等级`, `金币数量`, `经验数量`) VALUES
(1, 10, 100, 5000),
(2, 20, 200, 10000),
(3, 30, 300, 15000);
