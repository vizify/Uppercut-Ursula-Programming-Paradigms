
from abc import ABC, abstractmethod
from typing import Any

class Attack(ABC):
    def __init__(self, p=0):
        self.power = p

    def getDamage(self, caster: Any, target: Any):
        if self.power == 0:
            return 0
        P = float(self.power)
        A = float(caster.atk.current(caster))
        La = int(caster.level)
        D = float(target.defense.current(target))
        Ld = float(target.level)
        Lm = (La + Ld)/2
        return max(int(P * (A * La - D * Ld) / (100 * Lm), 0)) + 1
    
    def execute(self, caster: Any, target: Any):
        dmg = self.getDamage(caster, target)
        if not caster.stunnded:
            target.hp.modify(-dmg)
            self.specialEffect(caster, target, dmg)
        else:
            caster.stunned = False
            self.specialEffect(caster, target, 0)

    def specialEffect(self, caster: Any, target: Any, dmg):
        pass

class Ember(Attack):
    def __init__(self):
        super().__init__(20)

class Drain(Attack):
    def __init__(self):
        super().__init__(15)
    def specialEffect(self, caster : Any, target : Any, dmg):
        caster.hp.modify(int(0.5*dmg+1))

class Headbutt(Attack):
    def __init__(self):
        super().__init__(25)
    def specialEffect(self, caster: Any, target: Any, dmg):
        caster.hp.modify(-4)

class Sleep(Attack):
    def specialEffect(self, caster: Any, target: Any, dmg):
        caster.hp.modify(14)
        caster.asleep = True

class Snore(Attack):
    def specialEffect(self, caster: Any, target: Any, dmg):
        target.defense.modify(1)

class Reinforce(Attack):
    def specialEffect(self, caster: Any, target: Any, dmg):
        caster.defense.modify(1)

class Roar(Attack):
    def specialEffect(self, caster: Any, target: Any, dmg):
        caster.atk.modify(1)

class SleepPowder(Attack):
    def specialEffect(self, caster: Any, target: Any, dmg):
        target.asleep = True

class Growl(Attack):
    def specialEffect(self, caster: Any, target: Any, dmg):
        target.atk.modify(-1)

class Carapace(Attack):
    def specialEffect(self, caster: Any, target: Any, dmg):
        caster.defense.modify(2)

class Protect(Attack):
    def specialEffect(self, caster: Any, target: Any, dmg):
        target.stunned = True

class WaterCanon(Attack):
    def __init__(self):
        super().__init__(15)
    def specialEffect(self, caster: Any, target: Any, dmg):
        target.defense.modify(-1)