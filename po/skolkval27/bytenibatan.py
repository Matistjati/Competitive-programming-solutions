wheat = int(input())
stone = int(input())
wool = int(input())
wood = int(input())

while wheat < 3 and wood >= 3:
    wheat += 1
    wood -= 3

while wood >= 3:
    wood -= 3
    wool += 1

while wool >= 2:
    wool -= 2
    stone += 1

if wheat >= 3 and stone >= 2:
    print("JA")
else:
    print("NEJ")
