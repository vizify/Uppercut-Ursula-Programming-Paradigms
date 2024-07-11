class Stat:
    def __init__(self, limit_to_base=False):
        self._base = 0
        self._current = 0
        self.limit_to_base = limit_to_base
        self.current = property(lambda self: self._current)  # read-only property

    def set_base(self, value):
        self._base = value
        self._current = value

    def __iadd__(self, other):
        self._base += 2
        return self

    def reset(self):
        self._current = self._base

    def modify(self, delta):
        self._current += delta

        if self._current < 0:
            self._current = 0
        if self._current > 100:
            self._current = 100

        if self.limit_to_base:
            if self._current > self._base:
                self._current = self._base

    def __str__(self):
        return f"{self._current}/{self._base}"

