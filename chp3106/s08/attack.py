from typing import Tuple

class Pokemon:
    def __init__(self, atk: int, def_: int, hp: int, level: int):
        self.atk = Stat(atk)
        self.def_ = Stat(def_)
        self.hp = Stat(hp)
        self.level = level
        self.asleep = False
        self.stunned = False

class Stat:
    def __init__(self, current: int):
        self.current = current
    
    def modify(self, amount: int):
        self.current = max(0, self.current + amount)

class Attack:
    def __init__(self, power: int = 0):
        self.power = power
    
    def get_damage(self, caster: Pokemon, target: Pokemon) -> int:
        if self.power == 0:
            return 0
        P = float(self.power)
        A = float(caster.atk.current)
        LA = float(caster.level)
        D = float(target.def_.current)
        LD = float(target.level)
        LM = float((LA + LD) / 2)
        return max(int(P * (A * LA - D * LD) / (100.0 * LM)), 0) + 1
    
    def execute(self, caster: Pokemon, target: Pokemon):
        dmg = self.get_damage(caster, target)
        if not caster.stunned:
            target.hp.modify(-dmg)
            self.special_effect(caster, target, dmg)
        else:
            caster.stunned = False
            self.special_effect(caster, target, 0)
    
    def special_effect(self, caster: Pokemon, target: Pokemon, dmg: int):
        pass

class Ember(Attack):
    def __init__(self):
        super().__init__(20)
    
    def special_effect(self, caster: Pokemon, target: Pokemon, dmg: int):
        pass

class Drain(Attack):
    def __init__(self):
        super().__init__(15)
    
    def special_effect(self, caster: Pokemon, target: Pokemon, dmg: int):
        caster.hp.modify(int(0.5 * dmg + 1))

class Headbutt(Attack):
    def __init__(self):
        super().__init__(25)
    
    def special_effect(self, caster: Pokemon, target: Pokemon, dmg: int):
        caster.hp.modify(-4)

class Sleep(Attack):
    def special_effect(self, caster: Pokemon, target: Pokemon, dmg: int):
        caster.hp.modify(14)
        caster.asleep = True

class Snore(Attack):
    def special_effect(self, caster: Pokemon, target: Pokemon, dmg: int):
        target.def_.modify(-1)

class Reinforce(Attack):
    def special_effect(self, caster: Pokemon, target: Pokemon, dmg: int):
        caster.def_.modify(1)

class Roar(Attack):
    def special_effect(self, caster: Pokemon, target: Pokemon, dmg: int):
        caster.atk.modify(1)

class SleepPowder(Attack):
    def special_effect(self, caster: Pokemon, target: Pokemon, dmg: int):
        target.asleep = True

class Growl(Attack):
    def special_effect(self, caster: Pokemon, target: Pokemon, dmg: int):
        target.atk.modify(-1)

class Carapace(Attack):
    def special_effect(self, caster: Pokemon, target: Pokemon, dmg: int):
        caster.def_.modify(2)

class Protect(Attack):
    def special_effect(self, caster: Pokemon, target: Pokemon, dmg: int):
        target.stunned = True

class WaterCanon(Attack):
    def __init__(self):
        super().__init__(15)
    
    def special_effect(self, caster: Pokemon, target: Pokemon, dmg: int):
        target.def_.modify(-1)

