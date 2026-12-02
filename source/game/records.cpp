#include "game/records.hpp"
#include "engine/save.hpp"

namespace { constexpr char MAGIC[5] = "SNK1"; }

void Records::load() {
    if (!save::read(MAGIC, &best_, sizeof(best_))) best_ = 0;
}

bool Records::submit(u16 score) {
    if (score <= best_) return false;
    best_ = score;
    save::write(MAGIC, &best_, sizeof(best_));
    return true;
}
