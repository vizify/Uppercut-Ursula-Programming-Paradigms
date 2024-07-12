class Stat():
    def __init__(self, limit_to_base):
        self._base = 0
        self._current = 0
        self._limit_to_base = limit_to_base

    @property
    def current(self):
        return self._current

    def setBase(self, value: int):
        self.base = value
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
