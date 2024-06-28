# S07-P1

# Implement the following `isPalindrome` function, such that all test pass (of # course, you are not allowed to use any non-local variable in the function ...).
# In case you don't know what a palindrome is, checkout : https://de.wikipedia.org/wiki/Palindrom.

#```python
sentence1 = "Vitaler Nebel mit Sinn ist im Leben relativ"
sentence2 = "In girum imus nocte ecce et consumimur igni"
sentence3 = "Chocolate actually doesn't give bonus points (sorry I lied ... but tanks anyway, that was appreciated)"

def isPalindrome(sentence):
    sentence = sentence.lower().replace(' ', '')
    return sentence == sentence[::-1]

assert isPalindrome(sentence1)
assert isPalindrome(sentence2)
assert not isPalindrome(sentence3) 
#```

