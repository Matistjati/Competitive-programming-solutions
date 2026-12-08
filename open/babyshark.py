s = input().split()

best = [-1,-1,"asd"]

run = [-1,""]
for i,w in enumerate(s):
    if w == run[1]:
        run[0] += 1
    else:
        run = [1, w]
    best = max(best, [run[0],-i,run[1]])

print(best[2])
