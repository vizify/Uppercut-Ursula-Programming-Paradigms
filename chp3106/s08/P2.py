class Rectangle(object):

    def __init__(self, base, height):
        for name, val in locals().items():
            if name != "self":
                try:
                    val = float(val)
                    setattr(self, name, val)
                except TypeError:
                    raise ValueError(f"{name} cannot be converted to float ({val})")

    @property
    def area(self):
        return self.base*self.height


class Triangle(Rectangle):
    @property
    def area(self):
        return super().area/2


# Do not modify the lines below
rect = Rectangle(2, 3)
assert type(rect.area) is float
assert rect.area == 6.0

tri = Triangle(2, 3)
assert type(tri.area) is float
assert tri.area == 3.0