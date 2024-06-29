# S07-P2

#Reduce the following Python code snippets into one-line statements using list or dictionary comprehension.

#```python
numbers = [31, 96, 72, 9, 85, 7, 84, 86, 94, 75]

# Compute the list of the sum of the digits for each number
sumDigits = []
for num in numbers:
    digits = str(num)
    s = 0
    for d in digits:
        s += int(d)
    sumDigits.append(s)

s1 = [sum(int(d) for d in str(num)) for num in numbers] # -> replace by your solution
assert s1 == sumDigits


# Sort into even and odd numbers
parity = {"even": [], "odd": []}
for num in numbers:
    if num % 2 == 0:
        parity["even"].append(num)
    else:
        parity["odd"].append(num)

s2 = {"even": [num for num in numbers if num % 2 == 0], "odd": [num for num in numbers if num %2 != 0]} # -> replace by your solution
assert s2 == parity    
#```

