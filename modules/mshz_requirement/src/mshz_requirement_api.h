/*
 * Copyright (C) 2026 AzerothCore <https://github.com/azerothcore/azerothcore-wotlk>
 * 
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 * 
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
 * for more details.
 * 
 * You should have received a copy of the GNU Affero General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef MSHZ_REQUIREMENT_API_H
#define MSHZ_REQUIREMENT_API_H

#include "mshz_requirement.h"

class MSHZRequirementAPI
{
public:
    MSHZRequirementAPI();
    ~MSHZRequirementAPI();
    
    static MSHZRequirementAPI* instance();

    // API: 检查玩家是否满足需求
    bool CheckRequirement(Player* player, uint32 reqId, uint32 count = 1, bool notice = true);
    
    // API: 扣除玩家资源
    void DeductResources(Player* player, uint32 reqId, uint32 count = 1, uint32 expItemId = 0);
    
    // API: 生成需求提示信息
    std::string GenerateNotice(Player* player, uint32 reqId, std::string generalText, std::string text, uint32 count = 1, uint32 chance = 100, uint32 vipRateType = 0, uint32 hrRateType = 0);
    
    // API: 获取金币消耗
    uint32 GetGoldCost(uint32 reqId, uint32 count = 1);
    
    // API: 获取需求描述
    std::string GetRequirementDescription(uint32 reqId, Player* player, uint32 count = 1);
    
    // API: 检查需求模板是否存在
    bool IsRequirementExist(uint32 reqId);
    
    // API: 重新加载配置
    void ReloadConfig();

private:
    void Initialize();
    
    MSHZRequirement* requirement;
    bool initialized;
};

#define sMSHZRequirementAPI MSHZRequirementAPI::instance()

#endif // MSHZ_REQUIREMENT_API_H