#include <Geode/Geode.hpp>

using namespace geode::prelude;

// Initial load hook. Gameplay recording and the pause-menu UI are added
// in subsequent implementation steps after the 2.2091 hooks are verified.
$on_mod(Loaded) {
    log::info("MaxFrame Analyzer loaded (Geode 6 / GD 2.2091 target).");
}
