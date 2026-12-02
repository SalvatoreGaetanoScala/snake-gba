// scene.hpp — Gestore di scene a pila (Title, Play, Pause sopra Play, ...).
// Le scene sono oggetti statici: nessuna allocazione. Le richieste di cambio
// vengono applicate a fine frame, mai a metà di un update().
#pragma once
#include "engine/input.hpp"

class Scene {
public:
    virtual void enter() {}             // diventa attiva (push o replace)
    virtual void exit() {}              // viene tolta
    virtual void resume() {}            // torna in cima dopo il pop di un overlay
    virtual void update(const Input& in) = 0;
protected:
    ~Scene() = default;
};

class SceneManager {
public:
    static constexpr int MAX_DEPTH = 4;

    void push(Scene* s)    { pending_ = Op::Push; target_ = s; }
    void pop()             { pending_ = Op::Pop; target_ = nullptr; }
    void replaceAll(Scene* s) { pending_ = Op::Replace; target_ = s; }

    void update(const Input& in);
    Scene* top() const { return depth_ ? stack_[depth_ - 1] : nullptr; }

private:
    enum class Op : u8 { None, Push, Pop, Replace };
    void apply();
    Scene* stack_[MAX_DEPTH] = {};
    int depth_ = 0;
    Op pending_ = Op::None;
    Scene* target_ = nullptr;
};
