1，功能加到我们的核心D:\AzerothCore\azerothcore-wotlk\modules内，生成一个单独的模块
2，严格遵守azerothcore-wotlk可用的风格逻辑，使用C++20风格，例如占位符%s,%u 要使用新的占位符｛｝
3，在创建SQL表的时候，生成角色库的表和世界库的表要分开创建，在世界库和角色库的表名字要以_MSHZ_为前缀的中文，具体分清楚每个表是做什么的，比如配置基础内容的，命名就是_MSHZ_配置_XXX表，表里面的列要翻译成中文,
4，建立统一的API接口
5，D:\AzerothCore\azerothcore-wotlk\modules\mshz_custom_functions查看功能模块是如何配置CMake构建的，和使用什么样的API接口