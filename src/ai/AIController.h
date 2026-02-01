#pragma once

#include "AIStrategy.h"
#include "BeginnerAI.h"
#include "IntermediateAI.h"
#include "AdvancedAI.h"
#include "../core/Types.h"
#include "../core/GameEngine.h"
#include <memory>

namespace AirHockey {

class AIController {
private:
    std::unique_ptr<AIStrategy> strategy;
    AILevel currentLevel;

public:
    AIController() : currentLevel(AILevel::Intermediate) {
        setLevel(AILevel::Intermediate);
    }

    void setLevel(AILevel level) {
        currentLevel = level;

        switch (level) {
            case AILevel::Beginner:
                strategy = std::make_unique<BeginnerAI>();
                break;
            case AILevel::Intermediate:
                strategy = std::make_unique<IntermediateAI>();
                break;
            case AILevel::Advanced:
                strategy = std::make_unique<AdvancedAI>();
                break;
        }
    }

    void update(GameEngine& engine, float dt) {
        if (!strategy) return;

        const Puck& puck = engine.getPuck();
        const Mallet& cpuMallet = engine.getCPUMallet();

        // 目標位置を計算
        Vector2D target = strategy->calculateTargetPosition(puck, cpuMallet, dt);

        // ゲームエンジンに目標位置を設定
        engine.setCPUMalletTarget(target.x, target.y);

        // マレットを移動
        engine.updateCPUMallet(strategy->getMoveSpeed(), dt);
    }

    AILevel getCurrentLevel() const {
        return currentLevel;
    }
};

} // namespace AirHockey
