# CMakeLists.txt
# 
# This file is part of the AzerothCore Project.
# 
# This file is free software; as a special exception the author gives
# unlimited permission to copy and/or distribute it, with or without
# modifications, as long as this notice is preserved.
# 
# This program is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY, without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
# 
# For more information, see the LICENSE file.

# Set the module linkage type
# Options: static, dynamic, default
set(MODULE_MSHZ_CUSTOM_FUNCTIONS static)

# Add include directory for mshz_requirement module
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/../mshz_requirement/src
)