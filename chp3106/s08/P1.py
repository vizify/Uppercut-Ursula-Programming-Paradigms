class Sentence():

    def __init__(self, s):
        self.s = s

    @property
    def copy(self):
        return Sentence(self.s)

    def __iadd__(self, other):
        if isinstance(other, Sentence):
            self.s += "\n" + other.s
        else:
            try:
                self.s += "\n" + other
            except TypeError:
                raise ValueError(f"cannot add {type(other)} to Sentence ({other})")
        return self
    
    def __add__(self, other): #overloads the add operator
        if isinstance(other, Sentence):
            return Sentence(self.s + "\n" + other.s)
        else:
            try:
                return Sentence(self.s + "\n" + other)
            except TypeError:
                raise ValueError(f"cannot add {type(other)} to Sentence ({other})")
            
    def __radd__(self, other): #overloads the radd operator
        return self.__add__(other)

    def __eq__(self, other):  #overloads the eq operator
        if isinstance(other, Sentence):
            return self.s == other.s
        else:
            try:
                return self.s == other
            except TypeError:
                raise ValueError(f"cannot add {type(other)} to Sentence ({other})")    
        
# Do not modify the code below
s1 = Sentence("Es war einmal in ei'm kleinen Städtchen, da")
s2 = Sentence("Lebte ein Mädchen namens Barbara")

easySong = s1 + s2
easySong += "Und diese Barbara war im ganzen Land"
easySong = "Für ihren abartig guten Rhabarberkuchen bekannt" + easySong
assert(type(easySong) == Sentence)

result = """
Es war einmal in ei'm kleinen Städtchen, da
Lebte ein Mädchen namens Barbara
Und diese Barbara war im ganzen Land
Für ihren abartig guten Rhabarberkuchen bekannt
""".strip()
#print(easySong.s)
assert easySong == result