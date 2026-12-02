#include "engine/scene.hpp"

void SceneManager::update(const Input& in) {
    if (Scene* s = top()) s->update(in);   // aggiorna solo la scena in cima
    apply();
}

void SceneManager::apply() {
    const Op op = pending_;
    pending_ = Op::None;
    switch (op) {
    case Op::None: break;
    case Op::Push:
        if (depth_ < MAX_DEPTH) { stack_[depth_++] = target_; target_->enter(); }
        break;
    case Op::Pop:
        if (depth_) {
            stack_[--depth_]->exit();
            if (Scene* s = top()) s->resume();
        }
        break;
    case Op::Replace:
        while (depth_) stack_[--depth_]->exit();
        stack_[depth_++] = target_;
        target_->enter();
        break;
    }
}
