-- MSHZ Custom Functions Table
SET NAMES utf8mb4;
USE acore_world;

-- Drop existing table if it exists
DROP TABLE IF EXISTS `_MSHZ_配置_功能表`;

-- Create new table
CREATE TABLE `_MSHZ_配置_功能表` (
  `类型` enum('Item','NPC','GameObject') CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL DEFAULT 'Item' COMMENT '支持物品、生物或物体',
  `生物物品或物体ID` int unsigned NOT NULL DEFAULT '0',
  `菜单ID` int unsigned NOT NULL DEFAULT '0',
  `上级菜单ID` int NOT NULL DEFAULT '0',
  `阵营` enum('联盟','部落','中立') CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL DEFAULT '中立',
  `功能选择` enum('无','返回主菜单','角色修改名字','角色修改种族','角色修改阵营','角色修改外观','角色重置天赋','角色武器技能全满','积分查询','积分领取制作中','脱离战斗','泡点','活动列表','军衔','招募','任务完成','会员','会员定点','重置特定副本','专业秒升','专业新增','重置日常任务','重置所有副本','绑定炉石点','传送','修理','银行','邮箱','转职','兑换码','抽奖制作中','斗气制作中','秒升角色等级','物品解绑','刷新附魔','提取宝石','一命挑战','附魔提取覆盖','npc商城','商城','综合职业训练师','双天赋','装备重命名') CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL DEFAULT '无',
  `需求模板ID` int unsigned NOT NULL DEFAULT '0' COMMENT '需求模板表中ID',
  `奖励模板ID` int unsigned NOT NULL DEFAULT '0' COMMENT '奖励模板表中ID',
  `GM命令组` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NULL COMMENT '点击该菜单调用的GM命令',
  `小图标ID` int unsigned NOT NULL DEFAULT '0' COMMENT '菜单前的小图标类型，常见小图标说明 0 - 白色聊天气泡 1 - 黄色袋子 2 - 飞行管理 3 - 书籍 4 -金色 齿轮 6 - 金币袋子 7 - 信息气泡 9 - 战斗 10 - 黄点',
  `大图标` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NULL COMMENT '例如Achievement_BG_winSOA.blp:28:28:0:0',
  `菜单文本` text CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NULL,
  `弹窗ID` int unsigned NOT NULL DEFAULT '0' COMMENT '弹窗配置表中的弹窗ID，当ReqId存在时，优先弹需求框，弹窗ID不为0时，弹提示框。ReqId不存在且弹窗ID为0，不弹窗',
  `战斗中可见` enum('是','否') CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci NOT NULL DEFAULT '否',
  PRIMARY KEY (`生物物品或物体ID`, `菜单ID`, `上级菜单ID`, `类型`, `功能选择`) USING btree
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci ROW_FORMAT=DYNAMIC;