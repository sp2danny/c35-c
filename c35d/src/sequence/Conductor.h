
#pragma once

#include "pch.hpp"

namespace C35 {

class Sequence
{
public:
    virtual ~Sequence() = default;
    virtual void Update(int ms) = 0;
    virtual bool Done() const = 0;
};

class Conductor
{
public:
    void Enqueue(std::unique_ptr<Sequence> sequence) {
        if (!sequence) throw std::invalid_argument("Null sequence");
        queue.push_back(std::move(sequence));
    }
    void Update(int ms) {
        if (queue.empty()) return;
        if (!queue.front()->Done()) queue.front()->Update(ms);
        if (queue.front()->Done()) queue.pop_front();
    }
    bool Busy() const { return !queue.empty(); }
    void Clear() { queue.clear(); }
private:
    std::deque<std::unique_ptr<Sequence>> queue;
};

inline Conductor conductor;

}
