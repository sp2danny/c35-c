#include "Combat.h"
#include "Conductor.h"
#include <cassert>
#include <iostream>
struct Step : C35::Sequence {
    int& count;
    bool done = false;
    explicit Step(int& count): count(count) {}
    void Update(int) override { ++count; done = true; }
    bool Done() const override { return done; }
};
int main() {
    std::mt19937 rng(42);
    for (int i=0;i<100;++i) {
        auto r=C35::CombatSystem::Resolve(2,3,4,5,rng);
        assert(r.attackerHP==0 || r.defenderHP==0);
        int a=4,d=5;
        for(auto round:r.rounds) {
            assert((a-round.attackerHP)+(d-round.defenderHP)==1);
            assert(round.attackerHP<=a && round.defenderHP<=d);
            a=round.attackerHP; d=round.defenderHP;
        }
        assert(a==r.attackerHP && d==r.defenderHP);
    }
    bool rejected=false;
    try { C35::CombatSystem::Resolve(0,0,1,1,rng); } catch(const std::invalid_argument&) { rejected=true; }
    assert(rejected);
    C35::Conductor c; int count=0;
    c.Enqueue(std::make_unique<Step>(count)); c.Enqueue(std::make_unique<Step>(count));
    c.Update(10); assert(count==1 && c.Busy());
    c.Update(10); assert(count==2 && !c.Busy());
    std::cout << "Core tests passed\n";
}
