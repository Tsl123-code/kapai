#ifndef LEVEL_CONFIG_LOADER_H
#define LEVEL_CONFIG_LOADER_H

#include "configs/models/LevelConfig.h"

/**
 * Loads level static config.
 */
class LevelConfigLoader
{
public:
    static LevelConfig loadDefaultLevel();

private:
    static LevelConfig _buildFallbackLevel();
};

#endif
