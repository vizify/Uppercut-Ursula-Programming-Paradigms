import os
class Analyse:
    def __init__(self):
        self.a,self.w, self.li = 0, 0, 0
        self.words = {}
    
    def analyse(self, line):
            #print(line)
            for char in line:
                if  char.isalpha():
                    char = char.lower()
                    self.a += 1
                    for i in char:
                        if char in self.words:
                            self.words[char] += 1
                        else:
                            self.words[char] = 1


a = Analyse()
try:
    with open('text.txt', 'r') as file:
        while True:
            line = file.readline()
            a.w += len(line.split())
            if line == '\n':
                pass
            elif not line:
                break
            else:
                a.analyse(line)
                a.li += 1

        ratio = a.w/a.li
        var = len([key for key, _ in a.words.items()])
        max_var = max(a.words.values())
        most_freg = [letter for letter, count in a.words.items() if count == max_var]

        for i in range(len(most_freg)):
            if i < len(most_freg) - 1:
                if most_freg[i] > most_freg[i+1]:
                    temp = most_freg[i]
                    most_freg[i] = most_freg[i+1]
                    most_freg[i+1] = temp
                else:
                    pass
        
        print(f"Analyze for text.txt\n -- nLines : {a.li}\n -- nWords : {a.w} ({ratio:.2f})\n -- nLetters : {a.a}\n -- most used letter(s) : {', '.join(most_freg)} ({max_var})\n -- number of different letters used : {var}")

except FileNotFoundError:
    print(f"ERROR: could not read the text.txt file")