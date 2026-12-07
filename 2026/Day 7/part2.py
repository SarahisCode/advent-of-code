#part 2
from collections import defaultdict
def findLocation(thing, prev_used):
    print(thing, prev_used)
    if len(prev_used) > 6:
        exit()
    if thing in findKey:
        for info in findKey[thing]:
            if info[0] == "at":
                return info[1]
            elif info[0] == "between":
                looping = False
                for part in info[1]:
                    if part in prev_used:
                        looping = True
                if looping:
                    continue
                firstLocation = findLocation(info[1][0], prev_used+[thing])
                secondLocation = findLocation(info[1][1], prev_used+[thing])
                return [(firstLocation[0]+secondLocation[0])/2, (firstLocation[1]+secondLocation[1])/2]
            elif info[0] == "ray":
                firstLocation = findLocation(info[1][0], prev_used+[thing])
                secondLocation = findLocation(info[1][1], prev_used+[thing])
                return [2*secondLocation[0]-firstLocation[0], 2*secondLocation[1]-firstLocation[1]]
            else:
                if info[1][1] in prev_used:
                    continue
                firstLocation = findLocation(info[1][1], prev_used+[thing])
                return [info[1][0][0]+firstLocation[0], info[1][0][1]+firstLocation[1]]   
    for start in findKey:
        for info in findKey[start]:
            if info[0] == "from":
                if info[1][1] == thing:
                    vect = info[1][0]
                    firstLocation = findLocation(start, prev_used+[thing])
                    return [firstLocation[0]+vect[0],firstLocation[1]+vect[1]]
            elif info[0] == "between":
                if thing in info[1]:
                    print(info)
                    otherLocation = findLocation(info[1][1-info[1].index(thing)], prev_used+[thing])
                    startLocation = findLocation(start, prev_used+[thing])
                    return [2*startLocation[0]-otherLocation[0], 2*startLocation[1]-otherLocation[1]]
    print(thing+" exploded")

with open("input.txt", "r") as f:
    stuff= f.readlines()

part1 = True
findKey = defaultdict(list)
for line in stuff:
    words = line.strip().split(" ")
    if words[2] == "at":
        findKey[words[0]].append(["at", [int(i) for i in words[3].split(",")]])
    elif words[2] == "between":
        findKey[words[0]].append(["between", [words[3], words[5]]])
    else:
        findKey[words[0]].append(["from", [[int(i) for i in words[2].split(",")], words[4]]])
print(findKey["RPQHRH"])
                


if part1:
    print(findLocation("SHOVEL", []))
else:
    print(findLocation("X", []))