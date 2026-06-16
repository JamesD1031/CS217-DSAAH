n = int(input())
arr = []
for i in range(n):
    arr.append(input())

for i in range(n):
    smallest = i
    for j in range(i+1, n):
        if arr[j] < arr[smallest]:
            smallest = j
    arr[i], arr[smallest] = arr[smallest], arr[i]

print(arr)