#include "pch.h"

#include "Events/AnimationEventHandler.h"
#include "Registry/RuntimeCache.h"

namespace SG::Events {

    AnimationEventHandler* AnimationEventHandler::GetSingleton() {
        static AnimationEventHandler singleton;
        return std::addressof(singleton);
    }

    RE::BSEventNotifyControl AnimationEventHandler::ProcessEvent(
        const RE::BSAnimationGraphEvent* event,
        RE::BSTEventSource<RE::BSAnimationGraphEvent>*
    ) {
        // Reserved for future animation-driven triggers.
        // Currently not used — all transitions use game-time Delayed calls.
        return RE::BSEventNotifyControl::kContinue;
    }
}
