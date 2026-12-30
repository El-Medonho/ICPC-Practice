n = int(input())

dig = []

while(n > 0):
    if(n % 2 == 0): dig += [0]
    else: dig += [1]
    n = n // 2

x = 0
y = 0
xc = 0
yc = 0
xd = []
yd = []

for i in range(0, dig.__len__()):
    if(i == 0):
        # if(dig[i] == 1): x = x+1
        xc = xc+1
    elif(i == 1):
        # if(dig[i] == 1): y = y+1
        yc = yc+1
    else:
        xl = xc
        yl = yc
        xc = xc - yl
        yc = yc + xl
        # if(dig[i] == 1): 
        #     x = x + xc
        #     y = y + yc

    xd += [xc]
    yd += [yc]

m = 1
cnt = 0
s = 0
l = 0

for i in range(0, dig.__len__()):
    j = len(dig) - 1 - i
    if(dig[j] == 1):
        x += xd[j] * m
        y += yd[j] * m
        if(l == 0): m *= -1
    l = dig[j]

print(x, y)
        