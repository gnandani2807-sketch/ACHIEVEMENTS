
numbers = list(map(int, input("Enter numbers separated by space: ").split()))
total = 0
maximum = numbers[0]
minimum = numbers[0]

for num in numbers:
    total += num

    if num > maximum:
        maximum = num

    if num < minimum:
        minimum = num

print("Sum =", total)
print("Max =", maximum)
print("Min =", minimum)

frequency = {}

for num in numbers:
    if num in frequency:
        frequency[num] += 1
    else:
        frequency[num] = 1

print("Frequency of each number:")
for key, value in frequency.items():
    print(key, ":", value)

reversed_list = []

for i in range(len(numbers) - 1, -1, -1):
    reversed_list.append(numbers[i])

print("Reversed List =", reversed_list)