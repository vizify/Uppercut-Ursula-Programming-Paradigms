import random
from abc import ABC, abstractmethod
from pokemon import Pokemon, Ronflex, Dracofeu, Florizarre, Tortank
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

