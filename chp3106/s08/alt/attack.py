from typing import Any

class Attack:
    def __init__(self, power: int = 0):
        self.power = power

    def get_damage(self, caster: Any, target: Any) -> int:
        if self.power == 0:
            return 0
        P = float(self.power)
        A = float(caster.atk.current)
        LA = float(caster.level)
        D = float(target.def_.current)
        LD = float(target.level)
        LM = float((LA + LD) / 2)
        return max(int(P * (A * LA - D * LD) / (100.0 * LM)), 0) + 1

    def execute(self, caster: Any, target: Any) -> None:
        dmg = self.get_damage(caster, target)
        if not caster.stunned:
            target.hp.modify(-dmg)
            self.special_effect(caster, target, dmg)
        else:
            caster.stunned = False
            self.special_effect(caster, target, 0)

    def special_effect(self, caster: Any, target: Any, dmg: int) -> None:
        pass

class Ember(Attack):
    def __init__(self):
        super().__init__(20)

    def special_effect(self, caster: Any, target: Any, dmg: int) -> None:
        # print("Ember")
        pass

class Drain(Attack):
    def __init__(self):
        super().__init__(15)

    def special_effect(self, caster: Any, target: Any, dmg: int) -> None:
        # print("Drain")
        caster.hp.modify(int(0.5 * dmg + 1))

class Headbutt(Attack):
    def __init__(self):
        super().__init__(25)

    def special_effect(self, caster: Any, target: Any, dmg: int) -> None:
        # print("Headbutt")
        caster.hp.modify(-4)

class Sleep(Attack):
    def special_effect(self, caster: Any, target: Any, dmg: int) -> None:
        # print("Sleep")
        caster.hp.modify(14)
        caster.asleep = True

class Snore(Attack):
    def special_effect(self, caster: Any, target: Any, dmg: int) -> None:
        # print("Snore")
        target.def_.modify(-1)

class Reinforce(Attack):
    def special_effect(self, caster: Any, target: Any, dmg: int) -> None:
        # print("Reinforce")
        caster.def_.modify(1)

class Roar(Attack):
    def special_effect(self, caster: Any, target: Any, dmg: int) -> None:
        # print("Roar")
        caster.atk.modify(1)

class SleepPowder(Attack):
    def special_effect(self, caster: Any, target: Any, dmg: int) -> None:
        # print("SleepPowder")
        target.asleep = True

class Growl(Attack):
    def special_effect(self, caster: Any, target: Any, dmg: int) -> None:
        # print("Growl")
        target.atk.modify(-1)

class Carapace(Attack):
    def special_effect(self, caster: Any, target: Any, dmg: int) -> None:
        caster.def_.modify(2)

class Protect(Attack):
    def special_effect(self, caster: Any, target: Any, dmg: int) -> None:
        target.stunned = True

class WaterCanon(Attack):
    def __init__(self):
        super().__init__(15)

    def special_effect(self, caster: Any, target: Any, dmg: int) -> None:
        target.def_.modify(-1)

