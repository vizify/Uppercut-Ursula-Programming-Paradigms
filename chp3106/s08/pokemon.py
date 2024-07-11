import warnings
import random
from abc import ABC, abstractmethod
from stat import Stat
from attack import Headbutt, Sleep, SleepPowder, Snore, Ember, Drain, Reinforce, Roar, Growl, Carapace, Protect, WaterCanon

class Pokemon:
    number = 0

    def __init__(self, name, level):
        self.name = name
        self.level = level
        self.current_move = 0
        self.asleep = False
        self.hp = Stat(True)
        self.atk = Stat(False)
        self.def_ = Stat(False)
        self.strategy = []
        self.moves = []
        Pokemon.number += 1

    def __del__(self):
        Pokemon.number -= 1

    def is_ko(self):
        return self.hp.current <= 0

    def rest(self):
        self.hp.reset()
        self.atk.reset()
        self.def_.reset()
        self.asleep = False
        self.current_move = 0

    def restart(self):
        self.atk.reset()
        self.def_.reset()
        self.asleep = False
        self.stunned = False
        self.current_move = 0

    def level_up(self):
        self.level += 1
        self.hp += 1
        self.atk += 1
        self.def_ += 1

    def attack(self, other):
        if self.is_ko() or other.is_ko():
            return False
        if self.asleep:
            self.asleep = False
            return False

        current_move_index = self.strategy[self.current_move]
        self.moves[current_move_index].execute(self, other)

        self.current_move = (self.current_move + 1) % len(self.strategy)
        return True

    def fight_with(self, other):
        round_counter = 0
        while not self.is_ko() and not other.is_ko() and round_counter < 200:
            self.attack(other)
            if other.is_ko() or self.is_ko():
                break
            other.attack(self)
            round_counter += 1
        return not self.is_ko()

    def read_strategy(self, tokens, name):
        default_strategy = [0, 1, 2]

        if len(tokens) < 3 and len(tokens) > 0:
            raise ValueError(f"incomplete strategy for {name} ({' '.join(tokens)})")

        for i in range(3):
            try:
                if i >= len(tokens):
                    self.strategy.append(default_strategy[i])
                    continue
                move_index = int(tokens[i])
                if move_index < 0 or move_index > 2:
                    raise ValueError
            except ValueError:
                raise ValueError(f"wrong strategy input for {name} ({tokens[i]})")
            self.strategy.append(move_index)

        if len(tokens) > 3:
            warnings.warn(f"ignoring additional strategy inputs for {name} ({' '.join(tokens[3:])})")

    def __str__(self):
        return f"{self.name} (hp: {self.hp}, atk: {self.atk}, def: {self.def_}, lvl: {self.level})"

    @classmethod
    def infos(cls):
        print(f"Number of Pokemons in the area : {cls.number}")

    def __copy__(self):
        print("Cloning Pokemon is forbidden in this world !!!")
        return self

class Ronflex(Pokemon):
    def __init__(self, level):
        super().__init__("Ronflex", level)
        self.setup()

    def setup(self):
        self.hp.set_base(60)
        self.atk.set_base(45)
        self.def_.set_base(30)

        self.moves = [Headbutt(), Sleep(), Snore()]

class Dracofeu(Pokemon):
    def __init__(self, level):
        super().__init__("Dracofeu", level)
        self.setup()

    def setup(self):
        self.hp.set_base(50)
        self.atk.set_base(55)
        self.def_.set_base(35)

        self.moves = [Ember(), Reinforce(), Roar()]

class Florizarre(Pokemon):
    def __init__(self, level):
        super().__init__("Florizarre", level)
        self.setup()

    def setup(self):
        self.hp.set_base(45)
        self.atk.set_base(45)
        self.def_.set_base(35)

        self.moves = [Drain(), SleepPowder(), Growl()]

class Tortank(Pokemon):
    def __init__(self, level):
        super().__init__("Tortank", level)
        self.setup()

    def setup(self):
        self.hp.set_base(45)
        self.atk.set_base(40)
        self.def_.set_base(35)

        self.moves = [WaterCanon(), Carapace(), Protect()]

# Note: The Stat, Move, and specific move classes (like Headbutt, Sleep, etc.) are not provided in the original code,
# so they are not included in this translation. You would need to implement these classes separately.

def WARN(x):
    print(f"WARNING : {x}")

class Pokemon(ABC):
    number = 0

    def __init__(self, level):
        self.level = level
        Pokemon.number += 1

    @abstractmethod
    def setup(self):
        pass

    @abstractmethod
    def restart(self):
        pass

    @abstractmethod
    def rest(self):
        pass

    @abstractmethod
    def levelUp(self):
        pass

    def readStrategy(self, strats, name):
        if not strats:
            WARN(f"no strategy given for {name} in input file, using 0 1 2 as default strategy")
            self.strategy = [0, 1, 2]
        else:
            self.strategy = [int(s) for s in strats]

    def fightWith(self, other):
        return random.choice([True, False])

    def __str__(self):
        return f"{self.__class__.__name__} (Lv. {self.level})"

class Ronflex(Pokemon):
    def setup(self):
        pass

    def restart(self):
        pass

    def rest(self):
        pass

    def levelUp(self):
        self.level += 1

class Dracofeu(Pokemon):
    def setup(self):
        pass

    def restart(self):
        pass

    def rest(self):
        pass

    def levelUp(self):
        self.level += 1

class Florizarre(Pokemon):
    def setup(self):
        pass

    def restart(self):
        pass

    def rest(self):
        pass

    def levelUp(self):
        self.level += 1

class Tortank(Pokemon):
    def setup(self):
        pass

    def restart(self):
        pass

    def rest(self):
        pass

    def levelUp(self):
        self.level += 1

class Trainer:
    MAX_POKEBALL = 6

    def __init__(self):
        self.pokemons = [None] * self.MAX_POKEBALL

    def encounter(self, world):
        p = None
        t = None

        line = world.readline().strip()
        tokens = line.split()

        if not tokens:
            raise ValueError("encountered empty line")

        strats = []
        level = 1
        if tokens[0] != "TeamRocket":
            if len(tokens) == 1:
                WARN(f"no level nor strategy given for {tokens[0]} in input file, using level=1 and 0 1 2 as default strategy")
            else:
                level = int(tokens[1])
                if level < 0:
                    raise ValueError(f"negative level for {tokens[0]}")

            if tokens[0] == "Ronflex":
                p = Ronflex(level)
            elif tokens[0] == "Dracofeu":
                p = Dracofeu(level)
            elif tokens[0] == "Florizarre":
                p = Florizarre(level)
            elif tokens[0] == "Tortank":
                p = Tortank(level)
            else:
                raise ValueError(f"encountered unknown Pokemon ({tokens[0]})")

            if len(tokens) == 2:
                WARN(f"no strategy given for {tokens[0]} in input file, using 0 1 2 as default strategy")
            if len(tokens) > 2:
                strats = tokens[2:]

            p.readStrategy(strats, tokens[0])
            p.setup()

            i = 0
            while i < self.MAX_POKEBALL:
                if self.pokemons[i] is None:
                    print(f" -- captured : {p}")
                    self.pokemons[i] = p
                    break
                i += 1

            if i == self.MAX_POKEBALL:
                n = 0
                while n < self.MAX_POKEBALL and self.pokemons[n] is not None:
                    self.pokemons[n].rest()
                    main_wins = self.pokemons[n].fightWith(p)
                    if main_wins:
                        print(f" -- {self.pokemons[n]} won against {p}")
                        self.pokemons[n].levelUp()
                        del p
                        p = None
                        break
                    else:
                        print(f" -- {self.pokemons[n]} lost against {p}")
                        del self.pokemons[n]
                        for c in range(n, self.MAX_POKEBALL - 1):
                            self.pokemons[c] = self.pokemons[c + 1]
                            if self.pokemons[c + 1] is None:
                                break
                        self.pokemons[self.MAX_POKEBALL - 1] = None
                        p.restart()
                if self.pokemons[0] is None:
                    del p
                    p = None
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
    stolenPoke = [None] * Trainer.MAX_POKEBALL

    def __init__(self):
        super().__init__()

    @classmethod
    def infos(cls):
        print("Pokemon stolen by TeamRocket :")
        for i in range(cls.stolenNum):
            if cls.stolenPoke[i] is not None:
                print(f"- {cls.stolenPoke[i]}")

    def stealPoke(self, t):
        stolen_pokemon = t.steal()
        if stolen_pokemon is not None:
            TeamRocket.stolenPoke[TeamRocket.stolenNum] = stolen_pokemon
            TeamRocket.stolenNum += 1

