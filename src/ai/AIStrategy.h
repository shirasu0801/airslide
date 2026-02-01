#pragma once

#include "../physics/Vector2D.h"
#include "../entities/Puck.h"
#include "../entities/Mallet.h"

namespace AirHockey {

class AIStrategy {
public:
    virtual ~AIStrategy() = default;

    // 目標位置を計算
    virtual Vector2D calculateTargetPosition(
        const Puck& puck,
        const Mallet& cpuMallet,
        float dt
    ) = 0;

    // 移動速度を取得
    virtual float getMoveSpeed() const = 0;

    // 反応遅延を取得
    virtual float getReactionDelay() const = 0;
};

} // namespace AirHockey
