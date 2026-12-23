
def findRoad (e , s ,mp):
    visited = set()
    current = s
    result = []
    result.append(current)
    visited.add(current)
    
    while(len(visited) < len(mp)):
        minWeight = 1000000
        for it in mp[current]:
            if it not in visited and mp[current][it] < minWeight:
                minWeight = mp[current][it]
                next = it
        if(next == ""):
            break
        visited.add(next)
        result.append(next)
        current = next
    if(s in mp[current]):
        result.append(s)
    for i in range(len(result)):
        print(result[i], end = " ")
    


def Nhap(e ):
    mp ={}
    for _ in range(e):
        x,y,z = input().split()
        z = int(z)
        if x not in mp:
            mp[x] = {}
        mp[x][y] =z
    return mp



e,s = input().split()
e = int(e)
mp = Nhap(e)
findRoad(e , s ,mp)
