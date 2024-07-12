from abc import ABC, abstractmethod
from typing import Any

MAX_POKEBALL = 3

class Stat():
    def __init__(self, limit_to_base):
        self._base = 0
        self._current = 0
        self._limit_to_base = limit_to_base

    @property
    def current(self):
        return self._current

    def setBase(self, value: int):
        self._base = value
        self._current = value
        return self

    def __iadd__(self, other):
        self._base += other
        return self
    
    def reset(self):
        self._current = self._base
        return self
    
    def modify(self, delta: int):
        self._current += delta

        if self._current < 0:
            self._current = 0
        if self._current > 100:
            self._current = 100
        if self._limit_to_base == True:
            if self._current > self._base:
                self._current = self._base

    def __str__(self):
        return f"{self._current}/{self._base}"
    
class Pokemon():
    number = 0
    def __init__(self, n: str, l: int):
        Pokemon.number += 1
        self.name = n
        self.level = l
        self.currentMove = 0
        self.asleep = False
        self.stunned = False
        self.hp =  Stat(True)
        self.atk = Stat(False)
        self.defense = Stat(False)
        self.strategy = []
        self.Attack = []
        self.moves = []

    def __del__(self):
        Pokemon.number -= 1

    def isKO(self):
        return self.hp._current <= 0
    
    def rest(self):
        self.hp.reset()
        self.atk.reset()
        self.defense.reset()
        self.asleep = False
        self.currentMove = 0
    
    def restart(self):
        self.atk.reset()
        self.defense.reset()
        self.asleep = False
        self.stunned = False
        self.currentMove = 0

    def levelUp(self):
        self.level += 2
        self.hp += 2
        self.atk += 2
        self.defense += 2

    def attack(self, other):
        if self.isKO() or other.isKO():
            return False
        if self.asleep:
            self.asleep = False
            return False
        
        currentMoveIndex = self.strategy[self.currentMove]
        #self.moves[currentMoveIndex].execute
        self.currentMove = (self.currentMove + 1) % len(self.strategy)
        return True
    
    def fightWith(self, other):
        roundCounter = 0
        while not self.isKO() and not other.isKO() and roundCounter < 200:
            self.attack(other)
            if other.isKO() or self.isKO():
                break
            other.attack(self)
            roundCounter += 1
        return not self.isKO()
    
    def readStrategy(self, tokens, name):
        default_strategy = [0, 1, 2]
        i = 0
        if len(tokens) < 3 and len(tokens) > 0:
            str = ' '.join(tokens)
            str = str[:-1]
            raise ValueError(f"incomplete strategy for {name} ({str})")
        while i < 3:
            try:
                if i >= len(tokens):
                    self.strategy.append(self.default_strategy[i])
                    continue
                moveIndex = int(tokens[i])
                if moveIndex < 0 or moveIndex > 2:
                    raise ValueError("lol")
            except ValueError as e:
                raise ValueError(f"wrong strategy input for {name} ({tokens[i]})")
            self.strategy.append(moveIndex)
            i += 1
        if len(tokens) > 3:
            extra_tokens = ' '.join(tokens[3:])
            print(f"WARNING : ignoring additional strategy inputs for {name} ({extra_tokens})")

    def __str__(self):
        return f"(hp: {self.hp}, atk: {self.atk}, def: {self.defense}, lvl: {self.level})"
    
    @classmethod
    def infos(cls):
        print(f"Number of Pokemons in the area: {cls.number}")
    
    def __copy__(self):
        print("Cloning Pokemon is forbidden in this world !!!")
        return self
    
    @abstractmethod
    def setup(self):
        pass
def WARN(x):
    print(f"WARNING : {x}")
class Trainer():
    def __init__(self):
        self.pokemons = [None] * MAX_POKEBALL
    
    def encounter(self, world):
        p = None
        t = None

        lines = world.splitlines()
        allTokens = []
        for line in lines:
            line = line.strip()
            tokens = line.split()
            allTokens.append(tokens)

        if not tokens:
            raise ValueError("empty line")
        
        #for token in allTokens:
            #print(token)

        strats = []
        level = 1
        for i in range(len(allTokens)):
            if allTokens[i][0] != "TeamRocket":
                if len(allTokens[i]) == 1:
                    WARN(f"no level nor strategy given for " + tokens[0] + "in input, file, level=1 and 0 1 2 as default strategy")
                else:
                    level = int(allTokens[i][1])
                    if level < 0:
                        raise ValueError(f"negative level for {tokens[0]}")
                
                if allTokens[i][0] == "Ronflex":
                    p = Ronflex(level)
                elif allTokens[i][0] == "Dracofeu":
                    p = Dracofeu(level)
                elif allTokens[i][0] ==  "Florizarre":
                    p = Florizarre(level)
                elif allTokens[i][0] == "Tortank":
                    p = Tortank(level)
                else:
                    raise ValueError(f"encountered unknown Pokemon ({tokens[0]})")
                
                if len(allTokens[i]) == 2:
                    WARN(f"no strategy given for {allTokens[i][0]} in input file, using 0 1 2 as default strategy")
                if len(allTokens[i]) > 2:
                    strats = tokens[2:]
                p.readStrategy(strats, allTokens[i][0])
                p.setup()

                j = 0
                while j < MAX_POKEBALL:
                    if self.pokemons[j] is None:
                        print(f" -- captured : {p.name} {p}")
                        self.pokemons[j] = p
                        break
                    j += 1
                
                if j == MAX_POKEBALL:
                    n = 0
                    while n < MAX_POKEBALL and self.pokemons[n] is not None:
                        self.pokemons[n].rest()
                        mainWins = self.pokemons[n].fightWith(p)
                        if mainWins:
                            print(f" -- {self.pokemons[n].name} {self.pokemons[n]} won against {p.name} {p}")
                            self.pokemons[n].levelUp()
                            del p
                            p = None
                            break
                        else:
                            print(f" -- {self.pokemons[n]} lost against {p}")
                            del self.pokemons[n]
                            for c in range(n, MAX_POKEBALL - 1):
                                self.pokemons[c] = self.pokemons[c + 1]
                                if self.pokemons[c + 1] is None:
                                    break
                            self.pokemons[MAX_POKEBALL - 1] = None
                            p.restart()
                    if self.pokemons[0] is None:
                        del p
                        p = None

                #for element in self.pokemons:
                    #print(element)
                
            else:
                t = TeamRocket()
                t.stealPoke(self)

                return True
    def steal(self):
        if self.pokemons[0] is not None:
            temp = self.pokemons[0]
            for i in range(len(self.pokemons) - 1):
                self.pokemons[i] = self.pokemons[i + 1]
                if self.pokemons[i + 1] is None:
                    break
            self.pokemons[-1] = None
            return temp
        else:
            return None

class TeamRocket(Trainer):
    stolenNum = 0
    stolenPoke = [None] * MAX_POKEBALL

    def __init__(self):
        super().__init__()

    @classmethod
    def infos(cls):
        print("Pokemon stolen by TeamRocket :")
        for i in range(cls.stolenNum):
            if cls.stolenPoke[i] is not None:
                print(f"- {cls.stolenPoke[i].name}{cls.stolenPoke[i]}")

    def stealPoke(self, t):
        stolen_pokemon = t.steal()
        if stolen_pokemon is not None:
            TeamRocket.stolenPoke[TeamRocket.stolenNum] = stolen_pokemon
            TeamRocket.stolenNum += 1

class Ronflex(Pokemon):
    def __init__(self, level):
       super().__init__("Ronflex", level) 
       self.setup()
    def setup(self):
        self.hp.setBase(60)
        self.atk.setBase(45)
        self.defense.setBase(30)

        self.moves = [Headbutt(), Sleep(), Snore()]

class Dracofeu(Pokemon):
    def __init__(self, level):
       super().__init__("Dracofeu", level) 
       self.setup()
    def setup(self):
        self.hp.setBase(50)
        self.atk.setBase(55)
        self.defense.setBase(35)

        self.moves = [Ember(), Reinforce(), Roar()]

class Florizarre(Pokemon):
    def __init__(self, level):
       super().__init__("Florizarre", level) 
       self.setup()
    def setup(self):
        self.hp.setBase(45)
        self.atk.setBase(45)
        self.defense.setBase(35)

        self.moves = [Drain(), SleepPowder(), Growl()]

class Tortank(Pokemon):
    def __init__(self, level):
       super().__init__("Tortank", level) 
       self.setup()
    def setup(self):
        self.hp.setBase(45)
        self.atk.setBase(40)
        self.defense.setBase(35)

        self.moves = [WaterCanon(), Carapace(), Protect()]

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