#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <array>
#include <cstdint>
#include <string>
#include <vector>

using namespace geode::prelude;

namespace {
    struct InputEvent {
        std::uint64_t frame;
        bool down;
        bool player1;
        int button;
    };

    struct Session {
        PlayLayer* layer = nullptr;
        CCLabelBMFont* overlay = nullptr;
        std::uint64_t frame = 0;
        std::uint64_t jumpPresses = 0;
        std::uint64_t jumpReleases = 0;
        std::uint64_t lastJumpFrame = 0;
        std::vector<InputEvent> events;

        void reset() {
            frame = 0;
            jumpPresses = 0;
            jumpReleases = 0;
            lastJumpFrame = 0;
            events.clear();
            refresh();
        }

        void record(bool down, int button, bool player1) {
            // Geometry Dash button 1 is the primary jump input.
            if (button != 1 || !player1) return;

            events.push_back({frame, down, player1, button});
            if (down) {
                ++jumpPresses;
                lastJumpFrame = frame;
            } else {
                ++jumpReleases;
            }
            refresh();
        }

        void refresh() {
            if (!overlay) return;
            auto message = fmt::format(
                "MAXFRAME  |  FRAME: {}\nJUMP PRESS: {}  RELEASE: {}\nINPUT EVENTS: {}",
                frame, jumpPresses, jumpReleases, events.size()
            );
            overlay->setString(message.c_str());
        }
    };

    Session g_session;
}

class $modify(MaxFramePlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        g_session.layer = this;
        g_session.overlay = CCLabelBMFont::create("MAXFRAME", "bigFont.fnt");
        if (g_session.overlay) {
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            g_session.overlay->setAnchorPoint({0.f, 1.f});
            g_session.overlay->setPosition({12.f, winSize.height - 12.f});
            g_session.overlay->setScale(0.35f);
            g_session.overlay->setOpacity(210);
            this->addChild(g_session.overlay, 1000);
        }
        g_session.reset();
        log::info("MaxFrame Analyzer: recording session initialized.");
        return true;
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        if (g_session.layer == this) g_session.reset();
    }

    void onQuit() {
        if (g_session.layer == this) {
            g_session.layer = nullptr;
            g_session.overlay = nullptr;
        }
        PlayLayer::onQuit();
    }
};

class $modify(MaxFrameGameLayer, GJBaseGameLayer) {
    void update(float dt) {
        GJBaseGameLayer::update(dt);
        if (static_cast<GJBaseGameLayer*>(g_session.layer) == this) {
            ++g_session.frame;
            g_session.refresh();
        }
    }

    void handleButton(bool down, int button, bool isPlayer1) {
        if (static_cast<GJBaseGameLayer*>(g_session.layer) == this) {
            g_session.record(down, button, isPlayer1);
        }
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
    }
};

$on_mod(Loaded) {
    log::info("MaxFrame Analyzer loaded. Input frame recorder is ready.");
}
